// SPDX-License-Identifier: LGPL-3.0-only
// Tests for SetupCheck ("Check my setup": the facts turned into the list shown in the settings).

#include <string>

#include "MacroTree.h"
#include "SetupCheck.h"
#include "TestCheck.h"

using namespace SetupCheck;

namespace
{
    Facts AllGood()
    {
        Facts f;
        f.ChatBound      = true;
        f.SquadBound     = true;
        f.MumblePresent  = true;
        f.MumbleTicking  = true;
        f.InGameplay     = true;
        f.MapName        = "Lion's Arch";
        f.FolderWritable = EKnown::Yes;
        f.MapsListed     = 1523;
        return f;
    }

    const Item* Find(const std::vector<Item>& aItems, const std::string& aTitleStart)
    {
        for (const Item& i : aItems)
            if (i.Title.rfind(aTitleStart, 0) == 0) return &i;
        return nullptr;
    }

    void TestAllGood()
    {
        const std::vector<Item> items = Build(AllGood());
        CHECK(Worst(items) == EState::Ok);
        CHECK(items.size() == 6); // chat, squad, game data, folder, library, map list
        CHECK(items.front().Title.rfind("Chat key", 0) == 0); // what sending needs comes first
        const Item* game = Find(items, "Game data");
        CHECK(game && game->Detail.find("Lion's Arch") != std::string::npos);
        CHECK(!Find(items, "Advanced options")); // only listed when something is blocked
        const Item* maps = Find(items, "Map list");
        CHECK(maps && maps->Title.find("1523") != std::string::npos);
    }

    void TestChatKey()
    {
        Facts f = AllGood();
        f.ChatBound = false;
        const std::vector<Item> items = Build(f);
        CHECK(Worst(items) == EState::Problem);
        CHECK(items.front().State == EState::Problem);
        CHECK(items.front().Detail.find("Game Keybinds") != std::string::npos);
    }

    void TestSquadKey()
    {
        Facts f = AllGood();
        f.SquadBound = false;
        // No broadcast macros: fine, with a word on what it's for.
        const Item* none = nullptr;
        std::vector<Item> a = Build(f);
        none = Find(a, "Squad Broadcast");
        CHECK(none && none->State == EState::Ok && !none->Detail.empty());
        // With some: a note that names how many.
        f.BroadcastMacros = 2;
        std::vector<Item> b = Build(f);
        const Item* some = Find(b, "Squad Broadcast");
        CHECK(some && some->State == EState::Warn && some->Detail.find('2') != std::string::npos);
        CHECK(Worst(b) == EState::Warn);
    }

    void TestGameData()
    {
        Facts f = AllGood();
        f.MumblePresent = false;
        std::vector<Item> a = Build(f);
        CHECK(Find(a, "Game data")->State == EState::Problem);

        f = AllGood();
        f.InGameplay = false;
        f.MumbleTicking = false; // the tick stops at character select: that's not a problem
        std::vector<Item> b = Build(f);
        CHECK(Find(b, "Game data")->State == EState::Later);
        CHECK(Worst(b) == EState::Later);

        f = AllGood();
        f.MumbleTicking = false;
        std::vector<Item> c = Build(f);
        CHECK(Find(c, "Game data")->State == EState::Problem);

        f = AllGood();
        f.MapName.clear();
        std::vector<Item> d = Build(f);
        CHECK(Find(d, "Game data")->State == EState::Ok && Find(d, "Game data")->Detail.empty());
    }

    void TestFolderAndLibrary()
    {
        Facts f = AllGood();
        f.FolderWritable = EKnown::Unknown;
        std::vector<Item> a = Build(f);
        CHECK(Find(a, "Addon folder")->State == EState::Later);

        f.FolderWritable = EKnown::No;
        f.FolderError    = "Access is denied";
        std::vector<Item> b = Build(f);
        const Item* folder = Find(b, "Addon folder");
        CHECK(folder->State == EState::Problem && folder->Detail.find("Access is denied.") == 0);

        f = AllGood();
        f.LibraryFromNewer = true;
        f.LastSaveFailed   = true; // read-only wins: it's never saved, so "failed" would mislead
        std::vector<Item> c = Build(f);
        CHECK(Find(c, "Your library")->State == EState::Warn);

        f.LibraryFromNewer = false;
        std::vector<Item> d = Build(f);
        CHECK(Find(d, "Your library")->State == EState::Problem);
    }

