// SPDX-License-Identifier: LGPL-3.0-only
// Standalone tests for src/GameBinds.cpp (the player's game and Nexus keys from their files).
// Made-up samples only: never a player's real file.

#include <string>
#include <vector>

#include "GameBinds.h"
#include "TestCheck.h"

using Hotkey::Combo;
using namespace GameBinds;

static Combo K(uint16_t key, bool ctrl = false, bool alt = false, bool shift = false)
{
    Combo c;
    c.Key   = key;
    c.Ctrl  = ctrl;
    c.Alt   = alt;
    c.Shift = shift;
    return c;
}

static bool Parse(const std::string& aText, std::vector<Action>& aOut)
{
    const char* error = nullptr;
    const bool ok = ParseXml(aText, aOut, error);
    CHECK(ok == (error == nullptr));
    return ok;
}

static Table TableOf(ESource aSource, std::vector<GameBind> aGame)
{
    Table t;
    t.Source     = aSource;
    t.SourceTime = 1000;
    t.Game       = std::move(aGame);
    return t;
}

static std::string Find(const Table& aTable, const Combo& aCombo)
{
    std::string name;
    bool tr = false;
    FindGame(aTable, aCombo, name, tr);
    return name;
}

// Nexus' file: every action, internal names, both slots.
static const char* kNexusSample =
    "<?xml version=\"1.0\"?>\r\n"
    "<InputBindings>\r\n"
    "  <!-- a comment <action id=\"999\" device=\"Keyboard\" button=\"65\"/> -->\r\n"
    "  <action name=\"((MoveForward))\" id=\"0\" device=\"Keyboard\" button=\"87\" mod=\"0\" device2=\"Keyboard\" button2=\"31\" mod2=\"0\" />\r\n"
    "  <action name=\"((SkillProfession1))\" id=\"28\" device=\"Keyboard\" button=\"32\" device2=\"None\" />\r\n"
    "  <action name=\"((TargetCall))\" id=\"32\" device=\"Keyboard\" button=\"84\" mod=\"2\" />\r\n"
    "  <action name=\"((SquadMarkerSetAgent1))\" id=\"94\" device=\"Keyboard\" button=\"49\" mod=\"5\" />\r\n"
    "  <action name=\"((SpectatorPlayerRed1))\" id=\"104\" device=\"Keyboard\" button=\"49\" />\r\n"
    "  <action name=\"((SquadMarkerClearAllAgent))\" id=\"118\" device=\"Keyboard\" button=\"57\" mod=\"5\" />\r\n"
    "  <action name=\"((UiChatFocus))\" id=\"53\" device=\"Keyboard\" button=\"20\" />\r\n"
    "  <action name=\"((SpumoniMAM01))\" id=\"155\" device=\"Keyboard\" button=\"36\" mod=\"2\" />\r\n"
    "  <action name=\"((UiSomethingNew))\" id=\"300\" device=\"Keyboard\" button=\"40\" mod=\"4\" />\r\n"
    "  <action name=\"((MiscToggleLanguage))\" id=\"69\" device=\"Keyboard\" button=\"110\" />\r\n"
    "</InputBindings>\r\n";

static void TestParseNexus()
{
    std::vector<Action> a;
    CHECK(Parse(kNexusSample, a));
    CHECK(a.size() == 10); // the commented-out one isn't read
    CHECK(a[0].Id == 0 && a[0].Name == "((MoveForward))");
    CHECK(a[0].Keys[0].Device == EDevice::Keyboard && a[0].Keys[0].Button == 87);
    CHECK(a[0].Keys[1].Device == EDevice::Keyboard && a[0].Keys[1].Button == 31);
    CHECK(a[1].Keys[1].Device == EDevice::None);
    CHECK(a[2].Keys[0].Mod == kModCtrl);
    CHECK(a[3].Keys[0].Mod == (kModAlt | kModShift));

    const Table t = TableOf(ESource::Nexus, FromFull(a));
    CHECK(Find(t, K('W')) == "Move forward");
    CHECK(Find(t, K(0x26)) == "Move forward");           // Up, the secondary
    CHECK(Find(t, K(0x70)) == "Profession skill 1");     // F1
    CHECK(Find(t, K('T', true)) == "Call target");
    CHECK(Find(t, K('1', false, true, true)) == "Squad object marker");
    CHECK(Find(t, K('1')).empty());                      // spectator actions are left out...
    CHECK(Find(t, K('9', false, true, true)) == "Clear all squad object markers"); // ...but not 118
    for (const GameBind& b : t.Game) CHECK(b.Id != 53);  // plain Enter can't be a hotkey
    CHECK(Find(t, K(0x74, true)) == "Mount: Raptor");    // Ctrl+F5
    CHECK(Find(t, K(0x78, false, true)) == "Ui Something New"); // Alt+F9, Nexus' name made readable
    CHECK(Find(t, K('W', true)).empty());                // exact matches only
    // An unknown key code is left out, never guessed.
    for (const GameBind& b : t.Game) CHECK(b.Id != 69);
    std::string name;
    bool tr = false;
    CHECK(FindGame(t, K(0x70), name, tr) && tr);
    CHECK(FindGame(t, K(0x74, true), name, tr) && !tr);
}

