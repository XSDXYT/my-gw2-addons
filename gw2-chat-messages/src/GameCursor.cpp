// SPDX-License-Identifier: LGPL-3.0-only
#include "GameCursor.h"

#include "CursorSize.h"
#include "imgui.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

namespace
{
    struct Seen
    {
        HCURSOR Cursor;
        float   Scale;
    };

    constexpr size_t kMaxSeen   = 32;  // the game uses a handful; forget them all past this
    constexpr int    kMaxBitmap = 512; // a bigger bitmap isn't read (the fallback is used)

    constexpr ULONGLONG kForgetMs = 30000;
    constexpr auto      kPollEvery = std::chrono::milliseconds(100); // a new size shows within a tenth of a second

    // Handed from the cursor thread to the render thread.
    std::atomic<float>    s_Shared{1.0f};   // the scale for the cursor showing (or the last one)
    std::atomic<unsigned> s_MeasuredCount{0}; // new cursors measured so far

    // The cursor thread only.
    std::vector<Seen> s_Seen;
    ULONGLONG         s_SeenSince = 0;
    HCURSOR           s_Last      = nullptr;
    bool              s_EverSeen  = false; // a cursor was seen showing at least once
    float             s_Fallback  = 0.0f;  // from Windows' cursor size, read once

    // Starting and stopping the thread.
    std::mutex              s_StopLock;
    std::condition_variable s_StopWake;
    bool                    s_Stop = false;
    std::thread             s_Thread;

    // The render thread only.
    unsigned           s_SeenCount = 0;
    float              s_Scale     = 1.0f;
    std::vector<float> s_Saved; // Nexus' MouseCursorScale, per Push

    float Fallback()
    {
        if (s_Fallback <= 0.0f)
        {
            CursorSize::Extent e;
            e.Right    = GetSystemMetrics(SM_CXCURSOR);
            e.Down     = GetSystemMetrics(SM_CYCURSOR);
            s_Fallback = CursorSize::ScaleFor(e);
        }
        return s_Fallback;
    }

    // A bitmap's pixels as 32-bit values, rows from the top. Empty on failure.
    std::vector<uint32_t> ReadBits(HDC aDc, HBITMAP aBitmap, int aWidth, int aRows)
    {
        std::vector<uint32_t> bits(static_cast<size_t>(aWidth) * static_cast<size_t>(aRows));
        BITMAPINFO bi{};
        bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth       = aWidth;
        bi.bmiHeader.biHeight      = -aRows; // top-down
        bi.bmiHeader.biPlanes      = 1;
        bi.bmiHeader.biBitCount    = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        if (GetDIBits(aDc, aBitmap, 0, static_cast<UINT>(aRows), bits.data(), &bi, DIB_RGB_COLORS) != aRows) bits.clear();
        return bits;
    }

    float Measure(HCURSOR aCursor)
    {
        ICONINFO ii{};
        if (!GetIconInfo(aCursor, &ii)) return Fallback();
        struct Free // GetIconInfo hands us copies of both bitmaps
        {
            ICONINFO& I;
            ~Free()
            {
                if (I.hbmMask) DeleteObject(I.hbmMask);
                if (I.hbmColor) DeleteObject(I.hbmColor);
            }
        } free{ii};

        BITMAP bm{};
        if (!ii.hbmMask || !GetObject(ii.hbmMask, sizeof(bm), &bm)) return Fallback();
        const bool mono  = ii.hbmColor == nullptr;
        const int  w     = bm.bmWidth;
        const int  maskH = bm.bmHeight;
        const int  h     = mono ? maskH / 2 : maskH;
        if (w <= 0 || h <= 0 || w > kMaxBitmap || maskH > kMaxBitmap) return Fallback();

        HDC dc = GetDC(nullptr);
        if (!dc) return Fallback();
        std::vector<uint8_t> visible;
        const std::vector<uint32_t> mask = ReadBits(dc, ii.hbmMask, w, maskH);
        if (!mask.empty())
        {
            if (mono)
            {
                const auto half = mask.begin() + static_cast<std::ptrdiff_t>(static_cast<size_t>(w) * static_cast<size_t>(h));
                visible = CursorSize::VisibleFromMono(std::vector<uint32_t>(mask.begin(), half),
                                                      std::vector<uint32_t>(half, half + (half - mask.begin())));
            }
            else
            {
                const std::vector<uint32_t> colour = ReadBits(dc, ii.hbmColor, w, h);
                if (!colour.empty()) visible = CursorSize::VisibleFromColour(colour, mask);
            }
        }
        ReleaseDC(nullptr, dc);
        if (visible.empty()) return Fallback();
        const CursorSize::Extent e = CursorSize::Measure(visible, w, h, static_cast<int>(ii.xHotspot), static_cast<int>(ii.yHotspot));
        if (e.Right <= 0 && e.Down <= 0) return Fallback();
        return CursorSize::ScaleFor(e);
    }

