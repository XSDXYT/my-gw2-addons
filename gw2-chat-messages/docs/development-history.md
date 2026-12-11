# Development history before the first release

The detailed change notes written while the addon was built, before its first public
release. From the first release on, [CHANGELOG.md](../CHANGELOG.md) lists the changes.

### Added
- **Send one line at random:** tick it in the macro editor and each send picks one of the macro's
  lines instead of sending them all, never the same one twice in a row. Good for greetings and
  thank-yous with some variety. The library and the quick menu show `random (5)` after its name,
  and the status line and the send log say which line went. The starter library has an example:
  Examples > Basics > Welcome (random).
- **Imported macros say where they came from:** a new import option, **Note where it came
  from** (ticked at first), puts a line at the top of each imported macro's note with the date
  and time (in UTC) and the kind of source: an export file, a text file, the clipboard, someone's
  library or Blish HUD. Importing the same macro again replaces that line instead of adding
  another. A note that's already full is shortened at its end, and the preview marks it
  **NOTE SHORTENED**.

### Fixed
- **Frame rate:** the game could stutter for a frame (up to about 40 ms) when its mouse cursor
  changed, while the addon looked at the new cursor to keep its tooltips clear of it. The
  cursor is now checked in the background.
- **Frame rate:** the first search after opening a big library could take a few milliseconds
  in one frame. The search now gets ready a little at a time while the library or the quick menu
  is open.
- **Import preview:** importing from Blish HUD (or a whole library) could show no list of macros
  to tick in the preview, only the totals. The list now always keeps a few rows, and the
  Import and Export windows scroll when they're short.
- **Security:** a macro file from someone else with one very long line (full of `{`, `[` or
  spaces) could freeze the game when that macro was opened in the editor. The check that offers
  to split a long line now takes the same time however the line is made up.
- **Security:** a crafted Blish HUD `macros.db` could freeze the game, or run it out of memory,
  during **Import > From Blish HUD**: with a line full of `{`, with thousands of macros pointing
  at one long line or sharing one title, or by reusing its own blocks. Each line is now read
  once, an import takes at most 16 MB of line text in all (a warning says when the rest of the
  macros were left out), blocks used twice are left out as damaged, and a repeated title finds
  its next free number at once. Real Chat Shorts files never come near these limits.

### Changed
- **Smoother with a big library:** saving your macros, a backup and typing in a search box (the
  library's or the quick menu's) no longer cause a short stutter when you have hundreds of
  macros. Saving now copies the library a little at a time and writes the file in the
  background, and a search only looks again at the macros you changed.

### Added
- **Wait until I've finished typing in chat:** a new setting (settings, **General** tab, *Sending
  macros*; off by default). With it on, a macro you send with **Send now** or the quick menu while
  the game's chat box is open isn't refused any more: it waits, and goes out 2 to 10 seconds (you
  choose; 2 by default) after you've closed chat. A small box shows the waiting macro and its
  countdown, with **Cancel**. It isn't sent if you change map or if it's still waiting after 60
  seconds, and an alert tells you. Hotkeys never wait (while you type, their keys are letters).
  The send log shows it as **Waiting for chat**, then **Sent** with how long it waited, or **Not
  sent** with the reason.
- **Folder colours:** select a folder and pick one of eight colours in its new **Colour:** row
  (or **Default**). The folder's name shows in that colour in the library, the quick menu, **Move to...** and the
  Import and Export windows. Macros keep their channel's colour. The colour is saved with the
  folder and goes along in exports.
- **Pie UI's colours:** if you use [Pie UI](https://github.com/PieOrCake/pie_ui), tick **Use Pie
  UI's colours in this addon's windows** (Settings, **Look and language** tab, *Colours*) and this
  addon's windows take the colours of your Pie UI theme, following it when you change it. Off by
  default; channel and folder colours and warnings stay as they are.
- **Your own game keys in the hotkey warnings:** the addon now reads your game keys from your
  saved bindings (Options > Control Options > **Save Bindings**) or Nexus' copy of them, whichever
  is newer, and the keybinds of Nexus and its addons, instead of knowing only GW2's defaults. It
  only reads these files and never changes them. When the key you press for a hotkey is a game key
  or a Nexus keybind, a pop-up says what uses it, and the hotkey is only saved after **Use it
  anyway**. Every warning says where the keys came from and how old they are. The first **Set...**
  shows how to save your bindings, the settings' **General** tab has a new **Game keys** section,
  and **Check my setup** now lists every hotkey clash (game keys, Nexus keybinds, other programs'
  shortcuts, other macros) and where the game keys come from. See the new wiki page *Game keys*.
