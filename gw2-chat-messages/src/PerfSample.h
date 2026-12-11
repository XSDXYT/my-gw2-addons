// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// The frame recorder's sample library (docs/performance.md, "The frame recorder"): a big,
// made-up library to record the addon's cost with, much bigger than a real one. Like the
// recorder, it's only in builds made on the owner's PC (CHATMSG_PERF_RECORDER), plus the unit
// tests (CHATMSG_UNIT_TESTS); no published release has it.
// No Nexus or ImGui dependency. Tested by tests/PerfSampleTests.cpp.
//
// What's in it, so it exercises everything that runs per frame or per key press:
// - about 1,050 macros in 163 folders, every folder level down to the 6-level limit;
// - 1 to 5 lines a macro, and some with 20; long lines near the 199 limit; placeholders
//   ({time}, {random 1 100}, {map}); notes; filters (game modes and maps, on folders and macros);
// - 22 hotkeys, all Ctrl+Alt+Shift with F1-F12 or Num 0-9, so they're hard to press by accident;
// - lines only to Party, a whisper to a made-up name, or Squad without the broadcast: sending one
//   never reaches public chat (outside a party or squad the game just says you're not in one).
// English only: it's a test tool.

#if defined(CHATMSG_PERF_RECORDER) || defined(CHATMSG_UNIT_TESTS)

#include <cstddef>

#include "MacroTree.h"

namespace PerfSample
{
    // The top-level folder's name. It's found by this name (it has no reserved id).
    constexpr const char* kFolderName = "Perf sample library";
    // The made-up whisper recipient (no such character can exist: it has a space and a digit).
    constexpr const char* kWhisperTo = "Perf Nobody 1";

    // The sample folder at the top of the library, or nullptr.
    MacroTree::Node* Find(const MacroTree::Tree& aTree);

    // Adds the sample library as a new top-level folder and returns it. nullptr if it's already
    // there (Find) or couldn't be added.
    MacroTree::Node* Add(MacroTree::Tree& aTree);

    // How many macros and folders Add makes (the folder itself included).
    size_t MacroCount();
    size_t FolderCount();
}

#endif
