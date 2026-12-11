// SPDX-License-Identifier: LGPL-3.0-only
// Standalone tests for src/SendPlan.cpp: the exact step sequence the sender performs.

#include <string>
#include <vector>

#include "ChatLine.h"
#include "SendPlan.h"
#include "TestCheck.h"

using namespace SendPlan;
using MacroTree::EChannel;
using MacroTree::Line;

static Line L(EChannel c, const std::string& msg, const std::string& to = "", bool bc = false)
{
    Line l;
    l.Channel = c;
    l.Message = msg;
    l.WhisperTo = to;
    l.SquadBroadcast = bc;
    return l;
}

// Build without the steps that empty a box (KeyEnd, ClearBox): most tests look at what's typed,
// and TestClearLeftover checks those steps.
static Plan Bld(const std::vector<Line>& aLines, bool aIsCommander, const std::vector<Origin>& aOrigins = {})
{
    Plan p = SendPlan::Build(aLines, aIsCommander, aOrigins);
    std::vector<Step> kept;
    for (Step& st : p.Steps)
        if (st.Type != EStep::KeyEnd && st.Type != EStep::ClearBox) kept.push_back(std::move(st));
    p.Steps = std::move(kept);
    return p;
}

static void TestClearLeftover()
{
    // Leftover text in the box (in-game check B4): End, then Backspace in chunks, right after chat
    // opens and before anything is typed.
    Plan p = SendPlan::Build({L(EChannel::Say, "test 1")}, false);
    CHECK(p.Error.empty());
    const size_t chunks = static_cast<size_t>(kClearBackspaces / kClearChunk);
    CHECK(p.Steps.size() == 5 + 1 + chunks);
    CHECK(p.Steps[0].Type == EStep::OpenChat && p.Steps[1].Type == EStep::WaitChatOpen);
    CHECK(p.Steps[2].Type == EStep::KeyEnd);
    int keys = 0;
    for (size_t k = 0; k < chunks; k++)
    {
        const Step& st = p.Steps[3 + k];
        CHECK(st.Type == EStep::ClearBox && st.Keys == kClearChunk && st.Frames >= 1 && st.Line == 0);
        keys += st.Keys;
    }
    CHECK(keys == kClearBackspaces && keys > static_cast<int>(ChatLine::kMaxChatLength));
    CHECK(p.Steps[3 + chunks].Type == EStep::Type && p.Steps[3 + chunks].Text == "/s test 1");

    auto clears = [](const Plan& pl, size_t line) {
        size_t n = 0;
        for (const Step& st : pl.Steps) if (st.Type == EStep::KeyEnd && st.Line == line) n++;
        return n;
    };
    // Later lines in the same box: our own Enter left it empty, so no clearing.
    p = SendPlan::Build({L(EChannel::Say, "a"), L(EChannel::Party, "b"), L(EChannel::Whisper, "c", "Some Name")}, false);
    CHECK(clears(p, 0) == 1 && clears(p, 1) == 0 && clears(p, 2) == 0);
    // A whisper first: cleared before "/w ".
    p = SendPlan::Build({L(EChannel::Whisper, "c", "Some Name")}, false);
    CHECK(p.Steps[2].Type == EStep::KeyEnd && p.Steps[3 + chunks].Text == "/w ");
    // The squad broadcast box is another box: cleared the first time it opens too.
    p = SendPlan::Build({L(EChannel::Say, "a"), L(EChannel::Squad, "b", "", true), L(EChannel::Squad, "c", "", true),
                         L(EChannel::Map, "d")}, true);
    CHECK(clears(p, 0) == 1 && clears(p, 1) == 1 && clears(p, 2) == 0 && clears(p, 3) == 0);
    // Not commander: the broadcast line goes in the chat box, already cleared.
    p = SendPlan::Build({L(EChannel::Say, "a"), L(EChannel::Squad, "b", "", true)}, false);
    CHECK(clears(p, 0) == 1 && clears(p, 1) == 0);
    // An empty first line is skipped: the first sent line clears.
    p = SendPlan::Build({L(EChannel::Say, ""), L(EChannel::Say, "x")}, false);
    CHECK(clears(p, 0) == 0 && clears(p, 1) == 1);
    // Nothing to send, or refused: no steps at all.
    CHECK(SendPlan::Build({L(EChannel::Say, "")}, false).Steps.empty());
    // The preview shows only what's typed.
    const std::vector<Line> lines = {L(EChannel::Say, "test 1")};
    const std::vector<Typed> t = Describe(SendPlan::Build(lines, false), lines);
    CHECK(t.size() == 1 && t[0].Text == "/s test 1" && !t[0].Tab);
}

