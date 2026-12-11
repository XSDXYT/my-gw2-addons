// SPDX-License-Identifier: LGPL-3.0-only
#include "PieUi.h"

#include <atomic>
#include <mutex>

#include "Globals.h"
#include "imgui.h"

namespace PieUi
{
    namespace
    {
        std::atomic<bool>     s_Loaded{false};
        std::atomic<uint32_t> s_Gen{0}; // 0 = no theme yet
        std::mutex            s_Mutex;  // guards s_Theme; held only for a copy of about 400 bytes
        PieTheme::Theme       s_Theme;
        std::atomic<uint32_t> s_Refused{0};

        // May run on any thread (Nexus calls subscribers on the raiser's thread).
        void OnReady(void*) { s_Loaded = true; }

        void OnTheme(void* aPayload)
        {
            PieTheme::Theme t;
            // Untrusted (another addon's): checked for null, version and count before it's read.
            if (!PieTheme::Copy(aPayload, ImGuiCol_COUNT, t))
            {
                if (s_Refused.fetch_add(1) == 0)
                    LogF(LOGL_WARNING, "Pie UI sent a theme this version can't read; its colours aren't used.");
                return;
            }
            {
                std::lock_guard<std::mutex> lock(s_Mutex);
                s_Theme = t;
            }
            s_Loaded = true; // a theme means it's there, even if its READY came before our Init
            uint32_t g = s_Gen.load();
            while (!s_Gen.compare_exchange_weak(g, g + 1 == 0 ? 1 : g + 1)) {}
        }
    }

    void Init()
    {
        g_Api->Events_Subscribe(PieTheme::kEvReady, OnReady);
        g_Api->Events_Subscribe(PieTheme::kEvTheme, OnTheme);
        // Pie UI answers at once if it's loaded; if it loads later, it raises both itself.
        g_Api->Events_Raise(PieTheme::kEvPing, nullptr);
        g_Api->Events_Raise(PieTheme::kEvRequestTheme, nullptr);
    }

    void Shutdown()
    {
        g_Api->Events_Unsubscribe(PieTheme::kEvTheme, OnTheme);
        g_Api->Events_Unsubscribe(PieTheme::kEvReady, OnReady);
    }

    bool Loaded() { return s_Loaded; }

    bool Get(PieTheme::Theme& aOut, uint32_t& aGen)
    {
        const uint32_t g = s_Gen.load();
        if (g == 0 || g == aGen) return false;
        std::lock_guard<std::mutex> lock(s_Mutex);
        aOut = s_Theme;
        aGen = g;
        return true;
    }
}
