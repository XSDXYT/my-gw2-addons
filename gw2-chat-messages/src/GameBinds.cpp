// SPDX-License-Identifier: LGPL-3.0-only
#include "GameBinds.h"

#include <algorithm>
#include <cctype>
#include <cstring>

#include <nlohmann/json.hpp>

#include "GameKeys.h"
#include "Localization.h" // TX

using Hotkey::Combo;
using nlohmann::json;

namespace
{
    // Virtual-key codes (windows.h values).
    constexpr uint16_t kVkBackspace = 0x08, kVkTab = 0x09, kVkEnter = 0x0D, kVkSpace = 0x20;
    constexpr uint16_t kVkPageUp = 0x21, kVkPageDown = 0x22, kVkLeft = 0x25, kVkUp = 0x26, kVkRight = 0x27;
    constexpr uint16_t kVkDown = 0x28, kVkPrintScreen = 0x2C, kVkNumPlus = 0x6B, kVkNumMinus = 0x6D;
    constexpr uint16_t kVkF1 = 0x70, kVkNumLock = 0x90, kVkEquals = 0xBB, kVkMinus = 0xBD, kVkSlash = 0xBF;
    constexpr uint16_t kVkBackquote = 0xC0, kVkBackslash = 0xDC;

    // The game's key codes we're sure of: each one checked against GW2's default keys in a real
    // GameBinds.xml (Move forward is 87 'W' with 31 Up as its secondary, Swap weapons 17 '`', ...).
    // Letters and digits are their ASCII codes. A code missing here is left out, never guessed.
    struct KeyCode { uint16_t Game; uint16_t Vk; };
    constexpr KeyCode kKeyCodes[] = {
        {4, kVkBackslash}, {7, kVkMinus}, {8, kVkEquals}, {11, kVkNumLock}, {15, kVkSlash},
        {16, kVkPrintScreen}, {17, kVkBackquote}, {18, kVkBackspace}, {20, kVkEnter}, {21, kVkSpace},
        {22, kVkTab}, {26, kVkPageDown}, {27, kVkPageUp}, {28, kVkDown}, {29, kVkLeft}, {30, kVkRight},
        {31, kVkUp}, {91, kVkNumPlus},
        {105, kVkEnter}, // the number pad's Enter: the same key to a hotkey
        {106, kVkNumMinus},
    };

    using Mod = uint8_t;
    constexpr Mod S = GameBinds::kModShift, C = GameBinds::kModCtrl, A = GameBinds::kModAlt;

