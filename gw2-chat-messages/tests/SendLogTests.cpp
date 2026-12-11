// SPDX-License-Identifier: LGPL-3.0-only
// Tests for SendLog (the send log's entries and text, and the channel summary after a macro's name).

#include <string>
#include <vector>

#include "MacroTree.h"
#include "SendLog.h"
#include "TestCheck.h"

using namespace SendLog;
using MacroTree::EChannel;
using MacroTree::Line;

namespace
{
    Entry Make(uint64_t aMacro, EResult aResult, const std::string& aDetail = {}, EFrom aFrom = EFrom::Hotkey)
    {
        Entry e;
        e.Time    = "12:00:00";
        e.MacroId = aMacro;
        e.Macro   = "M" + std::to_string(aMacro);
        e.From    = aFrom;
        e.Result  = aResult;
        e.Detail  = aDetail;
        return e;
    }

    Line L(EChannel aChannel, const std::string& aWhisper = {}, bool aBroadcast = false)
    {
        Line l;
        l.Channel        = aChannel;
        l.Message        = "secret text";
        l.WhisperTo      = aWhisper;
        l.SquadBroadcast = aBroadcast;
        return l;
    }

    void TestAddAndCap()
    {
        Log log;
        CHECK(log.Entries().empty());
        const uint64_t g0 = log.Gen();
        const uint64_t a = log.Add(Make(1, EResult::Sending));
        const uint64_t b = log.Add(Make(2, EResult::Sending));
        CHECK(a != b);
        CHECK(log.Gen() != g0);
        CHECK(log.Entries().size() == 2);
        CHECK(log.Entries().front().MacroId == 1); // oldest first
        for (uint64_t i = 0; i < kMaxEntries + 10; i++) log.Add(Make(100 + i, EResult::Refused, "no"));
        CHECK(log.Entries().size() == kMaxEntries);
        CHECK(log.Entries().back().MacroId == 100 + kMaxEntries + 9);
        CHECK(log.Entries().front().MacroId == 110); // the oldest were dropped
        log.Clear();
        CHECK(log.Entries().empty());
    }

    void TestFinish()
    {
        Log log;
        log.Add(Make(1, EResult::Sending));
        log.Add(Make(2, EResult::Refused, "Already sending a macro."));
        CHECK(log.Finish(1, EResult::Sent, "Sent 2 lines."));
        CHECK(log.Entries().front().Result == EResult::Sent);
        CHECK(log.Entries().front().Detail == "Sent 2 lines.");
        CHECK(!log.Finish(1, EResult::Failed, "x")); // nothing left sending for it
        CHECK(!log.Finish(2, EResult::Sent, "x"));   // a refused one never takes a result
        // The newest sending entry of that macro takes it.
        log.Add(Make(3, EResult::Sending));
        log.Add(Make(3, EResult::Sending));
        CHECK(log.Finish(3, EResult::Failed, "Line 1: chat didn't open."));
        CHECK(log.Entries().back().Result == EResult::Failed);
        CHECK(log.Entries()[log.Entries().size() - 2].Result == EResult::Sending);
        // Cleared while sending: the end finds nothing, and nothing breaks.
        log.Clear();
        CHECK(!log.Finish(3, EResult::Sent, "x"));
    }

    void TestIgnoredRepeats()
    {
        Log log;
        Entry e = Make(5, EResult::Ignored, "Another macro was still sending.");
        log.Add(e);
        e.Time = "12:00:05";
        const uint64_t id = log.Add(e);
        log.Add(e);
        CHECK(log.Entries().size() == 1);
        CHECK(log.Entries().back().Count == 3);
        CHECK(log.Entries().back().Time == "12:00:05");
        CHECK(log.Entries().back().Id == id);
        // A different reason, macro or start is a new entry.
        log.Add(Make(5, EResult::Ignored, "Cooldown, wait 3 s."));
        log.Add(Make(6, EResult::Ignored, "Cooldown, wait 3 s."));
        log.Add(Make(6, EResult::Ignored, "Cooldown, wait 3 s.", EFrom::QuickMenu));
        CHECK(log.Entries().size() == 4);
        // Refused entries are never merged.
        log.Add(Make(7, EResult::Refused, "no"));
        log.Add(Make(7, EResult::Refused, "no"));
        CHECK(log.Entries().size() == 6);
    }

