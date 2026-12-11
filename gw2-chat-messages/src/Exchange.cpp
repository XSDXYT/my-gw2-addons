// SPDX-License-Identifier: LGPL-3.0-only
#include "Exchange.h"

#include "Localization.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <set>

#include <nlohmann/json.hpp>

#include "ChatLine.h"
#include "ChatShorts.h"
#include "LiteDb.h"
#include "PathText.h"
#include "Placeholders.h"
#include "Version.h"

namespace fs = std::filesystem;
using nlohmann::json;
using namespace MacroTree;

namespace
{
    constexpr size_t kMaxFileNameBytes = 80;
    constexpr int    kMaxReadDepth     = 16; // folder levels read from disk (junction loops, silly trees)

    std::string Lower(const std::string& s)
    {
        std::string out = s;
        for (char& c : out)
            if (static_cast<unsigned char>(c) < 0x80) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return out;
    }

    void ClearLinkFiles(Node& aNode)
    {
        aNode.LinkFile.clear();
        for (auto& c : aNode.Children) ClearLinkFiles(*c);
    }

    // Checks what a source gave: something there, and not too much.
    // The preview draws every warning each frame (SEC-022): list at most kMaxWarnings. JSON is
    // capped while it's read (Tree::FromJson); a folder of up to kMaxFolderFiles files is cut here.
    void CapWarnings(std::vector<std::string>& aWarnings)
    {
        if (aWarnings.size() <= kMaxWarnings + 1) return;
        const size_t more = aWarnings.size() - kMaxWarnings;
        aWarnings.resize(kMaxWarnings);
        aWarnings.push_back(MoreWarnings(more));
    }

    void Finish(Exchange::Package& aPkg)
    {
        if (!aPkg.Ok()) return;
        const size_t count = Tree::CountDescendants(aPkg.Items.Root());
        if (count == 0) aPkg.Error = TR("There's nothing to import in it.");
        else if (count > Exchange::kMaxImportItems)
            aPkg.Error = Localization::Fmt(TR("It has %zu folders and macros. At most %zu can be imported at once."),
                                           count, static_cast<size_t>(Exchange::kMaxImportItems));
    }

    bool ReadFile(const fs::path& aFile, size_t aMaxBytes, std::string& aOut, std::string& aError)
    {
        std::error_code ec;
        const auto size = fs::file_size(aFile, ec);
        if (ec) { aError = TR("It couldn't be read."); return false; }
        if (size > aMaxBytes)
        {
            aError = Localization::Fmt(TR("It's too big (over %zu KB)."), static_cast<size_t>(aMaxBytes / 1024));
            return false;
        }
        std::ifstream in(aFile, std::ios::binary);
        if (!in) { aError = TR("It couldn't be opened."); return false; }
        aOut.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        if (aOut.size() >= 3 && aOut.compare(0, 3, "\xEF\xBB\xBF") == 0) aOut.erase(0, 3); // UTF-8 BOM
        return true;
    }

    std::string Utf8Name(const fs::path& aPath) { return PathText::Utf8(aPath); } // std::string in C++17

    // A macro from raw text; false (with a warning) if the text has no lines. aTooBig: set when
    // it was left out for being too big once its characters were repaired.
    bool AddTextMacro(Tree& aTree, Node* aParent, const std::string& aName, const std::string& aText,
                      std::vector<std::string>& aWarnings, bool* aTooBig = nullptr)
    {
        // A file in another encoding (Windows-1252, say) isn't UTF-8: such bytes would make every
        // save of the library fail, so they're replaced.
        std::string text = aText;
        const bool repaired = ChatLine::RepairUtf8(text);
        if (repaired && text.size() > Exchange::kMaxTextBytes) // each replaced byte takes three (SEC-023, SEC-025)
        {
            aWarnings.push_back(Localization::Fmt(TR("\"%s\" isn't saved as UTF-8, and with its characters replaced "
                                                     "it's over %zu KB, so it was left out."),
                                                  aName.c_str(), static_cast<size_t>(Exchange::kMaxTextBytes / 1024)));
            if (aTooBig) *aTooBig = true;
            return false;
        }
        std::vector<Line> lines = ChatLine::ParseRaw(text);
        if (lines.empty())
        {
            aWarnings.push_back(Localization::Fmt(TR("\"%s\" has no lines, so it was left out."), aName.c_str()));
            return false;
        }
        if (lines.size() > kMaxLines)
        {
            lines.resize(kMaxLines);
            aWarnings.push_back(Localization::Fmt(TR("\"%s\" has more than %zu lines. Only the first %zu were kept."),
                                                  aName.c_str(), static_cast<size_t>(kMaxLines), static_cast<size_t>(kMaxLines)));
        }
        std::string name = Tree::CleanName(aName);
        if (name.empty()) name = TR("Imported macro");
        Result r = aTree.AddMacro(aParent, name);
        if (!r.Ok)
        {
            aWarnings.push_back(Localization::Fmt(TR("\"%s\" was left out: %s"), aName.c_str(), r.Error.c_str()));
            return false;
        }
        r.Target->Lines = std::move(lines);
        if (repaired)
            aWarnings.push_back(Localization::Fmt(TR("\"%s\" isn't saved as UTF-8, so some of its characters couldn't "
                                                     "be read and were replaced. Save it as UTF-8 and import it again "
                                                     "to keep them."), aName.c_str()));
        return true;
    }

    struct FolderReader
    {
        Tree&                     Items;
        std::vector<std::string>& Warnings;
        size_t                    Files = 0;
        size_t                    Bytes = 0;     // text read so far
        bool                      Full  = false; // kMaxFolderBytes reached: nothing more is read
        bool                      WarnedCount = false;
        bool                      WarnedDepth = false;

