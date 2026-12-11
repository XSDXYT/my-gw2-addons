// SPDX-License-Identifier: LGPL-3.0-only
// Standalone tests for src/CodePage.cpp: text turned into the bytes the game gets when it's typed
// (GW2's window isn't a Unicode window: SEC-045). Code pages are given explicitly, so the results
// don't depend on the PC running the tests.

#include <cstdint>
#include <string>
#include <vector>

#include "CodePage.h"
#include "SendPlan.h"
#include "TestCheck.h"

using MacroTree::EChannel;
using MacroTree::Line;

static Line SayLine(const std::string& msg)
{
    Line l;
    l.Channel = EChannel::Say;
    l.Message = msg;
    return l;
}

static void TestBytes()
{
    std::string b;
    std::vector<uint32_t> missing;

    // Plain text is unchanged.
    CHECK(CodePage::ToBytes("/s Hello, world! 123", 1252, b, &missing) && b == "/s Hello, world! 123" && missing.empty());

    // Western letters and punctuation become their code page byte: what a keyboard gives the game.
    CHECK(CodePage::ToBytes(u8"é", 1252, b) && b == "\xE9");            // é
    CHECK(CodePage::ToBytes(u8"–", 1252, b) && b == "\x96");            // – (en dash)
    CHECK(CodePage::ToBytes(u8"“”", 1252, b) && b == "\x93\x94");  // “ ”
    CHECK(CodePage::ToBytes(u8"€", 1252, b) && b == "\x80");            // €

    // The in-game test of 2026-12-09: ★ ☀ ♥ 日 aren't in code page 1252. They're listed (each once,
    // in order) and left out, and the call says so.
    missing.clear();
    CHECK(!CodePage::ToBytes(u8"A★B☀C★D♥", 1252, b, &missing));
    CHECK(b == "ABCD");
    CHECK(missing == std::vector<uint32_t>({0x2605, 0x2600, 0x2665}));
    CHECK(CodePage::Missing(u8"1é2–3“4♥5★6日7", 1252) ==
          std::vector<uint32_t>({0x2665, 0x2605, 0x65E5}));

    // SEC-045: č, ě and į were typed as Enter, Escape and "/" (only the low byte was kept). They
    // aren't in 1252, so they're refused; in Central European 1250 they're ordinary letters.
    CHECK(CodePage::Missing(u8"čěį", 1252) == std::vector<uint32_t>({0x010D, 0x011B, 0x012F}));
    CHECK(CodePage::ToBytes(u8"č", 1250, b) && b == "\xE8");
    // No character above ASCII ever becomes a control byte or a "/" by itself.
    for (uint32_t cp = 0x80; cp < 0x3000; cp++)
    {
        std::string one;
        if (cp >= 0xD800 && cp <= 0xDFFF) continue;
        char u[4];
        size_t n = 0;
        if (cp < 0x800) { u[0] = static_cast<char>(0xC0 | (cp >> 6)); u[1] = static_cast<char>(0x80 | (cp & 0x3F)); n = 2; }
        else { u[0] = static_cast<char>(0xE0 | (cp >> 12)); u[1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F)); u[2] = static_cast<char>(0x80 | (cp & 0x3F)); n = 3; }
        for (unsigned page : {1252u, 1250u, 1251u, 932u})
        {
            if (!CodePage::ToBytes(std::string(u, n), page, one)) continue;
            bool bad = false;
            for (unsigned char c : one) bad = bad || c < 0x20 || c == 0x7F || (one.size() == 1 && c < 0x80);
            if (bad) { CHECK(!bad); break; }
        }
    }

    // East Asian code pages give two bytes for a character, as the keyboard does.
    CHECK(CodePage::ToBytes(u8"日", 932, b) && b.size() == 2 && static_cast<unsigned char>(b[0]) >= 0x81);

    // Outside the BMP (emoji) and broken UTF-8: refused, never guessed.
    CHECK(CodePage::Missing(u8"\U0001F600", 1252) == std::vector<uint32_t>({0x1F600}));
    CHECK(CodePage::Missing("a\xFF" "b", 1252) == std::vector<uint32_t>({0xFFFD}));

    // A PC set to UTF-8 (65001) has every character.
    CHECK(CodePage::ToBytes(u8"★\U0001F600", 65001, b) && b == u8"★\U0001F600");

    // At most aMax listed (the editor stops early on a long line).
    CHECK(CodePage::Missing(u8"★☀♥♦", 1252, 2).size() == 2);
    // Repeated characters are listed once, the same on this PC's code page (kThisPc).
    {
        std::string emoji;
        for (int i = 0; i < 150; i++) emoji += u8"\U0001F600";
        CHECK(CodePage::Missing(emoji + u8"★" + emoji, 1252) == std::vector<uint32_t>({0x1F600, 0x2605}));
        CHECK(CodePage::Missing(emoji, CodePage::kThisPc).size() <= 1);
    }

    // Cached per character for the editor; the same answers.
    CHECK(CodePage::CanType('A', 1252) && CodePage::CanType(0xE9, 1252) && !CodePage::CanType(0x2605, 1252));
    CHECK(!CodePage::CanType(0x2605, 1252)); // second time: from the cache
    CHECK(CodePage::CanType('A', CodePage::kThisPc));
}

static void TestDescribe()
{
    CHECK(CodePage::Describe({0x2605, 0x2600}) == u8"★ (U+2605), ☀ (U+2600)");
    CHECK(CodePage::Describe({0x1F600}) == u8"\U0001F600 (U+1F600)");
    CHECK(CodePage::Describe({0x2605, 0x2600, 0x2665}, 2) == u8"★ (U+2605), ☀ (U+2600), ...");
    CHECK(CodePage::Describe({}).empty());
}

static void TestSendPlanRefuses()
{
    // A line with a character the game can't take when typed is refused before anything is sent,
    // and the error names it.
    SendPlan::Plan p = SendPlan::Build({SayLine(u8"x!★Hop")}, false, {}, 1252);
    CHECK(!p.Error.empty() && p.Steps.empty());
    CHECK(p.Error.find("U+2605") != std::string::npos && p.Error.find("Line 1") != std::string::npos);

    // The whole macro: a bad second line stops the first one too.
    p = SendPlan::Build({SayLine("fine"), SayLine(u8"č")}, false, {}, 1252);
    CHECK(!p.Error.empty() && p.Steps.empty() && p.Error.find("Line 2") != std::string::npos);
    // The same letter on a PC whose code page has it: sent.
    p = SendPlan::Build({SayLine("fine"), SayLine(u8"č")}, false, {}, 1250);
    CHECK(p.Error.empty() && p.LinesToSend == 2);

    // Western accents and punctuation still go.
    p = SendPlan::Build({SayLine(u8"héllo – “quotes”")}, false, {}, 1252);
    CHECK(p.Error.empty() && p.LinesToSend == 1);

    // A whisper recipient is typed too.
    Line w;
    w.Channel   = EChannel::Whisper;
    w.WhisperTo = u8"Na★me";
    w.Message   = "hi";
    p = SendPlan::Build({w}, false, {}, 1252);
    CHECK(!p.Error.empty() && p.Error.find("U+2605") != std::string::npos);
}

void RunCodePageTests()
{
    TestBytes();
    TestDescribe();
    TestSendPlanRefuses();
}