// The game's saved file: only the changes, display names, slots not mentioned keep their default.
static const char* kSavedSample =
    "<InputBindings>\n"
    "    <action name=\"Strafe Left\" id=\"2\" device2=\"Keyboard\" button2=\"81\"/>\n"
    "    <action name=\"Turn Left\" id=\"4\" device=\"None\"/>\n"
    "    <action name=\"Autorun\" id=\"7\" device=\"Keyboard\" button=\"4\" mod=\"6\"/>\n"
    "    <action name=\"Information Dialog\" id=\"51\" device=\"Keyboard\" button=\"78\"/>\n"
    "    <action name=\"Special Action\" id=\"82\" device=\"Keyboard\" button=\"7\"/>\n"
    "    <action name=\"Stow &amp; Draw\" id=\"68\" device=\"Keyboard\" button=\"4\" mod=\"2\"/>\n"
    "    <action name='Profession Skill 1' id='28' device='Keyboard' button='32' mod='1'/>\n"
    "</InputBindings>\n";

static void TestParseSaved()
{
    std::vector<Action> a;
    CHECK(Parse(kSavedSample, a));
    CHECK(a.size() == 7);
    CHECK(a[0].Keys[0].Device == EDevice::Unset);       // the primary isn't mentioned
    CHECK(a[0].Keys[1].Device == EDevice::Keyboard && a[0].Keys[1].Button == 81);
    CHECK(a[1].Keys[0].Device == EDevice::None && a[1].Keys[1].Device == EDevice::Unset);
    CHECK(a[5].Name == "Stow & Draw");

    const Table t = TableOf(ESource::Saved, FromSaved(a));
    CHECK(Find(t, K('A')) == "Strafe left");            // default primary kept
    CHECK(Find(t, K('Q')) == "Strafe left");            // the new secondary
    CHECK(Find(t, K(0x25)).empty());                    // Left was the old secondary
    CHECK(Find(t, K('R')).empty());                     // Autorun moved...
    CHECK(Find(t, K(0x90)) == "Autorun");               // ...its secondary (Num Lock) stayed
    CHECK(Find(t, K(0xDC, true, true)) == "Autorun");   // Ctrl+Alt+backslash
    CHECK(Find(t, K('N')) == "Information panel");      // swapped with Special action
    CHECK(Find(t, K(0xBD)) == "Special action");        // '-': Special action comes first...
    CHECK(Find(t, K(0x70)).empty());                    // F1 alone is free now
    CHECK(Find(t, K(0x70, false, false, true)) == "Profession skill 1");
    CHECK(Find(t, K(0xDC, true)) == "Stow & Draw");     // an action without a default: the file's name
    CHECK(Find(t, K('E')) == "Turn right");             // untouched defaults are there
    CHECK(Find(t, K('V')) == "Dodge");

    // Every action on a key, each name once: V is Dodge and Mount ability 1; Page Up zooms in
    // and moves the map a floor up.
    std::vector<Use> v = FindGames(t, K('V'));
    CHECK(v.size() == 2 && v[0].Name == "Dodge" && v[1].Name == "Mount ability 1" && v[0].Translated);
    CHECK(FindGames(t, K(0x21)).size() == 2);
    CHECK(FindGames(t, K('W', true)).empty());
    std::vector<GameBind> twice = FromSaved(a);
    twice.push_back(twice[0]); // the same action twice on one key: named once
    CHECK(FindGames(TableOf(ESource::Saved, twice), twice[0].Combo).size() == FindGames(t, twice[0].Combo).size());
    // The defaults: GameKeys' one text, which names them all.
    CHECK(FindGames(TableOf(ESource::Defaults, {}), K('V')).size() == 1);
}