    void TestAdvancedAndMaps()
    {
        Facts f = AllGood();
        f.LinkedBlocked = 3;
        f.MapsListed    = 0;
        std::vector<Item> a = Build(f);
        const Item* adv = Find(a, "Advanced options");
        CHECK(adv && adv->State == EState::Warn && adv->Detail.find('3') != std::string::npos);
        CHECK(Find(a, "Map list")->State == EState::Warn);

        f.MapListError = "HTTP 503";
        std::vector<Item> b = Build(f);
        CHECK(Find(b, "Map list")->Detail.find("HTTP 503") != std::string::npos);
    }

    void TestHotkeys()
    {
        Facts f = AllGood();
        CHECK(!Find(Build(f), "Hotkeys")); // no keyboard hotkeys: not listed

        f.HotkeysChecked = 3;
        f.HotkeysUnknown = 1;
        std::vector<Item> a = Build(f);
        CHECK(Find(a, "Hotkeys")->State == EState::Later);

        f.HotkeysUnknown = 0;
        std::vector<Item> b = Build(f);
        CHECK(Find(b, "Hotkeys")->State == EState::Ok && Worst(b) == EState::Ok);

        f.HotkeysUnknown = 1; // a taken one is shown even while others are still checked
        f.HotkeysTaken = {"Ctrl+F1 (Say hello)", "Ctrl+F1 (Wave)"};
        f.HotkeyClashes = {{"F2 (Dance): game key \"Profession skill 2\"", false},
                           {"Ctrl+O (Menu): Nexus keybind \"KB_MENU\", which keeps the key", true}};
        std::vector<Item> c = Build(f);
        const Item* hk = Find(c, "Hotkeys");
        CHECK(hk && hk->State == EState::Warn && hk->Title.find('4') != std::string::npos);
        // The ones that never fire first, then the ones that do both.
        const size_t wave = hk->Detail.find("Ctrl+F1 (Wave): another program's Windows shortcut");
        const size_t menu = hk->Detail.find("Ctrl+O (Menu)");
        const size_t dance = hk->Detail.find("F2 (Dance)");
        CHECK(hk->Detail.find("Ctrl+F1 (Say hello): another program's Windows shortcut") == 0);
        CHECK(wave != std::string::npos && menu != std::string::npos && dance != std::string::npos);
        CHECK(wave < menu && menu < dance);
        // Listed after the library, before the map list.
        size_t lib = 0, hot = 0, maps = 0;
        for (size_t i = 0; i < c.size(); i++)
        {
            if (c[i].Title.rfind("Your library", 0) == 0) lib = i;
            if (c[i].Title.rfind("Hotkeys", 0) == 0) hot = i;
            if (c[i].Title.rfind("Map list", 0) == 0) maps = i;
        }
        CHECK(lib < hot && hot < maps);

        // Only other clashes (no Windows ones): still listed.
        Facts g = AllGood();
        g.HotkeyClashes = {{"F2 (Dance): game key \"Profession skill 2\"", false}};
        const std::vector<Item> gItems = Build(g);
        CHECK(Find(gItems, "Hotkeys") && Find(gItems, "Hotkeys")->State == EState::Warn);
    }

