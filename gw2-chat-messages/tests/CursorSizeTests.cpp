// SPDX-License-Identifier: LGPL-3.0-only
// Tests for CursorSize (how far the game's cursor reaches, for tooltip placement).

#include "CursorSize.h"
#include "TestCheck.h"

using namespace CursorSize;

static void TestMeasure()
{
    // A 4x3 cursor, hotspot at (1, 0); pixels at (1,0), (3,1) and (0,2).
    std::vector<uint8_t> v = {0, 1, 0, 0,
                              0, 0, 0, 1,
                              1, 0, 0, 0};
    Extent e = Measure(v, 4, 3, 1, 0);
    CHECK(e.Right == 3); // x = 3 is 3 pixels from x = 1, counting the hotspot's column
    CHECK(e.Down == 3);
    // Pixels left of / above the hotspot don't count.
    e = Measure(v, 4, 3, 3, 2);
    CHECK(e.Right == 1 && e.Down == 1);
    // Nothing visible, a bad size, or too few values.
    CHECK(Measure(std::vector<uint8_t>(12, 0), 4, 3, 0, 0).Right == 0);
    CHECK(Measure(v, 0, 3, 0, 0).Down == 0);
    CHECK(Measure(v, 4, 4, 0, 0).Right == 0);
}

static void TestVisibleFromColour()
{
    // With alpha: alpha decides, the mask is ignored.
    std::vector<uint32_t> colour = {0xFF000000u, 0x00FFFFFFu, 0x80123456u};
    std::vector<uint32_t> mask   = {0x00FFFFFFu, 0x00000000u, 0x00FFFFFFu};
    std::vector<uint8_t> v = VisibleFromColour(colour, mask);
    CHECK(v.size() == 3 && v[0] && !v[1] && v[2]);
    // Without alpha: black in the AND mask shows.
    colour = {0x00FF0000u, 0x00FF0000u};
    mask   = {0x00000000u, 0x00FFFFFFu};
    v = VisibleFromColour(colour, mask);
    CHECK(v[0] && !v[1]);
    // A short mask: the rest counts as visible.
    v = VisibleFromColour({0x00000000u, 0x00000000u}, {0x00FFFFFFu});
    CHECK(!v[0] && v[1]);
    // No alpha and an all-black mask (an alpha cursor whose alpha was lost): non-black colour shows,
    // so a small cursor in a big bitmap isn't measured as the whole bitmap.
    v = VisibleFromColour({0x00000000u, 0x00FFFFFFu, 0x00000000u}, {0u, 0u, 0u});
    CHECK(!v[0] && v[1] && !v[2]);
}

static void TestVisibleFromMono()
{
    // AND white + XOR black = transparent; AND white + XOR white = inverted (shows); AND black = shows.
    std::vector<uint32_t> a = {0x00FFFFFFu, 0x00FFFFFFu, 0x00000000u};
    std::vector<uint32_t> x = {0x00000000u, 0x00FFFFFFu, 0x00000000u};
    std::vector<uint8_t> v = VisibleFromMono(a, x);
    CHECK(v.size() == 3 && !v[0] && v[1] && v[2]);
}

static void TestScaleFor()
{
    CHECK(ScaleFor({}) == 1.0f);
    CHECK(ScaleFor({10, 12}) == 1.0f); // small cursors: ImGui's own gap
    const float s = ScaleFor({40, 66});
    CHECK(s * kImGuiCursorPx >= 66.0f + kGapPx - 0.01f && s * kImGuiCursorPx <= 66.0f + kGapPx + 0.01f);
    CHECK(ScaleFor({100000, 0}) * kImGuiCursorPx <= kMaxPx + kGapPx + 0.01f);
}

void RunCursorSizeTests()
{
    TestMeasure();
    TestVisibleFromColour();
    TestVisibleFromMono();
    TestScaleFor();
}
