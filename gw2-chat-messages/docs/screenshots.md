# Screenshots

The screenshots the README and the wiki pages need. Each one has a placeholder in those pages,
marked with `<!-- screenshot: file-name.png -->` and a line "Screenshot to come".

## Where to put them

Save each screenshot as a PNG with exactly the file name below, in:

```
C:\Dropbox\~ Github\GW2_Chat_Messages\docs\images\
```

At each build, Claude checks that folder. Each new file replaces its placeholders with the
image, and its row is marked **Captured** and moves from the list to [Done](#done) at the bottom.
Nothing in the folder is overwritten. So the list only shows pictures still to take, and
[Retakes](#retakes) the ones to redo.

The list is kept up to date with every change, in the order described in
[How this list is ordered](#how-this-list-is-ordered-keep-it-this-way).

## Tips

- **Crop to the addon's window** (or the menu or dialog), with a little of the game around it.
  Win+Shift+S (Snipping Tool) works well with the game in windowed or borderless mode.
- **Hide names:** blur or crop out character names, account names and guild tags you don't want
  shown, especially in chat screenshots.
- Use made-up example macros (like the ones suggested below), not private ones.
- **Advanced options** (options page, General tab) is off on a new install, and most pictures
  are taken that way. A row that needs it ticked says so.
- Keep the game's default UI size, the Nexus default font, the addon's **Text size** on Nexus font,
  the size it starts with (except for `text-size.png`) and its **Language** on English (except for `library-german.png`),
  so the pictures match what most players see.
- Take a whole group in one sitting: its first line says what to set up.
- PNG, ideally under 1 MB each.

## How this list is ordered (keep it this way)

Owner, 2026-11-27. The pictures are grouped by the part of the addon they show and the setup they
need, so one sitting covers a whole group. The groups are in the order to take them (each
builds on the setup of the ones before), and the rows in each group in the order the screens
come up. With every change:

- **A new picture** goes into the group of its screen, placed where its screen comes up; when
  none fits, a new group goes where its setup fits the order.
- **The `#` is the picture's id:** it's never reused or renumbered, and a new picture takes the
  next one (the last given is 67).
- **A row whose screen changed** gets a new description, and goes back to **Needed** (moving
  from [Done](#done) to its group) if its picture is out of date.
- Each group says what to set up first; keep that line current when a row is added or moved.

## The list

### 1. First run and updates

A fresh addon folder (rename yours first, as in-game check W1 does), **Advanced options** off. `whats-new.png` needs a build with a changelog section of its own (in-game check W4). Put your own folder back afterwards.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 44 | `welcome.png` | A first run (with **Advanced options** off): the library window open by itself with the Examples folder in it, and the **Welcome to Chat Messages** window in front (its one page: the Examples folder, "Take a short tour...?", the line about the gear and the chat bubble's Settings, **Take the tour** / **Not now**). | The macro library | Captured (2026-11-30), retake |
| 45 | `tour-step.png` | The tour on step 4 ("Send now and Preview"): `Hello` selected, its header outlined in yellow, and the step's box beside it, with the same yellow border and a solid background, showing "Step 4 of 8", **Back**, **Next** and **Skip the tour**. | The macro library | Captured (2026-11-30), retake |
| 46 | `whats-new.png` | **What's new in Chat Messages** after an update: a version's title, headings and bullets, the scrollbar, **Show what's new after each update** ticked and **Close**. | Installation | Needed |
| 31 | `starter-library.png` | The library on a first run, after **Not now** in the welcome: the **Examples** folder open with Basics, Placeholders and Filters (and Filters' two sub-folders) expanded, one example macro (e.g. Two channels) selected in the editor. Basics now has **Welcome (random)** with its `[random (3)]` tag (2026-12-06). | The macro library | Captured (2026-11-30), retake |

### 2. The library window

Your own library, with a few folders (e.g. *Raids › Wing 3*, *WvW*, *Guild*, a folder with a filter) and the examples. **Advanced options** off. For `folder-colours.png` give three folders a colour (and set them back afterwards if you like). For `channel-tags.png` tick **Show each macro's channels after its name** (gear > Library), and untick it afterwards: the other pictures are taken without it. Take `text-size.png` last, then set the text size back to Nexus font.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 6 | `tree-context-menu.png` | Right-click menu on a folder in the library tree (shows **Move up** / **Move down**, the new **Move to...**, Export, Import into this folder, Sort...). The menu has a new item (2026-11-30). | The macro library | Captured (2026-11-30), retake |
| 50 | `move-to.png` | Right-click a macro inside a folder > **Move to...**: the **Move to...** window (its first line names the macro) with **Top level** and the folders indented as a tree, one folder picked (highlighted), the folder it's in now greyed out (hover it so the tooltip "It's in this folder now." shows), and **Move** / **Cancel** at the bottom. | The macro library | Needed |
| 52 | `import-export-menu.png` | The toolbar's **Import and export** menu open (**Import...**, **Export all**, **Export some...**, **Exports folder**), the mouse over one so its tooltip shows, with the toolbar's groups visible behind it (since 2026-12-02 the last group is **Send log** and the gear). | Import and export | Needed |
| 58 | `channel-tags.png` | With **Show each macro's channels after its name** ticked (gear > Library tab): the library tree with four or five macros showing their channels in grey after the name, e.g. `[Squad broadcast]`, `[Party + Say]`, `[Map]`, `[W: Name]` (blur the name, or use a made-up one), one with a hotkey and one favourite (`*`) so the order shows. Crop to the tree. | The macro library | Needed |
| 53 | `tree-preview.png` | The mouse resting on a macro in the library tree (one with two channels and a short note, e.g. **Two channels**): its preview tooltip with the note in grey and each line with its channel. Crop to the tree and the tooltip. | The macro library | Needed |
| 17 | `text-size.png` | The library window at the biggest text size, with the Settings window's **Text size** dropdown (gear > Look and language tab) open in front of it. The dropdown left the toolbar (2026-11-30). | The macro library | Captured (2026-11-30), retake |
| 62 | `folder-colours.png` | The library with three or four top-level folders in different colours (e.g. *Raids* red, *WvW* green, *Guild* blue, one left on the default pale yellow) and one of them selected: its details show the **Colour:** row with **Default** and the eight squares, the chosen one framed, under **Favourite**. Crop to the library window. | The macro library | Needed |
| 54 | `tree-grab-handles.png` | Dragging a macro by its grab handle (the dotted column at the tree's left edge): the drop line between two rows, or a folder framed for "into", and the drag tooltip showing the macro's name and "Above ..." / "Into ...". Crop to the tree. | The macro library | Needed |
| 37 | `folder-filters.png` | The library with two or three folders that have filters, showing their tags (`Roaming  [WvW]`, `LA  [1 map]`), one of them dimmed because it isn't active here, and that folder selected: its details show **Where it's active** open with WvW ticked, a map listed, and "Not active here". | Filters | Captured (2026-11-30), retake |
| 20 | `search.png` | The library tree while searching: a word typed in the **Search** box (e.g. `stack`), the "Found: ..." line, an opened folder path with a highlighted match, and one macro marked "(found in its lines)". Crop to the tree pane. | The macro library | Captured (2026-11-30), retake |
| 19 | `trash-bin.png` | The library with the **Trash bin (F/M)** opened at the bottom of the tree (two or three items, one a folder), one item selected so the details pane shows **Restore** / **Delete permanently...**. | The macro library | Captured (2026-11-30), retake |

### 3. The macro editor

One macro selected, with 3-4 lines (a say line, a whisper, a squad line with **Broadcast**), a placeholder, a filter and a hotkey. **Advanced options** off. For `key-steps.png`, remove `"game_keys_asked"` from `settings.json` first (game closed); for `key-clash.png` and `hotkey-game-key.png`, saved bindings (Options > Control Options > **Save Bindings**) read by the addon.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 7 | `macro-editor-lines.png` | With **Advanced options** off (the default): the macro editor's **Lines (n)** rows with 3-4 lines, each starting with its grab handle (dots, 2026-12-01): a say line, a whisper with its **Recipient** box in the row, a squad line with **Broadcast** ticked, each with its count, up/down arrows and **X** on the right (ideally one long line with a yellow count). | Editing macros | Needed |
| 55 | `line-drag.png` | Dragging line 1 of a 3-line macro by its grab handle: the drop line between lines 2 and 3 (or under 3), and the tooltip with "Line 1:", the line in its channel colour and "Below line 3". | Editing macros | Needed |
| 67 | `random-line.png` | With **Advanced options** off: a macro with 3 greetings to Say and **Send one line at random** ticked above its lines, the grey "Each send picks one of these lines." under it, and in the library its row with `[random (3)]` after the name (channel tags off) or `[random (3), Say]` (on); ideally the status line "Sent line 2 of 3 (picked at random)." after a **Send now**. | Editing macros | Needed |
| 48 | `split-long-line.png` | With **Advanced options** off: a macro's **Lines (n)** rows with one line over 199 characters: its red count, the red "Over 199 characters: this line won't be sent." under it and the **Split into two lines** button, ideally with its tooltip showing. | Editing macros | Needed |
| 12 | `placeholders-tooltip.png` | The tooltip from hovering **Placeholders (?)** in the editor: `{time}` to `{nexus}`, with the line about other `{ }` text under it (no `{txt}` or `{json}` any more). | Placeholders | Needed |
| 29 | `send-preview.png` | The macro editor after **Preview** on a 2-3 line macro with a whisper and a placeholder: each line's channel and typed text under the buttons, the whisper's "then Tab, then:" row, the note about placeholders, and **Close preview**. | Sending macros | Needed |
| 9 | `send-status.png` | The editor after **Send now**, with the status line ("Sent 3 lines." or "Sending line 2 of 3...") under the header with the **Send now** and **Preview** buttons, in normal text (not yellow, 2026-11-30). A successful send: errors now show in the error window instead. | Sending macros | Needed |
| 11 | `filters.png` | **Where it's active** opened: game modes ticked, two or three maps listed by name, and the "Active here" line. | Filters | Needed |
| 25 | `filter-map-search.png` | **Where it's active** opened with `lion` typed in **Find a map by name or id**: the list of matches ("Lion's Arch - Kryta (50)", one marked "(been there)"), and the **Maps you've been to** dropdown next to it. | Filters | Needed |
| 10 | `hotkey-set.png` | The open **Hotkey and favourite** section of a macro: its **Hotkey:** row with a hotkey set (e.g. Ctrl+F1) and its **Change...** / **Clear** buttons, ideally with the "Also set on: ... Where both are active, this hotkey sends nothing." warning (two macros active in the same place with the same hotkey). | Sending macros | Needed |
| 59 | `key-steps.png` | The "Your game keys" pop-up from the first **Set...**: the line about reading the game keys (never changing them), the three steps (Options (F11) > Control Options, **Save Bindings**, **Done, read them now**), the grey line under them and the **Done, read them now** / **Not now** buttons. | Game keys | Needed |
| 60 | `key-clash.png` | The "This key is already used" pop-up after pressing a key that's a game key for **Set...** (e.g. F1 or Ctrl+T): "You pressed ... for "<macro>"...", the yellow line `... is "<action>" in your game keys (from your saved bindings, date), so pressing it does both.`, the grey line about it being only a warning, and **Use it anyway** / **Pick another key**. | Game keys | Needed |
| 26 | `hotkey-game-key.png` | The open **Hotkey and favourite** section of a macro (header ending "(it's a game key)"): its **Hotkey:** row set to one of your game keys (e.g. F1 or Ctrl+T), with the yellow note `F1 is "Profession skill 1" in your game keys (from your saved bindings, date)...` under it (2026-12-03: it used to say "In GW2's default keys"). | Sending macros | Needed |
| 42 | `editor-note.png` | A macro selected in the library, its **Note** section open (under **Where it's active** and **Hotkey and favourite**) with the grey "What it's for..." line and a two-line note in the box (e.g. "Before each boss" / "Needs commander tag"). | Editing macros | Needed |

### 4. The macro editor with Advanced options on

Tick **Advanced options** (options page, General tab). The same macro, linked to a text file, with a cooldown. Take `advanced-off-macro.png` last, after unticking the box again.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 43 | `editor-advanced.png` | With **Advanced options** ticked: a macro's editor scrolled to the bottom, the **Advanced** section open: **Edit the lines as:** Lines / Raw text, **Cooldown:** and **Text file link: none** with its box and **Link**. | Advanced options, Editing macros | Needed |
| 8 | `macro-editor-raw.png` | With **Advanced options** ticked (options page, General tab): the same macro edited as **Raw text** (chosen in the **Advanced** section), with the **Will send:** list under it. | Editing macros | Needed |
| 30 | `hotkey-cooldown.png` | With **Advanced options** ticked (options page, General tab): the macro editor's **Advanced** section open with the **Cooldown:** row showing a value (e.g. 10 seconds) and the yellow "(N s left)" just after a hotkey send, and the **Hotkey and favourite** header above showing the hotkey. | Sending macros | Needed |
| 16 | `link-file.png` | With **Advanced options** ticked on the options page: a macro's **Advanced** section opened at the bottom, its **Text file link** part with a file linked ("In step") and the Open file / Open folder / Unlink buttons. | Advanced options | Needed |
| 40 | `advanced-off-macro.png` | With **Advanced options** off: a macro linked to a text file selected in the library, dimmed in the tree with "(advanced option)" in grey after its name, its header with a faded **Send now** and the yellow "This macro is linked to a text file, which is an advanced option..." note under it, and no **Advanced** section at the bottom. | Advanced options | Needed |

### 5. Sending in game

Chat visible, in a party or squad if you can (so every line shows), and the library closed for `send-alert.png`. For `chat-wait-box.png`, tick **Wait until I've finished typing in chat** (settings, General tab) first. For `send-log.png`, send a few macros first (Send now, a hotkey, the quick menu), one refused or stopped, one held while typing in chat, and a hotkey pressed twice quickly.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 2 | `chat-result.png` | The game's chat box right after sending a multi-line macro, showing two or three lines in different channels (e.g. squad, party, map). | README | Captured (2026-11-25), retake |
| 15 | `send-alert.png` | A Nexus alert on screen from a hotkey that couldn't send, with the error window it also opens. Easiest: give two macros that are both active here the same hotkey, then press it with the library closed. | Safety and troubleshooting | Needed |
| 18 | `error-window.png` | The error window with "What you did" and the OK / Copy to clipboard buttons. Easiest: toolbar **Export all** with an empty library, or select a folder 6 levels deep and click **New folder**. (A duplicate name shows it as a pop-up over the name box, which works too.) | Safety and troubleshooting | Needed |
| 64 | `chat-wait-box.png` | With **Wait until I've finished typing in chat** ticked: the small waiting box near the top centre with `"Say hello": sends in 2 s` and **Cancel**, right after you closed chat (a macro picked in the quick menu while you were typing). The game's chat area visible below it, if it fits. | Sending macros | Needed |
| 57 | `send-log.png` | The **Send log** window after a few sends: rows newest first with the time, macro, **Send now** / **Hotkey** (its key in grey) / **Quick menu**, the channels, and the results: two or three **Sent** (green), one **Refused** or **Failed** (yellow or red, with its reason, e.g. Escape pressed while sending), and one **Ignored x2** (grey, a hotkey pressed twice quickly), and one **Sent** with "(Waited N s for chat.)" (a macro held while typing). The library's toolbar with its **Send log** button behind it, if it fits. | Sending macros | Needed |
| 51 | `report-github.png` | The **Report it on GitHub?** window in front of the error window, right after **Copy to clipboard** (the error window's "Copied." showing behind it), with **Open the bug report form** / **Not now**. | Reporting a problem | Needed |

### 6. The quick menu

A few favourites (one a folder), a few macros sent recently, and a macro with a note.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 3 | `quick-menu.png` | The quick menu open from right-clicking the chat bubble icon: the empty search box at the top, nested folders under it, and the mouse over a macro (one with a note) so its note and line preview show. | README, Sending macros | Captured (2026-11-25), retake |
| 22 | `quick-menu-search.png` | The quick menu pop-up (opened by its key) with a word typed in its search box that finds three or more macros: the flat result list with each macro's folders in brackets, the second result highlighted with the down arrow (since 2026-12-02), and the mouse over another so its preview shows. | Sending macros | Needed |
| 35 | `quick-menu-favourites.png` | The quick menu with 2-3 **Favourites** (one a folder opened as a sub-menu, one faded because it isn't active on this map) and 2-3 **Recently sent** macros above the folders (each with its folders in brackets), and the library behind it showing a favourite with `*` after its name. | Sending macros | Needed |

### 7. Import and export

Something to export, and the import setup of in-game check J10. `import-window.png` and `import-library.png` need **Advanced options** ticked.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 36 | `export-window.png` | The **Export** window: the library as a tree with tick boxes, one folder ticked with a sub-folder showing **[some]**, a macro outside it ticked, the "N folder(s) and M macro(s) ticked" line, a file name typed, and the **Save as a .json file** / **Copy to the clipboard** buttons. | Import and export | Needed |
| 14 | `import-window.png` | With **Advanced options** ticked (options page, General tab): the Import window with something loaded: the target folder, the options, **Note where it came from** (ticked), **Select all / Deselect all**, and the preview with its checkboxes (one item unticked), at least one **NAME TAKEN** item and its choice box, a macro marked **REMOVED PLACEHOLDER**, and (with **Keep hotkeys** ticked) one marked **YOUR HOTKEY** with its notice above the preview. In-game check J10 sets this up (use **Keep both (rename)**). | Import and export | Needed |
| 47 | `import-blish.png` | With **Advanced options** off: the Import window with **From Blish HUD** chosen and a Chat Shorts `macros.db` loaded (**Load from Blish HUD**): the three-way choice (**Macros**, **From Blish HUD**, no **A whole library**), the **Load from Blish HUD** button, step 2's folder name (`Imported`), and the preview with the new folder holding the macros A to Z. | Import and export | Needed |
| 21 | `import-library.png` | With **Advanced options** ticked (options page, General tab): the Import window with **A whole library** chosen and a file like `Alex.json` loaded: step 2's folder name (`From Alex`), **Keep hotkeys** unticked, and the preview with the new folder holding their folders and macros. | Import and export | Needed |

### 8. The options page in Nexus

The addon's page in **Nexus > Options** (and our own Settings window, for `settings-window.png`, with a few macros in the library), and Nexus' own Game Keybinds. `options-advanced.png` needs a linked macro and a cooldown (from group 4) with the box off; `options-map-list.png` needs the box ticked; `options-restore.png` needs a few backups. `setup-check.png` is taken in game (not at character select), with your keys set as usual. `game-keys-settings.png` needs saved bindings (Options > Control Options > **Save Bindings**).

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 28 | `options-links.png` | The bottom of the addon's page in Nexus > Options (the version and links moved there on 2026-12-04, under a line): the line, the version, the build stamp, the **Chat Messages on GitHub** and **ArenaNet's macro policy** links (the mouse over the policy link, so its address shows) and the line about the policy under them. | ArenaNet's policies | Needed |
| 23 | `language-options.png` | The addon's page in Nexus > Options, **Look and language** tab, with the **Language** dropdown open: **Follow Nexus (...)**, English (US), Deutsch, Español, Français with their percentages, and under it **Use language files from the localization folder** unticked (the default) with its grey line. **Advanced options** off (it makes no difference here). | Languages | Needed |
| 41 | `language-own-files.png` | The same section with **Use language files from the localization folder** ticked: the **Open localization folder** / **Reload language files** buttons and the text under them, and a file of your own in the dropdown (e.g. **Nederlands (0%) - file from your localization folder**, from in-game check Q6). | Languages | Needed |
| 33 | `options-backups.png` | The **Backups** tab of the addon's options page with backups on: **Make backups of my macros** ticked, **Back up every** 1 day(s), **Copies to keep** 7, the text about the folder and file names, "Last backup: ... UTC." and the **Back up now** / **Open the backups folder** buttons. | Backups and restore | Needed |
| 34 | `options-restore.png` | The **Restore** tab with 3-4 backups and one safety copy listed: the Date (UTC), Time (UTC), Folders, Macros and Type columns and the **Restore...** buttons (the mouse over a date, so the file name shows). "Safety copy" on one line, the last column just as wide as its button (2026-12-04). | Backups and restore | Needed |
| 39 | `options-advanced.png` | The addon's page in Nexus > Options, **General** tab, its *Advanced options* section (the last one): the **Advanced options** checkbox (unticked) with **[?]** next to it (the mouse over **[?]**, so its tooltip with the wiki address shows), the text under it listing the features behind it, and the two yellow lines "1 macro(s) linked to a text file..." and "1 macro(s) with a cooldown..." (have one of each). | Advanced options | Needed |
| 27 | `options-map-list.png` | With **Advanced options** ticked (options page, General tab): the addon's page in Nexus > Options, **Library** tab, its *Map list* section (with the *Trash bin*, *Example macros* and *Quick menu* sections above it): "Map list: 1,5xx maps, from ..." and the **Refresh map list** button. | Filters | Needed |
| 49 | `settings-window.png` | With **Advanced options** off: the library window with the mouse over the gear at the end of its toolbar (its tooltip showing, clear of the cursor), and the **Chat Messages settings** window open beside it on the **General** tab, showing the five framed tabs (**General** filled and joined to the line under them, since 2026-12-04) and the titled sections. | The macro library | Needed |
| 66 | `tooltip-cursor.png` | With **Advanced options** off, the game's **Interface Size** on **Larger** and its mouse contrast on **Low** (as most players don't have it: set them back afterwards): the **Chat Messages settings** window, **Look and language** tab, with the mouse over the **(?)** after **Use Pie UI's colours in this addon's windows**, its tooltip open beside or below the big cursor with none of its text under it. | The macro library | Needed |
| 56 | `setup-check.png` | With **Advanced options** off, in game: the **Chat Messages settings** window, **General** tab, scrolled to *Check my setup* after **Check now**: the grey line, the button, "Checked at ...", and the list with its coloured words (all OK is fine; a yellow Note on the map list or Squad Broadcast key shows the colours better). | Safety and troubleshooting | Needed |
| 61 | `game-keys-settings.png` | With **Advanced options** off: the **Chat Messages settings** window, **General** tab, its *Game keys* section (under *Check my setup*): "From your saved bindings (<name>.xml, date).", the (?) with its tooltip showing (the three files), "Nexus keybinds: N read." and the **How to save them...** / **Read them again** / **Open the folder** buttons. | Game keys | Needed |
| 65 | `chat-wait-setting.png` | With **Advanced options** off: the **Chat Messages settings** window, **General** tab, its *Sending macros* section (above *Advanced options*): **Wait until I've finished typing in chat** ticked, "Send it this long after chat closes: 2 seconds (2 to 10)", and the (?) with its tooltip showing. | Sending macros | Needed |
| 5 | `nexus-game-keybinds.png` | Nexus > Options > Game Keybinds, showing the **Chat** (and **Squad Broadcast**) keys set. | Installation | Needed |

### 9. Another language

The addon's **Language** set to **Deutsch**. Set it back to English afterwards.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 24 | `library-german.png` | The library window in German (pick **Deutsch**), with a macro selected so the editor shows. | Languages | Needed |

### 10. Pie UI's colours

[Pie UI](https://github.com/PieOrCake/pie_ui) installed, with a theme picked in it (a colourful one shows the difference best), and **Use Pie UI's colours in this addon's windows** ticked (gear > Look and language). **Advanced options** off. Untick it afterwards if you don't want it.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 63 | `pie-ui-theme.png` | The library window (a few folders, one with a colour, and a macro selected) in Pie UI's colours, and the **Chat Messages settings** window beside it on the **Look and language** tab, showing *Text size* and the *Colours* section with the box ticked. A bit of Pie UI's own HUD in view helps show that they match. | The macro library | Needed |

## Retakes

Captured pictures that work but could be better. Save the new picture in `docs\images\` under
the same name, replacing the old one (the README and wiki already point to it). Its row in the
list above says "Captured, retake" until then; once the new picture is in, its row here goes and
its row in the list moves to Done.

| Image | What to change | Noted |
|---|---|---|
| `chat-result.png` | The middle line is the game's red "No one hears you." because nobody was near for the **Say** line. Retake with someone nearby, or with a macro whose lines go to Party and Squad, so every line shows as sent. | 2026-11-25 |
| `quick-menu.png` | No line preview shows: retake with the mouse resting over a macro (e.g. **Two channels**, given a short note first) so its note (in grey) and lines appear next to the menu, as the row asks. The search box's hint was also cut off ("Search (Enter sends the f..."); since 2026-12-02 it reads "Search (arrows pick, Enter sends)" and the box is as wide as the hint, so retake with a build from then on. | 2026-11-25 |
| `tour-step.png` | A thin scrollbar shows inside the step's box, at its right edge (fixed in #124: the box's padding is rounded and its scrollbar is off). Retake the same view with a build from #124 or later. | 2026-11-30 |
| `welcome.png` | The welcome now has the tour's look: a thick yellow border and a solid background (2026-11-30). Retake the same first-run view. | 2026-11-30 |
| `tree-context-menu.png` | The item menu has a new **Move to...** entry (2026-11-30). Retake the same folder menu with a build from this PR or later. | 2026-11-30 |
| `starter-library.png` | The library tree now has a column of grab handles (dots) at its left edge (2026-12-01). Retake the same view. | 2026-12-01 |
| `folder-filters.png` | The library tree now has a column of grab handles (dots) at its left edge (2026-12-01). Retake the same view. | 2026-12-01 |
| `search.png` | The library tree now has a column of grab handles (dots) at its left edge (2026-12-01). Retake the same view. | 2026-12-01 |
| `trash-bin.png` | The library tree now has a column of grab handles (dots) at its left edge (2026-12-01). Retake the same view. | 2026-12-01 |
| `text-size.png` | The Text size dropdown left the toolbar (2026-11-30): retake with the Settings window's **Text size** dropdown (gear > Look and language tab) open in front of the library at the biggest size, as its row says. | 2026-11-30 |

## Done

Pictures that are in the docs and need nothing more. If a later change makes one out of date,
its row goes back to **Needed** in the list above.

| # | File name | What to capture | Used in | Status |
|---|---|---|---|---|
| 1 | `library-window.png` | The whole library window: the Examples folder expanded with **Two channels** selected, so the editor shows on the right (the name with **Send now** / **Preview** / **...**, the grey line in sentences ("In Examples > Basics. Active everywhere."), **Lines (2)**, then the open **Where it's active** and **Hotkey and favourite** sections; with **Advanced options** off). The toolbar with **Import and export**, **Send log** and the gear, the empty **Search (Ctrl+F)** box, the unticked **Only active in ...** checkbox and the tree's grab handles show. | README, wiki Home, The macro library | Captured (2026-12-09) |
| 4 | `nexus-quick-access.png` | The Nexus Quick Access bar with the chat bubble icon (the quick bubble, since 2026-11-25), mouse over it so the tooltip shows. A small crop is fine. | Installation | Captured (2026-11-25) |
| 13 | `export-menu.png` | Right-click a macro > **Export** submenu open. | Import and export | Captured (2026-11-30) |
| 38 | `new-folder-modes.png` | The **New folder** name box with a name typed and **Active in:** PvE / WvW / PvP below it (WvW only ticked), and the "Maps: in the folder's details" line. | The macro library | Captured (2026-11-30) |
| 32 | `examples-replace.png` | The "Replace the examples?" prompt in the library after **Add the example macros** on the options page, with the trash bin on: the folder's current name, the yellow count of folders and macros that go to the trash bin, "can't be merged", and **Replace** / **Cancel**. | The macro library | Captured (2026-11-30) |
