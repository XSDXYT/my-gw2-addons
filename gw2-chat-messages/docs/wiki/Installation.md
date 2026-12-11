# Installation

## What you need

- Guild Wars 2 (64-bit, as it is today).
- [Nexus](https://raidcore.gg/Nexus), the addon loader by Raidcore.

## Install

1. Install Nexus and start the game once, so it creates `<GW2>\addons\`.
2. Download `GW2_Chat_Messages.dll` from the
   [latest release](https://github.com/Marthisdil/GW2_Chat_Messages/releases/latest) and copy it into
   `<GW2>\addons\`.
3. Start the game. Nexus loads the addon, and a chat bubble icon appears in the Nexus bar
   (Quick Access).

![The chat bubble icon in the Nexus bar](../images/nexus-quick-access.png)

Nexus checks for updates from then on and offers each new release. Test builds are published
as GitHub pre-releases, which Nexus only offers if you opt in to them.

Every release is scanned on [VirusTotal](https://www.virustotal.com) before it's published: the
release's text on GitHub shows the DLL's SHA-256 and links to the scan report. To check that
your download is the same file, compare its hash with the one in the release text:

```powershell
Get-FileHash "<GW2>\addons\GW2_Chat_Messages.dll" -Algorithm SHA256
```

A Nexus update downloads the same file as the release.

## Set your chat keys in Nexus

The addon opens chat with your own game keys, through Nexus. It never guesses a key. Check these
in **Nexus > Options > Game Keybinds**, and make them match your game settings:

- **Chat** (needed for every macro).
- **Squad Broadcast** chat (only needed for squad broadcast lines, as commander).

<!-- screenshot: nexus-game-keybinds.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Chat key in Nexus > Options > Game Keybinds.*

If a key isn't set, the macro isn't sent and you get a message telling you which key is missing.

## Optional Nexus keybinds

In **Nexus > Options > Keybinds** you can set keys for:

- **Show/hide Chat Messages library**
- **Open Chat Messages quick menu**
- **Show/hide Chat Messages settings** (the addon's [Settings window](The-Macro-Library#settings))

None has a key by default. Your macro hotkeys are set in the addon itself (see
[Sending macros](Sending-Macros)), not here.

## Updating and removing

- To update, replace the DLL (or let Nexus update it). Your macros are kept, because they're
  stored in a separate folder (see [Files and data](Files-and-Data)).
- **What's new:** once after each update, a window lists what changed since the version you
  were running before (in English; it scrolls when it's long). A regular release shows the
  regular releases' notes only; a Dev test build (a pre-release) shows them all. Untick **Show what's new after each update**, in the window
  or on the addon's page in Nexus options, to turn it off.

<!-- screenshot: whats-new.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the What's new window after an update.*
- To remove the addon, delete the DLL. Delete `<GW2>\addons\GW2_Chat_Messages\` too if you don't want
  to keep your macros.
