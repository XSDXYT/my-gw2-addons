// SPDX-License-Identifier: LGPL-3.0-only
#include "SendLog.h"

#include <algorithm>
#include <utility>

#include "Localization.h"

namespace SendLog
{
    uint64_t Log::Add(Entry aEntry)
    {
        m_Gen++;
        if (aEntry.Result == EResult::Ignored && !m_Entries.empty())
        {
            Entry& last = m_Entries.back();
            if (last.Result == EResult::Ignored && last.MacroId == aEntry.MacroId && last.From == aEntry.From &&
                last.Detail == aEntry.Detail)
            {
                last.Count++;
                last.Time = std::move(aEntry.Time);
                return last.Id;
            }
        }
        aEntry.Id    = m_NextId++;
        aEntry.Count = 1;
        m_Entries.push_back(std::move(aEntry));
        while (m_Entries.size() > kMaxEntries) m_Entries.pop_front();
        return m_Entries.back().Id;
    }

    bool Log::Finish(uint64_t aMacroId, EResult aResult, const std::string& aDetail)
    {
        for (auto it = m_Entries.rbegin(); it != m_Entries.rend(); ++it)
        {
            if (it->MacroId != aMacroId || it->Result != EResult::Sending) continue;
            it->Result = aResult;
            it->Detail = aDetail;
            m_Gen++;
            return true;
        }
        return false;
    }

    bool Log::Resolve(uint64_t aMacroId, EResult aResult, const std::string& aDetail)
    {
        for (auto it = m_Entries.rbegin(); it != m_Entries.rend(); ++it)
        {
            if (it->MacroId != aMacroId || it->Result != EResult::Waiting) continue;
            it->Result = aResult;
            if (!aDetail.empty()) it->Detail = aDetail;
            m_Gen++;
            return true;
        }
        return false;
    }

    void Log::Clear()
    {
        m_Entries.clear();
        m_Gen++;
    }

    const char* ResultWord(EResult aResult)
    {
        switch (aResult)
        {
        case EResult::Sending: return TR("Sending");
        case EResult::Sent:    return TR("Sent");
        case EResult::Failed:  return TR("Failed");
        case EResult::Refused: return TR("Refused");
        case EResult::Ignored: return TR("Ignored");
        case EResult::Waiting: return TR("Waiting for chat");
        case EResult::NotSent: return TR("Not sent");
        }
        return "";
    }

    const char* FromWord(EFrom aFrom)
    {
        switch (aFrom)
        {
        case EFrom::Library:   return TR("Send now");
        case EFrom::Hotkey:    return TR("Hotkey");
        case EFrom::QuickMenu: return TR("Quick menu");
        }
        return "";
    }

    std::string ToText(const Log& aLog, size_t aMax)
    {
        std::string out;
        size_t n = 0;
        for (auto it = aLog.Entries().rbegin(); it != aLog.Entries().rend() && n < aMax; ++it, ++n)
        {
            const Entry& e = *it;
            out += e.Time + "  " + ResultWord(e.Result);
            if (e.Count > 1) out += " x" + std::to_string(e.Count);
            out += "  \"" + e.Macro + "\" (" + FromWord(e.From);
            if (!e.Hotkey.empty()) out += " " + e.Hotkey;
            if (!e.Channels.empty()) out += ", " + e.Channels;
            out += ")";
            if (!e.Detail.empty()) out += ": " + e.Detail;
            out += "\r\n";
        }
        return out;
    }

    std::string ChannelSummary(const std::vector<MacroTree::Line>& aLines, bool aWhisperNames, size_t aMax)
    {
        std::vector<std::string> names;
        for (const MacroTree::Line& l : aLines)
        {
            std::string name;
            if (!l.UnknownChannel.empty()) name = l.UnknownChannel;
            else if (l.Channel == MacroTree::EChannel::Squad && l.SquadBroadcast) name = TR("Squad broadcast");
            else if (l.Channel == MacroTree::EChannel::Whisper && aWhisperNames && !l.WhisperTo.empty())
                name = Localization::Fmt(TR("W: %s"), l.WhisperTo.c_str());
            else name = Localization::Translate(MacroTree::ChannelLabel(l.Channel));
            bool seen = false;
            for (const std::string& s : names)
                if (s == name) { seen = true; break; }
            if (!seen) names.push_back(std::move(name));
        }
        std::string out;
        const size_t shown = aMax == 0 ? names.size() : std::min(names.size(), aMax);
        for (size_t i = 0; i < shown; i++) out += (i ? " + " : "") + names[i];
        if (shown < names.size()) out = Localization::Fmt(TR("%s + %zu more"), out.c_str(), names.size() - shown);
        return out;
    }
}
