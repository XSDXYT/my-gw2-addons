// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Import and export of folders and macros (docs/design.md, "Import / export").
// No Nexus or ImGui dependency (tested by tests/ExchangeTests.cpp). Reads files with
// std::filesystem; the UI decides which paths.
//
// An import never touches the library directly: a source is first read into a Package (its own
// small tree), then BuildPlan shows what would happen (new, merged, renamed, replaced, skipped,
// too deep), and only Apply changes the library.

#include <ctime>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

#include "MacroTree.h"

namespace Exchange
{
    using MacroTree::Node;
    using MacroTree::Tree;

    constexpr size_t kMaxJsonBytes   = 4 * 1024 * 1024; // an export file
    constexpr size_t kMaxTextBytes   = 256 * 1024;      // one .txt macro
    constexpr size_t kMaxFolderFiles = 2000;            // .txt files read from one folder
    constexpr size_t kMaxFolderBytes = 16 * 1024 * 1024; // their text in all (SEC-025)
    constexpr size_t kMaxImportItems = 5000;            // folders + macros in one import

    // --- Export ---------------------------------------------------------------------------------

    // The export format: the same as macros.json, with these nodes at the top level. Link files
    // are left out (they're paths on this PC), and so is the trash bin (it isn't in the tree).
    // "kind" is "export"; aFormat is the format of the library they come from (Tree::Format), so
    // items read from a newer version's file keep its number.
    nlohmann::json ExportJson(const std::vector<const Node*>& aNodes, int aFormat = MacroTree::kFormatVersion);
    std::string    ExportJsonText(const std::vector<const Node*>& aNodes, int aFormat = MacroTree::kFormatVersion); // pretty-printed
    // A macro as raw text, one line per row ("/s hi"). Not for a macro with a line for an unknown
    // channel (MacroTree::HasUnknownChannel): text has no way to write that channel.
    std::string    ExportText(const Node& aMacro);
    // A safe Windows file name from a folder or macro name, with the extension (".json", ".txt").
    std::string    FileNameFor(const std::string& aName, const std::string& aExt);

    // --- Exporting a selection (the Export window's checkboxes) ---
    // The ticked folders and macros, by id (the library can change while the window is open; ids
    // of items that are gone are ignored). The same rules as the import preview: ticking or
    // unticking a folder does the same to everything inside it; ticking an item also ticks the
    // folders above it; a folder whose contents are all unticked is unticked too (an empty folder
    // keeps its own tick).
    struct Pick
    {
        std::set<uint64_t> Ids;
    };
    bool IsPicked(const Pick& aPick, const Node& aNode);
    void SetPicked(Pick& aPick, const Node& aNode, bool aOn);
    void PickAll(Pick& aPick, const Tree& aTree, bool aOn);
    // Whether a ticked folder has unticked items inside (shown as "some").
    bool IsPartlyPicked(const Pick& aPick, const Node& aFolder);
    // How many folders and macros the export would hold.
    void CountPicked(const Pick& aPick, const Tree& aTree, size_t& aFolders, size_t& aMacros);
    // The export of the ticked items, in library order, in their folders: a ticked folder holds
    // only its ticked contents. The same format as ExportJson.
    nlohmann::json ExportPickedJson(const Tree& aTree, const Pick& aPick);
    std::string    ExportPickedText(const Tree& aTree, const Pick& aPick); // pretty-printed

    // --- Reading a source -----------------------------------------------------------------------

    // The kind of source a package came from, for the line added to each imported macro's note
    // (SourceNoteLine). The readers set it; the UI sets Clipboard for pasted text.
    enum class ESource : uint8_t // keep the order of SourceSentences() in Exchange.cpp
    {
        Unknown,
        JsonFile,  // a .json file (an export from this addon)
        TextFile,  // a .txt file, or a folder of them
        Clipboard, // pasted text
        Library,   // someone's whole library (macros.json)
        BlishHud,  // Blish HUD Chat Shorts (macros.db)
    };

    struct Package // NOLINT(bugprone-exception-escape): SEC-030, accepted (MSVC set move allocates)
    {
        Tree                     Items;   // what was read, at its top level
        std::string              Error;   // set if nothing could be read
        std::vector<std::string> Warnings;
        std::string              Source;  // what was read, for display ("Pasted text", a file name)
        bool                     NotOurFormat = false; // valid JSON, but not an export or a library
        ESource                  Kind = ESource::Unknown;

