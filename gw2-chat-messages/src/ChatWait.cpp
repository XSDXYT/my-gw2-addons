// SPDX-License-Identifier: LGPL-3.0-only
#include "ChatWait.h"

#include <algorithm>

#include <nlohmann/json.hpp>

#include "Localization.h"

namespace ChatWait
{
    int ClampDelay(int aSec) { return std::clamp(aSec, kMinDelaySec, kMaxDelaySec); }

    bool OnFromSettings(const nlohmann::json& aSettings)
    {
        if (!aSettings.is_object()) return false;
        const auto it = aSettings.find(kSetting);
        return it != aSettings.end() && it->is_boolean() && it->get<bool>();
    }

    int DelayFromSettings(const nlohmann::json& aSettings)
    {
        if (!aSettings.is_object()) return kDefaultDelaySec;
        const auto it = aSettings.find(kDelaySetting);
        if (it == aSettings.end() || !it->is_number_integer()) return kDefaultDelaySec;
        const int64_t v = it->get<int64_t>();
        return v < kMinDelaySec ? kMinDelaySec : v > kMaxDelaySec ? kMaxDelaySec : static_cast<int>(v);
    }

    const char* DropDetail(EDrop aWhy)
    {
        switch (aWhy)
        {
        case EDrop::None:       return "";
        case EDrop::Cancelled:  return TR("You cancelled it.");
        case EDrop::MapChanged: return TR("You changed map while it waited.");
        case EDrop::TimedOut:   return TR("Chat was open too long (60 s).");
        case EDrop::MacroGone:  return TR("The macro was deleted while it waited.");
        case EDrop::SettingOff: return TR("Waiting for chat was turned off.");
        }
        return "";
    }

    const char* DropAlert(EDrop aWhy)
    {
        switch (aWhy)
        {
        case EDrop::None:       return "";
        case EDrop::Cancelled:  return TR("%s wasn't sent: you cancelled it.");
        case EDrop::MapChanged: return TR("%s wasn't sent: you changed map.");
        case EDrop::TimedOut:   return TR("%s wasn't sent: chat was open too long.");
        case EDrop::MacroGone:  return TR("%s wasn't sent: it was deleted.");
        case EDrop::SettingOff: return TR("%s wasn't sent: waiting for chat was turned off.");
        }
        return "";
    }

    bool Waiter::Hold(uint64_t aMacroId, ESource aSource, uint32_t aMapId, double aNow)
    {
        if (Waiting() || aMacroId == 0) return false;
        m_MacroId  = aMacroId;
        m_Source   = aSource;
        m_MapId    = aMapId;
        m_Start    = aNow;
        m_Counting = false;
        return true;
    }

    Result Waiter::Base(double aNow) const
    {
        Result r;
        r.MacroId   = m_MacroId;
        r.Source    = m_Source;
        r.WaitedSec = std::max(0.0, aNow - m_Start);
        return r;
    }

    void Waiter::Reset()
    {
        m_MacroId  = 0;
        m_Counting = false;
    }

    Result Waiter::Drop(EDrop aWhy, double aNow)
    {
        if (!Waiting()) return {};
        Result r = Base(aNow);
        r.Action = EAction::Drop;
        r.Why    = aWhy;
        Reset();
        return r;
    }

    Result Waiter::Tick(const Facts& aFacts, int aDelaySec, double aNow)
    {
        if (!Waiting()) return {};
        if (!aFacts.MacroExists) return Drop(EDrop::MacroGone, aNow);
        // Map 0 = not known (MumbleLink not up yet): the first real map counts as the start's.
        if (m_MapId == 0) m_MapId = aFacts.MapId;
        else if (aFacts.MapId != 0 && aFacts.MapId != m_MapId) return Drop(EDrop::MapChanged, aNow);

        const bool ready = !aFacts.ChatOpen && aFacts.GameFocused && aFacts.InGameplay;
        if (!ready)
        {
            m_Counting = false; // the delay starts over once everything is back
            if (aNow - m_Start >= kGiveUpSec) return Drop(EDrop::TimedOut, aNow);
            Result r = Base(aNow);
            r.Action = EAction::Wait;
            return r;
        }
        // Ready: the delay runs. One already running when kGiveUpSec passes still finishes.
        if (!m_Counting)
        {
            m_Counting   = true;
            m_DelayStart = aNow;
        }
        const double left = ClampDelay(aDelaySec) - (aNow - m_DelayStart);
        Result r = Base(aNow);
        if (left <= 0.0)
        {
            r.Action = EAction::Send;
            Reset();
            return r;
        }
        r.Action      = EAction::Wait;
        r.Counting    = true;
        r.SecondsLeft = left;
        return r;
    }
}
