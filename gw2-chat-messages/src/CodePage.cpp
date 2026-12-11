// SPDX-License-Identifier: LGPL-3.0-only
#include "CodePage.h"

#include <windows.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>

#include "ChatLine.h"

namespace CodePage
{
    namespace
    {
        unsigned Resolve(unsigned aCodePage) { return aCodePage == kThisPc ? GetACP() : aCodePage; }

        void AppendUtf8(uint32_t aCp, std::string& aOut)
        {
            if (aCp < 0x80) aOut += static_cast<char>(aCp);
            else if (aCp < 0x800)
            {
                aOut += static_cast<char>(0xC0 | (aCp >> 6));
                aOut += static_cast<char>(0x80 | (aCp & 0x3F));
            }
            else if (aCp < 0x10000)
            {
                aOut += static_cast<char>(0xE0 | (aCp >> 12));
                aOut += static_cast<char>(0x80 | ((aCp >> 6) & 0x3F));
                aOut += static_cast<char>(0x80 | (aCp & 0x3F));
            }
            else
            {
                aOut += static_cast<char>(0xF0 | (aCp >> 18));
                aOut += static_cast<char>(0x80 | ((aCp >> 12) & 0x3F));
                aOut += static_cast<char>(0x80 | ((aCp >> 6) & 0x3F));
                aOut += static_cast<char>(0x80 | (aCp & 0x3F));
            }
        }

        // One character's bytes in code page aPage (already resolved). False when the code page
        // doesn't have it: then nothing may be typed for it.
        bool Encode(uint32_t aCp, unsigned aPage, std::string& aOut)
        {
            aOut.clear();
            // ASCII is the same byte in every ANSI code page.
            if (aCp < 0x80)
            {
                aOut += static_cast<char>(aCp);
                return true;
            }
            // Broken UTF-8 comes in as U+FFFD (ChatLine::CodePointAt): refused, never guessed.
            if (aCp > 0x10FFFF || (aCp >= 0xD800 && aCp <= 0xDFFF) || aCp == 0xFFFD) return false;
            if (aPage == CP_UTF8)
            {
                AppendUtf8(aCp, aOut);
                return true;
            }

            wchar_t w[2];
            int n = 1;
            if (aCp < 0x10000) w[0] = static_cast<wchar_t>(aCp);
            else
            {
                const uint32_t v = aCp - 0x10000;
                w[0] = static_cast<wchar_t>(0xD800 + (v >> 10));
                w[1] = static_cast<wchar_t>(0xDC00 + (v & 0x3FF));
                n = 2;
            }

            char buf[16];
            BOOL usedDefault = FALSE;
            int len = WideCharToMultiByte(aPage, WC_NO_BEST_FIT_CHARS, w, n, buf, sizeof(buf), nullptr, &usedDefault);
            // Some code pages (GB18030 and a few others) take no flags: the round trip below still
            // catches a guess.
            if (len <= 0 && GetLastError() == ERROR_INVALID_FLAGS)
            {
                usedDefault = FALSE;
                len = WideCharToMultiByte(aPage, 0, w, n, buf, sizeof(buf), nullptr, nullptr);
            }
            if (len <= 0 || usedDefault) return false;

            // The bytes must give exactly this character back: no "best fit" stand-in (ā for a).
            wchar_t back[4];
            const int backLen = MultiByteToWideChar(aPage, MB_ERR_INVALID_CHARS, buf, len, back, 4);
            if (backLen != n || back[0] != w[0] || (n == 2 && back[1] != w[1])) return false;

            // Never a control byte, and never plain ASCII standing in for something else: what
            // SEC-045 was (č typed as Enter).
            for (int i = 0; i < len; i++)
            {
                const unsigned char c = static_cast<unsigned char>(buf[i]);
                if (c < 0x20 || c == 0x7F) return false;
            }
            if (len == 1 && static_cast<unsigned char>(buf[0]) < 0x80) return false;

            aOut.assign(buf, static_cast<size_t>(len));
            return true;
        }

        // The PC's code page doesn't change while the game runs: each BMP character is looked up
        // once. 0 = not yet, 1 = can be typed, 2 = can't.
        std::array<std::atomic<uint8_t>, 0x10000> s_ThisPc{};
    }

    bool CanType(uint32_t aCp, unsigned aCodePage)
    {
        if (aCp < 0x80) return true;
        std::string bytes;
        if (aCodePage != kThisPc || aCp >= 0x10000) return Encode(aCp, Resolve(aCodePage), bytes);
        std::atomic<uint8_t>& slot = s_ThisPc[aCp];
        const uint8_t known = slot.load(std::memory_order_relaxed);
        if (known != 0) return known == 1;
        const bool ok = Encode(aCp, GetACP(), bytes);
        slot.store(ok ? 1 : 2, std::memory_order_relaxed);
        return ok;
    }

    bool ToBytes(const std::string& aUtf8, unsigned aCodePage, std::string& aBytes, std::vector<uint32_t>* aMissing)
    {
        const unsigned page = Resolve(aCodePage);
        aBytes.clear();
        aBytes.reserve(aUtf8.size());
        bool ok = true;
        std::string one;
        for (size_t i = 0; i < aUtf8.size();)
        {
            uint32_t cp = 0;
            const size_t len = ChatLine::CodePointAt(aUtf8, i, cp);
            i += len > 0 ? len : 1;
            if (Encode(cp, page, one))
            {
                aBytes += one;
                continue;
            }
            ok = false;
            if (aMissing && std::find(aMissing->begin(), aMissing->end(), cp) == aMissing->end()) aMissing->push_back(cp);
        }
        return ok;
    }

    std::vector<uint32_t> Missing(const std::string& aUtf8, unsigned aCodePage, size_t aMax)
    {
        std::vector<uint32_t> out;
        for (size_t i = 0; i < aUtf8.size() && out.size() < aMax;)
        {
            uint32_t cp = 0;
            const size_t len = ChatLine::CodePointAt(aUtf8, i, cp);
            i += len > 0 ? len : 1;
            // Checked before CanType: characters above U+FFFF aren't remembered, and the editor
            // asks every frame, so a line of one emoji repeated costs one lookup, not hundreds.
            if (cp < 0x80 || std::find(out.begin(), out.end(), cp) != out.end()) continue;
            if (!CanType(cp, aCodePage)) out.push_back(cp);
        }
        return out;
    }

    std::string Describe(const std::vector<uint32_t>& aCps, size_t aMax)
    {
        std::string out;
        for (size_t i = 0; i < aCps.size(); i++)
        {
            if (i == aMax)
            {
                out += ", ...";
                break;
            }
            if (i > 0) out += ", ";
            const uint32_t cp = aCps[i];
            // Broken UTF-8 has no character to show.
            if (cp != 0xFFFD && cp <= 0x10FFFF && (cp < 0xD800 || cp > 0xDFFF))
            {
                AppendUtf8(cp, out);
                out += ' ';
            }
            char code[16];
            std::snprintf(code, sizeof(code), "(U+%04X)", static_cast<unsigned>(cp));
            out += code;
        }
        return out;
    }
}
