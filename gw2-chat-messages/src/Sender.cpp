// SPDX-License-Identifier: LGPL-3.0-only
#include "Sender.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <optional>
#include <utility>
#include <thread>

#include <random>

#include "CodePage.h"
#include "Globals.h"
#include "Localization.h"
#include "MapNames.h"
#include "Mumble.h"
#include "Placeholders.h"
#include "SendPlan.h"

namespace
{
    using Clock = std::chrono::steady_clock;
    using SendPlan::EStep;

    constexpr int kChatOpenTimeoutMs   = 750;
    constexpr int kChatCloseTimeoutMs  = 750;
    constexpr int kModifierWaitMs      = 500;
    constexpr int kWindowCallTimeoutMs = 1000;
    constexpr int kBindHoldMs          = 30;
    constexpr int kPollMs              = 10;
    constexpr int kFrameWaitTimeoutMs  = 1500; // a pause's frames must be drawn within this

    // --- Game state ----------------------------------------------------------------------------

    Mumble::Data*     s_Mumble   = nullptr;
    Mumble::Identity* s_Identity = nullptr;
    NexusLinkData_t*  s_Nexus    = nullptr;

    // Mumble is shared memory the game rewrites every frame: copy the bits we read.
    bool TextboxFocused() { return s_Mumble && s_Mumble->Context.IsTextboxFocused; }
    bool GameFocused()    { return s_Mumble && s_Mumble->Context.IsGameFocused; }
    bool InGameplay()     { return s_Nexus && s_Nexus->IsGameplay; }
    bool IsCommander()    { return s_Identity && s_Identity->IsCommander; }

    bool AnyModifierHeld()
    {
        const int keys[] = {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN};
        for (int k : keys)
            if (GetAsyncKeyState(k) & 0x8000) return true;
        return false;
    }

