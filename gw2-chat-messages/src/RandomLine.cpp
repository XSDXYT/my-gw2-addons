// SPDX-License-Identifier: LGPL-3.0-only
#include "RandomLine.h"

namespace RandomLine
{
    size_t Choices(const std::vector<MacroTree::Line>& aLines)
    {
        size_t n = 0;
        for (const MacroTree::Line& l : aLines)
            if (!l.Message.empty()) n++;
        return n;
    }

    size_t Pick(const std::vector<MacroTree::Line>& aLines, size_t aLast, const std::function<size_t(size_t)>& aRoll)
    {
        std::vector<size_t> pool;
        pool.reserve(aLines.size());
        for (size_t i = 0; i < aLines.size(); i++)
            if (!aLines[i].Message.empty() && i != aLast) pool.push_back(i);
        // Only the last pick has text (or it's the only line): it's sent again.
        if (pool.empty()) return aLast < aLines.size() && !aLines[aLast].Message.empty() ? aLast : kNone;
        if (pool.size() == 1 || !aRoll) return pool[0];
        const size_t r = aRoll(pool.size());
        return pool[r < pool.size() ? r : pool.size() - 1];
    }

    std::vector<MacroTree::Line> Only(const std::vector<MacroTree::Line>& aLines, size_t aIndex)
    {
        std::vector<MacroTree::Line> out = aLines;
        for (size_t i = 0; i < out.size(); i++)
            if (i != aIndex)
            {
                out[i].Message.clear();
                out[i].WhisperTo.clear(); // not filled in either: a recipient's placeholder can't stop the send
            }
        return out;
    }
}