static std::vector<EStep> Types(const Plan& p)
{
    std::vector<EStep> t;
    for (const Step& s : p.Steps) t.push_back(s.Type);
    return t;
}

static void TestSimpleLine()
{
    Plan p = Bld({L(EChannel::Say, "hello")}, false);
    CHECK(p.Error.empty());
    CHECK(p.LinesToSend == 1);
    CHECK(Types(p) == (std::vector<EStep>{EStep::OpenChat, EStep::WaitChatOpen, EStep::Type, EStep::KeyEnter, EStep::WaitChatClosed}));
    CHECK(p.Steps[2].Text == "/s hello");

    p = Bld({L(EChannel::Current, "/wave")}, false);
    CHECK(p.Steps[2].Text == "/wave");
}

static void TestTwoLinesPause()
{
    Plan p = Bld({L(EChannel::Map, "a"), L(EChannel::Party, "b")}, false);
    CHECK(p.LinesToSend == 2);
    CHECK(p.Steps.size() == 11);
    CHECK(p.Steps[5].Type == EStep::Pause && p.Steps[5].Ms == kPauseBetweenLinesMs);
    CHECK(p.Steps[5].Frames == 0); // between lines: time only, chat is closed
    CHECK(p.Steps[8].Text == "/p b" && p.Steps[8].Line == 1);
}

static void TestWhisper()
{
    Plan p = Bld({L(EChannel::Whisper, "hi there", "Some Name")}, false);
    CHECK(p.Error.empty());
    CHECK(Types(p) == (std::vector<EStep>{EStep::OpenChat, EStep::WaitChatOpen, EStep::Type, EStep::Pause,
                                          EStep::Type, EStep::KeyTab, EStep::Pause, EStep::Type,
                                          EStep::KeyEnter, EStep::WaitChatClosed}));
    CHECK(p.Steps[2].Text == "/w ");
    // The game needs time to open the recipient box and, after Tab, to move to the message box:
    // text typed sooner is lost (in-game check C1).
    CHECK(p.Steps[3].Ms == kPauseAfterWhisperCommandMs && p.Steps[3].Ms >= 50);
    CHECK(p.Steps[3].Frames == kFramesAfterWhisperCommand && p.Steps[3].Frames >= 2);
    CHECK(p.Steps[4].Text == "Some Name");
    CHECK(p.Steps[6].Ms == kPauseAfterTabMs && p.Steps[6].Ms >= 100);
    CHECK(p.Steps[6].Frames == kFramesAfterTab && p.Steps[6].Frames >= 2);
    CHECK(p.Steps[7].Text == "hi there");
    for (const Step& s : p.Steps) CHECK(s.Line == 0);

    p = Bld({L(EChannel::Say, "ok"), L(EChannel::Whisper, "hi")}, false);
    CHECK(!p.Error.empty() && p.Steps.empty()); // nothing is sent if any line is invalid
    CHECK(p.Error.find("Line 2") == 0);
}

static void TestBroadcast()
{
    Plan p = Bld({L(EChannel::Squad, "Stack on tag", "", true)}, true);
    CHECK(p.Steps[0].Type == EStep::OpenSquadBroadcast);
    CHECK(p.Steps[2].Text == "Stack on tag");

    // Not commander: a normal squad message.
    p = Bld({L(EChannel::Squad, "Stack on tag", "", true)}, false);
    CHECK(p.Steps[0].Type == EStep::OpenChat);
    CHECK(p.Steps[2].Text == "/d Stack on tag");
}