    template <class Pred>
    bool WaitUntil(Pred aPred, int aTimeoutMs, const std::atomic<bool>& aStop)
    {
        const auto until = Clock::now() + std::chrono::milliseconds(aTimeoutMs);
        while (!aPred())
        {
            if (aStop || Clock::now() >= until) return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(kPollMs));
        }
        return true;
    }

    // --- Running code on the game's window thread ----------------------------------------------
    // The worker posts a private message to the game window; our WndProc hook (which runs on the
    // window thread) picks it up, runs the queued call, and consumes the message. Keys and text
    // then reach the game exactly as from its own message loop, with nothing touching the OS
    // input state.

    std::atomic<HWND> s_Hwnd{nullptr};
    UINT              s_CallMsg = 0;

    std::mutex              s_CallMutex;
    std::condition_variable s_CallCv;
    std::function<void()>   s_Call;
    uint64_t                s_CallSeq  = 0; // id of the call waiting in s_Call
    uint64_t                s_CallDone = 0; // id of the last finished call
    uint64_t                s_CallFail = 0; // id of the last call that threw (counts as failed)

    UINT OnWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        (void)wParam;
        (void)lParam;
        if (!s_Hwnd.load()) s_Hwnd = hWnd;
        if (uMsg != s_CallMsg || s_CallMsg == 0) return uMsg; // everything else passes through untouched

        std::function<void()> call;
        uint64_t seq;
        {
            std::lock_guard<std::mutex> lock(s_CallMutex);
            call = std::move(s_Call);
            s_Call = nullptr;
            seq = s_CallSeq;
        }
        // We're inside the game's window procedure: an exception escaping here would end the game.
        // Catch everything; the worker sees the step as failed and aborts the macro safely.
        bool threw = false;
        try { if (call) call(); }
        catch (...) { threw = true; }
        {
            std::lock_guard<std::mutex> lock(s_CallMutex);
            s_CallDone = seq;
            if (threw) s_CallFail = seq;
        }
        s_CallCv.notify_all();
        return 0; // ours: don't pass it to the game
    }

    // Runs aCall on the window thread and waits for it. aCall must own its data (capture by value):
    // after a timeout the worker moves on while the call may still run later.
    bool OnWindowThread(std::function<void()> aCall)
    {
        const HWND hwnd = s_Hwnd.load();
        if (!hwnd || !s_CallMsg) return false;
        uint64_t seq;
        {
            std::lock_guard<std::mutex> lock(s_CallMutex);
            s_Call = std::move(aCall);
            seq = ++s_CallSeq;
        }
        if (!PostMessageW(hwnd, s_CallMsg, 0, 0))
        {
            std::lock_guard<std::mutex> lock(s_CallMutex);
            s_Call = nullptr;
            return false;
        }
        std::unique_lock<std::mutex> lock(s_CallMutex);
        const bool done = s_CallCv.wait_for(lock, std::chrono::milliseconds(kWindowCallTimeoutMs),
                                            [seq] { return s_CallDone >= seq; });
        if (!done && s_CallSeq == seq) s_Call = nullptr; // too late: don't run it
        return done && s_CallFail != seq;
    }

    // Window-thread helpers (only called inside OnWindowThread).
    void PostToGame(HWND h, UINT msg, WPARAM w, LPARAM l) { g_Api->WndProc_SendToGameOnly(h, msg, w, l); }

    // aBytes are already in the PC's code page (CodePage::ToBytes): GW2's window isn't a Unicode
    // window and reads WM_CHAR as one code page byte, as Windows hands it a keyboard's characters.
    // A whole UTF-16 unit lost its high byte there (SEC-045: č became Enter).
    void TypeBytes(HWND h, const std::string& aBytes)
    {
        for (char c : aBytes) PostToGame(h, WM_CHAR, static_cast<WPARAM>(static_cast<unsigned char>(c)), 1);
    }

    // A full key press as the game's message loop would see it: down, char, up.
    void PressKey(HWND h, UINT aVk, wchar_t aChar)
    {
        LPARAM scan = static_cast<LPARAM>(MapVirtualKeyW(aVk, MAPVK_VK_TO_VSC)) << 16;
        // End is an extended key: without the flag its scan code is the number pad's 1 key.
        if (aVk == VK_END) scan |= LPARAM(1) << 24;
        PostToGame(h, WM_KEYDOWN, aVk, 1 | scan);
        if (aChar) PostToGame(h, WM_CHAR, static_cast<WPARAM>(aChar), 1 | scan);
        PostToGame(h, WM_KEYUP, aVk, 1 | scan | (LPARAM(1) << 30) | (LPARAM(1) << 31));
    }

    // Converts on the worker, before anything is typed: a character the code page doesn't have is
    // never typed as something else. SendPlan already refused such a line; this is the backstop.
    enum class ETyped { Done, NoWindow, Untypeable };
    ETyped Type(const std::string& aText)
    {
        std::string bytes;
        if (!CodePage::ToBytes(aText, CodePage::kThisPc, bytes)) return ETyped::Untypeable;
        const HWND h = s_Hwnd.load();
        // Copying the bytes may throw (out of memory) here on the worker, where WorkerMain catches
        // it; the call itself runs inside OnWndProc's catch.
        return OnWindowThread([h, bytes] { TypeBytes(h, bytes); }) ? ETyped::Done : ETyped::NoWindow; // NOLINT(bugprone-exception-escape): see above
    }

    bool Key(UINT aVk, wchar_t aChar)
    {
        const HWND h = s_Hwnd.load();
        return OnWindowThread([h, aVk, aChar] { PressKey(h, aVk, aChar); });
    }

    // Backspace aCount times in one window-thread call (a chunk of SendPlan's ClearBox), as real
    // presses: down, the '\b' character, up.
    bool Backspaces(int aCount)
    {
        const HWND h = s_Hwnd.load();
        return OnWindowThread([h, aCount] { for (int k = 0; k < aCount; k++) PressKey(h, VK_BACK, L'\b'); });
    }

    // --- The worker ----------------------------------------------------------------------------

    std::thread             s_Thread;
    std::atomic<bool>       s_Stop{false};
    std::atomic<uint64_t>   s_Frames{0}; // frames drawn so far (FrameRendered), for the whisper pauses
    std::atomic<bool>       s_Busy{false};
    std::mutex              s_JobMutex;
    std::condition_variable s_JobCv;
    std::optional<std::vector<MacroTree::Line>> s_Job; // the macro's lines, placeholders not filled in yet
    uint64_t                s_JobMacro = 0;

    std::mutex      s_StatusMutex;
    Sender::Status  s_Status;
    std::atomic<uint64_t> s_StatusSeq{0}; // s_Status.Seq, readable without the lock

    void SetStatus(Sender::EState aState, size_t aLine, size_t aLines, const std::string& aMsg, uint64_t aMacro)
    {
        std::lock_guard<std::mutex> lock(s_StatusMutex);
        s_Status.State   = aState;
        s_Status.Line    = aLine;
        s_Status.Lines   = aLines;
        s_Status.Message = aMsg;
        s_Status.MacroId = aMacro;
        if (aState == Sender::EState::Done || aState == Sender::EState::Failed) s_StatusSeq = ++s_Status.Seq;
    }

    // Why the game isn't ready for us to type, or empty if it is.
    std::string NotReadyReason()
    {
        if (!s_Mumble || !s_Nexus)   return TR("Game data isn't available yet.");
        if (!InGameplay())           return TR("Not in game (loading screen or character select).");
        if (!GameFocused())          return TR("The game window isn't focused.");
        if (TextboxFocused())        return TR("A text box is open in game. Close it (or finish typing) and try again.");
        if (!s_Hwnd.load())          return TR("The game window isn't known yet. Try again in a moment.");
        return {};
    }

    // Closes chat if *we* left it open, so the game is back to normal. Never touches a chat box
    // the user opened themselves (e.g. a send refused because they're typing). At most one Escape
    // per macro: Mumble lags a frame behind, and a second Escape on the open game opens its menu.
    bool s_EscapeSent    = false;
    bool s_WeOpenedChat  = false; // set when we press the chat key, cleared once chat has closed

    void CloseChatIfOpen()
    {
        if (!s_WeOpenedChat || s_EscapeSent || !TextboxFocused()) return;
        s_EscapeSent = true;
        Key(VK_ESCAPE, 0x1B);
    }

    std::string Run(const SendPlan::Plan& aPlan, uint64_t aMacro)
    {
        size_t sent = 0;
        size_t currentLine = static_cast<size_t>(-1);
        size_t lineNumber = 0;

        for (const SendPlan::Step& step : aPlan.Steps)
        {
            if (s_Stop) return TR("Stopped.");
            if (step.Line != currentLine)
            {
                currentLine = step.Line;
                lineNumber++;
                SetStatus(Sender::EState::Sending, lineNumber, aPlan.LinesToSend, {}, aMacro);
            }
            const std::string where = Localization::Fmt(TR("Line %zu: "), static_cast<size_t>(step.Line + 1));

            switch (step.Type)
            {
            case EStep::OpenChat:
            case EStep::OpenSquadBroadcast:
            {
                // Never act while the user holds a modifier: Shift+Enter, Ctrl+... would change what our keys do.
                if (!WaitUntil([] { return !AnyModifierHeld(); }, kModifierWaitMs, s_Stop))
                    return where + TR("a Shift, Ctrl, Alt or Windows key is held down. Release it and try again.");
                const std::string why = NotReadyReason();
                if (!why.empty()) return where + why;

                const EGameBinds bind = step.Type == EStep::OpenChat ? GB_UiChatFocus : GB_UiSquadBroadcastChatFocus;
                if (!g_Api->GameBinds_IsBound(bind))
                    return step.Type == EStep::OpenChat
                        ? TR("Nexus doesn't know your \"Chat\" key. Set it in Nexus > Options > Game Keybinds.")
                        : TR("Nexus doesn't know your \"Squad Broadcast\" chat key. Set it in Nexus > Options > Game Keybinds.");
                g_Api->GameBinds_Press(bind);
                std::this_thread::sleep_for(std::chrono::milliseconds(kBindHoldMs));
                g_Api->GameBinds_Release(bind);
                s_WeOpenedChat = true;
                break;
            }
            case EStep::WaitChatOpen:
                if (!WaitUntil(TextboxFocused, kChatOpenTimeoutMs, s_Stop))
                    return where + TR("chat didn't open. Check your chat key in Nexus > Options > Game Keybinds.");
                break;
            case EStep::KeyEnd:
                // Only inside a focused chat box: End and Backspace mean nothing to us outside it.
                if (!TextboxFocused()) return where + TR("chat closed before typing.");
                if (!Key(VK_END, 0)) { CloseChatIfOpen(); return where + TR("couldn't reach the game window."); }
                break;
            case EStep::ClearBox:
            {
                if (!TextboxFocused()) return where + TR("chat closed before typing.");
                const uint64_t start = s_Frames.load();
                if (!Backspaces(std::clamp(step.Keys, 0, SendPlan::kClearChunk))) { CloseChatIfOpen(); return where + TR("couldn't reach the game window."); }
                // A frame between chunks: the game updates the box as it draws, and no frame does it all.
                if (step.Frames > 0 &&
                    !WaitUntil([start, n = static_cast<uint64_t>(step.Frames)] { return s_Frames.load() >= start + n; },
                               kFrameWaitTimeoutMs, s_Stop))
                {
                    if (s_Stop) return TR("Stopped.");
                    CloseChatIfOpen();
                    return where + TR("the game stopped drawing frames while typing; nothing more was typed and chat was closed.");
                }
                break;
            }
            case EStep::Type:
            {
                if (!TextboxFocused()) { return where + TR("chat closed while typing."); }
                const ETyped typed = Type(step.Text);
                if (typed == ETyped::Untypeable)
                {
                    CloseChatIfOpen();
                    return where + TR("it has characters that can't be typed into chat on this PC. Nothing more was typed and chat was closed.");
                }
                if (typed != ETyped::Done) { CloseChatIfOpen(); return where + TR("couldn't reach the game window."); }
                break;
            }
            case EStep::KeyTab:
                // Only ever inside a focused chat box, never on the open game (where Tab targets enemies).
                if (!TextboxFocused()) return where + TR("chat closed before the whisper message.");
                if (!Key(VK_TAB, L'\t')) { CloseChatIfOpen(); return where + TR("couldn't reach the game window."); }
                break;
            case EStep::KeyEnter:
                if (!TextboxFocused()) return where + TR("chat closed before sending.");
                if (!Key(VK_RETURN, L'\r')) { CloseChatIfOpen(); return where + TR("couldn't reach the game window."); }
                break;
            case EStep::WaitChatClosed:
                if (!WaitUntil([] { return !TextboxFocused(); }, kChatCloseTimeoutMs, s_Stop))
                {
                    CloseChatIfOpen();
                    return where + TR("the game didn't take the message; chat was closed.");
                }
                s_WeOpenedChat = false; // the game closed it: it's no longer ours to close
                sent++;
                break;
            case EStep::Pause:
            {
                // The time first (WaitUntil wakes early on a stop), then the frames: the game
                // processes our keys in its message loop and updates its chat boxes as it draws.
                const uint64_t start = s_Frames.load();
                WaitUntil([] { return false; }, step.Ms, s_Stop);
                if (s_Stop) return TR("Stopped.");
                if (step.Frames > 0 &&
                    !WaitUntil([start, n = static_cast<uint64_t>(step.Frames)] { return s_Frames.load() >= start + n; },
                               kFrameWaitTimeoutMs, s_Stop))
                {
                    if (s_Stop) return TR("Stopped.");
                    CloseChatIfOpen();
                    return where + TR("the game stopped drawing frames while typing; nothing more was typed and chat was closed.");
                }
                break;
            }
            }
        }
        (void)sent;
        return {};
    }

    // --- Placeholders: the outside world for Placeholders::Expand -------------------------------

    std::string Utf8(const wchar_t* aText, int aLen)
    {
        const int n = WideCharToMultiByte(CP_UTF8, 0, aText, aLen, nullptr, 0, nullptr, nullptr);
        if (n <= 0) return {};
        std::string s(static_cast<size_t>(n), '\0');
        WideCharToMultiByte(CP_UTF8, 0, aText, aLen, s.data(), n, nullptr, nullptr);
        return s;
    }

    Placeholders::Context PlaceholderContext()
    {
        SYSTEMTIME st{};
        GetLocalTime(&st);
        Placeholders::Context c;
        c.Year = st.wYear;
        c.Month = st.wMonth;
        c.Day = st.wDay;
        c.Hour = st.wHour;
        c.Minute = st.wMinute;
        wchar_t day[64] = {};
        const int n = GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", day, 64, nullptr);
        c.Weekday = n > 1 ? Utf8(day, n - 1) : std::string("Today");
        c.AddonVersion = std::string(kAddonName) + " " + kVersionText;
        c.Random = [](long long aMin, long long aMax) {
            // One per thread: the sender worker and Preview (render thread) can both roll at once.
            thread_local std::mt19937_64 rng{std::random_device{}()};
            return std::uniform_int_distribution<long long>(aMin, aMax)(rng);
        };
        c.MapName = [](std::string& aName, std::string& aError) {
            const uint32_t id = s_Mumble ? s_Mumble->Context.MapID : 0;
            return MapNames::Get(id, aName, aError);
        };
        return c;
    }

    // Fills in placeholders, then builds the steps (SendPlan::Prepare). Runs on the worker: {map}
    // may wait on the network. Returns the error, or "" with aPlan ready.
    std::string Prepare(const std::vector<MacroTree::Line>& aLines, SendPlan::Plan& aPlan)
    {
        aPlan = SendPlan::Prepare(aLines, IsCommander(), PlaceholderContext(), [] { return s_Stop.load(); });
        return aPlan.Error;
    }

    void WorkerMain()
    {
        for (;;)
        {
            std::vector<MacroTree::Line> lines;
            uint64_t macro = 0;
            {
                std::unique_lock<std::mutex> lock(s_JobMutex);
                s_JobCv.wait(lock, [] { return s_Stop.load() || s_Job.has_value(); });
                if (s_Stop) return;
                if (!s_Job) continue; // can't happen (the wait checks it), but never read an empty job
                lines = std::move(*s_Job);
                s_Job.reset();
                macro = s_JobMacro;
            }

            s_EscapeSent   = false;
            s_WeOpenedChat = false;
            SendPlan::Plan plan;
            std::string error;
            // An exception escaping this thread would end the game (std::terminate). Treat it as a
            // failed send: the same clean-up as any other failure below.
            try
            {
                error = Prepare(lines, plan);
                if (error.empty()) error = Run(plan, macro);
            }
            catch (const std::exception& e)
            {
                error = std::string(TR("Internal error while sending: ")) + e.what();
            }
            catch (...)
            {
                error = TR("Internal error while sending.");
            }
            if (error.empty())
            {
                SetStatus(Sender::EState::Done, plan.LinesToSend, plan.LinesToSend,
                          plan.LinesToSend == 1 ? std::string(TR("Sent 1 line."))
                                                : Localization::Fmt(TR("Sent %zu lines."), static_cast<size_t>(plan.LinesToSend)), macro);
            }
            else
            {
                CloseChatIfOpen();
                SetStatus(Sender::EState::Failed, 0, plan.LinesToSend, error, macro);
                LogF(LOGL_WARNING, "Send failed: %s", error.c_str());
            }
            s_Busy = false;
        }
    }
}

