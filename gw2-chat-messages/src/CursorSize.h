// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// How far the game's mouse cursor reaches from its hotspot, so our tooltips open clear of it
// (docs/design.md, "Tooltips and the cursor"). ImGui keeps a tooltip out of a box of
// 24 * style.MouseCursorScale pixels right of and below the hotspot; GW2's cursor grows with the
// interface size and the mouse contrast setting, so Ui.cpp sets that scale from the real cursor
// around our own windows (src/GameCursor.*). No Nexus, ImGui or windows.h dependency. Tested by
// tests/CursorSizeTests.cpp.

#include <cstdint>
#include <vector>

namespace CursorSize
{
    // ImGui v1.80's hard-coded cursor box (FindBestWindowPosForPopup): 24 px at scale 1.
    constexpr float kImGuiCursorPx = 24.0f;
    // Space between the cursor's last pixel and the tooltip.
    constexpr int kGapPx = 6;
    // Larger cursors than this are taken as this (a broken bitmap can't push tooltips off screen).
    constexpr int kMaxPx = 256;

    // The visible part of a cursor, measured from its hotspot: pixels to the right of it and below
    // it, the hotspot's own pixel included. 0 when nothing is visible there.
    struct Extent
    {
        int Right = 0;
        int Down  = 0;
    };

    // aVisible: aWidth * aHeight values, row by row from the top, non-zero where the cursor shows.
    Extent Measure(const std::vector<uint8_t>& aVisible, int aWidth, int aHeight, int aHotX, int aHotY);

    // Which pixels show, from a 32-bit colour cursor (top-down BGRA) and its AND mask (as 32-bit
    // pixels, white = transparent). With any alpha the alpha decides; without, the mask does, or,
    // when the mask is all black (an alpha cursor whose alpha was lost), the non-black colour.
    std::vector<uint8_t> VisibleFromColour(const std::vector<uint32_t>& aColour, const std::vector<uint32_t>& aAndMask);
    // From a monochrome cursor: the AND mask and the XOR mask (the two halves of its bitmap, as
    // 32-bit pixels). A pixel shows unless AND is white and XOR is black.
    std::vector<uint8_t> VisibleFromMono(const std::vector<uint32_t>& aAnd, const std::vector<uint32_t>& aXor);

    // The style.MouseCursorScale that keeps ImGui's tooltips clear of this cursor: never below 1
    // (ImGui's own size), capped at kMaxPx.
    float ScaleFor(Extent aExtent);
}