static void TestEmptyAndTooLong()
{
    Plan p = Bld({L(EChannel::Say, ""), L(EChannel::Say, "x")}, false);
    CHECK(p.Error.empty() && p.LinesToSend == 1);
    CHECK(p.Steps[0].Type == EStep::OpenChat); // no pause before the first sent line
    CHECK(p.Steps[2].Line == 1);

    p = Bld({L(EChannel::Say, "")}, false);
    CHECK(!p.Error.empty() && p.Steps.empty());
    p = Bld({}, false);
    CHECK(!p.Error.empty());

    p = Bld({L(EChannel::Say, std::string(196, 'a'))}, false); // "/s " + 196 = 199
    CHECK(p.Error.empty());
    p = Bld({L(EChannel::Say, std::string(197, 'a'))}, false);
    CHECK(!p.Error.empty() && p.Steps.empty());
}

// SEC-035: a whisper recipient longer than any name is refused, so it's never typed.
static void TestRecipientTooLong()
{
    const size_t max = ChatLine::kMaxRecipientLength;
    Plan p = Bld({L(EChannel::Whisper, "hi", std::string(max, 'a'))}, false);
    CHECK(p.Error.empty());
    p = Bld({L(EChannel::Whisper, "hi", std::string(max + 1, 'a'))}, false);
    CHECK(!p.Error.empty() && p.Steps.empty());
    // Counted in UTF-16 units, like chat: an emoji is two.
    std::string emoji;
    for (size_t i = 0; i < max / 2 + 1; i++) emoji += "\xF0\x9F\x98\x80";
    p = Bld({L(EChannel::Whisper, "hi", emoji)}, false);
    CHECK(!p.Error.empty() && p.Steps.empty());
    // Megabytes from a file: refused, and nothing is planned.
    p = Bld({L(EChannel::Say, "ok"), L(EChannel::Whisper, "hi", "Bob" + std::string(1 << 20, ' '))}, false);
    CHECK(!p.Error.empty() && p.Steps.empty() && p.Error.find("Line 2") == 0);
    // The recipient of a line that isn't a whisper is never typed, so it isn't checked.
    p = Bld({L(EChannel::Say, "hi", std::string(max + 1, 'a'))}, false);
    CHECK(p.Error.empty());
}

// SEC-013: only our own Enter and Tab may reach the chat box.
static void TestControlCharacters()
{
    const char* bad[] = {"a\tb", "a\rb", "a\nb", "a\x08" "b", "\x1B" "a", "a\x7F", "a\xC2\x85" "b", "a\xC2\x9F"};
    for (const char* msg : bad)
    {
        Plan p = Bld({L(EChannel::Say, "ok"), L(EChannel::Current, msg)}, false);
        CHECK(!p.Error.empty() && p.Steps.empty());
        CHECK(p.Error.find("Line 2") == 0);
        p = Bld({L(EChannel::Squad, msg, "", true)}, true); // the broadcast box too
        CHECK(!p.Error.empty() && p.Steps.empty());
    }
    // A whisper's recipient is typed too; one left on a non-whisper line isn't.
    CHECK(!Bld({L(EChannel::Whisper, "hi", "Some\tName")}, false).Error.empty());
    CHECK(Bld({L(EChannel::Say, "hi", "Some\tName")}, false).Error.empty());
    // Accents, a no-break space (0xC2 0xA0) and other UTF-8 text are fine.
    Plan p = Bld({L(EChannel::Say, "caf\xC3\xA9 \xC2\xA0 \xE2\x82\xAC")}, false);
    CHECK(p.Error.empty() && p.Steps[2].Text == "/s caf\xC3\xA9 \xC2\xA0 \xE2\x82\xAC");
}

// The mask for a text whose bytes from aFrom on came from a placeholder value.
static std::vector<bool> V(const std::string& aText, size_t aFrom)
{
    std::vector<bool> m(aText.size(), false);
    for (size_t k = aFrom; k < aText.size(); k++) m[k] = true;
    return m;
}

static Origin O(std::vector<bool> aMessage, std::vector<bool> aTo = {})
{
    Origin o;
    o.Message   = std::move(aMessage);
    o.WhisperTo = std::move(aTo);
    return o;
}

