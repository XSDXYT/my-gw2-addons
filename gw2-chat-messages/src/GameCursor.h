// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Keeps our tooltips clear of the game's mouse cursor (docs/design.md, "Tooltips and the cursor").
// GameCursor's own thread asks Windows which cursor is showing, 10 times a second, and measures
// one it hasn't seen (its bitmap, src/CursorSize.*), remembering the answer. Neither runs on the
// render thread: reading a new cursor's bitmap took up to 42 ms (X6 with 9b2c948), and asking
// which cursor shows up to 19 ms while the game changed it (X6 with 2912e26). The render thread
// only reads the size the thread last found. Around our own windows and Nexus' options page, Push
// sets ImGui's style.MouseCursorScale from it, so every tooltip opens beside or below the cursor,
// never under it; Pop puts Nexus' value back. Everything but Init and Shutdown: render thread only.

namespace GameCursor
{
    void Init();     // AddonLoad: starts the cursor thread
    void Shutdown(); // AddonUnload, after the last frame: stops and joins the cursor thread
    bool NewFrame(); // start of Ui::Render; true when a new cursor was measured since the last frame (the frame recorder's event)
    void Push();     // every Push needs a Pop
    void Pop();
}
