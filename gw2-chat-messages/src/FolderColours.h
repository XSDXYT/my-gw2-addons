// SPDX-License-Identifier: LGPL-3.0-only
#pragma once
// Folder colours (docs/design.md, "Folder colours"): the palette a folder's name can be drawn in.
// A folder saves the palette's key ("blue") in macros.json, never RGB, so a later version can
// retune a colour without touching anyone's file. A key this version doesn't know (a newer
// version's colour) is kept by MacroTree and drawn in the default folder colour.
// No Nexus or ImGui dependency. Tested by tests/MacroTreeTests.cpp.

#include <cstddef>
#include <string>

namespace FolderColours
{
    struct Entry
    {
        const char* Key;   // saved in macros.json ("colour"); never changes once released
        const char* Label; // TX text: the swatch's tooltip
        float R, G, B;     // 0..1, light enough to read on dark themes (Nexus' and Pie UI's)
    };

    // The palette in the order the picker shows it (after "Default").
    const Entry* Palette();
    size_t Count();

    // The entry for a saved key; nullptr for "" (the default colour) and for a key this version
    // doesn't know.
    const Entry* Find(const std::string& aKey);
}
