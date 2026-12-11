// SPDX-License-Identifier: LGPL-3.0-only
#include "SendPlan.h"

#include <algorithm>
#include <cstdint>

#include "ChatLine.h"
#include "Localization.h"

namespace SendPlan
{
    using MacroTree::EChannel;
    using MacroTree::Line;
    using ChatLine::CodePointAt;
    using ChatLine::IsSpaceLike;

    namespace
    {
        void Add(Plan& p, EStep t, size_t line, std::string text = {}, int ms = 0, int frames = 0)
        {
            Step s;
            s.Type   = t;
            s.Line   = line;
            s.Text   = std::move(text);
            s.Ms     = ms;
            s.Frames = frames;
            p.Steps.push_back(std::move(s));
        }

        static_assert(kClearBackspaces > static_cast<int>(ChatLine::kMaxChatLength), "must empty a full chat box");
        static_assert(kClearChunk > 0 && kClearBackspaces % kClearChunk == 0, "whole chunks");

        // Empties the box that just opened: End, then Backspace in chunks (see kClearBackspaces).
        void AddClear(Plan& p, size_t line)
        {
            Add(p, EStep::KeyEnd, line);
            for (int done = 0; done < kClearBackspaces; done += kClearChunk)
            {
                Step s;
                s.Type   = EStep::ClearBox;
                s.Line   = line;
                s.Keys   = kClearChunk;
                s.Frames = kFramesAfterClearChunk;
                p.Steps.push_back(std::move(s));
            }
        }

        bool HasControlChar(const std::string& s) { return ChatLine::ControlsToSpaces(s) != s; }

        constexpr size_t kMissingListed = 8; // characters named in the error, then "..."

        // Whether a "/" chat could read as a command came from a placeholder value. aText is what's
        // typed into one box (from its start); aFromValue marks the bytes that came from a value
        // (shorter or empty = the rest was written by the user). Every "/" at the start, or right
        // after a command word and its spaces, must be the user's: a channel command empties the
        // box, so the next "/" starts a new command ("/g /w Name" whispers).
        bool ValueStartsCommand(const std::string& aText, const std::vector<bool>& aFromValue)
        {
            auto fromValue = [&](size_t k) { return k < aFromValue.size() && aFromValue[k]; };
            size_t i = 0;
            for (;;)
            {
                uint32_t cp = 0;
                while (i < aText.size())
                {
                    const size_t len = CodePointAt(aText, i, cp);
                    if (!IsSpaceLike(cp)) break;
                    i += len;
                }
                if (i >= aText.size() || aText[i] != '/') return false;
                if (fromValue(i)) return true;
                while (i < aText.size()) // the command word, up to the next space
                {
                    const size_t len = CodePointAt(aText, i, cp);
                    if (IsSpaceLike(cp)) break;
                    i += len;
                }
            }
        }

        std::vector<bool> Prefixed(size_t aOwn, const std::vector<bool>& aFromValue)
        {
            std::vector<bool> out(aOwn, false);
            out.insert(out.end(), aFromValue.begin(), aFromValue.end());
            return out;
        }
    }