void Sender::Init()
{
    s_Mumble   = static_cast<Mumble::Data*>(g_Api->DataLink_Get(DL_MUMBLE_LINK));
    s_Identity = static_cast<Mumble::Identity*>(g_Api->DataLink_Get(DL_MUMBLE_LINK_IDENTITY));
    s_Nexus    = static_cast<NexusLinkData_t*>(g_Api->DataLink_Get(DL_NEXUS_LINK));
    s_CallMsg  = RegisterWindowMessageW(L"GW2ChatMessages.ZhCN.Sender.Call"); // unique; can't clash with the game's own
    s_Stop     = false;
    s_Busy     = false;
    SetStatus(EState::Idle, 0, 0, {}, 0);
    s_Thread   = std::thread(WorkerMain);
    g_Api->WndProc_Register(OnWndProc);
}

void Sender::Shutdown()
{
    {
        // Under the mutex, so the idle worker can't miss it between its check and its wait
        // (SEC-036): that wait has no timeout.
        std::lock_guard<std::mutex> lock(s_JobMutex);
        s_Stop = true;
    }
    s_JobCv.notify_all();
    // Bounded: the idle wait wakes on the notify above, and every wait during a send times out
    // (game steps ~1 s, a {map} download ~3 s per stage).
    if (s_Thread.joinable()) s_Thread.join();
    g_Api->WndProc_Deregister(OnWndProc);
    {
        std::lock_guard<std::mutex> lock(s_CallMutex);
        s_Call = nullptr;
    }
    s_Hwnd = nullptr;
    s_Mumble = nullptr;
    s_Identity = nullptr;
    s_Nexus = nullptr;
}

