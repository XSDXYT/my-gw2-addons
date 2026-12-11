// SPDX-License-Identifier: LGPL-3.0-only
// Tests for RandomLine ("Send one line at random": which line a send picks).

#include "RandomLine.h"
#include "TestCheck.h"

#include <random>

using namespace RandomLine;
using MacroTree::EChannel;
using MacroTree::Line;

namespace
{
    Line L(const char* aMessage, EChannel aChannel = EChannel::Say)
    {
        Line l;
        l.Channel = aChannel;
        l.Message = aMessage;
        return l;
    }
}

static void TestChoices()
{
    CHECK(Choices({}) == 0);
    CHECK(Choices({L(""), L("")}) == 0);
    CHECK(Choices({L("a"), L(""), L("b")}) == 2);
}

static void TestPickRules()
{
    const auto first = [](size_t) { return size_t(0); };
    const auto last  = [](size_t n) { return n - 1; };
    // Nothing with text: nothing to send.
    CHECK(Pick({}, kNone, first) == kNone);
    CHECK(Pick({L(""), L("")}, kNone, first) == kNone);
    // Empty lines are never picked.
    CHECK(Pick({L(""), L("a"), L("")}, kNone, first) == 1);
    CHECK(Pick({L(""), L("a"), L(""), L("b")}, kNone, last) == 3);
    // Never the same line twice in a row...
    CHECK(Pick({L("a"), L("b"), L("c")}, 0, first) == 1);
    CHECK(Pick({L("a"), L("b"), L("c")}, 2, last) == 1);
    // ...so two lines take turns.
    std::vector<Line> two = {L("a"), L("b")};
    size_t at = kNone;
    for (int i = 0; i < 6; i++)
    {
        const size_t p = Pick(two, at, first);
        CHECK(p != at && p < 2);
        at = p;
    }
    // One line with text: sent every time, even right after itself.
    CHECK(Pick({L("only"), L("")}, 0, first) == 0);
    CHECK(Pick({L(""), L("only")}, 1, last) == 1);
    // A last pick that's gone (the lines were edited) is simply ignored.
    CHECK(Pick({L("a")}, 7, first) == 0);
    CHECK(Pick({L("a"), L("b")}, 7, last) == 1);
    // A bad roll can't go past the end.
    CHECK(Pick({L("a"), L("b"), L("c")}, kNone, [](size_t) { return size_t(99); }) == 2);
    // No roll: the first one it can pick.
    CHECK(Pick({L("a"), L("b")}, 0, nullptr) == 1);
}

static void TestPickSpread()
{
    // With a real random source every line comes up, none twice in a row, roughly evenly.
    std::mt19937 rng(12345); // NOLINT(bugprone-random-generator-seed): a fixed seed, so the test always runs the same
    const auto roll = [&rng](size_t n) { return std::uniform_int_distribution<size_t>(0, n - 1)(rng); };
    const std::vector<Line> lines = {L("a"), L(""), L("b"), L("c"), L("d")};
    size_t count[5] = {}, at = kNone;
    for (int i = 0; i < 4000; i++)
    {
        const size_t p = Pick(lines, at, roll);
        CHECK(p != at && p < lines.size() && p != 1);
        count[p]++;
        at = p;
    }
    CHECK(count[1] == 0);
    for (size_t i : {0u, 2u, 3u, 4u}) CHECK(count[i] > 800 && count[i] < 1200);
}

static void TestOnly()
{
    std::vector<Line> lines = {L("a"), L("b", EChannel::Party), L("c", EChannel::Whisper)};
    lines[2].WhisperTo = "Someone.1234";
    const std::vector<Line> one = Only(lines, 1);
    CHECK(one.size() == 3);
    CHECK(one[0].Message.empty() && one[2].Message.empty());
    CHECK(one[1].Message == "b" && one[1].Channel == EChannel::Party);
    CHECK(one[2].Channel == EChannel::Whisper && one[2].WhisperTo.empty()); // not filled in for nothing
    CHECK(Only(lines, 2)[2].WhisperTo == "Someone.1234");                   // the picked whisper keeps it
    CHECK(Only(lines, kNone).size() == 3 && Choices(Only(lines, kNone)) == 0);
}

void RunRandomLineTests()
{
    TestChoices();
    TestPickRules();
    TestPickSpread();
    TestOnly();
}
