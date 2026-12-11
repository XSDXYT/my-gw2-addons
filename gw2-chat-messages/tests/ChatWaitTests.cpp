// SPDX-License-Identifier: LGPL-3.0-only
// Tests for ChatWait (holding a macro until the player has finished typing in chat).

#include <string>

#include <nlohmann/json.hpp>

#include "ChatWait.h"
#include "TestCheck.h"

using namespace ChatWait;

namespace
{
    Facts Typing(uint32_t aMap = 15)
    {
        Facts f;
        f.ChatOpen    = true;
        f.GameFocused = true;
        f.InGameplay  = true;
        f.MapId       = aMap;
        return f;
    }

    Facts Free(uint32_t aMap = 15)
    {
        Facts f = Typing(aMap);
        f.ChatOpen = false;
        return f;
    }
}

static void TestHoldOneAtATime()
{
    Waiter w;
    CHECK(!w.Waiting());
    CHECK(w.Tick(Free(), 2, 0.0).Action == EAction::Idle);
    CHECK(!w.Hold(0, ESource::Library, 15, 0.0)); // no macro id
    CHECK(w.Hold(7, ESource::QuickMenu, 15, 10.0));
    CHECK(w.Waiting() && w.MacroId() == 7);
    CHECK(!w.Hold(8, ESource::Library, 15, 10.5)); // one at a time
    CHECK(!w.Hold(7, ESource::Library, 15, 10.5));
    CHECK(w.MacroId() == 7);
}

static void TestSendsAfterDelayOnceChatCloses()
{
    Waiter w;
    w.Hold(7, ESource::QuickMenu, 15, 10.0);
    Result r = w.Tick(Typing(), 2, 11.0);
    CHECK(r.Action == EAction::Wait && !r.Counting);
    r = w.Tick(Typing(), 2, 20.0);
    CHECK(r.Action == EAction::Wait && !r.Counting);
    // Chat closes at 20.5: the delay (2 s) starts then, not at the start.
    r = w.Tick(Free(), 2, 20.5);
    CHECK(r.Action == EAction::Wait && r.Counting && r.SecondsLeft > 1.99 && r.SecondsLeft <= 2.0);
    r = w.Tick(Free(), 2, 22.0);
    CHECK(r.Action == EAction::Wait && r.Counting && r.SecondsLeft > 0.49 && r.SecondsLeft < 0.51);
    r = w.Tick(Free(), 2, 22.5);
    CHECK(r.Action == EAction::Send && r.MacroId == 7 && r.Source == ESource::QuickMenu);
    CHECK(r.WaitedSec > 12.49 && r.WaitedSec < 12.51);
    CHECK(!w.Waiting());
    CHECK(w.Tick(Free(), 2, 23.0).Action == EAction::Idle);
}

static void TestDelayIsClamped()
{
    Waiter w;
    w.Hold(1, ESource::Library, 15, 0.0);
    CHECK(w.Tick(Free(), 0, 1.0).Action == EAction::Wait); // 0 -> 2 s
    CHECK(w.Tick(Free(), 0, 2.9).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 0, 3.0).Action == EAction::Send);
    w.Hold(1, ESource::Library, 15, 0.0);
    CHECK(w.Tick(Free(), 99, 1.0).Action == EAction::Wait); // 99 -> 10 s
    CHECK(w.Tick(Free(), 99, 10.9).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 99, 11.0).Action == EAction::Send);
    CHECK(ClampDelay(1) == kMinDelaySec && ClampDelay(11) == kMaxDelaySec && ClampDelay(5) == 5);
}

static void TestDelayStartsOver()
{
    // Chat reopened, the game in the background, a loading screen: each restarts the delay.
    Waiter w;
    w.Hold(1, ESource::Library, 15, 0.0);
    CHECK(w.Tick(Free(), 3, 1.0).Counting);
    CHECK(!w.Tick(Typing(), 3, 3.0).Counting); // chat opened again during the delay
    CHECK(w.Tick(Free(), 3, 4.0).Counting);    // closed: 3 s from now
    Facts away = Free();
    away.GameFocused = false;
    CHECK(w.Tick(away, 3, 6.5).Action == EAction::Wait);
    Result r = w.Tick(Free(), 3, 7.0); // back: a full delay again
    CHECK(r.Counting && r.SecondsLeft > 2.99);
    Facts loading = Free();
    loading.InGameplay = false;
    CHECK(!w.Tick(loading, 3, 9.0).Counting);
    CHECK(w.Tick(Free(), 3, 9.5).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 3, 12.4).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 3, 12.5).Action == EAction::Send);
}

