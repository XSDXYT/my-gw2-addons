# Nexus addon library listing (draft)

The text for the addon's page in Nexus' addon library, to paste into Raidcore's
**Start a project** form after the first release is published. How to submit: Raidcore's
[Packaging and Distributing](https://raidcore.gg/gw2/guides/tools/nexus/addon-development/packaging-and-distribution)
guide, "Listing your addon in the Nexus library". Raidcore reviews every addon before it's
listed; only approved, public addons with a signature and a release source show in the game.

## Steps

1. Wait until the first Rel release is published on GitHub (its DLL is the download below).
2. Sign in at [raidcore.gg](https://raidcore.gg) and open
   [Start a project](https://raidcore.gg/gw2/addons/create).
3. Fill in the fields from the next section.
4. Declare the labels (see "Labels") and submit for review.
5. After approval, check that the addon shows in Nexus' in-game library and installs from it.

Updates need nothing more: every new GitHub release (numbers-only tag, one DLL, the same
signature) reaches players through Nexus.

## Form fields

| Field | Value |
|---|---|
| Name | GW2 Chat Messages |
| Short summary | Chat macros in folders: send one or more lines to any chat channel from a hotkey, a menu or a button. |
| Signature | `0x523CBA0E` (never changes; it's the value `GetAddonDef` returns) |
| Release source URL | `https://github.com/Marthisdil/GW2_Chat_Messages` |
| Direct download URL | `https://github.com/Marthisdil/GW2_Chat_Messages/releases/latest/download/GW2_Chat_Messages.dll` |
| Cover image | The quick bubble icon (`resources/icons/`), or a screenshot of the library window once it's taken (`docs/images/library-window.png`) |
| Categories | Chat, and Utility / quality of life (whichever of the form's categories are closest) |
| Custom URL | `/gw2/addons/chat-messages` |
| Website | `https://github.com/Marthisdil/GW2_Chat_Messages/wiki` |
| Visibility | Public |

## Labels

From Raidcore's [Addon Policy](https://raidcore.gg/gw2/addon-policy). A review can add a label
the author didn't declare, so declare honestly:

- **Macro Usage: yes.** The addon types chat messages for you when you press a hotkey, pick
  one from a menu or click a button. Each press sends one macro (its lines in order) and only
  chat: it never moves your character, uses skills or repeats on its own. See ArenaNet's macro
  policy note below.
- **Memory Access: no.** It reads only MumbleLink (through Nexus) and its own files, never the
  game's memory.
- **AI Notice: yes.** The code was written with AI help (the README's "AI Disclosure").

## Page content

Paste as the page's text (it's plain Markdown).

---

**GW2 Chat Messages** keeps your chat macros in a library you organise yourself, and types
them into chat for you, from a hotkey, a menu or a button.

> **First public release.** Sending, hotkeys, the quick menu, the editor, saving and backups
> have been tested in game; a few extras are still being tested. Think of this release as a
> beta: please report anything odd on
> [GitHub](https://github.com/Marthisdil/GW2_Chat_Messages/issues).

### What it does

- **Folders:** keep macros in folders up to 6 levels deep (expansion › map › event), drag and
  drop to arrange them, give folders a colour, and search by name, text or hotkey.
- **Multi-line macros:** each line goes to its own channel: say, map, party, squad (with squad
  broadcast as commander), team, guild 1–6, whisper, emote, reply, or the open chat tab.
  English, German, French and Spanish chat commands all work.
- **Three ways to send:** a hotkey (with Ctrl, Alt or Shift, mouse buttons 3 to 5 too), the
  quick menu (right-click the chat bubble icon or press its key: favourites and recent macros at
  the top), or **Send now** in the library. **Preview** shows exactly what would be typed.
- **Filters:** limit a macro or a folder to PvE, WvW or PvP and to certain maps, so one hotkey
  can do different things in different places.
- **Placeholders:** `{time}`, `{today}`, `{random 1 6}`, `{map}` and more, filled in as it's
  sent.
- **Import and export:** share a macro, a folder or your whole library as files or through the
  clipboard, with a preview and undo. Import your macros from Blish HUD's Chat Shorts module.
- **Safe for your keyboard and your frame rate:** keys go only to the game window, chat opens
  with your own Chat key, your modifiers are never pressed for you, and nothing fires while
  you're typing. While you play, the addon costs about 0.04 ms a frame
  ([how that's measured](https://github.com/Marthisdil/GW2_Chat_Messages/wiki/Frame-Rate)).
- **Also:** a trash bin, scheduled backups with restore, a send log, text size, and English,
  German, French and Spanish.

### Getting started

1. Install it from this page (or copy `GW2_Chat_Messages.dll` into `<GW2>\addons\`).
2. In Nexus > Options > Game Keybinds, set your **Chat** key (and **Squad Broadcast** if you're
   a commander): the addon uses them to open chat.
3. Left-click the chat bubble icon in the Nexus bar. The **Examples** folder shows what a macro
   can do, and a short tour walks you through the library.

The [wiki](https://github.com/Marthisdil/GW2_Chat_Messages/wiki) explains every feature.

### Macros and ArenaNet's policy

ArenaNet's macro policy allows macros while you're at the keyboard, as long as they don't
exploit the game or give an unfair advantage, and each one is a single action you start again
yourself. This addon only types chat: you start every send, one press sends a macro's lines
once, and it never uses skills, moves your character or sends while you're away. Read
ArenaNet's own pages, and how the addon fits them:
[ArenaNet's policies](https://github.com/Marthisdil/GW2_Chat_Messages/wiki/ArenaNet-Policies).

### Thanks

Modelled on [Chat Shorts](https://github.com/agaertner/bhm-chat-macros), the Blish HUD module by
Nekres. Thank you to Delta and the Raidcore team for Nexus.

---

## Before submitting, check

- The release is out, and the direct download URL above downloads the DLL.
- The ArenaNet policy paragraph matches the
  [ArenaNet-Policies](https://github.com/Marthisdil/GW2_Chat_Messages/wiki/ArenaNet-Policies)
  wiki page (it's the longer version; I kept this one short).
- The summary fits the form's length limit (it's 101 characters).