static void TestRefused()
{
    std::vector<Action> a;
    const char* error = nullptr;
    CHECK(!ParseXml("<!DOCTYPE x [<!ENTITY e \"boom\">]><InputBindings></InputBindings>", a, error) && error);
    CHECK(!ParseXml("<Something><action id=\"0\" device=\"Keyboard\" button=\"87\"/></Something>", a, error) && error);
    CHECK(a.empty());
    CHECK(!ParseXml("<InputBindings><action id=\"0\" button=\"87/></InputBindings>", a, error) && error); // no closing quote
    CHECK(!ParseXml("<InputBindings><action id=\"0\" button=\"8<7\"/></InputBindings>", a, error) && error);
    CHECK(!ParseXml(std::string(kMaxFileBytes + 1, ' '), a, error) && error);
    CHECK(!ParseXml("not xml at all", a, error) && error);
    // Odd values are skipped or read as unbound, never trusted.
    CHECK(Parse("<InputBindings>"
                "<action id=\"-1\" device=\"Keyboard\" button=\"87\"/>"
                "<action id=\"9999999\" device=\"Keyboard\" button=\"87\"/>"
                "<action id=\"x\" device=\"Keyboard\" button=\"87\"/>"
                "<action id=\"0\" device=\"Keyboard\" button=\"99999999\"/>"
                "<action id=\"1\" device=\"Joystick\" button=\"83\"/>"
                "</InputBindings>", a));
    CHECK(a.size() == 2);
    CHECK(a[0].Keys[0].Device == EDevice::None && a[1].Keys[0].Device == EDevice::None);
    // A name with control characters is cleaned and cut.
    CHECK(Parse("<InputBindings><action name=\"a\tb\" id=\"5\"/><action name=\"" + std::string(500, 'x') +
                "\" id=\"6\"/></InputBindings>", a));
    CHECK(a[0].Name == "ab" && a[1].Name.size() == kMaxNameBytes);
    // At most kMaxActions are kept.
    std::string many = "<InputBindings>";
    for (size_t i = 0; i < kMaxActions + 10; i++) many += "<action id=\"1\"/>";
    CHECK(Parse(many + "</InputBindings>", a));
    CHECK(a.size() == kMaxActions);
}

static void TestKeyCodes()
{
    CHECK(KeyToVk('A') == 'A' && KeyToVk('0') == '0');
    CHECK(KeyToVk(32) == 0x70 && KeyToVk(43) == 0x7B); // F1, F12
    CHECK(KeyToVk(17) == 0xC0);                        // `
    CHECK(KeyToVk(27) == 0x21 && KeyToVk(26) == 0x22); // Page Up, Page Down
    CHECK(KeyToVk(31) == 0x26);                        // Up
    CHECK(KeyToVk(110) == 0 && KeyToVk(2) == 0 && KeyToVk(200) == 0);
    Combo c;
    Slot s;
    s.Device = EDevice::Keyboard;
    s.Button = 84;
    s.Mod    = kModShift | kModCtrl;
    CHECK(ToCombo(s, c) && c == K('T', true, false, true));
    s.Device = EDevice::None;
    CHECK(!ToCombo(s, c));
}

static void TestDefaults()
{
    size_t n = 0;
    const DefaultAction* d = Defaults(n);
    CHECK(n > 80);
    for (size_t i = 0; i < n; i++)
    {
        CHECK(d[i].Name && d[i].Name[0]);
        CHECK(KeyToVk(d[i].Key1) != 0);
        CHECK(d[i].Key2 == 0 || KeyToVk(d[i].Key2) != 0);
        for (size_t j = i + 1; j < n; j++) CHECK(d[i].Id != d[j].Id);
    }
    // The defaults with no changes give what GameKeys has for the same keys.
    const Table t = TableOf(ESource::Saved, FromSaved({}));
    CHECK(Find(t, K('W')) == "Move forward");
    CHECK(Find(t, K(0x70)) == "Profession skill 1");
    CHECK(Find(t, K('H', true, false, true)) == "Show or hide the whole UI");
    CHECK(Find(t, K(0x0D, false, false, true)) == "Squad broadcast message");
    // Only the defaults known: GameKeys answers.
    Table none;
    CHECK(Find(none, K(0x70)) == "Profession skill 1");
    CHECK(Find(none, K('V')) == "Dodge, and mount ability 1");
}

