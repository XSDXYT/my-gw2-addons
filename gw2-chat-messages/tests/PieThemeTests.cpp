// SPDX-License-Identifier: LGPL-3.0-only
// Standalone tests for src/PieTheme.cpp: Pie UI's theme payload (an untrusted input from another
// addon) is checked before it's read, and the setting is off unless saved as true.

#include <cstring>
#include <string>

#include <nlohmann/json.hpp>

#include "PieTheme.h"
#include "TestCheck.h"

using nlohmann::json;
using namespace PieTheme;

namespace
{
    Payload Sample(uint32_t aCount)
    {
        Payload p{};
        p.Version = kVersion;
        p.Accent  = 0xFF00FFFFu;
        p.Count   = aCount;
        for (uint32_t i = 0; i < kMaxColors; i++) p.Colors[i] = 0xFF000000u + i;
        return p;
    }

    void TestCopy()
    {
        Theme t;
        // Pie UI's ImGui has 53 colours here (ImGui 1.80's ImGuiCol_COUNT), ours too: all kept.
        Payload p = Sample(53);
        CHECK(Copy(&p, 53, t) && t.Count == 53 && t.Colors[0] == 0xFF000000u && t.Colors[52] == 0xFF000034u);
        CHECK(t.Colors[53] == 0); // nothing past the count

        // A newer ImGui on Pie UI's side (more colours): only ours are kept.
        p = Sample(58);
        CHECK(Copy(&p, 53, t) && t.Count == 53);
        // An older one (fewer): only its own.
        p = Sample(40);
        CHECK(Copy(&p, 53, t) && t.Count == 40 && t.Colors[40] == 0);
        // Exactly the cap is fine.
        p = Sample(kMaxColors);
        CHECK(Copy(&p, 200, t) && t.Count == kMaxColors);
    }

    void TestRefused()
    {
        Theme t;
        Payload good = Sample(53);
        CHECK(Copy(&good, 53, t));
        const Theme before = t;

        CHECK(!Copy(nullptr, 53, t));
        Payload p = Sample(53);
        p.Version = 2;
        CHECK(!Copy(&p, 53, t));
        p.Version = 0;
        CHECK(!Copy(&p, 53, t));
        p = Sample(0);
        CHECK(!Copy(&p, 53, t));
        p = Sample(kMaxColors + 1);
        CHECK(!Copy(&p, 53, t));
        p = Sample(0xFFFFFFFFu);
        CHECK(!Copy(&p, 53, t));
        p = Sample(53);
        CHECK(!Copy(&p, 0, t)); // nothing of ours to fill
        // A refused payload leaves the last good theme as it was.
        CHECK(t.Count == before.Count && t.Colors == before.Colors);

        // Another version is refused after reading only its first 4 bytes.
        const uint32_t onlyVersion = 7;
        CHECK(!Copy(&onlyVersion, 53, t));
    }

    void TestSetting()
    {
        CHECK(!FromSettings(json::object()));
        CHECK(!FromSettings(json::parse(R"({"pie_ui_theme": false})")));
        CHECK(!FromSettings(json::parse(R"({"pie_ui_theme": 1})")));
        CHECK(!FromSettings(json::parse(R"({"pie_ui_theme": "true"})")));
        CHECK(!FromSettings(json::array()));
        CHECK(FromSettings(json::parse(R"({"pie_ui_theme": true})")));
    }
}

void RunPieThemeTests()
{
    TestCopy();
    TestRefused();
    TestSetting();
}