bool Sender::Start(uint64_t aMacroId, const std::vector<MacroTree::Line>& aLines, std::string& aError)
{
    if (s_Busy.exchange(true))
    {
        aError = TR("Already sending a macro.");
        return false;
    }
    // Placeholders and the plan are prepared on the worker (they may need the network); every
    // step there checks the game again, so this is only the quick "can we start at all" test.
    const std::string why = NotReadyReason();
    if (!why.empty())
    {
        s_Busy = false;
        aError = why;
        SetStatus(EState::Failed, 0, 0, aError, aMacroId);
        return false;
    }
    SetStatus(EState::Sending, 0, 0, {}, aMacroId); // Line 0: still preparing
    {
        std::lock_guard<std::mutex> lock(s_JobMutex);
        s_Job = aLines;
        s_JobMacro = aMacroId;
    }
    s_JobCv.notify_one();
    return true;
}

void Sender::FrameRendered()
{
    s_Frames.fetch_add(1);
}

Sender::Status Sender::GetStatus()
{
    std::lock_guard<std::mutex> lock(s_StatusMutex);
    return s_Status;
}

uint64_t Sender::StatusSeq() { return s_StatusSeq.load(); }

bool Sender::IsBusy() { return s_Busy.load(); }

SendPlan::Plan Sender::Preview(const std::vector<MacroTree::Line>& aLines)
{
    Placeholders::Context ctx = PlaceholderContext();
    // The render thread must never wait on the network: only names already in the cache.
    ctx.MapName = [](std::string& aName, std::string& aError) {
        const uint32_t id = s_Mumble ? s_Mumble->Context.MapID : 0;
        if (id == 0)
        {
            aError = TR("you're not on a map right now.");
            return false;
        }
        if (MapNames::Lookup(id, aName)) return true;
        MapNames::Request(id);
        aError = TR("the map's name is still being looked up. Try Preview again in a moment.");
        return false;
    };
    return SendPlan::Prepare(aLines, IsCommander(), ctx);
}
