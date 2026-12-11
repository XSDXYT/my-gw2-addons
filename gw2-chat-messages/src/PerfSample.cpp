// SPDX-License-Identifier: LGPL-3.0-only
#include "PerfSample.h"

// Only in builds made on the owner's PC and in the unit tests (PerfSample.h).
#if defined(CHATMSG_PERF_RECORDER) || defined(CHATMSG_UNIT_TESTS)

#include <cstdio>
#include <string>

#include "Hotkey.h"

namespace
{
    using MacroTree::EChannel;
    using MacroTree::Line;
    using MacroTree::Node;
    using MacroTree::Tree;

    // The shape: kAreas folders (level 2), each with kAreaMacros macros and kGroups folders
    // (level 3), each with kGroupMacros macros and kSets folders (level 4) of kSetMacros macros.
    // The first set also goes two levels deeper (5 and 6), with kDeepMacros macros in each.
    constexpr size_t kAreas       = 10;
    constexpr size_t kAreaMacros  = 4;
    constexpr size_t kGroups      = 5;
    constexpr size_t kGroupMacros = 2;
    constexpr size_t kSets        = 2;
    constexpr size_t kSetMacros   = 9;
    constexpr size_t kDeepMacros  = 3;

    const char* const kWords[] = {"Stack", "Pull", "Ready check", "Loot", "Rally", "Gate", "Boss", "Event",
                                  "Tag up", "Waypoint", "Supply", "Siege", "Escort", "Defend", "Retreat", "Push",
                                  "Heal", "Res", "Break bar", "Cleanse", "Portal", "Mount up", "Dodge", "Split"};
    constexpr size_t kWordCount = sizeof(kWords) / sizeof(kWords[0]);

    // 22 hotkeys: Ctrl+Alt+Shift with F1-F12, then Num 0-9.
    constexpr size_t kHotkeys = 22;
    Hotkey::Combo HotkeyFor(size_t aIndex)
    {
        Hotkey::Combo c;
        c.Key   = static_cast<uint16_t>(aIndex < 12 ? 0x70 + aIndex : 0x60 + (aIndex - 12));
        c.Ctrl  = true;
        c.Alt   = true;
        c.Shift = true;
        return c;
    }

    std::string Number(size_t aN, int aWidth)
    {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%0*zu", aWidth, aN);
        return buf;
    }

    // One line: Party mostly, sometimes a whisper to nobody or Squad (never broadcast).
    Line MakeLine(size_t aMacro, size_t aLine)
    {
        Line l;
        const size_t k = aMacro * 7 + aLine;
        if (k % 7 == 3)
        {
            l.Channel   = EChannel::Whisper;
            l.WhisperTo = PerfSample::kWhisperTo;
        }
        else if (k % 11 == 5) l.Channel = EChannel::Squad;
        else l.Channel = EChannel::Party;

        std::string m = "Perf test " + Number(aMacro + 1, 4) + "." + std::to_string(aLine + 1) + ": " +
                        kWords[k % kWordCount] + " at the " + kWords[(k + 5) % kWordCount];
        if (aMacro % 3 == 0) m += ", it's {time}";
        if (aMacro % 13 == 0) m += ", roll {random 1 100}";
        if (aMacro % 17 == 0) m += ", in {map}";
        // A long line, under the limit with its "/p " (ASCII: 1 unit a byte). Not with a placeholder:
        // filled in, it could go over.
        if (aMacro % 9 == 4 && m.find('{') == std::string::npos)
            while (m.size() < 185) m += " and then " + std::string(kWords[(m.size() + k) % kWordCount]);
        if (m.size() > 190) m.resize(190);
        l.Message = m;
        return l;
    }

    struct Builder
    {
        Tree&  T;
        size_t Macros  = 0;
        size_t Hotkeys = 0;

        Node* Folder(Node* aParent, const std::string& aName, bool aExpanded)
        {
            Node* f = T.AddFolder(aParent, aName).Target;
            if (f) f->Expanded = aExpanded;
            return f;
        }

        void Macro(Node* aParent)
        {
            if (!aParent) return;
            const size_t i = Macros++;
            const std::string name = std::string(kWords[i % kWordCount]) + " " + Number(i + 1, 4);
            Node* m = T.AddMacro(aParent, name).Target;
            if (!m) return;
            const size_t lines = i % 50 == 49 ? 20 : 1 + i % 5;
            for (size_t n = 0; n < lines; ++n) m->Lines.push_back(MakeLine(i, n));
            if (i % 6 == 0) m->Note = "Perf sample note for " + name + ".\nA second line, never sent.";
            // A hotkey that's free: a shared key sends nothing, so taking one of the player's own
            // would turn their macro off.
            if (i % 47 == 0)
                while (Hotkeys < kHotkeys)
                {
                    const Hotkey::Combo c = HotkeyFor(Hotkeys++);
                    if (!T.MacrosWithHotkey(c).empty()) continue;
                    m->Hotkey = c;
                    break;
                }
            if (!m->Hotkey.Empty()) return; // no filters on these, so the hotkey works on every map
            if (i % 8 == 1) m->GameModes = MacroTree::GM_WvW | MacroTree::GM_PvE;
            if (i % 10 == 3) m->MapIds = {50, 1315, 18}; // Lion's Arch, Lion's Arch Aerodrome, Divinity's Reach
        }
    };
}

namespace PerfSample
{
    size_t MacroCount()
    {
        return kAreas * (kAreaMacros + kGroups * (kGroupMacros + kSets * kSetMacros)) + 2 * kDeepMacros;
    }

    size_t FolderCount() { return 1 + kAreas + kAreas * kGroups + kAreas * kGroups * kSets + 2; }

    Node* Find(const Tree& aTree)
    {
        for (const auto& c : aTree.Root().Children)
            if (c->IsFolder() && c->Name == kFolderName) return c.get();
        return nullptr;
    }

    Node* Add(Tree& aTree)
    {
        if (Find(aTree)) return nullptr;
        Builder b{aTree};
        Node* root = b.Folder(nullptr, kFolderName, true);
        if (!root) return nullptr;
        for (size_t a = 0; a < kAreas; ++a)
        {
            // Area 1 is open all the way down (the most rows to draw); the others are closed.
            const bool open = a == 0;
            Node* area = b.Folder(root, "Area " + Number(a + 1, 2), open);
            if (!area) continue;
            if (a == 2) area->GameModes = MacroTree::GM_WvW;   // a folder filter
            if (a == 3) area->MapIds = {50, 1315};              // a folder map filter
            for (size_t m = 0; m < kAreaMacros; ++m) b.Macro(area);
            for (size_t g = 0; g < kGroups; ++g)
            {
                Node* group = b.Folder(area, std::string("Group ") + static_cast<char>('A' + g), open);
                for (size_t m = 0; m < kGroupMacros; ++m) b.Macro(group);
                for (size_t s = 0; s < kSets; ++s)
                {
                    Node* set = b.Folder(group, "Set " + std::to_string(s + 1), open);
                    for (size_t m = 0; m < kSetMacros; ++m) b.Macro(set);
                    if (a == 0 && g == 0 && s == 0 && set) // down to the 6-level limit
                    {
                        Node* deeper = b.Folder(set, "Deeper", true);
                        for (size_t m = 0; m < kDeepMacros; ++m) b.Macro(deeper);
                        Node* deepest = b.Folder(deeper, "Deepest", true);
                        for (size_t m = 0; m < kDeepMacros; ++m) b.Macro(deepest);
                    }
                }
            }
        }
        return root;
    }
}

#endif
