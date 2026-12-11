// SPDX-License-Identifier: LGPL-3.0-only
#include "Hotkeys.h"

#include <windows.h>

#include <atomic>
#include <bitset>
#include <deque>
#include <mutex>

#include "Globals.h"
#include "Mumble.h"
#include "PerfRecorder.h"
#include "WorkQueue.h"

namespace
{
    constexpr size_t kMaxQueued = 8; // presses waiting for the render thread; extra ones are dropped

    Mumble::Data*    s_Mumble = nullptr;
    NexusLinkData_t* s_Nexus  = nullptr;

    std::atomic<bool> s_UiTyping{false};

    std::mutex                s_QueueMutex;
    std::deque<Hotkey::Combo> s_Queue;

    // Capture: 0 idle, 1 waiting for a key, 2 got one (s_Captured), 3 cancelled.
    std::atomic<int>      s_CaptureState{0};
    std::atomic<uint32_t> s_Captured{0};

    // Windows global shortcuts: checked on their own thread (RegisterHotKey for an instant), the
    // answers kept in s_Shortcuts. s_ShortcutGen counts the answers, so a list built from them
    // knows when to rebuild.
    WorkQueue                s_Probes;
    std::mutex               s_ShortcutMutex;
    Hotkey::ShortcutCache    s_Shortcuts;
    std::atomic<uint32_t>    s_ShortcutGen{0};

    bool KeyHeld(int aVk) { return (GetAsyncKeyState(aVk) & 0x8000) != 0; }

