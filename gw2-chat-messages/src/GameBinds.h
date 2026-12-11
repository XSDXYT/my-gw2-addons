// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// The player's own game and Nexus keys, read from their files, so the hotkey warnings name what a
// key really does (docs/design.md, "Game keys"). Three files, all read only (never written,
// moved, renamed or copied) and all untrusted (hand-edited or damaged):
//   Documents\Guild Wars 2\InputBinds\*.xml   the game's saved bindings (Save Bindings in the game):
//                                             only the actions changed from the defaults
//   <GW2>\addons\Nexus\GameBinds.xml          Nexus' copy of the game keys: every action
//   <GW2>\addons\Nexus\InputBinds.json        every addon's Nexus keybinds
// The game keys come from the newer of the two XML files, else GW2's defaults (GameKeys). This
// module parses the text and builds the table; KeyFiles.cpp reads the files on the writer thread.
// No Nexus, ImGui or windows.h dependency (tests/GameBindsTests.cpp).

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "Hotkey.h"

namespace GameBinds
{
    constexpr size_t kMaxFileBytes  = 1024 * 1024; // larger files are refused, not read
    constexpr size_t kMaxActions    = 2000;        // <action> elements kept from one XML file
    constexpr size_t kMaxAddonBinds = 2000;        // entries kept from InputBinds.json
    constexpr size_t kMaxNameBytes  = 200;         // an action's or addon bind's name, cut there
    constexpr int    kMaxJsonDepth  = 4;           // InputBinds.json: [ { ... } ]
    constexpr size_t kMaxSavedFiles = 200;         // files looked at in the InputBinds folder
    constexpr int64_t kStaleSec     = 30LL * 24 * 3600; // Check my setup's note: older than 30 days

    // One key slot of an action (each has a primary and a secondary). In the game's saved file a
    // slot that isn't mentioned keeps its default: Unset.
    enum class EDevice : uint8_t { Unset, None, Keyboard, Mouse };
    struct Slot
    {
        EDevice  Device = EDevice::Unset;
        uint16_t Button = 0; // the game's own key code (KeyToVk), or its mouse button number
        uint8_t  Mod    = 0; // kModShift | kModCtrl | kModAlt
    };
    constexpr uint8_t kModShift = 1, kModCtrl = 2, kModAlt = 4;

    struct Action
    {
        int         Id = -1;  // the game's action id, the same in every file and language
        std::string Name;     // as in the file: "((MoveForward))" (Nexus) or "Autorun" (the game's language)
        Slot        Keys[2];  // primary, secondary
    };

    // Reads an <InputBindings> file (either XML file above): only <action .../> elements and their
    // attributes, with a parser of our own (no entities beyond &amp; &lt; &gt; &quot; &apos;, no
    // DTD: a file with <!DOCTYPE or <!ENTITY is refused). False with aError (English, TX: look it
    // up before showing it) when the text isn't such a file. Actions without a valid id are skipped.
    bool ParseXml(const std::string& aText, std::vector<Action>& aOut, const char*& aError);

    // The game's key code -> a Windows virtual key (0: a code we don't know: such a bind is left
    // out, never guessed). Mouse buttons the same (Mouse 3/4/5 only).
    uint16_t KeyToVk(uint16_t aButton);
    uint16_t MouseToVk(uint16_t aButton);
    // A slot as a hotkey combo. False for an unbound slot or a key we don't know.
    bool ToCombo(const Slot& aSlot, Hotkey::Combo& aOut);

    // A game key: what aCombo does in the game.
    struct GameBind
    {
        Hotkey::Combo Combo;
        int           Id = -1;
        std::string   Name; // English, TX (Translated: look it up), or the file's own name
        bool          Translated = false;
    };
    // GW2's defaults by action (the game's codes), for the saved file's changes to apply to.
    struct DefaultAction
    {
        int         Id;
        const char* Name; // TX
        uint16_t    Key1; uint8_t Mod1;
        uint16_t    Key2; uint8_t Mod2; // 0: no secondary
    };
    const DefaultAction* Defaults(size_t& aCount);

    // Nexus' GameBinds.xml lists every action: its keys as they are. Spectator-mode actions and
    // keys a hotkey can't be (Hotkey::Fires) are left out of both.
    std::vector<GameBind> FromFull(const std::vector<Action>& aActions);
    // The game's saved file lists only what was changed: the defaults, with its changes on top.
    std::vector<GameBind> FromSaved(const std::vector<Action>& aChanges);
    // The name shown for an action: ours (TX) for an action we know, else from the file
    // ("((SpumoniMAM01))" -> "Mount: Raptor", "((UiFoo))" -> "Ui Foo").
    std::string NameOf(int aId, const std::string& aFileName, bool& aTranslated);

    // One of Nexus' addon keybinds (InputBinds.json). Code is a keyboard scan code; the caller
    // turns it into a virtual key (aScanToVk, MapVirtualKey on Windows). Only keyboard binds with
    // a key are kept.
    struct AddonBind
    {
        std::string   Identifier;    // "KB_MENU", "Toggle Event Timers"
        Hotkey::Combo Combo;
        bool          Passthrough = false; // the key also reaches the game (and us)
    };
    bool ParseAddonBinds(const std::string& aText, const std::function<uint16_t(uint16_t)>& aScanToVk,
                         std::vector<AddonBind>& aOut, const char*& aError);

    // Where the game keys came from.
    enum class ESource : uint8_t { Defaults, Nexus, Saved };

    // Everything known, built on the writer thread and read on the render thread.
    struct Table
    {
        ESource               Source     = ESource::Defaults;
        int64_t               SourceTime = 0; // the file's last change (Unix seconds); 0 for the defaults
        std::string           SavedName;      // the saved file's name ("My GW2 Bindings.xml"), for Saved
        std::vector<GameBind> Game;           // empty for the defaults (GameKeys::DefaultUse is used)
        int64_t               SavedTime  = 0; // each file's last change (0: missing or unreadable)
        int64_t               NexusTime  = 0;
        int64_t               AddonsTime = 0; // InputBinds.json
        bool                  AddonsRead = false; // InputBinds.json could be read
        bool                  SavedDirFound = false; // the InputBinds folder exists (for "Open the folder")
        std::vector<AddonBind> Addons;
        struct Problem
        {
            std::string File;  // "GameBinds.xml"
            const char* Error; // why it couldn't be read (English, TX)
        };
        std::vector<Problem>  Problems;       // files there but unreadable (a missing file isn't one)
    };

    // Which XML file wins: the newer one; a file that couldn't be read never does.
    // aSavedTime / aNexusTime: 0 when there's no usable file.
    ESource Pick(int64_t aSavedTime, int64_t aNexusTime);

    // What aCombo does in the game: every action on it, in the table's order, each name once
    // (empty: not a game key). For the defaults it's GameKeys::DefaultUse (one text naming them all).
    struct Use
    {
        std::string Name;
        bool        Translated = false;
    };
    std::vector<Use> FindGames(const Table& aTable, const Hotkey::Combo& aCombo);
    // The first of them.
    bool FindGame(const Table& aTable, const Hotkey::Combo& aCombo, std::string& aName, bool& aTranslated);
    // The addon bind on aCombo, or nullptr.
    const AddonBind* FindAddon(const Table& aTable, const Hotkey::Combo& aCombo);
    // Check my setup's note: only the defaults are known, or the file is older than kStaleSec.
    bool Stale(const Table& aTable, int64_t aNow);
}
