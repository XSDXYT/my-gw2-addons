// SPDX-License-Identifier: LGPL-3.0-only
// Tests for PerfSample (the frame recorder's sample library).

#include "PerfSample.h"
#include "ChatLine.h"
#include "Exchange.h"
#include "Hotkey.h"
#include "Placeholders.h"
#include "TestCheck.h"

#include <algorithm>
#include <functional>
#include <set>
#include <string>

#include <nlohmann/json.hpp>

using namespace MacroTree;

namespace
{
    void Walk(const Node& aNode, const std::function<void(const Node&)>& aFn)
    {
        aFn(aNode);
        for (const auto& c : aNode.Children) Walk(*c, aFn);
    }
}

// Its size: what MacroCount/FolderCount say, big, and still under the import limit.
static void TestSize()
{
    Tree t;
    Node* s = PerfSample::Add(t);
    CHECK(s != nullptr && s->IsFolder() && s->Parent == &t.Root() && s->Name == PerfSample::kFolderName);
    size_t folders = 0, macros = 0;
    Tree::CountDescendants(*s, &folders, &macros);
    CHECK(macros == PerfSample::MacroCount());
    CHECK(folders + 1 == PerfSample::FolderCount()); // + the sample folder itself
    CHECK(macros >= 1000);
    CHECK(folders + macros + 1 <= Exchange::kMaxImportItems);
}

// Every folder level down to the limit, and nothing deeper.
static void TestDepth()
{
    Tree t;
    Node* s = PerfSample::Add(t);
    int deepest = 0;
    Walk(*s, [&](const Node& n) {
        if (n.IsFolder()) deepest = std::max(deepest, Tree::FolderLevel(n));
    });
    CHECK(deepest == kMaxFolderDepth);
}

// Every line can be sent and never reaches public chat: Party, a whisper to the made-up name, or
// Squad without the broadcast. Within the length limit, no removed placeholder.
static void TestLines()
{
    Tree t;
    Node* s = PerfSample::Add(t);
    size_t party = 0, whisper = 0, squad = 0, long20 = 0, longLines = 0, notes = 0, placeholders = 0;
    Walk(*s, [&](const Node& n) {
        if (!n.IsMacro()) return;
        CHECK(!n.Lines.empty() && n.Lines.size() <= kMaxLines);
        CHECK(n.Note.empty() || Tree::CleanNote(n.Note) == n.Note);
        if (n.Lines.size() == 20) ++long20;
        if (!n.Note.empty()) ++notes;
        for (const Line& l : n.Lines)
        {
            CHECK(!l.Message.empty());
            CHECK(ChatLine::Utf16Length(ChatLine::TypedText(l)) <= ChatLine::kMaxChatLength);
            CHECK(!Placeholders::UsesRemoved(l.Message));
            if (ChatLine::Utf16Length(l.Message) >= 180)
            {
                ++longLines;
                CHECK(l.Message.find('{') == std::string::npos); // filled in, it could go over
            }
            if (l.Message.find('{') != std::string::npos) ++placeholders;
            switch (l.Channel)
            {
            case EChannel::Party: ++party; break;
            case EChannel::Whisper:
                ++whisper;
                CHECK(l.WhisperTo == PerfSample::kWhisperTo);
                break;
            case EChannel::Squad:
                ++squad;
                CHECK(!l.SquadBroadcast);
                break;
            default: CHECK(false); break;
            }
        }
    });
    CHECK(party > 0 && whisper > 0 && squad > 0);
    CHECK(long20 > 0 && longLines > 0 && notes > 0 && placeholders > 0);
}

// The hotkeys: unique, all three modifiers, none refused, no favourites (the quick menu has
// room for 10 only).
static void TestHotkeysAndFilters()
{
    Tree t;
    Node* s = PerfSample::Add(t);
    std::set<std::string> keys;
    size_t hotkeys = 0, modeFilters = 0, mapFilters = 0;
    Walk(*s, [&](const Node& n) {
        CHECK(!n.Favourite);
        if (n.GameModes != GM_All) ++modeFilters;
        if (!n.MapIds.empty()) ++mapFilters;
        CHECK(n.MapIds.size() <= kMaxMapIds);
        if (!n.IsMacro() || n.Hotkey.Empty()) return;
        ++hotkeys;
        CHECK(n.Hotkey.Ctrl && n.Hotkey.Alt && n.Hotkey.Shift);
        CHECK(Hotkey::Refusal(n.Hotkey).empty() && Hotkey::Fires(n.Hotkey));
        keys.insert(Hotkey::ToString(n.Hotkey));
    });
    CHECK(hotkeys == 22 && keys.size() == hotkeys);
    CHECK(modeFilters > 0 && mapFilters > 0);

    // The first one (Area 01) has no filter of its own: it works on every map.
    const Node* first = nullptr;
    Walk(*s, [&](const Node& n) {
        if (!first && n.IsMacro() && !n.Hotkey.Empty()) first = &n;
    });
    CHECK(first && Hotkey::ToString(first->Hotkey) == Hotkey::ToString(Hotkey::FromString("Ctrl+Alt+Shift+F1")));
    CHECK(first && first->GameModes == GM_All && first->MapIds.empty());
    for (const Node* p = first ? first->Parent : nullptr; p; p = p->Parent)
        CHECK(p->GameModes == GM_All && p->MapIds.empty());
}

// The player's own hotkeys are never taken: a shared key would send neither macro.
static void TestHotkeysLeftFree()
{
    Tree t;
    Node* mine = t.AddMacro(nullptr, "Mine").Target;
    CHECK(mine != nullptr);
    if (!mine) return;
    mine->Hotkey = Hotkey::FromString("Ctrl+Alt+Shift+F1");
    mine->Lines.push_back(Line{});
    CHECK(PerfSample::Add(t) != nullptr);
    CHECK(t.MacrosWithHotkey(mine->Hotkey).size() == 1);
    size_t hotkeys = 0;
    Walk(*PerfSample::Find(t), [&](const Node& n) {
        if (n.IsMacro() && !n.Hotkey.Empty()) ++hotkeys;
    });
    CHECK(hotkeys == 21);
}

// Found by name; a second Add adds nothing; it survives a save and load unchanged.
static void TestFindAndAgain()
{
    Tree t;
    CHECK(PerfSample::Find(t) == nullptr);
    Node* s = PerfSample::Add(t);
    CHECK(s && PerfSample::Find(t) == s);
    CHECK(PerfSample::Add(t) == nullptr);
    CHECK(t.Root().Children.size() == 1);

    Tree u;
    std::vector<std::string> w;
    CHECK(u.FromJson(t.ToJson(), &w) && w.empty() && u.ToJson() == t.ToJson());
    CHECK(PerfSample::Find(u) != nullptr);
}

void RunPerfSampleTests()
{
    TestSize();
    TestDepth();
    TestLines();
    TestHotkeysAndFilters();
    TestHotkeysLeftFree();
    TestFindAndAgain();
}
