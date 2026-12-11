// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// Embedded PNGs (resource type "PNG", as required by Nexus' Textures_*FromResource).
#define IDB_ICON        101
#define IDB_ICON_HOVER  102
#define IDB_GEAR        103 // the settings gear on the library's toolbar (white, tinted when drawn)

// Built-in language files (resource type "LOCALE"), from localization\ (docs/design.md, "Languages").
// en.json is the list of every English text: only its keys are accepted from other files.
#define IDR_LANG_EN     201
#define IDR_LANG_DE     202
#define IDR_LANG_FR     203
#define IDR_LANG_ES     204
#define IDR_LANG_ZH     205
#define IDR_ZH_GLYPHS   206
#define IDR_ZH_FONT     207

// CHANGELOG.md (resource type "NOTES"), for "What's new" after an update (docs/design.md, "Update notes").
#define IDR_CHANGELOG   301

// The test checklists' lists (resource types "TESTLIST" and "SHOTLIST"): docs\in-game-tests.md
// and docs\screenshots.md, only in builds made on the owner's PC (CHATMSG_PERF_RECORDER).
#define IDR_TESTLIST    401
#define IDR_SHOTLIST    402
