# Changelog

All notable user-visible changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [2026.12.11.0600] - 2026-12-11 (Rel)

- 首个简体中文版本。菜单、设置、导览、错误提示和宏库操作默认显示简体中文。
- 内置简体中文字形，通过 Nexus 直链提供更新。

## [2026.12.09.1951] - 2026-12-09 (Rel)

### Changed
- **Version numbers are numbers only** (like `2026.12.09.1951`), without `.Rel` or `.Dev`
  at the end, everywhere: the options page, the Nexus log, `{nexus}` and the DLL's Properties.
- **The licence is now the GNU LGPL v3** (LGPL-3.0-only) instead of the GPLv3, from this release
  on. The DLL's Properties show it under Copyright. The 2026.12.09.0548 release keeps the GPLv3.

### Fixed
- **Special characters are typed the way the game takes them.** The game only accepts typed
  characters from your Windows code page (as from a keyboard), and characters such as – or “ ”
  were lost, ♥ arrived as "e", and a few letters (like č or ě) could even act as Enter or Escape
  halfway through a line. Now every character your code page has arrives as written. A line
  with one it doesn't have (★, ☀, ♥, emoji on most Western PCs) isn't sent: the editor and
  Preview name the characters, so you can take them out. Blish HUD can send them because it
  pastes; this addon never uses your clipboard.

## [2026.12.09.0548] - 2026-12-09 (Rel)

**First public release.** It's been tested in game, but think of it as a beta: please report
anything odd (the error window has a button for it, or see the wiki's "Reporting a problem").

### Added
- **A macro library in folders:** chat macros in folders nested up to 6 levels deep, or at the
  top level. Drag and drop, sort A-Z, search by name, line text, hotkey or note, colour a
  folder, and see each macro's channels at a glance. A starter **Examples** folder shows what a
  macro can do.
- **Multi-line macros:** each line goes to its own channel (say, map, party, squad, squad
  broadcast, team, guild 1-6, whisper, emote, reply, or whichever channel is open). Edit them
  line by line, or as raw text with English, German, French or Spanish chat commands. A line
  that's too long for chat can be split in two. **Send one line at random** picks one line per
  send instead of all of them.
- **Three ways to send:** hotkeys (with Ctrl, Alt or Shift, and mouse buttons 3-5), the
  **quick menu** (right-click the chat bubble icon, or a key you choose) with favourites and
  recently sent macros, and **Send now** with a **Preview** of exactly what would be typed. The
  editor warns when a hotkey is one of your game or Nexus keys.
- **Wait until I've finished typing in chat:** a macro sent from Send now or the quick menu
  waits while you're typing in chat, then goes a moment after you close it.
- **Filters:** limit a macro, or a whole folder, to PvE, WvW or PvP and to certain maps, so
  one hotkey can do different things in different places.
- **Placeholders:** `{time}`, `{today}`, `{random 1 6}`, `{map}` and more, filled in when the
  message is sent.
- **Import and export:** share or back up the whole library, a folder or one macro, as `.json`
  or `.txt` files or through the clipboard, with a preview first and an undo. Import a friend's
  whole library, or your macros from Blish HUD's Chat Shorts module. Imported macros can note
  where they came from.
- **Keeping your macros safe:** a trash bin, backups on a schedule you choose (or a weekly
  safety copy) with a Restore tab. A library saved by a newer version of the addon is opened
  read-only, never overwritten.
- **Help when something goes wrong:** a send log of your last sends and what happened to each,
  "Check my setup", and an error window that copies a report or opens a GitHub issue form.
- **First-run welcome and tour**, and "What's new" after an update.
- **Advanced options:** extras most players never need stay behind one checkbox: text file
  links, hotkey cooldowns, the Raw text tab, importing a whole library, keeping hotkeys on
  import, and refreshing the map list by hand.
- **Languages and looks:** English, German, French and Spanish (following Nexus or your own
  choice, and your own language files if you opt in), text size, and an optional Pie UI theme.

### Safety and frame rate
- **Game input is never touched outside the game window:** keys go only to the game, chat
  opens with your own Chat key, your Tab, Shift and Ctrl are never pressed or released for
  you, and a macro won't fire while you're typing. Hotkeys are read, never blocked.
- **Frame rate:** measured in game with a 1,065-macro library: about 0.04 ms a frame while you
  play, and nothing that touches the disk or the network runs on the game's render thread.
  The wiki's "Frame rate" page has the method and the numbers.
- **Security review:** every file the addon reads from someone else (imports, shared
  libraries, Blish HUD's database, language files, key files) was audited before this release;
  the findings were fixed, including five ways a crafted file could freeze the game.

The full development history before this release is in
[docs/development-history.md](https://github.com/Marthisdil/GW2_Chat_Messages/blob/main/docs/development-history.md).