static void TestGiveUpAfter60s()
{
    Waiter w;
    w.Hold(1, ESource::Library, 15, 100.0);
    CHECK(w.Tick(Typing(), 2, 159.9).Action == EAction::Wait);
    Result r = w.Tick(Typing(), 2, 160.0);
    CHECK(r.Action == EAction::Drop && r.Why == EDrop::TimedOut && r.MacroId == 1);
    CHECK(!w.Waiting());

    // Away (not typing) counts too.
    w.Hold(2, ESource::Library, 15, 0.0);
    Facts away = Free();
    away.GameFocused = false;
    CHECK(w.Tick(away, 2, 61.0).Why == EDrop::TimedOut);

    // A delay already running when the 60 s pass still finishes.
    w.Hold(3, ESource::Library, 15, 0.0);
    CHECK(w.Tick(Typing(), 10, 55.0).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 10, 58.0).Counting);
    CHECK(w.Tick(Free(), 10, 61.0).Action == EAction::Wait);
    CHECK(w.Tick(Free(), 10, 68.0).Action == EAction::Send);
}

static void TestMapChangeDrops()
{
    Waiter w;
    w.Hold(1, ESource::Library, 15, 0.0);
    CHECK(w.Tick(Typing(15), 2, 1.0).Action == EAction::Wait);
    CHECK(w.Tick(Typing(0), 2, 2.0).Action == EAction::Wait); // unknown map: not a change
    Result r = w.Tick(Typing(50), 2, 3.0);
    CHECK(r.Action == EAction::Drop && r.Why == EDrop::MapChanged);

    // Held with no map known: the first real map counts as the start's.
    w.Hold(2, ESource::Library, 0, 0.0);
    CHECK(w.Tick(Typing(0), 2, 1.0).Action == EAction::Wait);
    CHECK(w.Tick(Typing(20), 2, 2.0).Action == EAction::Wait);
    CHECK(w.Tick(Typing(21), 2, 3.0).Why == EDrop::MapChanged);
}

static void TestMacroGoneAndDrop()
{
    Waiter w;
    w.Hold(1, ESource::Library, 15, 0.0);
    Facts gone = Typing();
    gone.MacroExists = false;
    Result r = w.Tick(gone, 2, 1.0);
    CHECK(r.Action == EAction::Drop && r.Why == EDrop::MacroGone && !w.Waiting());

    CHECK(w.Drop(EDrop::Cancelled, 2.0).Action == EAction::Idle); // nothing waits
    w.Hold(2, ESource::QuickMenu, 15, 5.0);
    r = w.Drop(EDrop::Cancelled, 9.0);
    CHECK(r.Action == EAction::Drop && r.Why == EDrop::Cancelled && r.MacroId == 2 && r.WaitedSec > 3.99);
    CHECK(!w.Waiting());
    CHECK(w.Hold(3, ESource::Library, 15, 10.0)); // free again
}

static void TestReasons()
{
    CHECK(std::string(DropDetail(EDrop::None)).empty() && std::string(DropAlert(EDrop::None)).empty());
    for (EDrop d : {EDrop::Cancelled, EDrop::MapChanged, EDrop::TimedOut, EDrop::MacroGone, EDrop::SettingOff})
    {
        CHECK(!std::string(DropDetail(d)).empty());
        const std::string alert = DropAlert(d);
        CHECK(alert.find("%s") == 0 && alert.find('%', 1) == std::string::npos); // the name, once
    }
}

static void TestSettings()
{
    using nlohmann::json;
    CHECK(!OnFromSettings(json::object()));
    CHECK(!OnFromSettings(json::array()));
    CHECK(!OnFromSettings(json{{kSetting, "true"}}));
    CHECK(OnFromSettings(json{{kSetting, true}}));
    CHECK(DelayFromSettings(json::object()) == kDefaultDelaySec);
    CHECK(DelayFromSettings(json{{kDelaySetting, 7}}) == 7);
    CHECK(DelayFromSettings(json{{kDelaySetting, 1}}) == kMinDelaySec);
    CHECK(DelayFromSettings(json{{kDelaySetting, 99999999999LL}}) == kMaxDelaySec);
    CHECK(DelayFromSettings(json{{kDelaySetting, -3}}) == kMinDelaySec);
    CHECK(DelayFromSettings(json{{kDelaySetting, 4.5}}) == kDefaultDelaySec);
    CHECK(DelayFromSettings(json{{kDelaySetting, "5"}}) == kDefaultDelaySec);
    CHECK(DelayFromSettings(json(nullptr)) == kDefaultDelaySec);
}

void RunChatWaitTests()
{
    TestHoldOneAtATime();
    TestSendsAfterDelayOnceChatCloses();
    TestDelayIsClamped();
    TestDelayStartsOver();
    TestGiveUpAfter60s();
    TestMapChangeDrops();
    TestMacroGoneAndDrop();
    TestReasons();
    TestSettings();
}