static uint16_t FakeScanToVk(uint16_t aCode)
{
    switch (aCode)
    {
    case 0x18: return 'O';
    case 0x23: return 'H';
    case 0x32: return 'M';
    default: return 0;
    }
}

static void TestAddonBinds()
{
    const std::string json =
        "[{\"Alt\":false,\"Code\":0,\"Ctrl\":false,\"Identifier\":\"KB_UNSET\",\"Passthrough\":false,\"Shift\":false,\"Type\":0},"
        "{\"Alt\":false,\"Code\":24,\"Ctrl\":true,\"Identifier\":\"KB_MENU\",\"Passthrough\":false,\"Shift\":false,\"Type\":1},"
        "{\"Alt\":false,\"Code\":35,\"Ctrl\":true,\"Identifier\":\"KB_TOGGLEHIDEUI\",\"Passthrough\":true,\"Shift\":false,\"Type\":1},"
        "{\"Alt\":true,\"Code\":50,\"Ctrl\":false,\"Identifier\":\"Toggle\\u0001 map\",\"Passthrough\":false,\"Shift\":false,\"Type\":1},"
        "{\"Alt\":false,\"Code\":99,\"Ctrl\":true,\"Identifier\":\"KB_UNKNOWN_KEY\",\"Passthrough\":false,\"Shift\":false,\"Type\":1},"
        "{\"Code\":24,\"Identifier\":\"KB_MOUSE\",\"Type\":2},"
        "{\"Code\":\"24\",\"Identifier\":\"KB_TEXT_CODE\",\"Type\":1},"
        "42, \"text\"]";
    std::vector<AddonBind> b;
    const char* error = nullptr;
    CHECK(ParseAddonBinds(json, FakeScanToVk, b, error) && !error);
    CHECK(b.size() == 3);
    CHECK(b[0].Identifier == "KB_MENU" && b[0].Combo == K('O', true) && !b[0].Passthrough);
    CHECK(b[1].Passthrough);
    CHECK(b[2].Identifier == "Toggle map" && b[2].Combo == K('M', false, true));

    Table t;
    t.Addons = b;
    CHECK(FindAddon(t, K('O', true)) && FindAddon(t, K('O', true))->Identifier == "KB_MENU");
    CHECK(FindAddon(t, K('O')) == nullptr);

    CHECK(!ParseAddonBinds("{\"a\":1}", FakeScanToVk, b, error) && error);
    CHECK(!ParseAddonBinds("[1,2", FakeScanToVk, b, error) && error);
    CHECK(!ParseAddonBinds("[[[[[[1]]]]]]", FakeScanToVk, b, error) && error);
    CHECK(!ParseAddonBinds(std::string(kMaxFileBytes + 1, ' '), FakeScanToVk, b, error) && error);
}

static void TestPickAndStale()
{
    CHECK(Pick(0, 0) == ESource::Defaults);
    CHECK(Pick(100, 0) == ESource::Saved);
    CHECK(Pick(0, 100) == ESource::Nexus);
    CHECK(Pick(200, 100) == ESource::Saved);
    CHECK(Pick(100, 200) == ESource::Nexus);
    CHECK(Pick(100, 100) == ESource::Saved); // a tie: straight from the game

    Table t;
    CHECK(Stale(t, 0)); // only the defaults
    t.Source     = ESource::Nexus;
    t.SourceTime = 1000;
    CHECK(!Stale(t, 1000 + kStaleSec));
    CHECK(Stale(t, 1001 + kStaleSec));
}

void RunGameBindsTests()
{
    TestParseNexus();
    TestParseSaved();
    TestRefused();
    TestKeyCodes();
    TestDefaults();
    TestAddonBinds();
    TestPickAndStale();
}
