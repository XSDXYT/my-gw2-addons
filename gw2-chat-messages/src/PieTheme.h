// SPDX-License-Identifier: LGPL-3.0-only
#pragma once
// Pie UI's theme (docs/design.md, "Pie UI theme"): the rules for its colour palette, which another
// addon (Pie UI, https://github.com/PieOrCake/pie_ui) sends over the Nexus event bus. Written from
// its published contract (PieUiAPI.h and INTEGRATION.md, API version 1), not copied from it.
// The payload is an untrusted input (docs/security-review.md): Copy checks it before reading.
// No Nexus or ImGui dependency. Tested by tests/PieThemeTests.cpp. The Nexus side is src/PieUi.*.

#include <array>
#include <cstddef>
#include <cstdint>

#include <nlohmann/json_fwd.hpp>

namespace PieTheme
{
    // Event names (Pie UI's contract).
    constexpr const char* kEvPing         = "EV_PIE_UI_PING";         // we raise it; Pie UI answers kEvReady
    constexpr const char* kEvReady        = "EV_PIE_UI_READY";        // Pie UI raises it (also on its own load)
    constexpr const char* kEvTheme        = "EV_PIEUI_THEME";         // Pie UI raises it with a Payload*
    constexpr const char* kEvRequestTheme = "EV_PIEUI_REQUEST_THEME"; // we raise it; Pie UI answers kEvTheme

    constexpr uint32_t kVersion   = 1;  // the only layout this build reads (PIEUI_THEME_VERSION)
    constexpr uint32_t kMaxColors = 96; // PIEUI_THEME_MAX_COLORS

    // The payload's layout for kVersion: IM_COL32 values indexed by ImGuiCol_.
    struct Payload
    {
        uint32_t Version;
        uint32_t Accent; // not an ImGuiCol_ slot (not used)
        uint32_t Count;  // valid entries in Colors (Pie UI's ImGuiCol_COUNT)
        uint32_t Colors[kMaxColors];
    };
    static_assert(sizeof(Payload) == 3 * 4 + kMaxColors * 4, "Pie UI's layout has no padding");

    // A checked copy of the palette.
    struct Theme
    {
        uint32_t Count = 0; // colours to use: min(the payload's count, ours)
        std::array<uint32_t, kMaxColors> Colors{};
    };

    // Checks a payload and copies it into aOut. Refused (false, aOut unchanged): null, another
    // version, a count of 0 or above kMaxColors. aOurCount is this build's ImGuiCol_COUNT; only the
    // first min(count, aOurCount) colours are kept. The pointer is never kept.
    bool Copy(const void* aPayload, size_t aOurCount, Theme& aOut);

    // The "pie_ui_theme" setting (settings.json): off unless saved as true.
    constexpr const char* kSetting = "pie_ui_theme";
    bool FromSettings(const nlohmann::json& aSettings);
}
