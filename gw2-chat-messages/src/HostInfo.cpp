// SPDX-License-Identifier: LGPL-3.0-only
#include "HostInfo.h"

#include <windows.h>

#include <mutex>
#include <string>
#include <vector>

#include "Globals.h"
#include "Storage.h"

namespace
{
    std::mutex  s_Mutex;    // held only to copy the strings, never during the file read
    std::string s_Nexus;    // empty until read
    std::string s_System;   // set in Start()

    // Text from Wine: kept short and printable (it's pasted into reports).
    std::string Clean(const char* aText)
    {
        std::string out;
        for (const char* c = aText; c && *c && out.size() < 64; c++)
            out += (*c >= 0x20 && *c < 0x7F) ? *c : '?';
        return out;
    }

    std::string FindSystem()
    {
        const HMODULE nt = GetModuleHandleW(L"ntdll.dll");
        if (!nt) return {};
        std::string windows;
        // RtlGetVersion gives the real version (GetVersionEx answers what the game's manifest allows).
        using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
        if (const auto get = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(nt, "RtlGetVersion")))
        {
            RTL_OSVERSIONINFOW v{};
            v.dwOSVersionInfoSize = sizeof(v);
            if (get(&v) == 0)
                windows = "Windows " + std::to_string(v.dwMajorVersion) + "." + std::to_string(v.dwMinorVersion) + "." +
                          std::to_string(v.dwBuildNumber);
        }
        // Wine (and Proton) add these to their ntdll; Windows has neither.
        using WineVersionFn = const char*(CDECL*)();
        using WineHostFn    = void(CDECL*)(const char**, const char**);
        const auto wine = reinterpret_cast<WineVersionFn>(GetProcAddress(nt, "wine_get_version"));
        if (!wine) return windows;
        std::string out = "Wine " + Clean(wine());
        if (const auto host = reinterpret_cast<WineHostFn>(GetProcAddress(nt, "wine_get_host_version")))
        {
            const char* sys = nullptr;
            const char* rel = nullptr;
            host(&sys, &rel);
            if (sys && *sys) out += " on " + Clean(sys) + (rel && *rel ? " " + Clean(rel) : std::string());
        }
        if (!windows.empty()) out += " (as " + windows + ")";
        return out;
    }

    // The file version of aPath's version resource, or empty. Writer thread only (reads the file).
    std::string ReadVersion(const std::wstring& aPath)
    {
        DWORD ignored = 0;
        const DWORD size = GetFileVersionInfoSizeW(aPath.c_str(), &ignored);
        if (size == 0 || size > (1u << 20)) return {};
        std::vector<unsigned char> data(size);
        if (!GetFileVersionInfoW(aPath.c_str(), 0, size, data.data())) return {};
        VS_FIXEDFILEINFO* info = nullptr;
        UINT len = 0;
        if (!VerQueryValueW(data.data(), L"\\", reinterpret_cast<void**>(&info), &len) || !info ||
            len < sizeof(VS_FIXEDFILEINFO) || info->dwSignature != 0xFEEF04BD)
            return {};
        return HostInfo::FormatVersion(info->dwFileVersionMS, info->dwFileVersionLS);
    }
}

void HostInfo::Start()
{
    {
        std::string sys = FindSystem();
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_System = std::move(sys);
    }
    if (!g_Api || !g_Api->Localization_Translate) return;
    // The module that holds Nexus' API functions is Nexus itself (whatever its file is called).
    HMODULE mod = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(g_Api->Localization_Translate), &mod) || !mod)
        return;
    std::wstring path(MAX_PATH, L'\0');
    for (;;)
    {
        const DWORD n = GetModuleFileNameW(mod, path.data(), static_cast<DWORD>(path.size()));
        if (n == 0) return;
        if (n < path.size()) { path.resize(n); break; }
        if (path.size() >= 32768) return;
        path.resize(path.size() * 2);
    }
    Storage::Post([path] {
        std::string v = ReadVersion(path);
        if (v.empty()) return;
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_Nexus = std::move(v);
    });
}

std::string HostInfo::System()
{
    std::lock_guard<std::mutex> lock(s_Mutex);
    return s_System.empty() ? std::string("unknown") : s_System;
}

std::string HostInfo::NexusVersion()
{
    std::lock_guard<std::mutex> lock(s_Mutex);
    return s_Nexus.empty() ? std::string("unknown") : s_Nexus;
}