    Plan Build(const std::vector<Line>& aLines, bool aIsCommander, const std::vector<Origin>& aOrigins,
               unsigned aCodePage)
    {
        Plan plan;

        if (!aOrigins.empty() && aOrigins.size() != aLines.size())
        {
            plan.Error = TR("Internal error: the lines changed while placeholders were filled in.");
            return plan;
        }

        // Validate everything before planning anything.
        for (size_t i = 0; i < aLines.size(); i++)
        {
            const Line& l = aLines[i];
            // A newer version's channel (MacroTree::Line::UnknownChannel): never sent, not even
            // empty, and never to the current channel instead.
            if (!l.UnknownChannel.empty())
            {
                plan.Error = Localization::Fmt(TR("Line %zu: its channel \"%s\" is from a newer version of the addon. "
                                                  "Update the addon, or pick another channel for it."),
                                               static_cast<size_t>(i + 1), l.UnknownChannel.c_str());
                return plan;
            }
            if (l.Message.empty()) continue;
            const std::string where = Localization::Fmt(TR("Line %zu: "), static_cast<size_t>(i + 1));
            if (ChatLine::Utf16Length(ChatLine::TypedText(l)) > ChatLine::kMaxChatLength)
            {
                plan.Error = where + Localization::Fmt(TR("too long for chat (over %zu characters)."), static_cast<size_t>(ChatLine::kMaxChatLength));
                return plan;
            }
            if (l.Channel == EChannel::Whisper && l.WhisperTo.empty())
            {
                plan.Error = where + TR("the whisper has no recipient.");
                return plan;
            }
            // A recipient is typed one character at a time on the game's window thread, and no
            // name is longer than this (SEC-035): a file could otherwise freeze the game.
            if (l.Channel == EChannel::Whisper && ChatLine::Utf16Length(l.WhisperTo) > ChatLine::kMaxRecipientLength)
            {
                plan.Error = where + Localization::Fmt(TR("the whisper recipient is too long (over %zu characters)."),
                                                       static_cast<size_t>(ChatLine::kMaxRecipientLength));
                return plan;
            }
            const bool whisper   = l.Channel == EChannel::Whisper;
            const bool broadcast = l.Channel == EChannel::Squad && l.SquadBroadcast && aIsCommander;
            // We type Message, and WhisperTo for whispers; the rest is our own text.
            if (HasControlChar(l.Message) || (whisper && HasControlChar(l.WhisperTo)))
            {
                plan.Error = where + TR("it has a control character (like a tab or a line break) that can't be typed into chat.");
                return plan;
            }
            // SEC-045: the game takes typed text only as the code page's bytes. A character the
            // code page doesn't have can't be typed (the sender refuses it too).
            {
                std::vector<uint32_t> missing = CodePage::Missing(l.Message, aCodePage, kMissingListed + 1);
                if (whisper)
                    for (uint32_t cp : CodePage::Missing(l.WhisperTo, aCodePage, kMissingListed + 1))
                        if (std::find(missing.begin(), missing.end(), cp) == missing.end()) missing.push_back(cp);
                if (!missing.empty())
                {
                    plan.Error = where + Localization::Fmt(TR("it has characters that can't be typed into chat on this PC: %s. "
                                                              "Take them out, or use other characters."),
                                                           CodePage::Describe(missing, kMissingListed).c_str());
                    return plan;
                }
            }
            if (!aOrigins.empty())
            {
                const Origin& o = aOrigins[i];
                bool message = false, to = false;
                if (whisper)
                {
                    to      = ValueStartsCommand(l.WhisperTo, o.WhisperTo); // the recipient box, after our "/w "
                    message = ValueStartsCommand(l.Message, o.Message);     // the message box, after Tab
                }
                else if (broadcast)
                    message = ValueStartsCommand(l.Message, o.Message);
                else
                {
                    // "/s hello": our own "/s " first, then the message, in one box.
                    const std::string typed = ChatLine::TypedText(l);
                    message = ValueStartsCommand(typed, Prefixed(typed.size() - l.Message.size(), o.Message));
                }
                if (message || to)
                {
                    plan.Error = where + (to ? TR("a placeholder would start a chat command in the whisper recipient (a \"/\" "
                                                  "at its start, or right after a command). Only a \"/\" you write yourself may do that.")
                                             : TR("a placeholder would start a chat command in the message (a \"/\" at its "
                                                  "start, or right after a command). Only a \"/\" you write yourself may do that."));
                    return plan;
                }
            }
        }

        bool clearedChat = false, clearedBroadcast = false; // each box is emptied once per macro
        for (size_t i = 0; i < aLines.size(); i++)
        {
            const Line& l = aLines[i];
            if (l.Message.empty()) continue;

            if (plan.LinesToSend > 0) Add(plan, EStep::Pause, i, {}, kPauseBetweenLinesMs);
            plan.LinesToSend++;

            const bool broadcast = l.Channel == EChannel::Squad && l.SquadBroadcast && aIsCommander;
            Add(plan, broadcast ? EStep::OpenSquadBroadcast : EStep::OpenChat, i);
            Add(plan, EStep::WaitChatOpen, i);
            bool& cleared = broadcast ? clearedBroadcast : clearedChat;
            if (!cleared)
            {
                AddClear(plan, i);
                cleared = true;
            }

            if (broadcast)
            {
                // The broadcast box has no channels: just the message.
                Add(plan, EStep::Type, i, l.Message);
            }
            else if (l.Channel == EChannel::Whisper)
            {
                // "/w " moves the cursor to the recipient box; Tab moves on to the message box.
                // Each move takes the game a few frames: pause before typing into the new box.
                Add(plan, EStep::Type, i, "/w ");
                Add(plan, EStep::Pause, i, {}, kPauseAfterWhisperCommandMs, kFramesAfterWhisperCommand);
                Add(plan, EStep::Type, i, l.WhisperTo);
                Add(plan, EStep::KeyTab, i);
                Add(plan, EStep::Pause, i, {}, kPauseAfterTabMs, kFramesAfterTab);
                Add(plan, EStep::Type, i, l.Message);
            }
            else
            {
                Add(plan, EStep::Type, i, ChatLine::TypedText(l)); // "/s hello", or "hello"
            }

            Add(plan, EStep::KeyEnter, i);
            Add(plan, EStep::WaitChatClosed, i);
        }

        if (plan.LinesToSend == 0) plan.Error = TR("There's nothing to send: every line is empty.");
        return plan;
    }