    // One look at the cursor, on the cursor thread.
    void Check()
    {
        CURSORINFO ci{};
        ci.cbSize = sizeof(ci);
        // Hidden (mouse look) or unknown: keep the last size, or Windows' cursor size before the first.
        if (!GetCursorInfo(&ci) || !(ci.flags & CURSOR_SHOWING) || !ci.hCursor)
        {
            if (!s_EverSeen) s_Shared.store(Fallback());
            return;
        }
        // The game makes new cursors when the interface size or mouse contrast changes, and a new
        // one could get a freed handle's value: forget what was measured every 30 s (cheap to redo).
        const ULONGLONG now = GetTickCount64();
        if (now - s_SeenSince >= kForgetMs)
        {
            s_Seen.clear();
            s_SeenSince = now;
            s_Last      = nullptr;
        }
        if (ci.hCursor == s_Last) return;
        s_Last     = ci.hCursor;
        s_EverSeen = true;
        const auto it = std::find_if(s_Seen.begin(), s_Seen.end(), [&](const Seen& s) { return s.Cursor == ci.hCursor; });
        if (it != s_Seen.end())
        {
            s_Shared.store(it->Scale);
            return;
        }
        const float scale = Measure(ci.hCursor);
        if (s_Seen.size() >= kMaxSeen) s_Seen.clear();
        s_Seen.push_back({ci.hCursor, scale});
        s_Shared.store(scale);
        s_MeasuredCount.fetch_add(1);
    }

    void Main()
    {
        std::unique_lock<std::mutex> lock(s_StopLock);
        while (!s_Stop)
        {
            lock.unlock();
            Check();
            lock.lock();
            s_StopWake.wait_for(lock, kPollEvery, [] { return s_Stop; });
        }
    }
}

void GameCursor::Init()
{
    s_Shared.store(Fallback()); // until the thread's first look
    {
        const std::lock_guard<std::mutex> lock(s_StopLock);
        s_Stop = false;
    }
    if (!s_Thread.joinable()) s_Thread = std::thread(Main);
}

void GameCursor::Shutdown()
{
    {
        const std::lock_guard<std::mutex> lock(s_StopLock);
        s_Stop = true;
    }
    s_StopWake.notify_all();
    if (s_Thread.joinable()) s_Thread.join();
}

bool GameCursor::NewFrame()
{
    s_Scale              = s_Shared.load();
    const unsigned count = s_MeasuredCount.load();
    const bool     came  = count != s_SeenCount;
    s_SeenCount          = count;
    return came;
}

void GameCursor::Push()
{
    ImGuiStyle& st = ImGui::GetStyle();
    s_Saved.push_back(st.MouseCursorScale);
    st.MouseCursorScale = std::max(st.MouseCursorScale, s_Scale);
}

void GameCursor::Pop()
{
    if (s_Saved.empty()) return;
    ImGui::GetStyle().MouseCursorScale = s_Saved.back();
    s_Saved.pop_back();
}
