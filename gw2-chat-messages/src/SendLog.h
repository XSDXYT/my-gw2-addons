// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// The send log (docs/design.md, "Send log"): the last sends, from anywhere (Send now, a hotkey,
// the quick menu), each with the time, the macro, how it was started, its channels and what
// happened: sent, or why it failed, was refused or ignored. Kept in memory only (cleared when the
// game closes) and never with the message text. The render thread builds it from what Ui.cpp
// already knows when a send starts and from the sender's status when it ends, so the sender
// itself is unchanged. Also the channel summary shown after a macro's name in the library
// (`ChannelSummary`). No Nexus or ImGui dependency. Tested by tests/SendLogTests.cpp.

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

#include "MacroTree.h"

namespace SendLog
{
    constexpr size_t kMaxEntries = 50; // older entries are dropped beyond this

    enum class EFrom { Library, Hotkey, QuickMenu };

    enum class EResult
    {
        Sending, // started, not ended yet
        Sent,    // every line went out
        Failed,  // the sender stopped part-way (or before typing): Detail says why
        Refused, // never started (game not ready, already sending, an advanced option off)
        Ignored, // a hotkey press that didn't start a send (another send running, a cooldown)
        Waiting, // held until the player has finished typing in chat (ChatWait.h)
        NotSent, // was held, then dropped (cancelled, map changed, ...): Detail says why
    };

    struct Entry
    {
        uint64_t    Id = 0;        // set by Log::Add, goes up with each new entry
        std::string Time;          // local time, "14:03:22"
        uint64_t    MacroId = 0;
        std::string Macro;         // the macro's name when it was sent
        EFrom       From = EFrom::Library;
        std::string Hotkey;        // the hotkey as shown to the user (From == Hotkey)
        std::string Channels;      // ChannelSummary(..., false)
        EResult     Result = EResult::Sending;
        std::string Detail;        // the sender's message ("Sent 2 lines.", "Line 2: chat didn't open...")
        unsigned    Count = 1;     // the same ignored press, repeated (shown as "x3")
    };

    class Log
    {
    public:
        // Adds an entry at the end (newest last) and returns its Id; keeps at most kMaxEntries.
        // An Ignored entry that repeats the newest one (same macro, start, result and detail)
        // counts it up and takes its time instead, so a held or hammered key doesn't fill the log.
        uint64_t Add(Entry aEntry);

        // The send of aMacroId ended: the newest entry for it that is still Sending takes the
        // result and the detail. False when there's none (the log was cleared meanwhile).
        bool Finish(uint64_t aMacroId, EResult aResult, const std::string& aDetail);

        // A held macro moved on (ChatWait.h): the newest entry for it that is still Waiting takes
        // aResult (Sending, Refused or NotSent) and, unless it's empty, aDetail. False when there's
        // none.
        bool Resolve(uint64_t aMacroId, EResult aResult, const std::string& aDetail);

        const std::deque<Entry>& Entries() const { return m_Entries; } // oldest first
        void     Clear();
        uint64_t Gen() const { return m_Gen; } // changes with every change, for caches

    private:
        std::deque<Entry> m_Entries;
        uint64_t          m_NextId = 1;
        uint64_t          m_Gen    = 0;
    };

    // The word for a result ("Sent", "Failed", ...) and for where a send started ("Hotkey"),
    // translated (TR).
    const char* ResultWord(EResult aResult);
    const char* FromWord(EFrom aFrom);

    // The log as text for the clipboard (newest first, at most aMax entries, CRLF lines), one line
    // each: "14:03:22  Sent  \"Pull\" (Hotkey Ctrl+1, Squad broadcast): Sent 1 line."
    std::string ToText(const Log& aLog, size_t aMax = kMaxEntries);

    // A macro's channels in line order, each once: "Squad", "Party + Say", "Squad broadcast",
    // "W: Name" (or "Whisper" when aWhisperNames is false: the log, which can be copied into a
    // bug report). Past aMax channels: "Party + Say + Map + 2 more". "" for no lines. An unknown
    // channel (from a newer version) shows as it was written. Translated (TR).
    std::string ChannelSummary(const std::vector<MacroTree::Line>& aLines, bool aWhisperNames, size_t aMax = 3);
}