// SEC-013: a "/" chat reads as a command must be one the user wrote.
static void TestPlaceholderCommand()
{
    auto refused = [](const Plan& p) { return !p.Error.empty() && p.Steps.empty(); };
    auto line1 = [&](EChannel c, const std::string& msg, size_t from, bool commander = false, bool bc = false) {
        return Bld({L(c, msg, "", bc)}, commander, {O(V(msg, from))});
    };

    // A whole value at the start, on any channel (the game reads commands as the text arrives, so
    // even after our own "/s " a "/" may begin one).
    CHECK(refused(line1(EChannel::Current, "/g hello", 0)));
    CHECK(line1(EChannel::Current, "/g hello", 0).Error.find("Line 1") == 0);
    CHECK(refused(line1(EChannel::Say, "/g hello", 0)));
    CHECK(refused(line1(EChannel::Guild, "/w Victim", 0)));
    CHECK(refused(line1(EChannel::Guild3, "/g hello", 0)));
    CHECK(refused(line1(EChannel::Squad, "/g hello", 0, true, true)));  // the broadcast box
    CHECK(refused(line1(EChannel::Squad, "/g hello", 0, false, true))); // not commander: "/d /g hello"

    // The gap the declined draft left: after a channel command the user wrote, the box is empty
    // again, so a value's "/" right after it starts another command.
    CHECK(refused(line1(EChannel::Current, "/g /w Victim", 3)));
    CHECK(refused(line1(EChannel::Current, "/g  \xC2\xA0/w Victim", 3)));  // after more spaces of any kind
    CHECK(refused(line1(EChannel::Current, "/g /wave /w Victim", 9)));    // after two of the user's commands
    CHECK(refused(line1(EChannel::Current, "/g /w Victim", 2)));           // the value adds the space too
    CHECK(refused(line1(EChannel::Current, "/wave /g hi", 1)));            // the user's "/", the value's word and "/g"
    CHECK(refused(line1(EChannel::Say, "/g hi", 0)));                      // after our own "/s "

    // Any kind of space first.
    CHECK(refused(line1(EChannel::Current, "   /g hello", 0)));
    CHECK(refused(line1(EChannel::Current, "\xC2\xA0/g hello", 0)));                   // U+00A0
    CHECK(refused(line1(EChannel::Say, "\xE3\x80\x80/g hello", 0)));                   // U+3000
    CHECK(refused(line1(EChannel::Map, "\xE2\x80\x8B \xEF\xBB\xBF/g hello", 0)));      // U+200B, U+FEFF
    CHECK(refused(line1(EChannel::Current, "\xE1\x9A\x80\xE2\x80\xAF\xE2\x81\x9F/g", 0))); // U+1680, U+202F, U+205F

    // Whispers: the recipient box (after our "/w ") and the message box (after Tab) both start fresh.
    Plan p = Bld({L(EChannel::Whisper, "hello", "/g")}, false, {O(V("hello", 5), V("/g", 0))});
    CHECK(refused(p));
    p = Bld({L(EChannel::Whisper, "/g hello", "Some Name")}, false, {O(V("/g hello", 0), V("Some Name", 9))});
    CHECK(refused(p));
    p = Bld({L(EChannel::Whisper, "hello", "Some Name")}, false, {O(V("hello", 0), V("Some Name", 0))});
    CHECK(p.Error.empty()); // values without "/" are fine

    // Allowed: the user's own commands, values after them that don't start with "/", and a "/"
    // later in the text.
    CHECK(line1(EChannel::Current, "/wave", 5).Error.empty());              // no value at all
    CHECK(line1(EChannel::Current, "/wave", 1).Error.empty());              // "/{map}": the user's "/"
    CHECK(line1(EChannel::Current, " /wave", 6).Error.empty());
    CHECK(line1(EChannel::Current, "/g 09:05", 3).Error.empty());           // "/g {time}"
    CHECK(line1(EChannel::Current, "/g /wave", 8).Error.empty());           // two of the user's commands
    p = line1(EChannel::Say, "/shrug 09:05", 7);
    CHECK(p.Error.empty() && p.Steps[2].Text == "/s /shrug 09:05");
    CHECK(line1(EChannel::Current, "at 09:05 /g", 3).Error.empty());        // "at {time} {map}"
    CHECK(line1(EChannel::Current, "/g hi /w x", 6).Error.empty());         // after the message started
    CHECK(line1(EChannel::Current, "/g hi /w x", 3).Error.empty());
    CHECK(line1(EChannel::Current, "  ", 0).Error.empty());                 // no "/" at all
    p = Bld({L(EChannel::Say, "hi", "/g")}, false, {O(V("hi", 2), V("/g", 0))});
    CHECK(p.Error.empty()); // a recipient on a non-whisper line isn't typed

    // Every line is checked, and nothing is sent if one fails.
    p = Bld({L(EChannel::Say, "ok"), L(EChannel::Current, "/g hello")}, false, {O(V("ok", 2)), O(V("/g hello", 0))});
    CHECK(refused(p) && p.Error.find("Line 2") == 0);
    // The origins must match the lines.
    CHECK(refused(Bld({L(EChannel::Say, "a"), L(EChannel::Say, "b")}, false, {O(V("a", 1))})));
}

