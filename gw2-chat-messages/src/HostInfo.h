// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

#include <string>

// What the addon can tell about the program it runs in, for reports: the Nexus version and the
// system (Windows, or Wine/Proton on Linux or macOS).
// Nexus' API has no call for its own version, so it's read from the file version of the DLL the
// API functions live in (Properties > Details). Reading that touches the disk, so Start() hands it
// to the writer thread (Storage::Post); NexusVersion() only copies the result.
namespace HostInfo
{
    void Start();               // after Storage::Init: finds Nexus' DLL and reads its version later
    std::string NexusVersion(); // "0.12.3.0", or "unknown" (not read yet, or no version in the DLL)
    // "Windows 10.0.26100", or "Wine 9.0 on Linux 6.8.0 (as Windows 10.0.19045)", or "unknown".
    // Found in Start() from ntdll (RtlGetVersion, and Wine's wine_get_version exports): no disk.
    std::string System();

    // "1.2.3.4" from a file version's two 32-bit halves (VS_FIXEDFILEINFO). Inline, so the tests
    // use it without Nexus or windows.h (tests/ChecklistTests.cpp).
    inline std::string FormatVersion(unsigned long aMs, unsigned long aLs)
    {
        return std::to_string((aMs >> 16) & 0xFFFF) + "." + std::to_string(aMs & 0xFFFF) + "." +
               std::to_string((aLs >> 16) & 0xFFFF) + "." + std::to_string(aLs & 0xFFFF);
    }
}