    // GW2's default keys by action, as GameBinds.xml writes them. Plain Tab, Enter, Space and
    // Backspace are left out (they can't be hotkeys: Hotkey::Refusal), and so are the spectator
    // actions (only in spectator mode: IsSpectator) apart from Free camera. The names are
    // GameKeys' where an action has its own line there.
    const GameBinds::DefaultAction kDefaults[] = {
        {0, TX("Move forward"), 87, 0, 31, 0},       {1, TX("Move backward"), 83, 0, 28, 0},
        {2, TX("Strafe left"), 65, 0, 29, 0},        {3, TX("Strafe right"), 68, 0, 30, 0},
        {4, TX("Turn left"), 81, 0, 0, 0},           {5, TX("Turn right"), 69, 0, 0, 0},
        {6, TX("Dodge"), 86, 0, 0, 0},               {7, TX("Autorun"), 82, 0, 11, 0},
        {17, TX("Swap weapons"), 17, 0, 0, 0},
        {18, TX("Weapon skill 1"), 49, 0, 0, 0},     {19, TX("Weapon skill 2"), 50, 0, 0, 0},
        {20, TX("Weapon skill 3"), 51, 0, 0, 0},     {21, TX("Weapon skill 4"), 52, 0, 0, 0},
        {22, TX("Weapon skill 5"), 53, 0, 0, 0},     {23, TX("Healing skill"), 54, 0, 0, 0},
        {24, TX("Utility skill 1"), 55, 0, 0, 0},    {25, TX("Utility skill 2"), 56, 0, 0, 0},
        {26, TX("Utility skill 3"), 57, 0, 0, 0},    {27, TX("Elite skill"), 48, 0, 0, 0},
        {28, TX("Profession skill 1"), 32, 0, 0, 0}, {29, TX("Profession skill 2"), 33, 0, 0, 0},
        {30, TX("Profession skill 3"), 34, 0, 0, 0}, {31, TX("Profession skill 4"), 35, 0, 0, 0},
        {79, TX("Profession skill 5"), 36, 0, 0, 0}, {201, TX("Profession skill 6"), 37, 0, 0, 0},
        {202, TX("Profession skill 7"), 38, 0, 0, 0},
        {82, TX("Special action"), 78, 0, 0, 0},
        {131, TX("Alert target"), 84, S, 0, 0},      {32, TX("Call target"), 84, C, 0, 0},
        {33, TX("Take target"), 84, 0, 0, 0},        {36, TX("Previous enemy"), 22, S, 0, 0},
        {41, TX("Black Lion Trading"), 79, 0, 0, 0}, {42, TX("Contacts"), 89, 0, 0, 0},
        {43, TX("Guild"), 71, 0, 0, 0},              {44, TX("Hero panel"), 72, 0, 0, 0},
        {45, TX("Inventory"), 73, 0, 0, 0},          {46, TX("Pet panel (ranger)"), 75, 0, 0, 0},
        {47, TX("Log out"), 43, 0, 0, 0},            {48, TX("Options"), 42, 0, 0, 0},
        {49, TX("Party"), 80, 0, 0, 0},              {50, TX("Scoreboard"), 66, 0, 0, 0},
        {209, TX("Wizard's Vault"), 72, S, 0, 0},    {51, TX("Information panel"), 7, 0, 0, 0},
        {70, TX("Show or hide chat"), 4, 0, 0, 0},   {52, TX("Chat command"), 15, 0, 0, 0},
        {55, TX("Show or hide the whole UI"), 72, S | C, 0, 0},
        {85, TX("Show or hide squad broadcast"), 4, S, 0, 0},
        {83, TX("Squad broadcast command"), 15, S, 0, 0},
        {84, TX("Squad broadcast message"), 20, S, 105, S},
        {14, TX("Zoom in"), 27, 0, 0, 0},            {15, TX("Zoom out"), 26, 0, 0, 0},
        {56, TX("Screenshot"), 16, 0, 0, 0},         {59, TX("Map"), 77, 0, 0, 0},
        {61, TX("Map floor down"), 26, 0, 0, 0},     {62, TX("Map floor up"), 27, 0, 0, 0},
        {63, TX("Zoom the map in"), 91, 0, 8, 0},    {64, TX("Zoom the map out"), 106, 0, 7, 0},
        {152, TX("Mount or dismount"), 88, 0, 0, 0}, {130, TX("Mount ability 1"), 86, 0, 0, 0},
        {153, TX("Mount ability 2"), 67, 0, 0, 0},
        {86, TX("Squad location marker"), 49, A, 0, 0}, {87, TX("Squad location marker"), 50, A, 0, 0},
        {88, TX("Squad location marker"), 51, A, 0, 0}, {89, TX("Squad location marker"), 52, A, 0, 0},
        {90, TX("Squad location marker"), 53, A, 0, 0}, {91, TX("Squad location marker"), 54, A, 0, 0},
        {92, TX("Squad location marker"), 55, A, 0, 0}, {93, TX("Squad location marker"), 56, A, 0, 0},
        {119, TX("Clear all squad location markers"), 57, A, 0, 0},
        {94, TX("Squad object marker"), 49, A | S, 0, 0},  {95, TX("Squad object marker"), 50, A | S, 0, 0},
        {96, TX("Squad object marker"), 51, A | S, 0, 0},  {97, TX("Squad object marker"), 52, A | S, 0, 0},
        {98, TX("Squad object marker"), 53, A | S, 0, 0},  {99, TX("Squad object marker"), 54, A | S, 0, 0},
        {100, TX("Squad object marker"), 55, A | S, 0, 0}, {101, TX("Squad object marker"), 56, A | S, 0, 0},
        {118, TX("Clear all squad object markers"), 57, A | S, 0, 0},
        {196, TX("Mastery skill"), 74, 0, 0, 0},     {65, TX("Interact"), 70, 0, 0, 0},
        {162, TX("Novelty"), 85, 0, 0, 0},           {210, TX("Decorate mode"), 76, 0, 0, 0},
        {160, TX("Full screen on or off"), 20, A, 0, 0},
        {120, TX("Free camera (spectators)"), 70, S | C, 0, 0},
    };

