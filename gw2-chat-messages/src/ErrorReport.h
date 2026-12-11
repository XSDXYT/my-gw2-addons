// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Error messages shown in their own window (docs/design.md, "Error window"): what went wrong,
// what the user did to get it, and a text version for "Copy to clipboard" so it can be pasted
// into a bug report. No Nexus or ImGui dependency (tested by tests/ErrorReportTests.cpp).

#include <cstddef>
#include <string>
#include <vector>

namespace ErrorReport
{
    constexpr size_t kMaxQueued = 20; // older errors are dropped beyond this

    struct Report
    {
        std::string Action;  // what the user did, e.g. "Created a folder named "test" in "Raids""
        std::string Message; // the error itself
        std::string When;    // local time, "2026-11-21 14:03:22"
        std::string Where;   // where in game, e.g. "PvE, Lion's Arch (50)" ("" if unknown)
        bool        SetupHint = false; // a send failed: the window offers "Check my setup"
    };

    // The text copied to the clipboard: addon and version, time, what was done, the error, where,
    // "Check my setup"'s list when one is given (SetupCheck::ToText, CRLF lines), and the send
    // log's last entries when given (SendLog::ToText). aSystem, when given, is a "System:" line
    // under the first (Windows or Wine, Nexus' and the addon's language).
    std::string ToText(const Report& aReport, const std::string& aAddonVersion, const std::string& aSetup = std::string(),
                       const std::string& aSendLog = std::string(), const std::string& aSystem = std::string());

    // Adds a report to the end of the queue, unless it's the same action and message as the last
    // one (a repeated click). Keeps at most kMaxQueued, dropping the oldest.
    void Add(std::vector<Report>& aQueue, Report aReport);
}
