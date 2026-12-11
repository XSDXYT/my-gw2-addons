// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Text as the game gets it when it's typed on a keyboard (SEC-045).
//
// GW2's window isn't a Unicode window: Windows hands it each typed character as the byte (two in
// East Asian code pages) of the PC's code page, and the game reads those bytes. A WM_CHAR with a
// whole UTF-16 unit kept only its low byte there (in-game test, 2026-12-09: ★ U+2605 became
// nothing, ♥ U+2665 an "e", 日 U+65E5 an "å"; č U+010D would have been Enter, ě U+011B Escape and
// į U+012F a "/"). So the sender types the code page's bytes, and a character the code page
// doesn't have can't be typed at all: SendPlan refuses such a line, and the editor marks it.
// Pasting (what Blish HUD does) could send it, but the sender never uses the clipboard.
//
// No Nexus or ImGui dependency (windows.h only in CodePage.cpp). Tested by tests/CodePageTests.cpp.

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace CodePage
{
    // The PC's own code page (Windows' CP_ACP, GetACP): what a keyboard's characters are turned into.
    constexpr unsigned kThisPc = 0;

    // aUtf8 as the bytes typed into the game with code page aCodePage. A character the code page
    // doesn't have (no "best fit" guesses), or broken UTF-8, is left out and listed in aMissing
    // (each once, in order). Returns true when nothing is missing.
    bool ToBytes(const std::string& aUtf8, unsigned aCodePage, std::string& aBytes,
                 std::vector<uint32_t>* aMissing = nullptr);

    // Just the characters ToBytes would leave out, at most aMax of them.
    std::vector<uint32_t> Missing(const std::string& aUtf8, unsigned aCodePage, size_t aMax = static_cast<size_t>(-1));

    // Whether one character can be typed. Remembered per character for kThisPc (the editor asks every
    // frame); any thread.
    bool CanType(uint32_t aCp, unsigned aCodePage);

    // "★ (U+2605), ☀ (U+2600)" for messages (the glyph may be missing from the font, the code
    // isn't); at most aMax, then ", ...".
    std::string Describe(const std::vector<uint32_t>& aCps, size_t aMax = 8);
}