- **A hotkey that never arrives:** if a key you press while setting a hotkey never reaches the
  addon (because Nexus, another addon or another program's shortcut already uses it), the editor
  no longer waits forever: after a second the error window says which key it was and where to look.
- **Another program's Windows shortcut:** some programs (an overlay, a voice chat, your keyboard's
  or graphics card's software) take a key for themselves, and Windows never passes it to the game.
  The addon now warns about it: when **Set...** has waited a few seconds with no key, it says a
  key may be another program's shortcut; a macro whose hotkey is one gets a red line in the editor
  ("(another program uses the key)" on the section), and **Check my setup** lists such hotkeys.
- **More in a copied error:** **Copy to clipboard** in the error window now also gives the Nexus
  version (read from Nexus' own file), your system (the Windows version, or Wine or Proton and
  the Linux or macOS version under it) and Nexus' and the addon's language, so a bug report
  says where it happened without you looking it up.
- **Send log:** a window with your last 50 sends since the game started: the time, the macro, how
  you started it (Send now, a hotkey, the quick menu), its channels, and what happened: sent,
  failed (and why), refused (and why), or a hotkey press that was ignored (another macro was still
  sending, or its cooldown wasn't over). Open it with **Send log** in the library's toolbar, in the
  chat bubble's right-click menu, or in the error window after a send fails. **Copy to clipboard**
  copies it for a bug report, and a send failure's copied error now ends with your last 10 sends.
  It's kept only until the game closes, and what your lines say is never kept.
- **Channel names after macros:** tick **Show each macro's channels after its name** (Settings >
  Library) to see a macro's channels in words, for example "[Party + Say]" or "[W: Name]", in
  grey after its name in the library and after it in the quick menu, not only in its colour.
- **Arrow keys in the quick menu's search:** up and down pick a result and Enter sends the
  highlighted one (before, Enter always sent the first).
- **Check my setup:** a new section in the settings' **General** tab. Click **Check now** for a
  list of what the addon needs to send your macros and save them: your Chat and Squad Broadcast
  keys in Nexus, the game's data (MumbleLink), the addon folder, your library and the map list.
  Each line says OK, Note, Problem or Later, and what to do. When a macro can't be sent, the error
  window has a **Check my setup** button that opens it, and **Copy to clipboard** adds the list
  to the copied error. It only checks: it never presses a key.
- **Grab handles:** each row in the library and each line in the macro editor has a small dotted
  handle at its left. Drag it to move the folder, macro or line. While you drag, a line shows
  where it will land (or a frame around the folder it goes into), and the tooltip says what the
  drop will do, for example "Into Raids", "Above Stack" or "Below line 2". Dragging a row by its
  name still works, and so do the up/down arrows and **Move up** / **Move down**.
- **Report an error on GitHub:** after **Copy to clipboard** in the error window, a small window
  asks whether to report it. **Open the bug report form** opens the addon's bug report form in
  your web browser, where you paste the copied error. The repository's issue forms ask for what's
  needed to look into a problem (paste the error, or fill in the version and build by hand),
  and there's a form for ideas too.
- **Settings, one click away:** a gear at the end of the library's toolbar opens a **Chat
  Messages settings** window with everything from the addon's page in Nexus > Options (General,
  Backups, Restore). You can also right-click the chat bubble icon and pick **Settings**, or set a
  key for **Show/hide Chat Messages settings** in Nexus > Options > Keybinds (no key by default).
  Both places show the same settings: a change in one shows in the other at once. The window uses
  the addon's text size; Nexus' page keeps Nexus' font.

- **Move to...:** right-click a folder or macro > **Move to...** opens a list of your folders
  (with **Top level** first and a search box). Pick one and click **Move** (or double-click it):
  the item goes to the end of that folder. Places it can't go are greyed out, with the reason when
  you hover them.
- **Right-click the empty space** under the library's tree for **New folder at the top level**,
  **New macro at the top level**, **Expand all**, **Collapse all** and **Sort A-Z**.

### Changed
- **A big library no longer slows the game:** the library's tree only draws the rows you can see.
  With a thousand macros in open folders, the open library took about 2.5 ms of every frame, most of
  it on rows scrolled out of view, which are now skipped.
- **Settings tabs look like tabs:** the tabs at the top of the settings (General, Look and
  language, Library, Backups, Restore) are now framed, with a border around each, more space,
  and the selected one filled and joined to a line under the bar, so they no longer read as a
  line of text. They follow Nexus' look, or Pie UI's colours if you use them.
- **The version and links moved to the bottom** of the settings, under a line: the version, the
  build, **Chat Messages on GitHub**, **ArenaNet's macro policy** and the line about the policy.
- **Tooltips open clear of the mouse cursor:** the addon now measures the game's cursor (it grows
  with the interface size and the mouse contrast setting), and every tooltip of this addon, the
  **(?)** ones included, opens beside or below it instead of under it.
- The settings' **Text and language** tab is now **Look and language**, with a new *Colours*
  section for Pie UI's colours.
- **A new macro starts with one line:** **New macro** now gives the macro one empty line to
  **Current** (the chat tab that's open), with the cursor already in its message box, so you can
  type straight away. An empty line is never sent.
- **Settings in five tabs:** the settings (the gear's window and the addon's page in Nexus >
  Options) now have **General** (Open macro library, Take the tour, What's new, Advanced
  options), **Text and language** (Text size, Language, your own language files), **Library**
  (trash bin, example macros, quick menu, map list), **Backups** and **Restore**. Each tab has
  titled sections, and the long explanations moved into a **(?)** you can hover.
- **The library's toolbar is tidier:** its buttons are in groups (New folder and New macro; Expand
  all, Collapse all and Sort A-Z; then sharing; the settings gear last). **Import...**, **Export
  all**, **Export some...** and **Exports folder** are now in one **Import and export** menu. The
  **Text size** dropdown left the toolbar: it's in the settings (the gear), on the General tab.
- **A macro that can't be sent because Advanced options are off** now says "(advanced option)" in
  grey after its name, in the library and the quick menu, so it no longer looks like a macro that
  just isn't active where you are.
