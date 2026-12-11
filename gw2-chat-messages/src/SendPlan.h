// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Turns a macro's lines into the exact steps the sender performs in game.
// No Nexus, ImGui or Windows dependency, so the sequence is unit-tested (tests/SendPlanTests.cpp).
// The rules behind each step are in docs/design.md, "Input safety".

#include <functional>
#include <string>
#include <vector>

#include "CodePage.h"
#include "MacroTree.h"
#include "Placeholders.h"

namespace SendPlan
{
    enum class EStep
    {
        OpenChat,            // press the user's "Chat focus" game bind
        OpenSquadBroadcast,  // press the user's "Squad broadcast chat focus" game bind
        WaitChatOpen,        // wait until the game reports a focused text box
        KeyEnd,              // move the cursor to the end of the box (before ClearBox)
        ClearBox,            // press Backspace Keys times, then wait until Frames more frames are drawn
        Type,                // type Text into the focused box
        KeyTab,              // whisper: move from the recipient box to the message box
        KeyEnter,            // send
        WaitChatClosed,      // wait until the text box loses focus (the message went out)
        Pause,               // wait Ms milliseconds, then until Frames more frames are drawn
    };

    struct Step
    {
        EStep       Type = EStep::Pause;
        std::string Text;      // Type only
        int         Ms   = 0;  // Pause only
        int         Frames = 0; // Pause, ClearBox: also wait until the game has drawn this many frames
        int         Keys = 0;   // ClearBox only: how many Backspace presses
        size_t      Line = 0;  // index of the macro line this step belongs to
    };

    struct Plan
    {
        std::vector<Step> Steps;
        size_t            LinesToSend = 0;
        std::string       Error; // non-empty: nothing may be sent
    };

    constexpr int kPauseBetweenLinesMs = 50;
    // Whispers: the game needs a few frames to open the recipient box after "/w " and to move the
    // cursor to the message box after Tab. Text typed sooner is lost (in-game check C1, 2026-11-25:
    // the name went in, the message didn't, and Enter sent nothing), so wait before typing on:
    // a minimum time, then a number of drawn frames, so a low frame rate (a WvW zerg) still gets
    // enough time.
    constexpr int kPauseAfterWhisperCommandMs = 100;
    constexpr int kFramesAfterWhisperCommand  = 2;
    constexpr int kPauseAfterTabMs            = 200;
    constexpr int kFramesAfterTab             = 3;

    // Leftover text: the game keeps what was typed in a chat box closed with Escape, and our text
    // went after it, so "/s test" was no longer a command ("leftover/s test 1" was sent to the
    // channel the box was on: in-game check B4, 2026-12-03). The first time a macro opens each box
    // (the chat box, the squad broadcast box), End and then Backspace more times than a chat line
    // can hold empty it. After our own Enter the box is empty, so later lines in that box skip it.
    // In chunks, one drawn frame apart, so no single frame does all of it. No Ctrl, no clipboard.
    constexpr int kClearBackspaces     = 200; // more than ChatLine::kMaxChatLength (199)
    constexpr int kClearChunk          = 50;
    constexpr int kFramesAfterClearChunk = 1;

    // Which bytes of a line's Message and WhisperTo came from placeholder values
    // (Placeholders::Result::FromValue). Empty vectors: all written by the user.
    struct Origin
    {
        std::vector<bool> Message, WhisperTo;
    };

    // Checks every line first, so a macro is either sent whole or not at all.
    // Lines with an empty message are skipped (chat ignores them anyway).
    // Refused: a line for a channel from a newer version (Line::UnknownChannel), even an empty one.
    // Refused (SEC-013):
    //  - typed text with a control character (C0, DEL, C1), so our own Enter and Tab are the only
    //    ones the game ever gets;
    //  - a "/" that chat would read as a command but that came from a placeholder value. The game
    //    reads commands as the text arrives and a channel command ("/g ") empties the box, so that's
    //    a "/" at the start of a box we type into, or right after a command word and its spaces
    //    ("/g /w Name"), on any channel, after any kind of space.
    // Refused (SEC-045): typed text with a character code page aCodePage doesn't have (CodePage):
    // the game only takes typed text as that code page's bytes, so it can't be typed.
    // aOrigins: empty, or one per line. aCodePage: this PC's unless a test gives one.
    Plan Build(const std::vector<MacroTree::Line>& aLines, bool aIsCommander,
               const std::vector<Origin>& aOrigins = {}, unsigned aCodePage = CodePage::kThisPc);

    // Fills in the placeholders of every line's message and whisper recipient, then Build()s the
    // plan from the filled-in text with their origins. This is everything a send does before it
    // touches the game, so Send now and Preview go through the same checks. On a placeholder
    // error, Plan::Error is "Line N: <error>" and there are no steps. aStop (optional) is asked
    // before each field; when it says true, Plan::Error is "Stopped.".
    Plan Prepare(const std::vector<MacroTree::Line>& aLines, bool aIsCommander,
                 const Placeholders::Context& aContext, const std::function<bool()>& aStop = {},
                 unsigned aCodePage = CodePage::kThisPc);

    // What a plan types, line by line, for the preview: the text in the chat box as the game gets
    // it. Plans with an Error have no lines.
    struct Typed
    {
        size_t             Line = 0;              // index of the macro line
        MacroTree::EChannel Channel = MacroTree::EChannel::Current;
        bool               Broadcast = false;     // sent in the squad broadcast box
        std::string        Text;                  // what's typed before Enter (whispers: "/w Name")
        std::string        AfterTab;              // whispers: the message, typed after Tab
        bool               Tab = false;           // a Tab is pressed between Text and AfterTab
    };
    std::vector<Typed> Describe(const Plan& aPlan, const std::vector<MacroTree::Line>& aLines);
}
