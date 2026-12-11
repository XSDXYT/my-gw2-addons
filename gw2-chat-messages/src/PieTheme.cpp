// SPDX-License-Identifier: LGPL-3.0-only
#include "PieTheme.h"

#include <algorithm>
#include <cstring>

#include <nlohmann/json.hpp>

namespace PieTheme
{
    bool Copy(const void* aPayload, size_t aOurCount, Theme& aOut)
    {
        if (!aPayload) return false;
        // The version first: only a kVersion payload is known to be a whole Payload.
        uint32_t version = 0;
        std::memcpy(&version, aPayload, sizeof(version));
        if (version != kVersion) return false;
        Payload p{};
        std::memcpy(&p, aPayload, sizeof(p));
        if (p.Count == 0 || p.Count > kMaxColors) return false;
        const uint32_t n = static_cast<uint32_t>(std::min<size_t>({p.Count, aOurCount, kMaxColors}));
        if (n == 0) return false;
        aOut.Count = n;
        aOut.Colors.fill(0);
        std::copy(p.Colors, p.Colors + n, aOut.Colors.begin());
        return true;
    }

    bool FromSettings(const nlohmann::json& aSettings)
    {
        if (!aSettings.is_object()) return false;
        auto it = aSettings.find(kSetting);
        return it != aSettings.end() && it->is_boolean() && it->get<bool>();
    }
}
