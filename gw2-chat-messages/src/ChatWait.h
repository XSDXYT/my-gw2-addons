// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Waiting for chat (docs/design.md, "Waiting for chat"): with the setting on, a macro started from
// Send now or the quick menu while the game's chat box is open is held here and sent once the
// player has finished typing: the chat box closed, the game in front and in gameplay, for the
// whole delay (2-10 s). One macro at a time. Dropped on a map change, after 60 s still waiting,
// or when the macro is gone. Hotkeys are never held (Ui.cpp). The render thread calls Tick once
// a frame while a macro waits; the sender (the input path) is unchanged and does its own checks
// when the macro is finally sent. Times are seconds on any steady clock (ImGui::GetTime()).
// No Nexus or ImGui dependency. Tested by tests/ChatWaitTests.cpp.

#include <cstdint>

#include <nlohmann/json_fwd.hpp>

namespace ChatWait
{
    constexpr const char* kSetting      = "wait_for_chat";     // settings.json: true or false
    constexpr const char* kDelaySetting = "wait_for_chat_sec"; // settings.json: whole seconds
    constexpr int    kMinDelaySec     = 2;
    constexpr int    kMaxDelaySec     = 10;
    constexpr int    kDefaultDelaySec = 2;
    constexpr double kGiveUpSec       = 60.0; // still waiting this long after the start: dropped

    // The delay as used: kMinDelaySec..kMaxDelaySec.
    int ClampDelay(int aSec);
    // The settings as saved: off unless saved as true; the delay clamped, the default if missing
    // or not a whole number.
    bool OnFromSettings(const nlohmann::json& aSettings);
    int  DelayFromSettings(const nlohmann::json& aSettings);

    // Where the held macro was started (it's sent with that place's rules).
    enum class ESource { Library, QuickMenu };

    // Why a held macro wasn't sent.
    enum class EDrop
    {
        None,
        Cancelled,  // Cancel in the box
        MapChanged, // the map changed while it waited
        TimedOut,   // still waiting kGiveUpSec after the start
        MacroGone,  // deleted or moved to the trash bin
        SettingOff, // the setting was turned off
    };

    // Why it wasn't sent, as whole sentences (translated, TR): for the send log ("You changed
    // map.") and for the alert, with %s for the macro's name ("%s wasn't sent: you changed map.").
    const char* DropDetail(EDrop aWhy);
    const char* DropAlert(EDrop aWhy);

    // What the game looks like this frame.
    struct Facts
    {
        bool     ChatOpen    = false; // MumbleLink IsTextboxFocused
        bool     GameFocused = false;
        bool     InGameplay  = false;
        uint32_t MapId       = 0;     // MumbleLink map id (0 = not known)
        bool     MacroExists = true;  // the held macro is still in the library (not the trash bin)
    };

    enum class EAction { Idle, Wait, Send, Drop };

    struct Result
    {
        EAction  Action      = EAction::Idle;
        uint64_t MacroId     = 0;
        ESource  Source      = ESource::Library;
        bool     Counting    = false; // Wait: the delay is running
        double   SecondsLeft = 0.0;   // Wait + Counting: until it's sent
        double   WaitedSec   = 0.0;   // Send / Drop: since it was held
        EDrop    Why         = EDrop::None; // Drop
    };

    class Waiter
    {
    public:
        // Holds the macro. False (nothing changes) when a macro already waits.
        bool Hold(uint64_t aMacroId, ESource aSource, uint32_t aMapId, double aNow);

        bool     Waiting() const { return m_MacroId != 0; }
        uint64_t MacroId() const { return m_MacroId; }

        // Lets the held macro go, unsent, for aWhy (Cancelled, SettingOff, ...). Returns the
        // Drop result for the log (Action Idle when nothing waited).
        Result Drop(EDrop aWhy, double aNow);

        // Once a frame while a macro waits. Send and Drop end the wait (the waiter is empty
        // afterwards); Wait says whether the delay is running and how long is left.
        Result Tick(const Facts& aFacts, int aDelaySec, double aNow);

    private:
        Result Base(double aNow) const;
        void   Reset();

        uint64_t m_MacroId    = 0;
        ESource  m_Source     = ESource::Library;
        uint32_t m_MapId      = 0;
        double   m_Start      = 0.0;
        bool     m_Counting   = false;
        double   m_DelayStart = 0.0;
    };
}