        void Read(const fs::path& aDir, Node* aParent, int aDepth)
        {
            std::error_code ec;
            std::vector<fs::directory_entry> entries;
            for (fs::directory_iterator it(aDir, fs::directory_options::skip_permission_denied, ec), end; !ec && it != end; it.increment(ec))
                entries.push_back(*it);
            std::sort(entries.begin(), entries.end(),
                      [](const fs::directory_entry& a, const fs::directory_entry& b) { return Lower(Utf8Name(a.path().filename())) < Lower(Utf8Name(b.path().filename())); });

            for (const fs::directory_entry& e : entries)
            {
                if (Full) return;
                std::error_code ec2;
                if (e.is_directory(ec2))
                {
                    if (aDepth >= kMaxReadDepth) continue;
                    Node* into = aParent;
                    const std::string name = Utf8Name(e.path().filename());
                    Result r = Items.AddFolder(aParent, name);
                    if (r.Ok) into = r.Target;
                    else if (!WarnedDepth)
                    {
                        // Too deep (or an odd name): its files go into the folder above.
                        Warnings.push_back(TR("Some folders are nested too deeply; their files were put in the folder above."));
                        WarnedDepth = true;
                    }
                    Read(e.path(), into, aDepth + 1);
                    if (into != aParent && into->Children.empty()) Items.Delete(*into); // no text files in it
                }
                else if (e.is_regular_file(ec2) && Lower(Utf8Name(e.path().extension())) == ".txt")
                {
                    if (Files >= Exchange::kMaxFolderFiles)
                    {
                        if (!WarnedCount)
                            Warnings.push_back(Localization::Fmt(TR("Only the first %zu text files were read."),
                                                                 static_cast<size_t>(Exchange::kMaxFolderFiles)));
                        WarnedCount = true;
                        return;
                    }
                    Files++;
                    std::string text, error;
                    const std::string name = Utf8Name(e.path().stem());
                    if (!ReadFile(e.path(), Exchange::kMaxTextBytes, text, error))
                    {
                        Warnings.push_back(Localization::Fmt(TR("\"%s\" was left out. %s"),
                                                             Utf8Name(e.path().filename()).c_str(), error.c_str()));
                        continue;
                    }
                    if (Bytes + text.size() > Exchange::kMaxFolderBytes)
                    {
                        Warnings.push_back(Localization::Fmt(TR("Only the first %zu MB of text files were read."),
                                                             static_cast<size_t>(Exchange::kMaxFolderBytes / (1024 * 1024))));
                        Full = true;
                        return;
                    }
                    Bytes += text.size();
                    AddTextMacro(Items, aParent, name, text, Warnings);
                }
            }
        }
    };

    // --- Planning -----------------------------------------------------------------------------

    // A folder things are planned into: the existing folder (if any) and the names taken there.
    struct Dest
    {
        const Node*           Existing = nullptr;
        int                   Level = 0;
        std::set<std::string> Folders, Macros; // lower-case names already there or planned
        // The existing items by lower-case name: a clash is one lookup, not a scan of every sibling
        // (SEC-027; the plan is rebuilt every frame while the Import window is open).
        std::map<std::string, const Node*> OldFolders, OldMacros;

        Dest(const Node* aExisting, int aLevel) : Existing(aExisting), Level(aLevel)
        {
            if (!aExisting) return;
            for (const auto& c : aExisting->Children)
            {
                const std::string lower = Lower(c->Name);
                (c->IsFolder() ? Folders : Macros).insert(lower);
                (c->IsFolder() ? OldFolders : OldMacros).emplace(lower, c.get()); // the first, as before
            }
        }

        const Node* Find(ENodeType aType, const std::string& aName) const
        {
            const auto& old = aType == ENodeType::Folder ? OldFolders : OldMacros;
            auto it = old.find(Lower(aName));
            return it == old.end() ? nullptr : it->second;
        }
    };

    std::string FreeName(const std::string& aName, const std::set<std::string>& aTaken)
    {
        // NumberedName keeps all of " (n)": cutting aName + " (n)" back to the length limit gave the
        // same taken name for every n on a 99-100 byte name, and the loop never ended (SEC-018).
        for (int n = 2;; n++)
        {
            const std::string candidate = Tree::NumberedName(aName, n);
            if (!aTaken.count(Lower(candidate))) return candidate;
        }
    }

    size_t SubtreeSize(const Node& aNode) { return 1 + Tree::CountDescendants(aNode); }

    // The user's own hotkeys (macros in the library, not the trash bin), by Combo::Pack.
    using HotkeyOwners = std::map<uint32_t, std::vector<const Node*>>;

    void CollectHotkeys(const Node& aFolder, HotkeyOwners& aOut)
    {
        for (const auto& c : aFolder.Children)
        {
            if (c->IsFolder()) CollectHotkeys(*c, aOut);
            else if (!c->Hotkey.Empty()) aOut[c->Hotkey.Pack()].push_back(c.get());
        }
    }

    bool UsesRemoved(const Node& aMacro)
    {
        for (const Line& l : aMacro.Lines)
            if (Placeholders::UsesRemoved(l.Message) || Placeholders::UsesRemoved(l.WhisperTo)) return true;
        return false;
    }

    struct Planner
    {
        const Exchange::Options& Opt;
        Exchange::Plan&          Out;
        const HotkeyOwners&      Mine;
        std::set<const Node*>    Gone; // the user's items inside a folder this import replaces

        void MarkGone(const Node& aFolder)
        {
            for (const auto& c : aFolder.Children)
            {
                Gone.insert(c.get());
                MarkGone(*c);
            }
        }