    void TestToText()
    {
        Log log;
        Entry a = Make(1, EResult::Sending);
        a.Macro    = "Pull";
        a.Hotkey   = "Ctrl+1";
        a.Channels = "Squad broadcast";
        log.Add(a);
        log.Finish(1, EResult::Sent, "Sent 1 line.");
        Entry b = Make(2, EResult::Ignored, "Another macro was still sending.", EFrom::Hotkey);
        b.Macro = "Ready";
        log.Add(b);
        log.Add(b);
        const std::string t = ToText(log);
        CHECK(t.find("12:00:00  Ignored x2  \"Ready\" (Hotkey): Another macro was still sending.\r\n") == 0); // newest first
        CHECK(t.find("12:00:00  Sent  \"Pull\" (Hotkey Ctrl+1, Squad broadcast): Sent 1 line.\r\n") != std::string::npos);
        CHECK(t.find("secret") == std::string::npos);
        CHECK(ToText(log, 1).find("Pull") == std::string::npos); // at most aMax entries
        CHECK(ToText(Log()).empty());
        Entry c = Make(3, EResult::Refused, "No.", EFrom::Library);
        Log l2;
        l2.Add(c);
        CHECK(ToText(l2) == "12:00:00  Refused  \"M3\" (Send now): No.\r\n");
    }

    void TestChannelSummary()
    {
        CHECK(ChannelSummary({}, true).empty());
        CHECK(ChannelSummary({L(EChannel::Squad)}, true) == "Squad");
        CHECK(ChannelSummary({L(EChannel::Party), L(EChannel::Say), L(EChannel::Party)}, true) == "Party + Say");
        CHECK(ChannelSummary({L(EChannel::Squad, {}, true)}, true) == "Squad broadcast");
        CHECK(ChannelSummary({L(EChannel::Squad, {}, true), L(EChannel::Squad)}, true) == "Squad broadcast + Squad");
        CHECK(ChannelSummary({L(EChannel::Whisper, "Some Name")}, true) == "W: Some Name");
        CHECK(ChannelSummary({L(EChannel::Whisper, "Some Name")}, false) == "Whisper"); // the log leaves names out
        CHECK(ChannelSummary({L(EChannel::Whisper, "A"), L(EChannel::Whisper, "B")}, true) == "W: A + W: B");
        CHECK(ChannelSummary({L(EChannel::Whisper, "A"), L(EChannel::Whisper, "B")}, false) == "Whisper");
        CHECK(ChannelSummary({L(EChannel::Whisper)}, true) == "Whisper"); // no recipient yet
        CHECK(ChannelSummary({L(EChannel::Current)}, true) == "Current channel");
        CHECK(ChannelSummary({L(EChannel::Guild3)}, true) == "Guild 3");
        Line unknown = L(EChannel::Current);
        unknown.UnknownChannel = "alliance";
        CHECK(ChannelSummary({unknown}, true) == "alliance");
        const std::vector<Line> many = {L(EChannel::Party), L(EChannel::Say), L(EChannel::Map), L(EChannel::Guild),
                                        L(EChannel::Emote)};
        CHECK(ChannelSummary(many, true) == "Party + Say + Map + 2 more");
        CHECK(ChannelSummary(many, true, 0) == "Party + Say + Map + Guild + Emote"); // 0 = no limit
        CHECK(ChannelSummary(many, true, 4) == "Party + Say + Map + Guild + 1 more");
    }

    void TestResolve()
    {
        Log log;
        log.Add(Make(1, EResult::Waiting, "Chat was open."));
        CHECK(!log.Finish(1, EResult::Sent, "x")); // waiting isn't sending
        CHECK(log.Resolve(1, EResult::Sending, {}));
        CHECK(log.Entries().back().Result == EResult::Sending && log.Entries().back().Detail == "Chat was open.");
        CHECK(!log.Resolve(1, EResult::NotSent, "x")); // nothing waits any more
        CHECK(log.Finish(1, EResult::Sent, "Sent 1 line. (Waited 7 s for chat.)"));
        log.Add(Make(2, EResult::Waiting));
        CHECK(log.Resolve(2, EResult::NotSent, "You changed map."));
        CHECK(log.Entries().back().Result == EResult::NotSent && log.Entries().back().Detail == "You changed map.");
        CHECK(!log.Resolve(3, EResult::NotSent, "x"));
        CHECK(std::string(ResultWord(EResult::Waiting)) == "Waiting for chat");
        CHECK(std::string(ResultWord(EResult::NotSent)) == "Not sent");
    }

    void TestWords()
    {
        CHECK(std::string(ResultWord(EResult::Sent)) == "Sent");
        CHECK(std::string(ResultWord(EResult::Ignored)) == "Ignored");
        CHECK(std::string(FromWord(EFrom::QuickMenu)) == "Quick menu");
        CHECK(std::string(FromWord(EFrom::Library)) == "Send now");
    }
}

void RunSendLogTests()
{
    TestAddAndCap();
    TestFinish();
    TestIgnoredRepeats();
    TestToText();
    TestChannelSummary();
    TestResolve();
    TestWords();
}