- **Hover a macro in the library** to see its lines, each with its channel, as in the quick menu.
  A channel is no longer shown by colour alone.
- **The line under a macro's name** reads as sentences, for example "In Examples > Basics.
  Hotkey Ctrl+F1. Active everywhere."
- **Sending progress** ("Preparing...", "Sending line 2 of 3...") is in normal text, not the
  yellow of warnings.
- **Empty screens say what to do:** an empty library points to **New macro** and the example
  macros in the settings, the quick menu to the library, and the details pane to **New macro**.
- **Move up / Move down** (right-click menu): on the first item in a folder, **Move up** now
  takes it out of the folder, just above it; click again to keep climbing to the top level.
  **Move down** on the last item does the same below the folder. A name that's already taken
  where it would go is refused with a message, as when dragging.
- **The tour and the welcome:** the tour's step box and the welcome window now stand out from the
  library under them: a thick yellow border (like the outline around the part a step is about)
  and a solid background.
- **Text size:** the addon now starts with Nexus' own font (the **Nexus font** entry, the size
  Nexus uses), not the smaller default font. You can still pick a smaller or bigger size from
  **Text size**, and a size you already picked is kept.
- **First run:** your library starts with the Examples folder, without a question first (they
  have no hotkeys, and you can delete them). The welcome now just offers the tour, and the tour
  opens the Examples folder and shows you one of them. **Add the example macros** on the options
  page still adds them again, and asks first if the folder is there.

### Fixed
- **Restore tab:** the **Type** column no longer wraps "Safety copy" into pieces while the
  column with the **Restore...** buttons takes all the spare width. That column is now as wide as
  its button; a wider window widens **Type** first, until its text fits, and only then adds space
  after the button.
- **Leftover text in chat:** if you had typed something in chat and closed it with Escape, the
  game kept that text, and a macro's line was typed after it: `leftover/s test 1` went to the
  channel chat was on instead of Say, and a whisper could have gone out in the open. Now the
  addon empties the chat box (End, then Backspace) before it types a macro's first line, and the
  squad broadcast box the first time it's used. No Ctrl and no clipboard.
- **Macro editor:** it no longer jiggles. When a macro's settings were just about the height of
  the pane (for example with **Advanced options** on), the scrollbar came and went every frame
  and the text jumped with it.
- **Welcome on a first run:** it now shows. It's a window of its own in front of the library and
  stays until you answer it. Before, it was a pop-up that another window could close as soon as
  it opened, so a new install got no question about the example macros and no tour offer.
- **Whispers:** the message is typed again. The addon typed it right after Tab, before the game
  had moved to the message box, so the message was lost and nothing was sent. It now waits a
  moment after `/w` and after Tab.
- **Error window:** it stays in front of the library window. Before, it could open behind it
  (or end up there after a click in the library), so an error went unseen until the library was
  closed.

### Changed
- **Smoother in game:** saving your macros and settings, backups, the map list and the Restore
  tab's reads now happen in the background, never while the game draws a frame. The library's
  search, the quick menu and the tree do less work per frame, and many text file links are
  checked a couple at a time. Nothing changes in what's saved or where.
- **A clearer macro editor:** the name sits at the top with **Send now**, **Preview** and a
  **...** menu (Rename, Duplicate, Delete), and a grey line under it shows the folder, the hotkey
  and where it's active. The lines come first, one compact row each (channel, message, count,
  up/down, **X**), with **Add line** under them. **Where it's active**, **Hotkey and favourite**
  and **Note** fold open and closed, show a summary when closed, and still show a problem in
  yellow (like a shared hotkey). The addon remembers which ones you keep open. With Advanced
  options ticked, an **Advanced** section at the bottom holds Raw text, the cooldown and the text
  file link.
- **Saved files work across versions:** what the addon saves now records its format and the
  version that saved it, so updates never lose your library and going back a version doesn't
  either. Settings a newer version added are kept and saved back untouched. A library saved by a
  newer version opens **read-only** (you can send, but changes aren't saved, so the newer file is
  never damaged). A line for a channel this version doesn't know is kept as it is, shown as
  **? name** in red, and never sent. An import from a newer version still works, with its items
  marked **NEWER VERSION** in the preview. Trash bin times are saved in UTC and shown in your
  local time, and the maps you've been to are kept in `settings.json`, so deleting `maps.json`
  no longer clears them.
- **Advanced options:** a new checkbox on the addon's options page (General tab), with **[?]**
  opening its wiki page. Features most players never need are kept behind it, so the addon stays
  simple: text file links, hotkey cooldowns, the Raw text tab, importing a whole library, Keep
  hotkeys on import and the Refresh map list button. It's off by
  default: they're hidden and don't work, and nothing you set is deleted. A macro linked to a
  text file can't be sent while it's off (its hotkey does nothing, it's faded in the quick menu,
  and Send now explains why); a cooldown is kept but ignored.
- **Your own language files** have their own checkbox, **Use language files from the
  localization folder**, under the Language dropdown (off by default; the folder isn't read
  until you tick it). They're no longer behind Advanced options.
- **Language files from other versions** keep working: a text the file has that this version
  doesn't use (reworded, removed, or new in a later version) is left out quietly instead of
  opening the error window, and a file made for a newer version is used for everything this
  version understands, with a note under the box. Language files now start with
  `"Format": 1`; when an English text is reworded, its old translation is kept under `"Unused"`
  for translators to reuse.