        // The flags of a macro that is imported (aReplaced: the user's macro it replaces, or null).
        void Flag(const Node& aSrc, Exchange::PlanItem& aItem, const Node* aReplaced)
        {
            using Exchange::EHotkeyRisk;
            aItem.UsesRemoved = UsesRemoved(aSrc);
            if (aItem.UsesRemoved) Out.UsesRemoved++;
            if (!Opt.SourceNote.empty())
            {
                Exchange::NoteWithSource(aSrc.Note, Opt.SourceNote, &aItem.NoteCut);
                if (aItem.NoteCut) Out.NotesCut++;
            }
            FlagNewer(aSrc, aItem);
            if (!aSrc.Hotkey.Empty())
            {
                if (!aSrc.Hotkey.HasModifier()) aItem.HotkeyRisk = EHotkeyRisk::NoModifier;
                else
                {
                    auto it = Mine.find(aSrc.Hotkey.Pack());
                    if (it != Mine.end())
                        for (const Node* owner : it->second)
                            // As in the editor: a shared hotkey only clashes where both can be active.
                            if (owner != aReplaced && !Gone.count(owner) && MacroTree::FiltersOverlap(aSrc, *owner))
                            {
                                aItem.HotkeyRisk = EHotkeyRisk::Clash;
                                break;
                            }
                }
            }
            // Replace: a risky hotkey isn't brought along, even with Keep hotkeys (owner, 2026-11-23).
            aItem.HotkeyCleared = aReplaced && Opt.KeepHotkeys && aItem.HotkeyRisk != EHotkeyRisk::None;
            if (aItem.HotkeyCleared) Out.HotkeysCleared++;
            else if (aItem.HotkeyRisk == EHotkeyRisk::NoModifier) Out.HotkeysNoModifier++; // comes along (if kept)
            else if (aItem.HotkeyRisk == EHotkeyRisk::Clash) Out.HotkeysClash++;
            if (!aReplaced) return;
            const bool brings = Opt.KeepHotkeys && !aItem.HotkeyCleared && !aSrc.Hotkey.Empty();
            aItem.LosesOwnHotkey = !aReplaced->Hotkey.Empty() && !(brings && aSrc.Hotkey == aReplaced->Hotkey);
            if (aItem.LosesOwnHotkey) Out.OwnHotkeysLost++;
            if (aItem.HotkeyCleared || aItem.LosesOwnHotkey) Out.HotkeysChanged++;
        }

        // Something from a newer version: a macro's own fields or lines, a folder's own fields (what's
        // inside a folder is flagged on its own items).
        void FlagNewer(const Node& aSrc, Exchange::PlanItem& aItem)
        {
            aItem.FromNewer = aSrc.IsMacro() ? MacroTree::HasNewerData(aSrc) : (aSrc.Extra != nullptr || MacroTree::HasUnknownColour(aSrc));
            if (aItem.FromNewer) Out.FromNewer++;
        }

        Exchange::EChoice ChoiceFor(const Node& aSrc) const
        {
            auto it = Opt.PerItem.find(&aSrc);
            Exchange::EChoice c = it != Opt.PerItem.end() ? it->second : aSrc.IsFolder() ? Opt.FolderConflict : Opt.MacroConflict;
            if (aSrc.IsMacro() && c == Exchange::EChoice::Merge) c = Exchange::EChoice::Rename;
            return c;
        }

        void Children(const Node& aSrcFolder, Dest& aDest, std::vector<Exchange::PlanItem>& aItems)
        {
            for (const auto& child : aSrcFolder.Children)
            {
                const Node& src = *child;
                Exchange::PlanItem item;
                item.Src  = &src;
                item.Name = src.Name;
                if (Opt.Unselected.count(&src)) NotSelected(src, item);
                else if (src.IsFolder()) Folder(src, aDest, item);
                else Macro(src, aDest, item);
                aItems.push_back(std::move(item));
            }
        }

        // Unticked: left out. Its contents are listed too (also unticked), so one can be ticked.
        void NotSelected(const Node& aSrc, Exchange::PlanItem& aItem)
        {
            aItem.Outcome = Exchange::EOutcome::NotSelected;
            Out.NotSelected++;
            for (const auto& c : aSrc.Children)
            {
                Exchange::PlanItem child;
                child.Src  = c.get();
                child.Name = c->Name;
                NotSelected(*c, child);
                aItem.Children.push_back(std::move(child));
            }
        }

        void Folder(const Node& aSrc, Dest& aDest, Exchange::PlanItem& aItem)
        {
            using Exchange::EChoice;
            using Exchange::EOutcome;
            const int level = aDest.Level + 1;
            // Nothing can exist that deep, so there's no name conflict to look at.
            if (level > kMaxFolderDepth)
            {
                if (Opt.Flatten)
                {
                    aItem.Outcome = EOutcome::Flattened;
                    Children(aSrc, aDest, aItem.Children); // its contents go where it would have gone
                }
                else
                {
                    aItem.Outcome = EOutcome::TooDeep;
                    Out.TooDeep += SubtreeSize(aSrc);
                }
                return;
            }

            if (aDest.Folders.count(Lower(aSrc.Name)))
            {
                aItem.Conflict = true;
                Out.Conflicts++;
                aItem.Choice = ChoiceFor(aSrc);
                const Node* existing = aDest.Find(ENodeType::Folder, aSrc.Name);
                EChoice choice = aItem.Choice;
                // Clashing with a folder this import adds itself: only a new name works.
                if (!existing && (choice == EChoice::Merge || choice == EChoice::Replace)) choice = EChoice::Rename;
                switch (choice)
                {
                case EChoice::Skip:
                    aItem.Outcome = EOutcome::Skipped;
                    Out.Skipped += SubtreeSize(aSrc);
                    return;
                case EChoice::Merge:
                {
                    aItem.Outcome = EOutcome::Merged;
                    aItem.Name    = existing->Name;
                    Out.Merged++;
                    Dest inner(existing, level);
                    Children(aSrc, inner, aItem.Children);
                    return;
                }
                case EChoice::Replace:
                {
                    aItem.Outcome = EOutcome::Replaced;
                    aItem.Name    = existing->Name;
                    Out.Replaced++;
                    FlagNewer(aSrc, aItem);
                    MarkGone(*existing); // their hotkeys don't clash with what comes in
                    Dest inner(nullptr, level); // its old contents go
                    Children(aSrc, inner, aItem.Children);
                    return;
                }
                case EChoice::Rename:
                    aItem.Outcome = EOutcome::Renamed;
                    aItem.Name    = FreeName(aSrc.Name, aDest.Folders);
                    Out.Renamed++;
                    break;
                }
            }
            aDest.Folders.insert(Lower(aItem.Name));
            Out.NewFolders++;
            FlagNewer(aSrc, aItem);
            Dest inner(nullptr, level);
            Children(aSrc, inner, aItem.Children);
        }

