// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// "Check my setup" (docs/design.md, "Check my setup"): what a player needs for the addon to send,
// checked on request and listed in plain words, so "why doesn't it type?" has an answer without
// the wiki. Ui.cpp gathers the facts (Nexus' game binds, MumbleLink, a test write in the addon
// folder on the writer thread, the library's state) and draws the list; this module turns the
// facts into the list. It never presses a key. No Nexus or ImGui dependency. Tested by
// tests/SetupCheckTests.cpp.

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "MacroTree.h"

namespace SetupCheck
{
    enum class EState
    {
        Ok,      // fine
        Warn,    // works, but something is off or limited
        Problem, // something the addon needs is missing: sending (or saving) won't work
        Later,   // can't be told here (not in game yet, or still checking)
    };

    enum class EKnown { Unknown, Yes, No };

    struct Facts
    {
        bool        ChatBound       = false; // Nexus knows the game's Chat key (GB_UiChatFocus)
        bool        SquadBound      = false; // ... and the Squad Broadcast key
        size_t      BroadcastMacros = 0;     // macros with a squad broadcast line (CountBroadcastMacros)
        bool        MumblePresent   = false; // Nexus shares MumbleLink
        bool        MumbleTicking   = false; // its tick moved in the last few seconds
        bool        InGameplay      = false; // not a loading screen or character select
        std::string MapName;                 // where the player is ("" if unknown)
        EKnown      FolderWritable  = EKnown::Unknown; // a test write in the addon folder
        std::string FolderError;             // why it couldn't be written
        bool        LibraryFromNewer = false; // macros.json is from a newer version: read-only
        bool        LastSaveFailed   = false; // the last save of macros.json failed
        size_t      LinkedBlocked    = 0;     // linked macros that can't be sent (Advanced options off)
        size_t      HotkeysChecked   = 0;     // keyboard hotkeys checked for Windows shortcuts (0: not listed)
        size_t      HotkeysUnknown   = 0;     // ... still being checked
        std::vector<std::string> HotkeysTaken; // "Ctrl+F1 (Say hello)": another program's Windows shortcut
        // Every other clash of a macro's hotkey (docs/design.md, "Game keys"): a game key, a Nexus
        // keybind, another macro active in the same place. Text: "Ctrl+F1 (Say hello): game key
        // \"Profession skill 1\" (from Nexus, 2026-02-24)". Never: the hotkey never fires (listed first).
        struct Clash
        {
            std::string Text;
            bool        Never = false;
        };
        std::vector<Clash> HotkeyClashes;
        // Where the game keys come from (only listed when GameKeysListed).
        bool        GameKeysListed   = false;
        int         GameKeysFrom     = 0;     // 0: only GW2's defaults, 1: Nexus' file, 2: the game's saved bindings
        std::string GameKeysDate;             // the file's date ("2026-02-24")
        bool        GameKeysOld      = false; // older than 30 days (GameBinds::kStaleSec)
        std::vector<std::string> GameKeysProblems; // "GameBinds.xml: The file isn't valid XML."
        size_t      MapsListed       = 0;     // maps in the GW2 API's list
        std::string MapListError;             // the list's last refresh error
    };

    struct Item
    {
        EState      State = EState::Ok;
        std::string Title;  // "Chat key: set"
        std::string Detail; // what it means, and what to do ("" for nothing more to say)
    };

    // The checks, in the order they're shown: what sending needs first.
    std::vector<Item> Build(const Facts& aFacts);

    // The worst state in the list (Problem > Warn > Later > Ok); Ok for an empty list.
    EState Worst(const std::vector<Item>& aItems);

    // The word shown before an item ("OK", "Note", "Problem", "Later"), translated.
    const char* StateWord(EState aState);

    // The list as text, one item per line (CRLF) with its detail, for the error report.
    std::string ToText(const std::vector<Item>& aItems);

    // The macros in the library (not the trash bin) with a keyboard hotkey that fires (mouse
    // buttons are never Windows shortcuts), in tree order, for the Windows shortcut check.
    std::vector<const MacroTree::Node*> KeyboardHotkeyMacros(const MacroTree::Tree& aTree);

    // How many macros in the library (not the trash bin) have a squad broadcast line.
    size_t CountBroadcastMacros(const MacroTree::Tree& aTree);
}