- **New icon:** the Quick Access icon in the Nexus bar is now a speech bubble with a lightning
  bolt (it was a scroll), so it reads as "chat, fast" even at small sizes.

### Added
- **Split a long line:** a line over 199 characters now has a **Split into two lines** button
  under it. It moves the end of the message to a new line under it, on the same channel (with
  the same recipient or Broadcast box), breaking at the last space that fits. It never breaks
  inside `{ }` or a chat link `[ ]`, and never so the new line starts with `/`.
- **Import from Blish HUD:** the Import window's **From Blish HUD** brings over the macros you
  made in Blish HUD's Chat Shorts module. **Load from Blish HUD** reads them from Blish HUD's
  folder (or pick a copy of its `macros.db` in the imports folder). They go into a new
  **Imported** folder, sorted A to Z, with their lines, channels, whisper names, squad
  broadcasts and where they're active; `{blish}` becomes `{nexus}`. Hotkeys come only with
  **Keep hotkeys**; voice commands and text file links aren't taken. Close Blish HUD first.
- **Releases are scanned on VirusTotal:** each release's page on GitHub shows the DLL's SHA-256
  and links to its VirusTotal report, so you can check the file you download.
- **A welcome for new players:** the first time the addon starts (no library yet), the library
  opens by itself and asks whether to add the example macros (they're no longer added without
  asking), then offers a short **tour** of the library window: eight steps, each outlining a part
  of the window with a box beside it (Back, Next, Skip). **Take the tour** on the addon's options
  page runs it again. Players updating with a library already don't see the welcome.
- **What's new after an update:** once after each update, a window lists what changed since the
  version you were running before (in English, scrolling if it's long). A regular release shows
  regular releases' notes only; a beta also shows the betas'. Untick **Show what's new after each update** (in
  the window or on the options page) to turn it off.
- **Duplicate a macro:** right-click a macro > **Duplicate** makes a copy right below it, named
  "Hello (2)" (a copy of "Hello (2)" is "Hello (3)"). It has the same lines, filters, cooldown
  and note, but no hotkey, isn't a favourite and isn't linked to a text file.
- **Notes on a macro:** a **Note (never sent)** box in the macro's editor, for what it's for or
  when to use it. It's shown in grey above the lines when you hover over the macro in the quick
  menu, the library's search finds it ("(found in its note)"), and it's exported and imported
  with the macro. Never typed into chat.
- **The map list follows game updates:** after the game is updated, the addon fetches the GW2
  API's map list again (a minute after it notices, and once more a day later), so new maps show
  up in the map search without waiting for the weekly refresh.
- **Filters on folders:** a folder can be limited to game modes and maps, like a macro, and
  everything inside it follows. The filters add up: a macro is active only where its own filter
  and every folder above it allow, so a "WvW only" folder means nothing in it fires in PvE. Set a
  folder's game modes when you create or rename it (**Active in:** PvE / WvW / PvP), and its maps
  in the folder's details under **Where it's active**. A folder with a filter shows it after its
  name, like `Roaming  [WvW, 2 maps]`, and is dimmed where it isn't active, with everything in
  it. A macro's editor says which folders also limit it, and warns when a macro (or a folder)
  can't be active anywhere because the filters have nothing in common. Hotkey clash warnings,
  the quick menu and **Only active here** take folder filters into account. Exports and imports
  carry a folder's filter.
- **Export a selection:** **Export some...** in the library's toolbar (or right-click > Export >
  **Choose more to export...**) opens an **Export** window: tick the folders and macros you want
  and save them in one `.json` file, or copy them to the clipboard. Ticking a folder ticks
  everything inside it; a folder with only some of its contents ticked keeps its place, with just
  those inside. It shows how many folders and macros are ticked, and you can name the file.
- **Favourites and recently sent:** the quick menu lists your **Favourites** and the macros you
  **Recently sent** (from anywhere, newest first) above the folders. Favourites show on every map,
  whatever their filters: one that isn't active where you are is faded, and still sends when you
  click it (its hotkey still follows its filters). Folders can be favourites too: a favourite
  folder opens as a sub-menu with everything in it. Mark up to 10 folders and macros with the
  new **Favourite** box (in a macro's editor or a folder's details) or right-click >
  **Favourite** in the library (it shows a `*` after the name); marking an 11th says why it
  can't. Recently sent shows only the macros active where you are. The options page's General
  tab sets how many recently sent macros show (0-10, 5 by default) and can clear the list.
  Favourites aren't exported.
