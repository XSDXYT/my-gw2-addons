// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Reads the player's game and Nexus key files (GameBinds.h) on the writer thread and hands the
// table to the render thread (docs/design.md, "Game keys"). The files are only ever opened for
// reading: never written, moved, renamed, deleted or copied. A file whose time and size are the
// same as last time isn't read again.

#include <cstdint>
#include <filesystem>
#include <memory>

#include "GameBinds.h"

namespace KeyFiles
{
    constexpr double kMaxAgeSec = 60.0; // Set... and the editor read again when the last read is older

    // AddonLoad, after Storage::Init: remembers the game folder (Nexus' Paths_GetGameDirectory) and
    // reads the files once. AddonUnload: forgets the table (the writer thread is Storage's).
    void Init();
    void Shutdown();

    // Render thread. Reads the files again on the writer thread when the last request was at
    // least aMaxAgeSec ago (0: now); while a read runs, it goes once more instead.
    void Refresh(double aNow, double aMaxAgeSec);
    // Render thread: the newest table (never null; the defaults until the first read is back).
    std::shared_ptr<const GameBinds::Table> Current();
    uint32_t Gen();    // changes when a new table arrives (only when a file changed)
    bool     Reading(); // a read is waiting or running

    // Where the game saves its bindings (Documents\Guild Wars 2\InputBinds), and Nexus' folder
    // (<GW2>\addons\Nexus). Empty when unknown. Both looked up once at Init: fine per frame.
    std::filesystem::path SavedFolder();
    std::filesystem::path NexusFolder();
}
