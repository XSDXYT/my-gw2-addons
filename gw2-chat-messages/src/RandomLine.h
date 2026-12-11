// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// "Send one line at random" (Node::RandomLine): which of a macro's lines a send picks.
// Each send picks one line with text, never the one picked last time when there's another to
// pick (two lines take turns). The pick is made in Ui.cpp's SendMacro, which hands the sender the
// macro's lines with every other line emptied (Only): Sender and SendPlan are unchanged, they
// already skip empty lines, and errors and Preview keep the line's real number.
// No Nexus or ImGui dependency. Tested by tests/RandomLineTests.cpp.

#include <cstddef>
#include <functional>
#include <vector>

#include "MacroTree.h"

namespace RandomLine
{
    constexpr size_t kNone = static_cast<size_t>(-1);

    // The lines a pick can choose from: those with text (an empty line is never sent).
    size_t Choices(const std::vector<MacroTree::Line>& aLines);

    // The index (into aLines) of the line to send, or kNone if no line has text. aLast: the index
    // picked last time (kNone for none), left out while another line can be picked. aRoll(n)
    // returns a number from 0 to n - 1 (n is at least 1).
    size_t Pick(const std::vector<MacroTree::Line>& aLines, size_t aLast, const std::function<size_t(size_t)>& aRoll);

    // aLines with every line but aIndex emptied (its text and whisper recipient, so no placeholder in
    // them is filled in): the same number of lines, so "Line 3" stays line 3.
    std::vector<MacroTree::Line> Only(const std::vector<MacroTree::Line>& aLines, size_t aIndex);
}