        void Macro(const Node& aSrc, Dest& aDest, Exchange::PlanItem& aItem)
        {
            using Exchange::EChoice;
            using Exchange::EOutcome;
            if (aDest.Macros.count(Lower(aSrc.Name)))
            {
                aItem.Conflict = true;
                Out.Conflicts++;
                aItem.Choice = ChoiceFor(aSrc);
                EChoice choice = aItem.Choice;
                const Node* existing = aDest.Find(ENodeType::Macro, aSrc.Name);
                if (!existing && choice == EChoice::Replace) choice = EChoice::Rename;
                if (choice == EChoice::Skip)
                {
                    aItem.Outcome = EOutcome::Skipped;
                    Out.Skipped++;
                    return;
                }
                if (choice == EChoice::Replace)
                {
                    aItem.Outcome = EOutcome::Replaced;
                    aItem.Name    = existing->Name;
                    Out.Replaced++;
                    Flag(aSrc, aItem, existing);
                    return;
                }
                aItem.Outcome = EOutcome::Renamed;
                aItem.Name    = FreeName(aSrc.Name, aDest.Macros);
                Out.Renamed++;
            }
            aDest.Macros.insert(Lower(aItem.Name));
            Out.NewMacros++;
            Flag(aSrc, aItem, nullptr);
        }
    };

    // --- Applying -----------------------------------------------------------------------------

    // The items in one destination folder by lower-case name, per type: built once per folder, so
    // finding or adding an item is one lookup instead of a scan of every sibling (SEC-027: 20,000
    // macros into one folder took 304 s in the test build).
    struct NameIndex
    {
        std::map<std::string, Node*> Folders, Macros;

        explicit NameIndex(Node& aFolder)
        {
            for (auto& c : aFolder.Children) Of(c->Type).emplace(Lower(c->Name), c.get());
        }
        std::map<std::string, Node*>& Of(ENodeType aType) { return aType == ENodeType::Folder ? Folders : Macros; }
        Node* Find(ENodeType aType, const std::string& aName)
        {
            auto& names = Of(aType);
            auto it = names.find(Lower(aName));
            return it == names.end() ? nullptr : it->second;
        }
    };

    void CopyMacro(const Node& aSrc, Node& aDst, bool aKeepHotkey, const std::string& aSourceNote)
    {
        aDst.Lines     = aSrc.Lines;
        aDst.GameModes = aSrc.GameModes;
        aDst.MapIds    = aSrc.MapIds;
        aDst.LinkFile.clear();
        aDst.Hotkey    = aKeepHotkey ? aSrc.Hotkey : Hotkey::Combo();
        aDst.CooldownSec = aSrc.CooldownSec;
        aDst.RandomLine  = aSrc.RandomLine;
        aDst.Note      = aSourceNote.empty() ? aSrc.Note : Exchange::NoteWithSource(aSrc.Note, aSourceNote);
        aDst.Colour    = aSrc.Colour; // a newer version's macro colour, kept as it came
        aDst.Extra     = aSrc.Extra; // a newer version's fields come along (the lines keep theirs)
    }

    // Adds a folder or macro, with "Name (2)" if the plan's name is taken after all.
    Node* AddNamed(Tree& aTree, Node& aDest, NameIndex& aIndex, ENodeType aType, const std::string& aName)
    {
        if (aType == ENodeType::Folder && Tree::FolderLevel(aDest) + 1 > kMaxFolderDepth) return nullptr;
        auto& names = aIndex.Of(aType);
        // NumberedName gives a new name for every n, so this ends.
        std::string name = Tree::CleanName(aName);
        for (int n = 2; name.empty() || names.count(Lower(name)); n++) name = Tree::NumberedName(aName, n);
        Result r = aTree.AddKnownFree(&aDest, aType, name);
        if (!r.Ok) return nullptr;
        names.emplace(Lower(r.Target->Name), r.Target);
        return r.Target;
    }

    void ApplyItems(Tree& aTree, Node& aDest, const std::vector<Exchange::PlanItem>& aItems, const Exchange::Options& aOpt, size_t& aCount)
    {
        using Exchange::EOutcome;
        NameIndex index(aDest);
        for (const Exchange::PlanItem& item : aItems)
        {
            const Node& src = *item.Src;
            switch (item.Outcome)
            {
            case EOutcome::Skipped:
            case EOutcome::TooDeep:
            case EOutcome::NotSelected:
                continue;
            case EOutcome::Flattened:
                ApplyItems(aTree, aDest, item.Children, aOpt, aCount);
                continue;
            case EOutcome::Merged:
                if (Node* existing = index.Find(ENodeType::Folder, item.Name))
                {
                    ApplyItems(aTree, *existing, item.Children, aOpt, aCount);
                    continue;
                }
                break; // gone since the plan was made: add it instead
            case EOutcome::Replaced:
                if (Node* existing = index.Find(src.Type, item.Name))
                {
                    aCount++;
                    if (src.IsFolder())
                    {
                        existing->Children.clear();
                        existing->Expanded  = src.Expanded;
                        existing->GameModes = src.GameModes; // a replaced folder takes the import's filter
                        existing->MapIds    = src.MapIds;
                        existing->Colour    = src.Colour; // and its colour
                        existing->Extra     = src.Extra;
                        ApplyItems(aTree, *existing, item.Children, aOpt, aCount);
                    }
                    else CopyMacro(src, *existing, aOpt.KeepHotkeys && !item.HotkeyCleared, aOpt.SourceNote);
                    continue;
                }
                break;
            case EOutcome::New:
            case EOutcome::Renamed:
                break;
            }

            Node* added = AddNamed(aTree, aDest, index, src.Type, item.Name);
            if (!added) continue;
            aCount++;
            if (src.IsFolder())
            {
                added->Expanded  = src.Expanded;
                added->GameModes = src.GameModes; // its filter comes along
                added->MapIds    = src.MapIds;
                added->Colour    = src.Colour; // its colour too
                added->Extra     = src.Extra;
                ApplyItems(aTree, *added, item.Children, aOpt, aCount);
            }
            else CopyMacro(src, *added, aOpt.KeepHotkeys && !item.HotkeyCleared, aOpt.SourceNote);
        }
    }
}

