# GW2 Chat Messages

GW2 Chat Messages is a [Nexus](https://raidcore.gg/Nexus) addon for Guild Wars 2. It keeps your
chat macros in folders and types them into chat for you.

> **Early releases:** they're tested in game, but think of them as a beta: please
> [report](Reporting-a-Problem) anything odd. More screenshots for these pages are coming soon.

![The macro library window](../images/library-window.png)

## Pages

- [Installation](Installation): install the addon and set the keys it needs.
- [The macro library](The-Macro-Library): folders, macros, drag and drop.
- [Editing macros](Editing-Macros): lines, channels, whispers, squad broadcasts, raw text.
- [Sending macros](Sending-Macros): Send now, hotkeys and the quick menu.
- [Game keys](Game-Keys): how the hotkey warnings know your game and Nexus keys, which files
  are read (never changed), and how to keep them up to date.
- [Filters](Filters): limit a macro, or a whole folder, to game modes and maps.
- [Placeholders](Placeholders): `{time}`, `{random}`, `{map}` and more.
- [Import and export](Import-and-Export): share and back up macros, with a preview and undo.
- [Languages](Languages): show the addon in English, German, French, Spanish, or a language
  file of your own.
- [Files and data](Files-and-Data): where your macros are saved.
- [Backups and restore](Backups-and-Restore): backups on a schedule you choose, and putting
  one back.
- [Advanced options](Advanced-Options): the features kept behind one checkbox (text file links,
  cooldowns, Raw text and more), and why.
- [Safety and troubleshooting](Safety-and-Troubleshooting): how sending stays safe, and what the
  error messages mean.
- [Reporting a problem](Reporting-a-Problem): how to send a bug report or an idea, and what to put in it.
- [Frame rate](Frame-Rate): how the addon keeps from costing the game frames, how that's
  measured, and the results.
- [ArenaNet's policies](ArenaNet-Policies): the macro policy, what the addon is for (and not
  for), and the disclaimer.

## In short

1. Open the library by left-clicking the chat bubble icon in the Nexus bar. The first time, it
   opens by itself with the [example macros](The-Macro-Library#the-examples-folder) to look at
   and try, and a [welcome](The-Macro-Library#the-welcome-and-the-tour) that offers a short
   tour.
2. Make a macro: give it one or more lines, each with its own channel and message.
3. Send it with **Send now**, a hotkey of your own, or the quick menu (right-click the chat
   bubble icon).

## License

From the next release on, the addon is licensed under the GNU LGPL v3 (LGPL-3.0-only): see
[COPYING.LESSER](https://github.com/Marthisdil/GW2_Chat_Messages/blob/main/COPYING.LESSER) and
[COPYING](https://github.com/Marthisdil/GW2_Chat_Messages/blob/main/COPYING). The first release,
2026.12.09.0548, keeps the GPLv3 it was published under.

## Credits

The addon is modelled on [Chat Shorts](https://github.com/agaertner/bhm-chat-macros), a
[Blish HUD](https://www.blishhud.com) module by Nekres
([agaertner on GitHub](https://github.com/agaertner)): its feature set, and a few facts from it
(the chat commands in each game language, the channel colours, the name length limit). No code
was copied; this addon was written from scratch in C++ for Nexus.

Thank you to Delta and the RaidCore team for [Nexus](https://raidcore.gg/gw2/nexus), the addon
loader this addon runs in, and for the excellent Nexus API documentation
([Nexus on GitHub](https://github.com/RaidcoreGG/Nexus)).

To match [Pie UI](https://github.com/PieOrCake/pie_ui)'s theme, I use the cross-addon API that its
author, [PieOrCake](https://github.com/PieOrCake), publishes for other addons. Thank you for
making it available.
