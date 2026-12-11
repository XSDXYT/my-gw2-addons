# Reporting a problem

Found a bug, or have an idea? Tell me on GitHub, in the addon's
[issues](https://github.com/Marthisdil/GW2_Chat_Messages/issues/new/choose). You need a (free)
GitHub account to send one.

## From an error in game

When the addon shows an error, its window has **Copy to clipboard**. Click it, and a small
window asks **Report it on GitHub?**:

- **Open the bug report form** opens the form in your web browser. Paste the error into **Error
  report** (Ctrl+V), then fill in what happened and the steps.
- **Not now** just closes the question. The error is still copied, so you can report it later.

In full screen, the browser opens behind the game: switch to it with Alt+Tab.

<!-- screenshot: report-github.png (docs/screenshots.md) -->
*Screenshot to come: the Report it on GitHub? window.*

The copied error already has the addon's version and build, the Nexus version, your system
(Windows, or Wine or Proton and the Linux or macOS version), Nexus' and the addon's language, the
time, what you did, the error and where you were in game. The addon can't see the game's own
language, so say it in the report if it isn't the same as Nexus'. When a macro couldn't be sent, it also has the setup check and your
last 10 sends (from the [send log](Sending-Macros#send-log): macro names and channels, never
what the lines say). Nothing is sent anywhere until you send the form yourself.

## Without an error window

Open the [bug report form](https://github.com/Marthisdil/GW2_Chat_Messages/issues/new?template=bug_report.yml)
and leave **Error report** empty, or paste the [send log](Sending-Macros#send-log) there (its
**Copy to clipboard**) when a hotkey or a send didn't do what you expected. Fill in **Addon
version** and **Build** by hand instead: they're
at the top of the addon's settings (the gear at the end of the library's toolbar, or Nexus >
Options > Chat Messages), for example "Chat Messages 2026.12.09.1951" and "Build abc1234,
2026-12-09 07:17 UTC".

## What helps most

- **The steps**, from opening the library: what you clicked and pressed, in order.
- **How often:** every time, sometimes, or once so far.
- **The macro's lines,** if it's about sending: each line with its channel (or, with
  [Advanced options](Advanced-Options) on, the macro's Raw text).
- **Your settings:** text size, language, and whether Advanced options is on.
- **A screenshot,** with character names hidden.

Take out anything private first. Whisper recipients can be replaced with `Name.1234`, and never
paste passwords or API keys.

## Ideas

Use the **Idea or request** form. Ideas are collected and discussed before anything is built,
and some won't fit, for example anything close to what
[ArenaNet's macro policy](ArenaNet-Policies) doesn't allow.