        bool Ok() const { return Error.empty(); }
    };

    // Our export format or a whole macros.json. A trash bin in it is never imported (a warning
    // says so).
    Package FromJsonText(const std::string& aText);
    // Raw text (one row per chat line) as one macro called aName.
    Package FromRawText(const std::string& aName, const std::string& aText);
    // Pasted text: JSON if it looks like JSON, otherwise raw text.
    Package FromText(const std::string& aName, const std::string& aText);
    // A .json or .txt file, or a folder of .txt files (sub-folders become folders).
    Package FromPath(const std::filesystem::path& aPath);

    // --- A whole library (someone else's macros.json) -------------------------------------------
    // Read like an export (its trash bin and link files are left out), but it's put into one new
    // folder at the top level (WrapInFolder), so it never mixes into the user's own folders.

    // macros.json or its backup, macros.json.bak: a .json or .bak file.
    bool    IsLibraryFileName(const std::filesystem::path& aPath);
    Package FromLibraryFile(const std::filesystem::path& aPath);
    // The suggested folder name: "From <file name>" ("From Alex" for Alex.json), or "Imported
    // library" for a file just called macros.json / macros.json.bak.
    std::string LibraryFolderName(const std::string& aSource);
    const char* LibraryFolderFallback(); // "Imported library", in the active language (TR)
    // Moves everything at the package's top level into one new folder called aName (cleaned;
    // LibraryFolderFallback() if empty). Returns that folder, or nullptr if the package is empty.
    Node* WrapInFolder(Package& aPkg, const std::string& aName);

    // --- From Blish HUD (Chat Shorts' macros.db) -------------------------------------------------
    // Read like any import (src/ChatShorts.*, src/LiteDb.*), and the UI puts the macros into one
    // new folder at the top level (WrapInFolder, named ChatShortsFolderName()), sorted A-Z.
    // aPath: the macros.db file, or the chat_shorts folder that holds it. A non-empty
    // "macros-log.db" next to it adds a warning (the newest changes may be missing).
    Package     FromChatShorts(const std::filesystem::path& aPath);
    const char* ChatShortsFolderName(); // "Imported", in the active language (TR)

    // --- Preview and import ---------------------------------------------------------------------

    // What to do when an item has the same name as one already in the target folder.
    enum class EChoice : uint8_t { Rename, Skip, Replace, Merge /* folders only */ };
    const char* ChoiceLabel(EChoice aChoice);

    enum class EOutcome : uint8_t
    {
        New,       // added as it is
        Renamed,   // added as "Name (2)"
        Merged,    // a folder whose contents go into the existing folder of that name
        Replaced,  // the existing item's contents are replaced
        Skipped,   // left out (with everything inside)
        TooDeep,   // a folder that would be nested past level 6: left out
        Flattened, // a folder that would be too deep: left out, its contents go one level up
        NotSelected, // unticked in the preview: left out (with everything inside)
    };

    struct Options
    {
        EChoice MacroConflict  = EChoice::Rename;
        EChoice FolderConflict = EChoice::Merge;
        bool    Flatten        = false; // too-deep folders: flatten (true) or leave out (false)
        bool    KeepHotkeys    = false; // off unless ticked: an imported hotkey sends its macro on that key
        // The line put at the top of each imported macro's note (SourceNoteLine), or empty for none
        // ("Note where it came from" unticked). See NoteWithSource.
        std::string SourceNote;
        std::map<const Node*, EChoice> PerItem; // overrides, keyed by the package's node
        std::set<const Node*> Unselected;       // unticked in the preview, keyed by the package's node
    };

    // --- Choosing what to import (the preview's checkboxes) ---
    // Everything is ticked at first. Ticking or unticking a folder does the same to everything
    // inside it. Ticking a macro (or folder) also ticks the folders above it, so it has somewhere
    // to go; a folder whose contents are all unticked is unticked too (an empty folder keeps its own
    // tick). A folder that's ticked imports only its ticked contents.
    bool   IsSelected(const Options& aOptions, const Node& aNode);
    void   SetSelected(Options& aOptions, const Node& aNode, bool aOn);
    void   SelectAll(Options& aOptions, const Tree& aPackage, bool aOn);
    // Whether a folder has both ticked and unticked items inside (shown as "some").
    bool   IsPartlySelected(const Options& aOptions, const Node& aFolder);