- **Backups:** the addon's options page now has **General**, **Backups** and **Restore** tabs
  (everything from before is on General). On **Backups**, turn on **Make backups of my macros**
  and choose how often (every 1-48 hours, 1-30 days, 1-8 weeks or 1-12 months) and how many
  copies to keep (1-50). They go into the new `backups\` folder, named with the date and time in
  UTC (`macros_backup_2026-11-23_21-46-05_UTC.json`), only when your macros changed, and the
  oldest are deleted beyond the number you keep. **Back up now** makes one at once. While
  backups are off, the addon quietly makes a safety copy once a week and keeps the last 4.
  **Restore** lists them all (date, time, folders, macros, type) and puts one back after asking,
  with **Undo restore** in the library window.
- **Example macros:** on the first run, the library starts with an **Examples** folder (with
  nested folders) showing several lines and channels, a whisper, an emote, placeholders and
  filters, in the addon's language and with no hotkeys. **Add the example macros** on the
  options page brings them back: if you still have the folder (even renamed or moved), it asks
  whether to replace it with a fresh copy (the old one goes to the trash bin; never merged), and
  if you had them before, it asks first. Your own macros aren't changed.
- **Hotkey cooldown:** each macro can have a cooldown (0 to 600 seconds, off by default). Its
  hotkey then waits that long after the macro was last sent; the first ignored press shows one
  alert, and the editor shows the time left. Send now and the quick menu always send. And every
  hotkey now ignores presses for 1 second after its macro was sent, so a double press can't send
  it twice.
- **Preview:** a button next to **Send now** shows what it would type, line by line, with
  placeholders filled in and the channel commands added (`/w Name`, then Tab, then the message,
  for a whisper), without sending anything. It runs the same checks as a real send, and its
  errors open the error window.
- **ArenaNet's macro policy:** the addon's options page links to
  [Policy: Macros and Macro Use](https://help.guildwars2.com/hc/en-us/articles/360013762153-Policy-Macros-and-Macro-Use) (and to the repository), under the version and
  build, with a reminder that the addon only sends messages you start and mustn't be used to
  automate gameplay. The README has a "Macro use and ArenaNet's policy" section, and the wiki an
  [ArenaNet's policies](https://github.com/Marthisdil/GW2_Chat_Messages/wiki/ArenaNet-Policies)
  page with the disclaimer.
- **Import and export folders, ready to use:** `imports\` and `exports\` are created when the
  addon loads. **Exports folder** in the toolbar opens the exports folder, and so does **Open
  exports folder** in the "Exported to ..." message.
- **The wiki is online:** the full user documentation is at
  https://github.com/Marthisdil/GW2_Chat_Messages/wiki (the README links to it).
- **Map search in the filters:** type part of a map's name (or its id) under **Maps** to find it
  in the GW2 API's full map list, shown with its region, and click it to add it. **Maps you've
  been to** lists the maps you visited lately. A map id the API no longer lists is marked in
  yellow with **(!)**, because the map may have been removed or replaced in a game update.
- **Map list on the options page:** how many maps are known and from when, and a **Refresh map
  list** button. The list is fetched on the first run, once a week, and when you change the
  language.
- **Hotkeys that are also GW2 default keys:** the hotkey editor says when a key is one of the
  game's default keybinds (for example F1 is "Profession skill 1", Ctrl+T is "Call target"),
  since pressing it does both. Your own keybinds may differ.

### Changed
- **Everything is translated now:** error messages from the library, imports, sending, link files,
  placeholders and map lookups, and the key names shown for hotkeys ("Maus 4", "Bild auf"), follow
  the addon's language. `macros.json` keeps the English key names, so files work in any language.
- **Map names follow the language** where the GW2 API has them (German, French, Spanish), in the
  filters and in `{map}`.
- The left and right mouse buttons stay refused as hotkeys, with or without Ctrl, Alt or Shift:
  the message now says why, and so do the README and the wiki.

### Removed
- **The `{txt}` and `{json}` placeholders** (a line from a text file, a value from a web page).
  A shared or imported macro could use them to type out a file from your PC or to make it fetch
  an address. A line that still has one isn't sent: the editor shows a red note under it, the
  error window says which placeholder it is, and the Import window marks such macros
  **REMOVED PLACEHOLDER**. Edit the line to remove it.

### Added
- **Import preview marks:** macros that still use the removed `{txt}` or `{json}` are marked
  **REMOVED PLACEHOLDER**. With **Keep hotkeys** ticked, a hotkey with no Ctrl, Alt or Shift, or
  one you already use, is marked too. A line above the preview counts each mark.
  Replace never brings such a hotkey along, and when a replaced macro loses or changes its
  hotkey, the preview marks it and the line after the import says so.
- **Languages:** the addon's text can be shown in English, German, French or Spanish. By default
  it follows Nexus' language; a **Language** dropdown on the options page picks one instead.
  The keybind names and the icon's tooltip follow Nexus' language too. More languages can be
  added as `.json` files in `<GW2>\addons\GW2_Chat_Messages\localization\` (**Open localization
  folder**, **Reload language files**); every file is checked before use, and texts that fail a
  check are shown in English. The German, French and Spanish texts were made by AI and need a
  native speaker's review. `localization/template.json` and `CONTRIBUTING.md` explain how to
  translate.
- **Only active here:** a checkbox under the library's search box shows only the macros that are
  active where you are, with a label that names it (e.g. "Only active in WvW on Eternal
  Battlegrounds (38)"). It follows map changes and is remembered.
- **Quick menu search:** a search box at the top of the quick menu lists the matching macros that
  are active here, with their folders; Enter sends the first. In the pop-up opened by its key you
  can type straight away.
- **Search box:** a **Search (Ctrl+F)** box above the library tree finds folders and macros by
  name, by the text of their lines, a whisper's recipient, or their hotkey (`ctrl+f1`), ignoring
  case and accents. The tree shows only the matches (with their folders opened and the match
  highlighted) until you clear it with **x** or Escape; then it's back as it was. Dragging and
  Move up/down are off while searching.
- **Import a whole library:** in the Import window, choose **A whole library** to import a copy
  of someone else's `macros.json` (or `macros.json.bak`). It goes into one new folder at the top
  level, named after the file (e.g. `From Alex`) and renamable, with their hotkeys off by default.
- **Build stamp:** every build shows the commit it was built from and its build time (UTC), e.g.
  `build db84a1e, 2026-11-21 19:20 UTC`, in the Nexus log, under the version on the options page,
  in copied error reports and in the DLL's Properties > Details (Comments).
- **Import, choose what to import:** every item in the Import preview has a checkbox. A folder's
  checkbox takes everything inside it, a macro's just that macro; **Select all** and **Deselect
  all** sit above the preview, and **Import selected** imports only what's ticked. Taken names are
  marked **NAME TAKEN**, next to what will happen and the choice box.
- **Trash bin counter:** the bin shows `Trash bin (folders/macros)`, e.g. `(1/4)`, counting
  everything inside deleted folders.
- **The trash bin isn't exported or imported:** exports never include it (the export message and
  menus say so while the bin holds anything), and importing a whole `macros.json` leaves its bin
  out, with a warning.
- **Trash bin:** deleted folders and macros go to a **Trash bin** at the bottom of the library
  instead of being gone for good. Right-click an item there to restore it (back where it was;
  if its folder is gone, you choose to recreate the folders or put it at the top level) or to
  delete it permanently; right-click the bin to empty it. Items in the bin can't be sent or used
  by a hotkey. Turn it off with "Use a trash bin for deleted folders and macros" on the addon's
  Nexus options page (on by default).
- **Character counter under the message box:** each line shows `23/199 characters` below its
  message, turning yellow from 150 and bright red from 180.
- **Error window:** every error now opens a small window with the message, what you did to get
  it, an **OK** button and **Copy to clipboard**. The copy includes the addon version, the time,
  what you did, the error and where you were in game, ready for a bug report. Several errors
  queue up ("Error 1 of 3"). Errors from a hotkey or the quick menu still show a Nexus alert too,
  and their window doesn't take focus, so the game keeps working.
- **Text size:** a "Text size" dropdown in the library's toolbar (and on the addon's Nexus options
  page) picks the size of the text in the addon's windows, from the fonts Nexus provides. Windows
  grow or shrink with it, long text wraps at the window's edge, buttons that don't fit move to
  the next line, and the tree and Import preview scroll sideways for long names. Saved in
  `settings.json`.
- **Text file links:** in the macro editor, "Text file link" keeps a macro in step with a `.txt`
  file (one chat line per row), both ways. Edit the file in Notepad and the macro follows within
  a second; edit the macro and the file is rewritten. A name alone goes in
  `<GW2>\addons\GW2_Chat_Messages\links\`. Open file, Open folder, Unlink and Recreate the file
  buttons. A deleted file is never recreated without asking, and a file that can't be read is
  never overwritten.
- **Export:** "Export all" in the toolbar saves your whole library, and right-click > Export saves
  one folder or macro. Save as a `.json` file, a macro as a `.txt` file of raw lines, or copy
  either to the clipboard. Files go to `<GW2>\addons\GW2_Chat_Messages\exports\` and are never
  overwritten.
- **Import:** a new Import window (toolbar "Import...", or right-click a folder > "Import into
  this folder...") reads a `.json` export, a `.txt` file (one macro), a folder of `.txt` files,
  or pasted text.
  - A preview shows what happens to every folder and macro before anything changes.
  - When a name is taken, choose Keep both (rename), Skip, Replace or (folders) Merge, for all
    items or one by one.
  - Folders that would be nested more than 6 deep are left out, or their contents moved up.
  - Choose whether to keep the imported hotkeys.
- **Undo import:** after an import, one click puts the library back as it was.
- **More placeholders:**
  - `{map}` is the name of the map you're on, like "Lion's Arch".
- **Map names in filters:** the map list in "Where it's active" shows names like
  "Queensdale (15)" instead of bare ids.
  - Names come from the official GW2 API (no API key) and are saved in
    `<GW2>\addons\GW2_Chat_Messages\maps.json`, so each map is only looked up once.
- While placeholders are being filled in, the status says "Preparing...".
- **Placeholders:** type these in a message and they're filled in when it's sent:
  - `{time}` (like 21:05), `{hour}`, `{min}` and `{today}` (like Friday, 20.11.2026).
  - `{random}` (0 to 100), `{random max}` and `{random min max}`.
  - `{nexus}` is this addon's name and version.
  - Anything else in `{ }` is sent exactly as typed.
  - If a placeholder can't be filled in (for example a wrong number in `{random}`), nothing is
    sent and you're told why.
  - Hover **Placeholders (?)** in the macro editor for the list. Lines with placeholders show
    their length as approximate ("~"), and the real length is checked when sending.
- **Filters:** choose where each macro is active, under "Where it's active" in the macro editor.
  - Tick the game modes it's for: PvE, WvW (including Armistice Bastion and Edge of the Mists)
    and PvP.
  - Optionally limit it to certain maps: "Add this map" adds the map you're on, or type a map id.
  - Hotkeys and the quick menu only use macros that are active where you are. **Send now** in the
    library always works.
  - The same hotkey can now be used by macros that are never active together, for example one
    for WvW and one for PvE. The editor only warns when two macros with the same hotkey can both
    be active.
  - In the library, macros that aren't active where you are are shown dimmed.
- **Quick menu:** right-click the scroll icon in the Nexus bar to see your library as menus and
  send any macro with one click.
  - Folders open as sub-menus. Folders with no macros inside are hidden.
  - Macros are coloured by channel and show their hotkey. Hovering one shows the lines it sends.
  - The same menu can pop up at the mouse pointer with its own key: set "Open Chat Messages quick
    menu" in Nexus > Options > Keybinds (no key is set by default). Press it again to close it.
  - If a macro sent from the menu fails, an on-screen alert says why.
  - The menu also has an item to open or hide the macro library.
- **Hotkeys:** give any macro its own hotkey in the macro editor: click **Set...** and press the
  key, with Ctrl, Alt or Shift if you like. Mouse 3 (middle), Mouse 4 and Mouse 5 work too.
  - The hotkey shows next to the macro's name in the tree. **Clear** removes it.
  - Hotkeys never block a key: the key still does its normal job in game, so pick one you don't
    use there. Plain letters and numbers get a warning; Escape, left/right click, and plain Tab,
    Enter, Space and Backspace can't be used.
  - Hotkeys don't fire while you're typing in chat or in any addon text box, outside gameplay, or
    while a macro is already sending.
  - If two macros share a hotkey, the editor warns you and pressing it sends nothing.
  - When a macro sent by hotkey fails, an on-screen alert says why.
  - Hotkeys are saved with your macros in `macros.json`.
- **Send now:** a button in the macro editor (and "Send now" in a macro's right-click menu) types
  each line into its chat channel and sends it, one line after another.
  - Chat is opened with your own Chat key from Nexus > Options > Game Keybinds. If it isn't set
    there, you're told so and nothing is sent.
  - Keys go only to the game window, never through Windows' global keyboard input, so your real
    Tab, Shift, Ctrl and Alt are never pressed or released for you.
  - Nothing is sent while you're typing in a game text box, while the game isn't focused, outside
    gameplay, or while you're holding Shift, Ctrl, Alt or Windows.
  - Each step is checked. If one fails, chat is closed and the rest of the macro is dropped, with
    a message saying why.
  - A macro with a line that's too long, or a whisper with no recipient, isn't sent at all.
  - One macro at a time: a second trigger while sending is ignored.
- **Macro editor:** select a macro to edit the messages it sends.
  - **Lines mode:** each line has a channel dropdown (Current channel, Say, Map, Party, Squad, Team,
    Reply, Whisper, Emote, Guild, Guild 1-6) and a message box.
    - Whisper lines have a recipient box. Squad lines have a **Broadcast** option, which only works
      while you're the commander.
    - You can add lines (a new line copies the previous line's channel and recipient), remove them,
      and reorder them with the up and down arrows. A macro can have up to 50 lines.
  - **Raw text mode:** type the lines the way you would in game, one per row, for example
    `/s hello`, `/w [Name] hi`, `/d ! Stack on tag`, `/g3 hi`.
    - The German, French and Spanish chat commands are understood too, and so are the long forms
      such as `/say` and `/guild3`.
    - Anything else starting with `/` (like `/wave`) is sent as typed.
    - A "Will send" list under the text shows how each row will be sent.
  - Each line shows a live character count against the game's 199-character limit, turning red
    when a line is too long. Lines with no message, and whispers with no recipient, are flagged.
  - In the tree, each macro is coloured by the channel of its first line.
- **Macro library window:** a folder tree on the left and details of the selected item on the right.
  - Create folders and macros at the top level or inside any folder. Folders can be nested up to
    6 levels deep.
  - Rename, delete (with a confirmation that says how much is inside a folder), move up/down, and
    sort A-Z, from the right-click menu or the buttons.
  - Drag and drop to move items: drop on the middle of a folder to put an item inside it, or just
    above or below an item to place it there. A move that isn't allowed (too deep, into itself, or
    a name that's already used there) shows the reason while you drag.
  - Expand all / collapse all. Open and closed folders are remembered.
  - Names are unique per folder (ignoring case), separately for folders and macros, up to 100
    characters.
- **Saving:** the library is saved to `<GW2>\addons\GW2_Chat_Messages\macros.json` shortly after each
  change and when the addon unloads. The previous version is kept as `macros.json.bak`. If the file
  can't be read, it's kept under a new name (never overwritten) and the backup is loaded instead.
- Project scaffolding: a Nexus addon that loads, with a Quick Access icon (a scroll) and an
  empty "Chat Messages" window. The window opens from the icon, from the Nexus options page, or
  with a keybind that you can set in Nexus (it has no default key).
- Visual Studio build producing `GW2_Chat_Messages.dll`, with the Nexus API, Mumble API,
  Dear ImGui v1.80 and nlohmann/json as git submodules.
- CI build on GitHub Actions. The Release DLL is available as a workflow artifact.
- Design notes in `docs/design.md`.

### Changed
- **Mouse hotkeys need Ctrl, Alt or Shift:** Mouse 3, 4 and 5 can only be hotkeys together with
  a modifier (e.g. Ctrl+Mouse 4), so a plain dodge or skill button can't send a macro by accident.
  A plain mouse hotkey you set earlier is kept but doesn't fire; the tree and the editor mark it
  so you can change it.
- **Imported macros come without their hotkeys:** **Keep hotkeys** in the Import window now starts
  unticked for every import (it was ticked for macros), so a shared file can't bind its macros to
  keys you press. Tick it for your own exports; the preview then shows each macro's hotkey.
- The data folder is now `<GW2>\addons\GW2_Chat_Messages\`, named like the DLL (it was
  `Chat Messages`). If you ran an earlier build, move that folder's files across.
- **Version numbers** are now the date and time the version was set (both UTC) plus the kind of build, like
  `2026.11.21.1412.Dev` (`Dev` until the first full release, then `Beta` or `Rel`). The DLL's
  Properties > Details tab shows it as File version and Product version.

### Fixed
- Unloading the addon (or closing the game) could, very rarely, hang: the map-name and sender
  threads could miss the signal to stop at exactly the wrong moment and wait forever.
- A whisper's recipient can be at most 29 characters (a character name is at most 19). A crafted
  file could give a whisper a recipient megabytes long, so sending it typed every character and
  froze the game, and chat was left open. Longer recipients from a file (an import, a link file,
  a shared `macros.json`) are cut to 29, and the import preview says which macro was changed. A
  longer recipient typed in the editor gets a red note under the line and isn't sent.
- An imported `.json` file (or a shared `macros.json`) can no longer bring a macro with more than
  50 lines, the most the editor allows. A crafted file could hold a macro with over a million
  lines, which froze the game once it was selected. The first 50 lines are kept, and the import
  preview says which macro was cut.
- A macro line with a huge number of `{` (from an imported file) no longer freezes the game while
  the Import window shows it or the editor has it open, and sending such a line no longer takes
  minutes.
- Hardening against crafted import files and odd file names:
  - A file or folder name Windows allows but UTF-8 can't hold, or such a character typed into a
    path or file name box, no longer ends the addon's frame with an error; it shows as `�`.
  - A damaged `maps.json` (wrongly typed values) is rebuilt instead of causing an error.
  - The Import window lists at most 200 warnings for one file (a crafted file could have
    millions, all drawn every frame), then counts the rest.
  - A folder import reads at most 16 MB of text. If the game runs out of memory while importing,
    nothing is imported and the error window says so.
  - Text that isn't UTF-8 grows when its characters are replaced. A `.txt` import or link file
    that would be over 256 KB that way is refused, and a macro too big for its link file isn't
    written to it, so a link no longer stops syncing.
  - Names crafted to slow down the check for duplicate names no longer freeze the game.
  - A control character pasted into a message or recipient box (such as U+0085) becomes a space
    right away, as a newline or tab already did.
- A placeholder value (such as `{map}`) could type control characters (Backspace, Escape,
  Tab...) into chat, or put a `/` where chat reads a command and so pick a channel or command the
  macro didn't name, even after one you wrote (`/g {map}` with a value starting `/w Name`).
  Control characters in a value now become spaces, and a macro isn't sent if a line's own text has
  one, or if a placeholder would start a command.
- Restoring from the trash bin, or importing next to an item with the same name, no longer
  freezes the game when that name is 99-100 characters long. The new name is shortened so all
  of " (2)" fits.
- Loading a library or an import with many items that have no id (for example a hand-written
  file) no longer freezes the game for many seconds.
- Importing a file with thousands of macros into one folder (or showing its preview when the
  names are already there) no longer freezes the game.
- An unexpected internal error while sending a macro (for example running out of memory, or a
  bad placeholder value) could close the game. It now fails like any other send: chat is
  closed if the addon opened it, and the error is shown.
- A damaged map-name cache (`maps.json`) entry is now skipped more strictly (only whole map ids
  are read).
- When a send was refused because you were typing in chat, the addon could press Escape and close
  your chat box. It now only ever closes a chat box it opened itself.
- An imported file, a whole library or a `macros.json` whose trash bin held a very deeply nested
  entry could close the game while it was read. It's now read without copying that entry.
- Importing or loading a file with thousands of folders or macros of the same name could freeze
  the game, and a repeated name close to the 100-character limit could freeze it for good.
  Repeated names are now renamed (`Name (2)`, `Name (3)`...) quickly; a name too long for the
  number is cut shorter to make room.
- Importing or pasting a file in which a folder's `expanded` value isn't `true` or `false` (for
  example `"yes"`) could close the game. That folder is now shown open, as when the value is missing.
- Importing a JSON file or pasted text whose `"format"` was `null`, text (`"1"`), a list or an
  object could close the game. It's now refused like any other file that isn't a Chat Messages
  export, and other errors while reading an import's JSON are shown as an import error.
- A `.txt` file not saved as UTF-8 (e.g. ANSI, with `ä` or `é`), imported or linked to a macro,
  stopped your macros from being saved for the rest of the session, and a `.json` export could
  close the game. Its characters that can't be read are now replaced with `�` (the font may show
  `?`), with a warning, and saving and exporting work.
- A tab, a lone carriage return or another control character inside a macro's line (from an
  import, a link file or `macros.json`) was typed into chat as that key. It's now a space.

### Documentation
- The README describes what the addon does, with a quick start.
- Full usage documentation, written for the project wiki, is in `docs/wiki/`.
- `docs/screenshots.md` lists the screenshots the README and wiki still need.