    void TestGameKeys()
    {
        Facts f = AllGood();
        CHECK(!Find(Build(f), "Game keys")); // not gathered: not listed
        f.GameKeysListed = true;
        const std::vector<Item> aItems = Build(f);
        const Item* a = Find(aItems, "Game keys");
        CHECK(a && a->State == EState::Warn && a->Detail.find("Save Bindings") != std::string::npos);

        f.GameKeysFrom = 1;
        f.GameKeysDate = "2026-02-24";
        std::vector<Item> b = Build(f);
        CHECK(Find(b, "Game keys")->State == EState::Ok);
        CHECK(Find(b, "Game keys")->Title.find("2026-02-24") != std::string::npos);
        CHECK(Find(b, "Game keys")->Title.find("Nexus") != std::string::npos);

        f.GameKeysOld = true;
        const std::vector<Item> oldItems = Build(f);
        CHECK(Find(oldItems, "Game keys")->State == EState::Warn);

        f.GameKeysFrom = 2;
        f.GameKeysOld  = false;
        f.GameKeysProblems = {"GameBinds.xml: The file isn't valid XML."};
        std::vector<Item> c = Build(f);
        CHECK(Find(c, "Game keys")->Title.find("saved bindings") != std::string::npos);
        CHECK(Find(c, "Game keys")->State == EState::Warn);
        CHECK(Find(c, "Game keys")->Detail.find("GameBinds.xml") != std::string::npos);
    }

    void TestKeyboardHotkeyMacros()
    {
        using namespace MacroTree;
        Tree t;
        Node* f = t.AddFolder(nullptr, "Raid").Target;
        Node* a = t.AddMacro(f, "Ctrl F1").Target;
        Node* b = t.AddMacro(nullptr, "Mouse").Target;
        Node* c = t.AddMacro(f, "None").Target;
        Node* d = t.AddMacro(nullptr, "Plain mouse").Target;
        Node* e = t.AddMacro(nullptr, "Ctrl F2").Target;
        a->Hotkey = Hotkey::FromString("Ctrl+F1");
        b->Hotkey = Hotkey::FromString("Ctrl+Mouse 4"); // mouse buttons are never Windows shortcuts
        (void)c;
        d->Hotkey = Hotkey::FromString("Mouse 4");      // never fires
        e->Hotkey = Hotkey::FromString("Ctrl+F2");
        CHECK(!a->Hotkey.Empty() && !b->Hotkey.Empty() && !d->Hotkey.Empty());
        std::vector<const Node*> got = KeyboardHotkeyMacros(t);
        CHECK(got.size() == 2 && got[0] == a && got[1] == e);
        CHECK(t.MoveToTrash(*e, "2026-12-03 10:00").Ok); // the trash bin isn't checked
        CHECK(KeyboardHotkeyMacros(t).size() == 1);
    }

    void TestWorstAndText()
    {
        CHECK(Worst({}) == EState::Ok);
        CHECK(Worst({{EState::Later, "a", ""}, {EState::Warn, "b", ""}}) == EState::Warn);
        CHECK(Worst({{EState::Problem, "a", ""}, {EState::Warn, "b", ""}}) == EState::Problem);
        CHECK(ToText({{EState::Ok, "Chat key: set in Nexus", ""}, {EState::Problem, "X", "Do Y."}}) ==
              "OK: Chat key: set in Nexus\r\nProblem: X - Do Y.\r\n");
    }

    void TestCountBroadcast()
    {
        using namespace MacroTree;
        Tree t;
        Node* f = t.AddFolder(nullptr, "Raid").Target;
        Node* a = t.AddMacro(f, "Stack").Target;
        Node* b = t.AddMacro(nullptr, "Plain squad").Target;
        Node* c = t.AddMacro(f, "Two broadcasts").Target;
        Line bl;
        bl.Channel = EChannel::Squad;
        bl.SquadBroadcast = true;
        Line sq;
        sq.Channel = EChannel::Squad;
        a->Lines = {bl};
        b->Lines = {sq};
        c->Lines = {bl, bl}; // counted once
        CHECK(CountBroadcastMacros(t) == 2);
        // The trash bin isn't counted.
        CHECK(t.MoveToTrash(*a, "2026-12-02 10:00").Ok);
        CHECK(CountBroadcastMacros(t) == 1);
    }
}

void RunSetupCheckTests()
{
    TestAllGood();
    TestChatKey();
    TestSquadKey();
    TestGameData();
    TestFolderAndLibrary();
    TestAdvancedAndMaps();
    TestWorstAndText();
    TestCountBroadcast();
    TestHotkeys();
    TestGameKeys();
    TestKeyboardHotkeyMacros();
}
