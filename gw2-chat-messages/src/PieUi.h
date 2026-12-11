// SPDX-License-Identifier: LGPL-3.0-only
#pragma once
// Pie UI's theme over the Nexus event bus (docs/design.md, "Pie UI theme"). Init subscribes to its
// events and asks for the theme; the handlers only copy the checked payload under a lock (they may
// run on any thread); the render thread reads the copy with Get. Shutdown unsubscribes.
// Nothing happens without Pie UI: raising an event no one listens to does nothing.

#include <cstdint>

#include "PieTheme.h"

namespace PieUi
{
    void Init();     // AddonLoad, after g_Api is set
    void Shutdown(); // AddonUnload, first: no handler runs after it returns

    // Whether Pie UI said it's loaded this session (EV_PIE_UI_READY).
    bool Loaded();
    // The last good theme, if one arrived. aGen changes with each new theme: pass the last one seen
    // and it returns false (aOut untouched) when nothing changed. Render thread.
    bool Get(PieTheme::Theme& aOut, uint32_t& aGen);
}