    // Nexus' internal names for the mounts (its file has no other name for them).
    struct MountName { int Id; const char* Name; };
    constexpr MountName kMounts[] = {
        {155, "Mount: Raptor"}, {156, "Mount: Springer"}, {157, "Mount: Skimmer"}, {158, "Mount: Jackal"},
        {159, "Mount: Griffon"}, {161, "Mount: Roller Beetle"}, {169, "Mount: Warclaw"}, {170, "Mount: Skyscale"},
    };

    // Spectator mode only: 102-113 (players) and 121-127 (free camera movement). 118 and 119 in
    // between are the squad markers' "clear all"; 120 (Free camera) stays.
    bool IsSpectator(int aId) { return (aId >= 102 && aId <= 113) || (aId >= 121 && aId <= 127); }

    const GameBinds::DefaultAction* FindDefault(int aId)
    {
        for (const auto& d : kDefaults)
            if (d.Id == aId) return &d;
        return nullptr;
    }

    // Control characters dropped, cut at kMaxNameBytes on a whole character.
    std::string CleanName(const std::string& aText)
    {
        std::string out;
        for (const char c : aText)
            if (static_cast<unsigned char>(c) >= 0x20 && c != 0x7F) out += c;
        if (out.size() > GameBinds::kMaxNameBytes)
        {
            size_t cut = GameBinds::kMaxNameBytes;
            while (cut > 0 && (static_cast<unsigned char>(out[cut]) & 0xC0) == 0x80) cut--;
            out.resize(cut);
        }
        return out;
    }

    // A whole non-negative number of at most 6 digits, else -1.
    long Number(const std::string& aText)
    {
        if (aText.empty() || aText.size() > 6) return -1;
        long v = 0;
        for (const char c : aText)
        {
            if (c < '0' || c > '9') return -1;
            v = v * 10 + (c - '0');
        }
        return v;
    }

    bool Lower(const std::string& aText, const char* aWord)
    {
        if (aText.size() != std::strlen(aWord)) return false;
        for (size_t i = 0; i < aText.size(); i++)
            if (std::tolower(static_cast<unsigned char>(aText[i])) != aWord[i]) return false;
        return true;
    }