namespace Exchange
{
    json ExportJson(const std::vector<const Node*>& aNodes, int aFormat)
    {
        json children = json::array();
        for (const Node* n : aNodes)
        {
            if (!n) continue;
            json j = MacroTree::NodeToJson(*n);
            // Link files are paths on this PC; they mean nothing elsewhere. Favourites are your own.
            std::vector<json*> stack{&j};
            while (!stack.empty())
            {
                json* cur = stack.back();
                stack.pop_back();
                cur->erase("link_file");
                cur->erase("favourite");
                auto it = cur->find("children");
                if (it != cur->end() && it->is_array())
                    for (json& c : *it) stack.push_back(&c);
            }
            children.push_back(std::move(j));
        }
        return json{{"format", aFormat}, {"saved_by", CHATMSG_VER_TEXT}, {"kind", "export"},
                    {"root", {{"children", std::move(children)}}}};
    }

    std::string ExportJsonText(const std::vector<const Node*>& aNodes, int aFormat)
    {
        // Text that isn't UTF-8 is written as U+FFFD instead of throwing.
        return ExportJson(aNodes, aFormat).dump(2, ' ', false, json::error_handler_t::replace);
    }

    std::string ExportText(const Node& aMacro) { return ChatLine::SerializeRaw(aMacro.Lines); }

    namespace
    {
        void SetPickedSubtree(Pick& aPick, const Node& aNode, bool aOn)
        {
            if (aOn) aPick.Ids.insert(aNode.Id);
            else aPick.Ids.erase(aNode.Id);
            for (const auto& c : aNode.Children) SetPickedSubtree(aPick, *c, aOn);
        }

        bool AnyPickedInside(const Pick& aPick, const Node& aFolder)
        {
            for (const auto& c : aFolder.Children)
                if (IsPicked(aPick, *c)) return true;
            return false;
        }

        bool AnyUnpickedInside(const Pick& aPick, const Node& aFolder)
        {
            for (const auto& c : aFolder.Children)
                if (!IsPicked(aPick, *c) || AnyUnpickedInside(aPick, *c)) return true;
            return false;
        }

        void CountIn(const Pick& aPick, const Node& aFolder, size_t& aFolders, size_t& aMacros)
        {
            for (const auto& c : aFolder.Children)
            {
                if (!IsPicked(aPick, *c)) continue;
                if (c->IsMacro()) { aMacros++; continue; }
                aFolders++;
                CountIn(aPick, *c, aFolders, aMacros);
            }
        }

        // Drops the unticked items from an exported node (j was made from n, so its "children"
        // are n's children in the same order).
        void Prune(json& j, const Node& n, const Pick& aPick)
        {
            auto it = j.find("children");
            if (it == j.end() || !it->is_array() || it->size() != n.Children.size()) return;
            json kept = json::array();
            for (size_t i = 0; i < n.Children.size(); i++)
            {
                if (!IsPicked(aPick, *n.Children[i])) continue;
                Prune((*it)[i], *n.Children[i], aPick);
                kept.push_back(std::move((*it)[i]));
            }
            *it = std::move(kept);
        }
    }

    bool IsPicked(const Pick& aPick, const Node& aNode) { return aPick.Ids.count(aNode.Id) > 0; }

    void SetPicked(Pick& aPick, const Node& aNode, bool aOn)
    {
        SetPickedSubtree(aPick, aNode, aOn);
        // The folders above (the library's root has no parent and is never listed).
        for (const Node* p = aNode.Parent; p && p->Parent; p = p->Parent)
        {
            if (aOn) aPick.Ids.insert(p->Id);
            else if (!AnyPickedInside(aPick, *p)) aPick.Ids.erase(p->Id);
        }
    }

    void PickAll(Pick& aPick, const Tree& aTree, bool aOn)
    {
        aPick.Ids.clear();
        if (aOn)
            for (const auto& c : aTree.Root().Children) SetPickedSubtree(aPick, *c, true);
    }

    bool IsPartlyPicked(const Pick& aPick, const Node& aFolder)
    {
        return aFolder.IsFolder() && IsPicked(aPick, aFolder) && AnyUnpickedInside(aPick, aFolder);
    }

    void CountPicked(const Pick& aPick, const Tree& aTree, size_t& aFolders, size_t& aMacros)
    {
        aFolders = aMacros = 0;
        CountIn(aPick, aTree.Root(), aFolders, aMacros);
    }

    json ExportPickedJson(const Tree& aTree, const Pick& aPick)
    {
        std::vector<const Node*> top;
        for (const auto& c : aTree.Root().Children)
            if (IsPicked(aPick, *c)) top.push_back(c.get());
        json j = ExportJson(top, aTree.Format());
        json& children = j["root"]["children"];
        for (size_t i = 0; i < top.size() && i < children.size(); i++) Prune(children[i], *top[i], aPick);
        return j;
    }

    std::string ExportPickedText(const Tree& aTree, const Pick& aPick)
    {
        return ExportPickedJson(aTree, aPick).dump(2, ' ', false, json::error_handler_t::replace);
    }