    // Why an imported macro's hotkey is flagged in the preview.
    enum class EHotkeyRisk : uint8_t
    {
        None,
        NoModifier, // no Ctrl, Alt or Shift: it fires on a key used while playing
        Clash,      // one of the user's own hotkeys (not the macro it replaces), where both can be
                    // active (FiltersOverlap): there the key would send nothing
    };

    struct PlanItem
    {
        const Node*           Src = nullptr;  // the package's node
        EOutcome              Outcome = EOutcome::New;
        std::string           Name;           // its name after the import
        bool                  Conflict = false; // an item of that name was already there
        EChoice               Choice = EChoice::Rename; // the choice used (when Conflict)
        std::vector<PlanItem> Children;       // folders: what happens inside
        // Macros that are imported (new, renamed or replacing), for the preview's flags:
        bool        UsesRemoved = false;      // a line uses {txt} or {json}, which were removed: it isn't sent
        // It has something from a newer version (MacroTree::HasNewerData; a folder: its own fields):
        // kept, but not used, and a line for an unknown channel isn't sent.
        bool        FromNewer = false;
        EHotkeyRisk HotkeyRisk = EHotkeyRisk::None; // its hotkey, whether or not Keep hotkeys is ticked
        // Replace with Keep hotkeys ticked and a risky hotkey: the macro comes without it.
        bool        HotkeyCleared = false;
        // Replace where the existing macro had a hotkey of its own, which goes.
        bool        LosesOwnHotkey = false;
        // Options::SourceNote set, and the note with that line is over the size limit: its end is cut.
        bool        NoteCut = false;
    };

    struct Plan
    {
        std::vector<PlanItem> Items;
        size_t NewFolders = 0, NewMacros = 0, Merged = 0, Renamed = 0, Replaced = 0, Skipped = 0, TooDeep = 0;
        size_t NotSelected = 0; // folders and macros unticked in the preview
        size_t Conflicts = 0;
        // Counts of the PlanItem flags above, over the macros that are imported. HotkeysNoModifier
        // and HotkeysClash count only hotkeys that aren't cleared (they come along if kept).
        size_t UsesRemoved = 0, HotkeysNoModifier = 0, HotkeysClash = 0, HotkeysCleared = 0, OwnHotkeysLost = 0;
        size_t FromNewer = 0; // folders and macros imported with FromNewer
        size_t HotkeysChanged = 0; // replaced macros with HotkeyCleared or LosesOwnHotkey (the notice after Import)
        size_t NotesCut = 0;       // imported macros with NoteCut

        size_t Changes() const { return NewFolders + NewMacros + Replaced; }
    };

    // What importing aPackage into aTarget (a folder of aTree) would do. Changes nothing.
    // Imported macros are flagged when they use a removed placeholder ({txt}, {json}), or when their
    // hotkey has no modifier or is one aTree already uses. Replace never brings such a hotkey, even with Keep
    // hotkeys ticked (HotkeyCleared); other new macros only show the flag.
    Plan BuildPlan(const Tree& aTree, const Node& aTarget, const Tree& aPackage, const Options& aOptions);

    // --- Where it came from (the note's first line) ---
    // "Imported 2026-12-05 23:41 UTC from Blish HUD (Chat Shorts).": one sentence per kind of
    // source (TR, the active language), the time in UTC. aNow: the time of the import.
    std::string SourceNoteLine(ESource aKind, std::time_t aNow);
    // Whether a note's line is such a line: one of these sentences, in English or the active
    // language, with a "YYYY-MM-DD HH:MM UTC" time (at most kMaxSourceLineBytes). A line of the
    // user's own that only has a time in it isn't one.
    constexpr size_t kMaxSourceLineBytes = 200;
    bool IsSourceLine(const std::string& aLine);
    // aNote with aLine at its top. A first line that IsSourceLine (an earlier import's) is replaced,
    // not kept below. Cleaned by Tree::CleanNote: past the size limit the end is cut (aCut).
    std::string NoteWithSource(const std::string& aNote, const std::string& aLine, bool* aCut = nullptr);

    // Imports by the plan (built from the same tree, target and package, unchanged since).
    // Returns the number of folders and macros added or replaced.
    size_t Apply(Tree& aTree, Node& aTarget, const Plan& aPlan, const Options& aOptions);
}