    // Only the five named entities; anything else stays as it is.
    std::string Unescape(const std::string& aText)
    {
        static const struct { const char* From; char To; } kEntities[] = {
            {"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'}, {"&apos;", '\''}};
        std::string out;
        for (size_t i = 0; i < aText.size();)
        {
            bool done = false;
            if (aText[i] == '&')
                for (const auto& e : kEntities)
                    if (aText.compare(i, std::strlen(e.From), e.From) == 0)
                    {
                        out += e.To;
                        i += std::strlen(e.From);
                        done = true;
                        break;
                    }
            if (!done) out += aText[i++];
        }
        return out;
    }

    bool IsNameChar(char c)
    {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == ':';
    }
    bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

    // One slot from its attributes ("device", "button", "mod" or "device2", ...). Unset when the
    // file doesn't mention it.
    GameBinds::Slot SlotFrom(const std::string* aDevice, const std::string* aButton, const std::string* aMod)
    {
        GameBinds::Slot s;
        if (!aDevice && !aButton) return s;
        const long button = aButton ? Number(*aButton) : -1;
        const long mod    = aMod ? Number(*aMod) : 0;
        // "None", or a button we can't read: not bound.
        if ((aDevice && Lower(*aDevice, "none")) || button < 0 || button > 0xFFFF) s.Device = GameBinds::EDevice::None;
        else
        {
            s.Device = aDevice && Lower(*aDevice, "mouse") ? GameBinds::EDevice::Mouse
                     : (!aDevice || Lower(*aDevice, "keyboard")) ? GameBinds::EDevice::Keyboard
                                                                 : GameBinds::EDevice::None;
            s.Button = static_cast<uint16_t>(button);
            s.Mod    = static_cast<uint8_t>(mod < 0 ? 0 : (mod & 7));
        }
        return s;
    }

    void Add(std::vector<GameBinds::GameBind>& aOut, int aId, const std::string& aName, bool aTranslated,
             const GameBinds::Slot& aSlot)
    {
        GameBinds::GameBind b;
        // A key a hotkey can't be (plain Tab, Enter, Space...) never needs a warning.
        if (!GameBinds::ToCombo(aSlot, b.Combo) || !Hotkey::Fires(b.Combo)) return;
        b.Id         = aId;
        b.Name       = aName;
        b.Translated = aTranslated;
        aOut.push_back(std::move(b));
    }

    GameBinds::Slot SlotOf(uint16_t aKey, uint8_t aMod)
    {
        GameBinds::Slot s;
        s.Device = aKey ? GameBinds::EDevice::Keyboard : GameBinds::EDevice::None;
        s.Button = aKey;
        s.Mod    = aMod;
        return s;
    }

    // Deepest nesting of [ and { outside strings (as Localization checks language files).
    int NestingDepth(const std::string& aText)
    {
        int depth = 0, deepest = 0;
        bool inString = false, escaped = false;
        for (const char c : aText)
        {
            if (inString)
            {
                if (escaped) escaped = false;
                else if (c == '\\') escaped = true;
                else if (c == '"') inString = false;
                continue;
            }
            if (c == '"') inString = true;
            else if (c == '[' || c == '{') { if (++depth > deepest) deepest = depth; }
            else if (c == ']' || c == '}') depth--;
        }
        return deepest;
    }
}

bool GameBinds::ParseXml(const std::string& aText, std::vector<Action>& aOut, const char*& aError)
{
    aOut.clear();
    aError = nullptr;
    if (aText.size() > kMaxFileBytes) { aError = TX("The file is too big (over 1 MB)."); return false; }
    size_t i = aText.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0; // a BOM
    bool root = false;
    while (i < aText.size())
    {
        const size_t lt = aText.find('<', i);
        if (lt == std::string::npos) break;
        if (aText.compare(lt, 4, "<!--") == 0)
        {
            const size_t end = aText.find("-->", lt + 4);
            if (end == std::string::npos) break;
            i = end + 3;
            continue;
        }
        if (aText.compare(lt, 2, "<!") == 0) { aError = TX("The file has a DOCTYPE or ENTITY part, which key files never have."); aOut.clear(); return false; }
        if (aText.compare(lt, 2, "<?") == 0)
        {
            const size_t end = aText.find("?>", lt + 2);
            if (end == std::string::npos) break;
            i = end + 2;
            continue;
        }
        // The element's name.
        size_t p = lt + 1;
        if (p < aText.size() && aText[p] == '/') p++;
        const size_t nameStart = p;
        while (p < aText.size() && IsNameChar(aText[p])) p++;
        const std::string name = aText.substr(nameStart, p - nameStart);
        if (name == "InputBindings") root = true;
        const bool isAction = root && name == "action" && aText[lt + 1] != '/';

        // Its attributes, up to '>' (values may not hold '<').
        std::vector<std::pair<std::string, std::string>> attrs;
        bool broken = false;
        while (p < aText.size() && aText[p] != '>')
        {
            if (IsSpace(aText[p]) || aText[p] == '/') { p++; continue; }
            const size_t an = p;
            while (p < aText.size() && IsNameChar(aText[p])) p++;
            if (p == an) { broken = true; break; }
            const std::string attr = aText.substr(an, p - an);
            while (p < aText.size() && IsSpace(aText[p])) p++;
            if (p >= aText.size() || aText[p] != '=') { broken = true; break; }
            p++;
            while (p < aText.size() && IsSpace(aText[p])) p++;
            if (p >= aText.size() || (aText[p] != '"' && aText[p] != '\'')) { broken = true; break; }
            const char quote = aText[p++];
            const size_t end = aText.find(quote, p);
            if (end == std::string::npos) { broken = true; break; }
            const std::string value = aText.substr(p, end - p);
            if (value.find('<') != std::string::npos) { broken = true; break; }
            p = end + 1;
            if (attrs.size() < 32) attrs.emplace_back(attr, value.size() > 1024 ? std::string() : Unescape(value));
        }
        if (broken || p >= aText.size()) { aError = TX("The file isn't valid XML."); aOut.clear(); return false; }
        i = p + 1;
        if (!isAction || aOut.size() >= kMaxActions) continue;

        auto find = [&](const char* aName) -> const std::string* {
            for (const auto& a : attrs)
                if (a.first == aName) return &a.second;
            return nullptr;
        };
        const std::string* id = find("id");
        const long idValue = id ? Number(*id) : -1;
        if (idValue < 0 || idValue > 100000) continue;
        Action act;
        act.Id = static_cast<int>(idValue);
        if (const std::string* n = find("name")) act.Name = CleanName(*n);
        act.Keys[0] = SlotFrom(find("device"), find("button"), find("mod"));
        act.Keys[1] = SlotFrom(find("device2"), find("button2"), find("mod2"));
        aOut.push_back(std::move(act));
    }
    if (!root) { aError = TX("The file isn't a key file (no <InputBindings> in it)."); aOut.clear(); return false; }
    return true;
}

uint16_t GameBinds::KeyToVk(uint16_t aButton)
{
    if ((aButton >= '0' && aButton <= '9') || (aButton >= 'A' && aButton <= 'Z')) return aButton;
    if (aButton >= 32 && aButton <= 43) return static_cast<uint16_t>(kVkF1 + (aButton - 32)); // F1-F12
    for (const auto& k : kKeyCodes)
        if (k.Game == aButton) return k.Vk;
    return 0;
}

uint16_t GameBinds::MouseToVk(uint16_t aButton)
{
    // Not checked yet against a real file: left out until it is (a mouse bind is never guessed).
    (void)aButton;
    return 0;
}

bool GameBinds::ToCombo(const Slot& aSlot, Combo& aOut)
{
    uint16_t vk = 0;
    if (aSlot.Device == EDevice::Keyboard) vk = KeyToVk(aSlot.Button);
    else if (aSlot.Device == EDevice::Mouse) vk = MouseToVk(aSlot.Button);
    if (!vk) return false;
    aOut       = Combo{};
    aOut.Key   = vk;
    aOut.Shift = (aSlot.Mod & kModShift) != 0;
    aOut.Ctrl  = (aSlot.Mod & kModCtrl) != 0;
    aOut.Alt   = (aSlot.Mod & kModAlt) != 0;
    return true;
}

const GameBinds::DefaultAction* GameBinds::Defaults(size_t& aCount)
{
    aCount = sizeof(kDefaults) / sizeof(kDefaults[0]);
    return kDefaults;
}

std::string GameBinds::NameOf(int aId, const std::string& aFileName, bool& aTranslated)
{
    aTranslated = false;
    if (const DefaultAction* d = FindDefault(aId))
    {
        aTranslated = true;
        return d->Name;
    }
    for (const auto& m : kMounts)
        if (m.Id == aId) return m.Name;
    std::string raw = aFileName;
    if (raw.size() >= 4 && raw.compare(0, 2, "((") == 0 && raw.compare(raw.size() - 2, 2, "))") == 0)
    {
        // Nexus' internal name: "((UiFoo))" -> "Ui Foo".
        raw = raw.substr(2, raw.size() - 4);
        std::string out;
        for (size_t i = 0; i < raw.size(); i++)
        {
            const char c = raw[i];
            if (i > 0 && c >= 'A' && c <= 'Z' && raw[i - 1] >= 'a' && raw[i - 1] <= 'z') out += ' ';
            out += c;
        }
        raw = out;
    }
    return raw.empty() ? std::string("#") + std::to_string(aId) : raw;
}

std::vector<GameBinds::GameBind> GameBinds::FromFull(const std::vector<Action>& aActions)
{
    std::vector<GameBind> out;
    for (const Action& a : aActions)
    {
        if (IsSpectator(a.Id)) continue;
        bool tr = false;
        const std::string name = NameOf(a.Id, a.Name, tr);
        for (const Slot& s : a.Keys) Add(out, a.Id, name, tr, s);
    }
    return out;
}

std::vector<GameBinds::GameBind> GameBinds::FromSaved(const std::vector<Action>& aChanges)
{
    auto change = [&](int aId) -> const Action* {
        for (const Action& a : aChanges)
            if (a.Id == aId) return &a;
        return nullptr;
    };
    std::vector<GameBind> out;
    for (const DefaultAction& d : kDefaults)
    {
        Slot keys[2] = {SlotOf(d.Key1, d.Mod1), SlotOf(d.Key2, d.Mod2)};
        if (const Action* c = change(d.Id))
            for (int k = 0; k < 2; k++)
                if (c->Keys[k].Device != EDevice::Unset) keys[k] = c->Keys[k];
        for (const Slot& s : keys) Add(out, d.Id, d.Name, true, s);
    }
    // Changed actions we have no default for (a mount, Stow weapons, ...): as the file says.
    for (const Action& a : aChanges)
    {
        if (FindDefault(a.Id) || IsSpectator(a.Id)) continue;
        bool tr = false;
        const std::string name = NameOf(a.Id, a.Name, tr);
        for (const Slot& s : a.Keys)
            if (s.Device != EDevice::Unset) Add(out, a.Id, name, tr, s);
    }
    return out;
}

bool GameBinds::ParseAddonBinds(const std::string& aText, const std::function<uint16_t(uint16_t)>& aScanToVk,
                                std::vector<AddonBind>& aOut, const char*& aError)
{
    aOut.clear();
    aError = nullptr;
    if (aText.size() > kMaxFileBytes) { aError = TX("The file is too big (over 1 MB)."); return false; }
    std::string text = aText;
    if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    if (NestingDepth(text) > kMaxJsonDepth) { aError = TX("The file is nested too deeply to be Nexus' keybinds."); return false; }
    const json doc = json::parse(text, nullptr, false);
    if (doc.is_discarded()) { aError = TX("The file isn't valid JSON."); return false; }
    if (!doc.is_array()) { aError = TX("The file isn't Nexus' keybinds (no [ ... ] at the top)."); return false; }
    for (const json& e : doc)
    {
        if (aOut.size() >= kMaxAddonBinds) break;
        if (!e.is_object()) continue;
        auto flag = [&](const char* aKey) {
            const auto it = e.find(aKey);
            return it != e.end() && it->is_boolean() && it->get<bool>();
        };
        const auto id   = e.find("Identifier");
        const auto code = e.find("Code");
        const auto type = e.find("Type");
        if (id == e.end() || !id->is_string() || code == e.end() || !code->is_number_unsigned()) continue;
        if (type == e.end() || !type->is_number_integer() || type->get<int64_t>() != 1) continue; // 1: keyboard
        const uint64_t c = code->get<uint64_t>();
        if (c == 0 || c > 0xFFFF) continue;
        const uint16_t vk = aScanToVk ? aScanToVk(static_cast<uint16_t>(c)) : 0;
        if (!vk) continue;
        AddonBind b;
        b.Identifier  = CleanName(id->get<std::string>());
        b.Combo.Key   = vk;
        b.Combo.Ctrl  = flag("Ctrl");
        b.Combo.Alt   = flag("Alt");
        b.Combo.Shift = flag("Shift");
        b.Passthrough = flag("Passthrough");
        aOut.push_back(std::move(b));
    }
    return true;
}

GameBinds::ESource GameBinds::Pick(int64_t aSavedTime, int64_t aNexusTime)
{
    if (aSavedTime > 0 && aSavedTime >= aNexusTime) return ESource::Saved;
    if (aNexusTime > 0) return ESource::Nexus;
    return ESource::Defaults;
}

std::vector<GameBinds::Use> GameBinds::FindGames(const Table& aTable, const Combo& aCombo)
{
    std::vector<Use> out;
    if (aCombo.Empty()) return out;
    if (aTable.Source == ESource::Defaults)
    {
        if (const char* use = GameKeys::DefaultUse(aCombo)) out.push_back({use, true});
        return out;
    }
    for (const GameBind& b : aTable.Game)
    {
        if (!(b.Combo == aCombo)) continue;
        bool seen = false;
        for (const Use& u : out) seen = seen || u.Name == b.Name;
        if (!seen) out.push_back({b.Name, b.Translated});
    }
    return out;
}

bool GameBinds::FindGame(const Table& aTable, const Combo& aCombo, std::string& aName, bool& aTranslated)
{
    const std::vector<Use> all = FindGames(aTable, aCombo);
    aName       = all.empty() ? std::string() : all[0].Name;
    aTranslated = !all.empty() && all[0].Translated;
    return !all.empty();
}

const GameBinds::AddonBind* GameBinds::FindAddon(const Table& aTable, const Combo& aCombo)
{
    if (aCombo.Empty()) return nullptr;
    for (const AddonBind& b : aTable.Addons)
        if (b.Combo == aCombo) return &b;
    return nullptr;
}

bool GameBinds::Stale(const Table& aTable, int64_t aNow)
{
    return aTable.Source == ESource::Defaults || aNow - aTable.SourceTime > kStaleSec;
}