    // The probe thread: is aCombo another program's global shortcut? Asks Windows for it; if
    // Windows gives it to us, it's let go at once (nothing is pressed or sent).
    void ProbeShortcut(Hotkey::Combo aCombo)
    {
        uint32_t mods = 0, vk = 0;
        bool taken = false;
        if (Hotkey::ShortcutArgs(aCombo, mods, vk))
        {
            // While the combo's key or one of its modifiers is held, a press of it may be on its
            // way: the instant we hold the key, it would come to us, not the game. Ask later.
            if (KeyHeld(static_cast<int>(vk)) || (aCombo.Ctrl && KeyHeld(VK_CONTROL)) ||
                (aCombo.Alt && KeyHeld(VK_MENU)) || (aCombo.Shift && KeyHeld(VK_SHIFT)))
            {
                std::lock_guard<std::mutex> lock(s_ShortcutMutex);
                s_Shortcuts.Retry(aCombo);
                return;
            }
            constexpr int kProbeId = 0x4D43; // ids are per thread: this one is only ours
            if (RegisterHotKey(nullptr, kProbeId, mods, vk))
            {
                UnregisterHotKey(nullptr, kProbeId);
                // A press in that instant was posted to this thread: drop it.
                MSG msg;
                while (PeekMessageW(&msg, nullptr, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {}
            }
            else taken = GetLastError() == ERROR_HOTKEY_ALREADY_REGISTERED;
        }
        {
            std::lock_guard<std::mutex> lock(s_ShortcutMutex);
            s_Shortcuts.Set(aCombo, taken);
        }
        s_ShortcutGen++;
    }

    // Render thread only: keys already down when the capture started, and the missed-key check.
    std::bitset<256>  s_DownAtStart;
    Hotkey::MissedKey s_Missed;
    bool              s_LeftGame = false; // another window was in front during this capture

    bool Down(int aVk) { return (GetKeyState(aVk) & 0x8000) != 0; } // state as of this message
    bool DownNow(int aVk) { return (GetAsyncKeyState(aVk) & 0x8000) != 0; }

    void TakeBaseline()
    {
        for (int vk = 1; vk < 256; vk++) s_DownAtStart[vk] = DownNow(vk);
    }

    // Keys pressed in another program never count (GetAsyncKeyState sees every window).
    bool GameInFront()
    {
        DWORD pid = 0;
        const HWND fg = GetForegroundWindow();
        return fg && GetWindowThreadProcessId(fg, &pid) && pid == GetCurrentProcessId();
    }

    // A mouse button goes to the window under the cursor (another monitor, the taskbar, an overlay
    // like Blish HUD), which isn't always the one in front.
    bool CursorOverGame()
    {
        POINT pt{};
        if (!GetCursorPos(&pt)) return false;
        DWORD pid = 0;
        const HWND w = WindowFromPoint(pt);
        return w && GetWindowThreadProcessId(w, &pid) && pid == GetCurrentProcessId();
    }

    uint16_t KeyOf(UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        switch (uMsg)
        {
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (lParam & (LPARAM(1) << 30)) return 0; // auto-repeat while held
            return static_cast<uint16_t>(wParam);
        case WM_MBUTTONDOWN:
            return Hotkey::kVkMButton;
        case WM_XBUTTONDOWN:
            return GET_XBUTTON_WPARAM(wParam) == XBUTTON1 ? Hotkey::kVkXButton1 : Hotkey::kVkXButton2;
        default:
            return 0;
        }
    }

    UINT OnWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        (void)hWnd;
        [[maybe_unused]] const PerfRec::WndProcTimer perf; // the frame recorder (only while recording)
        const uint16_t key = KeyOf(uMsg, wParam, lParam);
        if (key == 0 || Hotkey::IsModifierKey(key)) return uMsg;

        Hotkey::Combo c;
        c.Key   = key;
        c.Ctrl  = Down(VK_CONTROL);
        c.Alt   = Down(VK_MENU);
        c.Shift = Down(VK_SHIFT);

        if (s_CaptureState.load() == 1)
        {
            if (key == Hotkey::kVkEscape && !c.HasModifier()) s_CaptureState = 3;
            else
            {
                s_Captured = c.Pack();
                s_CaptureState = 2;
            }
            return uMsg; // still passed on: we never block input
        }

        if (s_UiTyping) return uMsg;                                        // typing in an addon window
        if (s_Mumble && s_Mumble->Context.IsTextboxFocused) return uMsg;    // typing in game
        if (!s_Nexus || !s_Nexus->IsGameplay) return uMsg;                  // loading screen, character select

        {
            std::lock_guard<std::mutex> lock(s_QueueMutex);
            if (s_Queue.size() < kMaxQueued) s_Queue.push_back(c);
        }
        return uMsg; // never consumed
    }
}

void Hotkeys::Init()
{
    s_Mumble = static_cast<Mumble::Data*>(g_Api->DataLink_Get(DL_MUMBLE_LINK));
    s_Nexus  = static_cast<NexusLinkData_t*>(g_Api->DataLink_Get(DL_NEXUS_LINK));
    s_CaptureState = 0;
    {
        std::lock_guard<std::mutex> lock(s_QueueMutex);
        s_Queue.clear();
    }
    s_Probes.Start();
    g_Api->WndProc_Register(OnWndProc);
}

void Hotkeys::Shutdown()
{
    g_Api->WndProc_Deregister(OnWndProc);
    s_Probes.Stop(); // joins the probe thread
    s_CaptureState = 0;
    {
        std::lock_guard<std::mutex> lock(s_QueueMutex);
        s_Queue.clear();
    }
    s_Mumble = nullptr;
    s_Nexus  = nullptr;
}

void Hotkeys::SetUiTyping(bool aTyping) { s_UiTyping = aTyping; }

bool Hotkeys::PopPress(Hotkey::Combo& aOut)
{
    std::lock_guard<std::mutex> lock(s_QueueMutex);
    if (s_Queue.empty()) return false;
    aOut = s_Queue.front();
    s_Queue.pop_front();
    return true;
}

void Hotkeys::StartCapture()
{
    TakeBaseline();
    s_Missed.Reset();
    s_LeftGame = false;
    s_CaptureState = 1;
}
void Hotkeys::CancelCapture() { s_CaptureState = 0; }
bool Hotkeys::IsCapturing() { return s_CaptureState.load() == 1; }

bool Hotkeys::PopCapture(Hotkey::Combo& aOut, bool& aCancelled)
{
    int state = s_CaptureState.load();
    if (state != 2 && state != 3) return false;
    if (!s_CaptureState.compare_exchange_strong(state, 0)) return false;
    aCancelled = state == 3;
    aOut = Hotkey::Combo::Unpack(s_Captured.load());
    return true;
}

bool Hotkeys::PopMissed(double aNow, Hotkey::Combo& aOut)
{
    if (s_CaptureState.load() != 1) return false;
    if (!GameInFront())
    {
        s_Missed.Reset();
        s_LeftGame = true;
        return false;
    }
    if (s_LeftGame)
    {
        // Back in the game: a key still held from the other window only sends auto-repeats
        // (which the hook skips), so it counts as down at the start.
        TakeBaseline();
        s_LeftGame = false;
    }
    const bool winDown = DownNow(VK_LWIN) || DownNow(VK_RWIN); // Windows shortcuts go to Windows
    Hotkey::Combo down;
    for (int vk = 1; vk < 256; vk++)
    {
        const uint16_t key = static_cast<uint16_t>(vk);
        if (Hotkey::MissedIgnores(key)) continue;
        if (!DownNow(vk))
        {
            s_DownAtStart[vk] = false; // released: pressing it again counts
            continue;
        }
        if (s_DownAtStart[vk] || !down.Empty()) continue;
        if (winDown || (Hotkey::IsMouseKey(key) && !CursorOverGame()))
        {
            s_DownAtStart[vk] = true; // not ours: skipped until released
            continue;
        }
        down.Key = key;
    }
    if (!down.Empty())
    {
        down.Ctrl  = DownNow(VK_CONTROL);
        down.Alt   = DownNow(VK_MENU);
        down.Shift = DownNow(VK_SHIFT);
        if (Hotkey::MissedIsSystem(down))
        {
            s_DownAtStart[down.Key] = true;
            down = Hotkey::Combo();
        }
    }
    const Hotkey::Combo missed = s_Missed.Update(down, aNow);
    if (missed.Empty()) return false;
    int waiting = 1;
    if (!s_CaptureState.compare_exchange_strong(waiting, 0)) return false; // the hook got a key after all
    aOut = missed;
    return true;
}

Hotkey::EShortcut Hotkeys::WindowsShortcut(const Hotkey::Combo& aCombo, double aNow)
{
    bool due = false;
    Hotkey::EShortcut state;
    {
        std::lock_guard<std::mutex> lock(s_ShortcutMutex);
        state = s_Shortcuts.Get(aCombo, aNow, due);
        if (due && s_Probes.Running()) s_Shortcuts.Checking(aCombo, aNow);
        else due = false;
    }
    if (due) s_Probes.Post([aCombo] { ProbeShortcut(aCombo); });
    return state;
}

uint32_t Hotkeys::ShortcutGen() { return s_ShortcutGen.load(); }