    std::string FileNameFor(const std::string& aName, const std::string& aExt)
    {
        std::string s;
        for (char c : aName)
        {
            const unsigned char u = static_cast<unsigned char>(c);
            s += (u < 0x20 || std::string("<>:\"/\\|?*").find(c) != std::string::npos) ? '_' : c;
        }
        // No spaces or dots at either end (Windows drops trailing ones).
        const size_t first = s.find_first_not_of(" .");
        s = first == std::string::npos ? std::string() : s.substr(first, s.find_last_not_of(" .") - first + 1);
        if (s.size() > kMaxFileNameBytes)
        {
            size_t cut = kMaxFileNameBytes;
            while (cut > 0 && (static_cast<unsigned char>(s[cut]) & 0xC0) == 0x80) cut--;
            s.resize(cut);
            const size_t last = s.find_last_not_of(" .");
            s.resize(last == std::string::npos ? 0 : last + 1);
        }
        if (s.empty()) s = "export";
        // Names Windows reserves for devices, with or without an extension.
        const std::string base = Lower(s.substr(0, s.find('.')));
        static const char* const kReserved[] = {"con", "prn", "aux", "nul", "com1", "com2", "com3", "com4", "com5",
                                                "com6", "com7", "com8", "com9", "lpt1", "lpt2", "lpt3", "lpt4",
                                                "lpt5", "lpt6", "lpt7", "lpt8", "lpt9"};
        for (const char* r : kReserved)
            if (base == r) { s = "_" + s; break; }
        return s + aExt;
    }

    Package FromJsonText(const std::string& aText)
    {
        Package p;
        p.Source = "JSON";
        p.Kind   = ESource::JsonFile;
        if (aText.size() > kMaxJsonBytes)
        {
            p.Error = Localization::Fmt(TR("It's too big (over %zu MB)."), static_cast<size_t>(kMaxJsonBytes / (1024 * 1024)));
            return p;
        }
        // The text is untrusted (pasted, or a file from imports\ or a library file): anything that
        // throws while reading it becomes the package's error, so it never reaches the UI and the
        // game. FromPath, FromText and FromLibraryFile read their JSON through here.
        try
        {
            const json j = json::parse(aText, nullptr, false);
            if (j.is_discarded()) { p.Error = TR("It isn't valid JSON."); return p; }
            std::vector<std::string> warnings;
            if (!p.Items.FromJson(j, &warnings))
            {
                p.Error = TR("It isn't a Chat Messages export.");
                p.NotOurFormat = true;
                return p;
            }
            if (p.Items.FromNewerVersion())
                p.Warnings.push_back(p.Items.SavedBy().empty()
                    ? std::string(TR("It was saved by a newer version of the addon. What this version doesn't know is kept, but not used."))
                    : Localization::Fmt(TR("It was saved by a newer version of the addon (%s). What this version doesn't know is kept, but not used."),
                                        p.Items.SavedBy().c_str()));
            for (std::string& w : warnings)
                if (!IsNewIdsWarning(w)) p.Warnings.push_back(std::move(w)); // ids are always new on import
            if (!p.Items.Trash().empty())
            {
                p.Warnings.push_back(Localization::Fmt(TR("Its trash bin (%zu item(s)) isn't imported: only its library is."),
                                                       p.Items.Trash().size()));
                p.Items.EmptyTrash();
            }
            ClearLinkFiles(p.Items.Root());
            Finish(p);
            return p;
        }
        catch (const std::exception&)
        {
            Package failed; // nothing half-read is kept
            failed.Source = "JSON";
            failed.Error  = TR("It couldn't be read.");
            return failed;
        }
    }

    Package FromRawText(const std::string& aName, const std::string& aText)
    {
        Package p;
        p.Source = aName;
        p.Kind   = ESource::TextFile;
        if (aText.size() > kMaxTextBytes)
        {
            p.Error = Localization::Fmt(TR("It's too big (over %zu KB)."), static_cast<size_t>(kMaxTextBytes / 1024));
            return p;
        }
        std::vector<std::string> warnings;
        bool tooBig = false;
        if (!AddTextMacro(p.Items, nullptr, aName, aText, warnings, &tooBig))
        {
            p.Error = tooBig ? TR("It isn't saved as UTF-8, and with its characters replaced it's too big.")
                             : TR("It has no lines to send.");
            return p;
        }
        p.Warnings = std::move(warnings);
        Finish(p);
        return p;
    }

    Package FromText(const std::string& aName, const std::string& aText)
    {
        const size_t first = aText.find_first_not_of(" \t\r\n");
        if (first != std::string::npos && aText[first] == '{') return FromJsonText(aText);
        return FromRawText(aName, aText);
    }

    static Package ReadPath(const fs::path& aPath);

    // A folder can hold up to kMaxFolderBytes of text; anything that throws while reading it (out
    // of memory, say) becomes the package's error instead of leaving the render callback (SEC-025).
    Package FromPath(const fs::path& aPath)
    {
        try
        {
            return ReadPath(aPath);
        }
        catch (const std::exception&)
        {
            Package failed; // nothing half-read is kept
            failed.Source = Utf8Name(aPath.filename());
            failed.Error  = TR("It couldn't be read.");
            return failed;
        }
    }

    static Package ReadPath(const fs::path& aPath)
    {
        Package p;
        p.Source = Utf8Name(aPath.filename());
        std::error_code ec;
        if (fs::is_directory(aPath, ec))
        {
            p.Kind = ESource::TextFile;
            Result r = p.Items.AddFolder(nullptr, Utf8Name(aPath.filename()));
            Node* top = r.Ok ? r.Target : nullptr;
            FolderReader reader{p.Items, p.Warnings};
            reader.Read(aPath, top, 1);
            CapWarnings(p.Warnings);
            if (top && top->Children.empty()) p.Items.Delete(*top);
            if (Tree::CountDescendants(p.Items.Root()) == 0)
                p.Error = TR("No .txt files with lines were found in it.");
            Finish(p);
            return p;
        }
        if (!fs::is_regular_file(aPath, ec))
        {
            p.Error = TR("It wasn't found.");
            return p;
        }
        const std::string ext = Lower(Utf8Name(aPath.extension()));
        if (ext != ".json" && ext != ".txt")
        {
            p.Error = TR("Only .json and .txt files (or a folder of .txt files) can be imported.");
            return p;
        }
        std::string text, error;
        if (!ReadFile(aPath, ext == ".json" ? kMaxJsonBytes : kMaxTextBytes, text, error))
        {
            p.Error = error;
            return p;
        }
        Package read = ext == ".json" ? FromJsonText(text) : FromRawText(Utf8Name(aPath.stem()), text);
        read.Source = p.Source;
        return read;
    }

