// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// The in-game test and screenshot checklists (docs/design.md, "Test checklists"): the owner's
// to-do lists, docs/in-game-tests.md and docs/screenshots.md, read in the game so testing needs
// no tabbing out. Like the frame recorder, they're only in builds made on the owner's PC
// (CHATMSG_PERF_RECORDER; the .rc builds the two files in only then), plus the unit tests
// (CHATMSG_UNIT_TESTS): no published release has them. English only: they're test tools.
//
// This module reads the two markdown files, keeps the marks (pass / fail / skip and a note per
// check, "taken" per picture, each with the build it was made with and a hash of the text it
// was made against, so a changed check shows as changed), saves them as JSON
// (<addon>\checklist.json) and fills in the report template. No Nexus or ImGui dependency.
// Tested by tests/ChecklistTests.cpp, which also reads the real files, so a format change in
// them fails the tests.

#if defined(CHATMSG_PERF_RECORDER) || defined(CHATMSG_UNIT_TESTS)

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace Checklist
{
    // In the DLL's text, so tools\check_no_recorder.ps1 can tell a build has the checklists.
    // Keep it the same as in that script.
    extern const char kMarker[];

    constexpr const char* kResultsFile = "checklist.json";
    constexpr const char* kReportFile  = "checklist_report.txt"; // ReportFile, written with each save
    constexpr int         kFormat      = 1;
    constexpr size_t      kMaxNote     = 500;          // bytes in a note
    constexpr size_t      kMaxFile     = 1024 * 1024;  // checklist.json is refused beyond this

    // --- docs/in-game-tests.md -----------------------------------------------------------------

    struct Check
    {
        std::string Id;    // "A1", "J3b"
        std::string Title; // "Loading"
        std::string Text;  // the check's text, ready to show (markdown marks removed)
        std::string Hash;  // of its id, title and text as written
        bool        Retest = false; // its text starts with "*(re-test": it passed before and is due again
        std::vector<std::string> Commands; // the PowerShell commands in it (Commands), for Copy buttons
    };

    struct Session
    {
        std::string Letter;   // "A", "AA"
        std::string Title;    // "Loading and the library"
        std::string Intro;    // the text before its first check ("" if none)
        std::string Needs;    // from the Progress table ("" if not there)
        std::vector<std::string> Commands; // the PowerShell commands in its intro
        int         Priority = 0; // the "## Priority N" it's under
        std::vector<Check> Checks;
    };

    struct Tests
    {
        std::vector<Session>     Sessions; // in the file's order (run order)
        std::vector<std::string> Template; // the report template's lines
    };

    // Reads the to-do part (the "## Priority N" sections, up to "## Report template") and the
    // report template. Done checks are not read.
    Tests ParseTests(const std::string& aMarkdown);

    // --- docs/screenshots.md -------------------------------------------------------------------

    struct Shot
    {
        int         Number = 0;
        std::string File;   // "welcome.png"
        std::string What;   // what to capture, ready to show
        std::string UsedIn; // the wiki page
        std::string Status; // "Needed", "Captured (2026-11-30), retake"
        std::string Retake; // what to change, from the Retakes table ("" if none)
        std::string Hash;   // of its row (and retake note) as written
    };

    struct ShotGroup
    {
        std::string Title; // "1. First run and updates"
        std::string Setup; // the group's setup text
        std::vector<Shot> Shots;
    };

    // The pictures still to take (a status that isn't "Captured", or one that's a retake), by
    // group, from "## The list" to "## Retakes", with the Retakes table's notes.
    std::vector<ShotGroup> ParseShots(const std::string& aMarkdown);

    // --- The marks -----------------------------------------------------------------------------

    enum class EResult { None, Pass, Fail, Skip };

    struct Mark
    {
        EResult     Result = EResult::None;
        std::string Note;
        std::string Build; // the build stamp it was marked with
        std::string Hash;  // the check's hash then
    };

    struct ShotMark
    {
        bool        Taken = false;
        std::string Build;
        std::string Hash;
    };

    struct Results
    {
        std::map<std::string, Mark>     Checks; // by check id
        std::map<std::string, ShotMark> Shots;  // by file name
    };

    // checklist.json. False (and aError, in English) if it isn't valid; ids, names and notes
    // that don't pass the checks are left out.
    bool ParseResults(const std::string& aJson, Results& aOut, std::string& aError);
    std::string ResultsJson(const Results& aResults);

    // The mark was made against another version of the check's text (or picture's row).
    bool Stale(const Mark& aMark, const Check& aCheck);
    bool Stale(const ShotMark& aMark, const Shot& aShot);
    // Marked, and not stale.
    bool Done(const Results& aResults, const Check& aCheck);
    // Marked Pass, and not stale: the window hides it (it moves to Done in the docs with the next update).
    bool Passed(const Results& aResults, const Check& aCheck);

    // The report template filled in: on the "Build:" line, "(stamp from the log)" gets aBuild,
    // "(Nexus version)" aNexus, "(languages)" aLanguages and "(system)" aSystem (each only when given: a report
    // written by hand keeps the placeholder); each check id gets "ok", "FAIL", "skip" or
    // "changed" after it, and each line ends with its notes.
    std::string Report(const Tests& aTests, const Results& aResults, const std::string& aBuild,
                       const std::string& aNexus = std::string(), const std::string& aLanguages = std::string(),
                       const std::string& aSystem = std::string());
    // The pictures ticked as taken, by file name, for a message or a PR.
    std::string ShotsReport(const std::vector<ShotGroup>& aGroups, const Results& aResults, const std::string& aBuild);
    // checklist_report.txt: a line saying when it was written (aWritten, e.g. "2026-12-02 19:30
    // UTC"), then Report, a blank line and ShotsReport. A copy of the marks that can be read or
    // pasted without the game (after a crash, say); checklist.json stays the one that's read back.
    std::string ReportFile(const Tests& aTests, const std::vector<ShotGroup>& aGroups, const Results& aResults,
                           const std::string& aBuild, const std::string& aWritten,
                           const std::string& aNexus = std::string(), const std::string& aLanguages = std::string(),
                           const std::string& aSystem = std::string());

    // Markdown made readable as plain text: ** and ` removed, *(...)* unwrapped.
    std::string Plain(const std::string& aMarkdown);
    // Source lines of one paragraph (or one list item with its continuation lines) joined with a
    // single space, so the window wraps them at its own edge. Blank lines, list items, table rows,
    // headings, "Needs:" lines and code blocks keep their breaks.
    std::string Reflow(const std::string& aText);
    // A short hash (16 hex digits) of a text.
    std::string HashOf(const std::string& aText);

    // The commands to run in a text, for the windows' Copy buttons: each `...` span that is a
    // PowerShell script call ("powershell ...", or one naming a .ps1 file), in order, once each.
    std::vector<std::string> Commands(const std::string& aMarkdown);

    // A command ready to paste: a bare script call gets "powershell -NoProfile -ExecutionPolicy
    // Bypass -File " in front, and "<addon>" becomes the addon folder (the word in single quotes if
    // it then has anything but letters, digits and _-.:\/, so PowerShell reads it as plain text:
    // SEC-039). Run it in the repository folder (the scripts are tools\...).
    std::string FillCommand(const std::string& aCommand, const std::string& aAddonDir);

    // A note cut to kMaxNote bytes (at a whole UTF-8 character) with control characters removed.
    std::string CleanNote(const std::string& aNote);
}

#endif