    Plan Prepare(const std::vector<Line>& aLines, bool aIsCommander, const Placeholders::Context& aContext,
                 const std::function<bool()>& aStop, unsigned aCodePage)
    {
        // A line that can't be sent at all is refused before any placeholder is filled in.
        for (const Line& l : aLines)
            if (!l.UnknownChannel.empty()) return Build(aLines, aIsCommander, {}, aCodePage);
        std::vector<Line> lines = aLines;
        std::vector<Origin> origins(lines.size()); // which bytes came from values
        for (size_t i = 0; i < lines.size(); i++)
        {
            std::pair<std::string*, std::vector<bool>*> fields[] = {{&lines[i].Message, &origins[i].Message},
                                                                     {&lines[i].WhisperTo, &origins[i].WhisperTo}};
            for (auto& [field, fromValue] : fields)
            {
                Plan stopped;
                if (aStop && aStop())
                {
                    stopped.Error = TR("Stopped.");
                    return stopped;
                }
                Placeholders::Result r = Placeholders::Expand(*field, aContext);
                if (!r.Error.empty())
                {
                    stopped.Error = Localization::Fmt(TR("Line %zu: "), static_cast<size_t>(i + 1)) + r.Error;
                    return stopped;
                }
                *field     = std::move(r.Text);
                *fromValue = std::move(r.FromValue);
            }
        }
        // Built from the filled-in text, so the 199-character and control character checks are on
        // what's really typed, and a value can't start a command (SEC-013).
        return Build(lines, aIsCommander, origins, aCodePage);
    }

    std::vector<Typed> Describe(const Plan& aPlan, const std::vector<Line>& aLines)
    {
        std::vector<Typed> out;
        if (!aPlan.Error.empty()) return out;
        for (const Step& s : aPlan.Steps)
        {
            if (s.Type == EStep::OpenChat || s.Type == EStep::OpenSquadBroadcast)
            {
                Typed t;
                t.Line      = s.Line;
                t.Channel   = s.Line < aLines.size() ? aLines[s.Line].Channel : EChannel::Current;
                t.Broadcast = s.Type == EStep::OpenSquadBroadcast;
                out.push_back(std::move(t));
            }
            else if (out.empty())
                continue; // every line starts by opening chat; nothing to attach this to
            else if (s.Type == EStep::KeyTab)
                out.back().Tab = true;
            else if (s.Type == EStep::Type)
                (out.back().Tab ? out.back().AfterTab : out.back().Text) += s.Text;
        }
        return out;
    }
}