    bool IsLibraryFileName(const fs::path& aPath)
    {
        const std::string ext = Lower(Utf8Name(aPath.extension()));
        return ext == ".json" || ext == ".bak";
    }

    Package FromLibraryFile(const fs::path& aPath)
    {
        Package p;
        p.Source = Utf8Name(aPath.filename());
        std::error_code ec;
        if (!fs::is_regular_file(aPath, ec))
        {
            p.Error = fs::is_directory(aPath, ec) ? TR("It's a folder. A library is one file: macros.json (or macros.json.bak).")
                                                  : TR("It wasn't found.");
            return p;
        }
        if (!IsLibraryFileName(aPath))
        {
            p.Error = TR("A library file is a macros.json (or its backup, macros.json.bak).");
            return p;
        }
        std::string text, error;
        if (!ReadFile(aPath, kMaxJsonBytes, text, error))
        {
            p.Error = error;
            return p;
        }
        Package read = FromJsonText(text);
        if (!read.Ok() && read.NotOurFormat)
            read.Error = TR("It isn't a Chat Messages library (macros.json).");
        read.Source = p.Source;
        read.Kind   = ESource::Library;
        return read;
    }

    const char* LibraryFolderFallback() { return TR("Imported library"); }

    std::string LibraryFolderName(const std::string& aSource)
    {
        std::string stem = aSource;
        for (const char* ext : {".bak", ".json"})
        {
            const std::string e = ext;
            if (stem.size() >= e.size() && Lower(stem.substr(stem.size() - e.size())) == e) stem.erase(stem.size() - e.size());
        }
        stem = Tree::CleanName(stem);
        if (stem.empty() || Lower(stem) == "macros") return LibraryFolderFallback();
        return Tree::CleanName(Localization::Fmt(TR("From %s"), stem.c_str()));
    }

    Package FromChatShorts(const fs::path& aPath)
    {
        Package p;
        p.Kind = ESource::BlishHud;
        try
        {
            std::error_code ec;
            fs::path file = aPath;
            if (fs::is_directory(file, ec)) file /= ChatShorts::kFileName;
            p.Source = Utf8Name(file.filename());
            std::string bytes, error;
            if (!fs::is_regular_file(file, ec))
            {
                p.Error = TR("It isn't there, or it isn't a file.");
                return p;
            }
            if (!ReadFile(file, LiteDb::kMaxFileBytes, bytes, error))
            {
                p.Error = error;
                return p;
            }
            const LiteDb::Result db = LiteDb::Read(bytes);
            if (!db.Ok())
            {
                p.Error = db.Error;
                return p;
            }
            p.Warnings = db.Warnings;
            const fs::path log = ChatShorts::LogFileOf(file);
            if (fs::is_regular_file(log, ec) && fs::file_size(log, ec) > 0 && !ec)
                p.Warnings.push_back(TR("Blish HUD hasn't finished saving this file (macros-log.db next to it isn't empty), so "
                                        "your newest changes may be missing. Close Blish HUD and load it again."));
            const auto it = db.Collections.find("chat_macros");
            if (it == db.Collections.end())
            {
                p.Error = TR("It isn't a Blish HUD Chat Shorts database (macros.db).");
                return p;
            }
            ChatShorts::Build(db.Collections, p.Items, p.Warnings);
            CapWarnings(p.Warnings);
            Finish(p);
        }
        catch (const std::exception&)
        {
            Package failed; // nothing half-read is kept
            failed.Source = p.Source;
            failed.Error  = TR("It couldn't be read.");
            return failed;
        }
        return p;
    }

    const char* ChatShortsFolderName() { return TR("Imported"); }

    Node* WrapInFolder(Package& aPkg, const std::string& aName)
    {
        Node& root = aPkg.Items.Root();
        if (root.Children.empty()) return nullptr;
        std::string name = Tree::CleanName(aName);
        if (name.empty()) name = LibraryFolderFallback();
        // Take the top level out first, so the new folder's name can't clash with one of them.
        std::vector<std::unique_ptr<Node>> items = std::move(root.Children);
        root.Children.clear();
        Result r = aPkg.Items.AddFolder(nullptr, name);
        Node* folder = r.Ok ? r.Target : nullptr;
        if (!folder) // can't happen with an empty top level; put everything back
        {
            root.Children = std::move(items);
            return nullptr;
        }
        for (auto& item : items)
        {
            item->Parent = folder;
            folder->Children.push_back(std::move(item));
        }
        return folder;
    }

    const char* ChoiceLabel(EChoice aChoice)
    {
        switch (aChoice)
        {
        case EChoice::Rename:  return TX("Keep both (rename)");
        case EChoice::Skip:    return TX("Skip");
        case EChoice::Replace: return TX("Replace");
        case EChoice::Merge:   return TX("Merge");
        }
        return "";
    }

    bool IsSelected(const Options& aOptions, const Node& aNode) { return !aOptions.Unselected.count(&aNode); }

    namespace
    {
        void SetSubtree(Options& aOptions, const Node& aNode, bool aOn)
        {
            if (aOn) aOptions.Unselected.erase(&aNode);
            else aOptions.Unselected.insert(&aNode);
            for (const auto& c : aNode.Children) SetSubtree(aOptions, *c, aOn);
        }