static Placeholders::Context PreviewCtx()
{
    Placeholders::Context c;
    c.Year = 2026; c.Month = 11; c.Day = 23; c.Hour = 9; c.Minute = 5;
    c.Random = [](long long aMin, long long) { return aMin; };
    c.MapName = [](std::string& aName, std::string&) { aName = "Lion's Arch"; return true; };
    return c;
}

static void TestPrepare()
{
    // Placeholders are filled in, then the plan is built from what's really typed.
    Plan p = Prepare({L(EChannel::Map, "LF1M at {map}"), L(EChannel::Whisper, "roll {random 3 9}", "Some Name")}, false, PreviewCtx());
    CHECK(p.Error.empty() && p.LinesToSend == 2);
    std::vector<Typed> t = Describe(p, {L(EChannel::Map, "x"), L(EChannel::Whisper, "y", "z")});
    CHECK(t.size() == 2);
    CHECK(t[0].Line == 0 && t[0].Channel == EChannel::Map && t[0].Text == "/m LF1M at Lion's Arch" && !t[0].Tab && t[0].AfterTab.empty());
    CHECK(t[1].Line == 1 && t[1].Channel == EChannel::Whisper && t[1].Text == "/w Some Name" && t[1].Tab && t[1].AfterTab == "roll 3");

    // A placeholder that can't be filled in: nothing to show, and the error names the line.
    Placeholders::Context bad = PreviewCtx();
    bad.MapName = [](std::string&, std::string& aErr) { aErr = "not yet."; return false; };
    p = Prepare({L(EChannel::Say, "ok"), L(EChannel::Say, "at {map}")}, false, bad);
    CHECK(p.Steps.empty() && p.Error.find("Line 2: ") == 0);
    CHECK(Describe(p, {}).empty());

    // A value that would start a command is refused, the same as on a real send (SEC-013).
    Placeholders::Context slash = PreviewCtx();
    slash.MapName = [](std::string& aName, std::string&) { aName = "/g hi"; return true; };
    p = Prepare({L(EChannel::Current, "{map}")}, false, slash);
    CHECK(!p.Error.empty() && p.Steps.empty());

    // Too long once filled in.
    Placeholders::Context longName = PreviewCtx();
    longName.MapName = [](std::string& aName, std::string&) { aName = std::string(200, 'a'); return true; };
    p = Prepare({L(EChannel::Say, "at {map}")}, false, longName);
    CHECK(p.Error.find("Line 1: ") == 0);

    // Stopping.
    p = Prepare({L(EChannel::Say, "hi")}, false, PreviewCtx(), [] { return true; });
    CHECK(!p.Error.empty() && p.Steps.empty());

    // Squad broadcast (as commander), empty lines skipped, and no placeholders at all.
    const std::vector<Line> lines{L(EChannel::Squad, "stack", "", true), L(EChannel::Say, ""), L(EChannel::Current, "/wave")};
    p = Prepare(lines, true, PreviewCtx());
    t = Describe(p, lines);
    CHECK(t.size() == 2);
    CHECK(t[0].Broadcast && t[0].Channel == EChannel::Squad && t[0].Text == "stack");
    CHECK(t[1].Line == 2 && !t[1].Broadcast && t[1].Text == "/wave");
    // Not commander: the same line goes to squad chat.
    t = Describe(Prepare(lines, false, PreviewCtx()), lines);
    CHECK(!t.empty() && !t[0].Broadcast && t[0].Text == "/d stack");
}

void RunSendPlanTests()
{
    TestClearLeftover();
    TestSimpleLine();
    TestTwoLinesPause();
    TestWhisper();
    TestBroadcast();
    TestEmptyAndTooLong();
    TestRecipientTooLong();
    TestControlCharacters();
    TestPlaceholderCommand();
    TestPrepare();
}