        bool AnySelectedInside(const Options& aOptions, const Node& aFolder)
        {
            for (const auto& c : aFolder.Children)
                if (IsSelected(aOptions, *c)) return true;
            return false;
        }

        bool AnyUnselectedInside(const Options& aOptions, const Node& aFolder)
        {
            for (const auto& c : aFolder.Children)
                if (!IsSelected(aOptions, *c) || AnyUnselectedInside(aOptions, *c)) return true;
            return false;
        }
    }

    void SetSelected(Options& aOptions, const Node& aNode, bool aOn)
    {
        SetSubtree(aOptions, aNode, aOn);
        // The folders above (the package's root has no parent and is never listed).
        for (const Node* p = aNode.Parent; p && p->Parent; p = p->Parent)
        {
            if (aOn) aOptions.Unselected.erase(p);
            else if (!AnySelectedInside(aOptions, *p)) aOptions.Unselected.insert(p);
        }
    }

    void SelectAll(Options& aOptions, const Tree& aPackage, bool aOn)
    {
        aOptions.Unselected.clear();
        if (!aOn)
            for (const auto& c : aPackage.Root().Children) SetSubtree(aOptions, *c, false);
    }

    bool IsPartlySelected(const Options& aOptions, const Node& aFolder)
    {
        return aFolder.IsFolder() && IsSelected(aOptions, aFolder) && AnyUnselectedInside(aOptions, aFolder);
    }

    Plan BuildPlan(const Tree& aTree, const Node& aTarget, const Tree& aPackage, const Options& aOptions)
    {
        Plan plan;
        HotkeyOwners mine;
        CollectHotkeys(aTree.Root(), mine);
        Planner planner{aOptions, plan, mine};
        Dest dest(&aTarget, Tree::FolderLevel(aTarget));
        planner.Children(aPackage.Root(), dest, plan.Items);
        return plan;
    }

    namespace
    {
        // The note line's sentences, by ESource: English and the active language's. Whole
        // sentences, so each language can put the time and the source where it fits.
        struct SourceSentence { const char* English; const char* Here; };
        std::vector<SourceSentence> SourceSentences()
        {
            return {
                {"Imported %s.",                              TR("Imported %s.")},
                {"Imported %s from an export file.",          TR("Imported %s from an export file.")},
                {"Imported %s from a text file.",             TR("Imported %s from a text file.")},
                {"Imported %s from the clipboard.",           TR("Imported %s from the clipboard.")},
                {"Imported %s from someone's library.",       TR("Imported %s from someone's library.")},
                {"Imported %s from Blish HUD (Chat Shorts).", TR("Imported %s from Blish HUD (Chat Shorts).")},
            };
        }

        // "0000-00-00 00:00 UTC", 0 = a digit: the time SourceNoteLine writes.
        constexpr char   kTimeShape[] = "0000-00-00 00:00 UTC";
        constexpr size_t kTimeLength  = sizeof(kTimeShape) - 1;

        bool IsTimeText(const std::string& aText, size_t aAt)
        {
            if (aAt + kTimeLength > aText.size()) return false;
            for (size_t k = 0; k < kTimeLength; k++)
            {
                const char c = aText[aAt + k];
                if (kTimeShape[k] == '0' ? !(c >= '0' && c <= '9') : c != kTimeShape[k]) return false;
            }
            return true;
        }

        // aLine is aSentence with a time where its %s is.
        bool MatchesSentence(const std::string& aLine, const char* aSentence)
        {
            const std::string s = aSentence ? aSentence : "";
            const size_t at = s.find("%s");
            if (at == std::string::npos) return false;
            const size_t tail = s.size() - at - 2;
            return aLine.size() == s.size() - 2 + kTimeLength
                && aLine.compare(0, at, s, 0, at) == 0
                && aLine.compare(at + kTimeLength, tail, s, at + 2, tail) == 0
                && IsTimeText(aLine, at);
        }
    }

    std::string SourceNoteLine(ESource aKind, std::time_t aNow)
    {
        std::tm utc{};
        if (gmtime_s(&utc, &aNow) != 0) return {};
        char when[32];
        if (std::strftime(when, sizeof(when), "%Y-%m-%d %H:%M UTC", &utc) == 0) return {};
        const std::vector<SourceSentence> s = SourceSentences();
        const size_t i = static_cast<size_t>(aKind);
        return Localization::Fmt(i < s.size() ? s[i].Here : s[0].Here, when);
    }

    bool IsSourceLine(const std::string& aLine)
    {
        if (aLine.size() > kMaxSourceLineBytes) return false;
        // Only the addon's own sentence, never a line of the user's that has a time in it.
        for (const SourceSentence& s : SourceSentences())
            if (MatchesSentence(aLine, s.English) || MatchesSentence(aLine, s.Here)) return true;
        return false;
    }

    std::string NoteWithSource(const std::string& aNote, const std::string& aLine, bool* aCut)
    {
        if (aCut) *aCut = false;
        std::string rest = Tree::CleanNote(aNote); // one kind of line break, as saved
        const size_t nl = rest.find('\n');
        if (IsSourceLine(rest.substr(0, nl))) rest = nl == std::string::npos ? std::string() : rest.substr(nl + 1);
        if (rest.empty()) return Tree::CleanNote(aLine, aCut);
        bool cut = false;
        std::string out = Tree::CleanNote(aLine + "\n" + rest, &cut);
        // Already at the line limit: the line joins the last two lines into one, which counts too.
        if (static_cast<size_t>(std::count(rest.begin(), rest.end(), '\n')) + 2 > MacroTree::kMaxNoteLines) cut = true;
        if (aCut) *aCut = cut;
        return out;
    }

    size_t Apply(Tree& aTree, Node& aTarget, const Plan& aPlan, const Options& aOptions)
    {
        size_t count = 0;
        ApplyItems(aTree, aTarget, aPlan.Items, aOptions, count);
        if (count) aTarget.Expanded = true;
        return count;
    }
}
