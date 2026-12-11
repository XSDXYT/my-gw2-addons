# GW2 Chat Messages — design

A Nexus addon that sends pre-written chat messages. It is modelled on the Blish HUD module
[bhm-chat-macros](https://github.com/agaertner/bhm-chat-macros) (v0.15.16, the version on its
`main` branch). The main difference is that macros are kept in a folder tree that the user builds.

## Decisions (2026-11-20)

| Topic | Decision |
|---|---|
| Tree depth | At most **6 levels of folders** (root → folder 1 → … → folder 6). Macros can sit at the root or in any folder. |
| Features | Every chat feature from bhm-chat-macros, including raw edit mode and `.txt` import/export. **No voice commands.** |
| Multi-line | A macro is an ordered list of lines. Each line has its own channel and its own message. One trigger sends the lines in order. |
| Hotkeys | Each macro can have a hotkey. CTRL, ALT and SHIFT modifiers are allowed, and so are mouse buttons (Mouse 3/4/5 only with a modifier, since 2026-11-21). Built into the addon, set in the macro editor (not Nexus keybinds). While one is being set, a key Windows saw pressed in the game's window that never reached our hook (Nexus, another addon or another program's global shortcut took it: in-game check F1, Ctrl+F1) ends the wait after a second with an error naming it; skipped: keys held since the capture started or since the game was last in front, Windows-key shortcuts, Alt+Tab/Alt+Esc/Ctrl+Esc, mouse buttons with the cursor outside the game's window; a plain Escape cancels (2026-12-03: `Hotkey::MissedKey`, `Hotkeys::PopMissed`; read-only `GetAsyncKeyState`, only during a capture). Another program's Windows global shortcut (`RegisterHotKey`) is taken before any window or `GetAsyncKeyState` sees the key, so that check can't catch it (F1 again, 2026-12-03: Ctrl+F1 was one on the tester's PC). Instead: **Set...** shows a hint after `Hotkey::kHintAfterSec` (4 s) with no key, and a set hotkey is checked by `Hotkeys::WindowsShortcut`: on its own probe thread, `RegisterHotKey` for the combo and, if Windows gives it, `UnregisterHotKey` at once (`ERROR_HOTKEY_ALREADY_REGISTERED` = taken); answers cached per combo (`Hotkey::ShortcutCache`, rechecked after a minute while shown, mouse buttons never checked). A free combo is ours for that instant, so a press then would be lost: the probe is skipped (`Retry`, after `kShortcutRetrySec`) while the combo's key or one of its modifiers is held. Programs that swallow keys with a low-level keyboard hook can't be detected: only the hint covers them. Taken: a red line under the hotkey, "(another program uses the key)" on the section's title, and a *Hotkeys* line in Check my setup. Not behind Advanced options: it only warns. The player's own game keys and Nexus keybinds come from their files since 2026-12-03 (see "Game keys"). |
| Import/export | Folder structure is carried along. An import **always shows a preview** (folders created, where each macro goes, conflicts) and changes nothing until the user confirms. |
| Game usability | Top priority: the addon must never break normal game input. See "Input safety". |

## Data model

```
Node   = Folder | Macro            (each has a stable id: 64-bit random, hex in JSON)
Folder = { id, name, children: [Node], expanded, colour? }
Macro  = { id, title, lines: [Line], gameModes: PvE|WvW|PvP, mapIds: [int], linkFile?, note? }
Line   = { channel, message, whisperTo?, squadBroadcast? }
channel ∈ Current, Emote, Say, Map, Party, Squad, Team, Reply, Whisper,
          Guild, Guild1..Guild6
```

- Folders are sorted the way the user arranges them, using drag and drop (with an option to
  sort A–Z).
- The 6-folder limit is checked on create, move and import. If moving a folder would push any of
  its descendants past level 6, the move is refused and the UI explains why.
- Storage is `<GW2>\addons\GW2_Chat_Messages\macros.json`, written via a temp file and then renamed.
  A `macros.json.bak` of the previous version is kept, and backups on a schedule (see "Backups").
- Messages are limited to 199 characters each, after placeholders are filled in. This is the same
  limit bhm uses. The editor shows a live character count.

## Saved files (2026-11-26)

How the addon changes what it saves (`macros.json`, `settings.json`, exports) without ever losing
or garbling a library, in either direction: an update reading an old file, or an old build
reading a newer one (someone going back a version, or importing a friend's export).

- **Additive vs breaking.** A new field, a new channel or a new setting is **additive**: it
  doesn't change the format number, because older builds keep it (below) and simply don't use
  it. Only a **breaking** change raises the number: a field renamed or given another meaning, a
  value stored another way, something moved. A setting is never given a new meaning under the
  same name: a new name is used instead. **Every PR that changes a saved file says in its
  description whether the change is additive or breaking** (and a breaking one raises
  `MacroTree::kFormatVersion`, adds the upgrade step and a sample file, below).
- **Unknown fields are kept.** Fields this build doesn't know are kept as they are, on the top
  level, on every folder and macro and on every line, and written back on save, so an older
  build never strips a newer feature's data (`MacroTree::Extra`). They're kept only while small
  (at most 32 per object, 8 levels deep, 256 values each; the rest are dropped with a warning),
  because the file is an untrusted input.
- **An unknown channel** (a newer version's) keeps its line as written: its channel key, message
  and recipient are kept and saved, the editor shows it as "? key" in red with an error, and the
  line is **never sent** (`SendPlan` refuses it; Raw text, .txt export and link files refuse
  such a macro, so the line can't turn into a current-channel line). Picking a channel in the
  editor replaces it.
- **A newer `macros.json` opens read-only.** A format number above this build's is read (what
  it knows), the library window says it's read-only, and nothing is saved over it: sending
  works, edits aren't saved (backups copy the file as it is). Update the addon to edit it.
- **Upgrades.** An older format is upgraded as it's read, one step per format number (the
  parser branches on `Format`), and before the first save in the new format the old file is
  copied once to `macros.json.v<N>.bak`. Every format has a sample file in `tests/samples/`
  (`macros_format<N>.json`) that the tests read, so an old format can never stop working.
- **Exports** follow the same rules: they carry `format`, `saved_by` and `"kind": "export"`. A
  newer export still imports: what this build knows is used, the rest kept, the import window
  warns, and the preview marks such items **NEWER VERSION**.
- **`settings.json`** has `"format": 1` (`Storage::kSettingsFormat`), added when it's missing;
  a newer number is kept. Unknown settings are always kept (the file is read and written whole).
- **Format 1** (the first release's) is:
  - top level: `format`, `saved_by` (the addon version that wrote it), `kind` (`"library"` or
    `"export"`), `root`, `trash` (left out when empty);
  - folders and macros: `type`, `id`, `name`, `favourite`, `colour` (folders, since 2026-12-04,
    additive; read and written on macros too, for a newer version), `expanded` (folders), `game_modes`
    and `map_ids` (left out when empty: everywhere), `children` (folders), `lines`,
    `link_file`, `hotkey`, `cooldown_sec` (macros, each only when set);
  - lines: `channel`, `message`, `whisper_to` (whispers), `squad_broadcast` (squad);
  - trash items: `item`, `from_ids`, `from_names`, `from_index`, `deleted_at` (UTC,
    `"2026-11-21T14:03:00Z"`, shown in local time).
- **Maps visited** are the player's own, so they're in `settings.json` (`visited_maps`), not in
  `maps.json`, which is only a cache that may be thrown away.
- Advanced options: no. This is invisible plumbing, the same with the box off and on.

## Features carried over from bhm-chat-macros

- **Duplicate** (built 2026-11-26 from the todo list; `Tree::Duplicate`, tested in
  `tests/MacroTreeTests.cpp`): right-click a macro > **Duplicate**. The copy goes right below it
  and is selected. It keeps the lines, filters, cooldown, note and a newer version's fields
  (`Extra`); it has no hotkey (a hotkey stays unique), isn't a favourite (at most 10, your choice)
  and isn't linked to a file (one file, one macro). Names: "Hello" > "Hello (2)", and "Hello (2)"
  > "Hello (3)", the next free number. Only a trailing " (n)" with 1 to 6 digits and no leading 0
  counts as a number ("Wing (02)" > "Wing (02) (2)"). Folders can't be duplicated. Not behind
  Advanced options: an everyday edit.
- **Moving items** (built 2026-11-30 from the todo list; not behind Advanced options: everyday
  library use). Besides dragging (by the row or its grab handle, "Grab handles"):
  - **Move up / Move down** (right-click): `Tree::Step` (tested in `tests/MacroTreeTests.cpp`).
    One place among its siblings; already first (last) in its folder, it leaves the folder and
    goes just above (below) it, one level per click, so repeated clicks climb to the top level
    (owner's choice: one folder up at a time, and down mirrors up). First (last) at the top
    level, the item is greyed out. A name taken one level up is refused with the usual error
    (`ShowError`), never renamed; leaving a folder can't break the 6-level limit. Off while
    searching or with "Only active here", as before. The folders above it open so it stays in
    view.
  - **Move to...** (right-click): a window of its own (`###chatmsg_moveto`, not a pop-up), the
    item's name in the text at the top (not the title: ImGui cuts a title at "##"), with **Top level** and the library's folders, indented as a tree
    (no macros, no collapsing), and a search box (`Search::Fold`, a folder's name; while
    searching it's a flat list of paths). A place `Tree::CanMove` refuses (the item itself, its
    own subfolders, too deep, a name taken) and the folder it's in now are greyed out, the
    reason on hover. **Move** (or a double-click) appends it to the picked folder with
    `EAction::Move` (`Flag`: from this window, for the error text), applied right after the
    window's `End` (not through the library's `ApplyPending`: the library may be closed
    meanwhile); the folders above it open and it's selected. The window closes by itself if the
    item is deleted. Works while searching the library. The list is cached on `s_TreeGen`, the
    item and the search text, rebuilt at least every `kCacheRefreshSec`, and drawn with
    `ImGuiListClipper` (one line per row).
  - **The empty space under the tree** (`##tree_end`, the top-level drop target) has its own
    right-click menu, like the items' menus: **New folder at the top level**, **New macro at the
    top level** (always the top level, whatever is selected: owner, 2026-11-30), **Expand all**,
    **Collapse all**, **Sort A-Z** (the whole library, as the toolbar's button; `EAction::Sort`
    with id 0). Every change goes through the `Action` queue.
- **Notes** (built 2026-11-26 from the todo list): a macro's **Note (never sent)**, a box about 3
  lines tall in the editor, under the link file. It's shown in grey above the lines in the quick
  menu's hover preview, found by the search ("(found in its note)"), copied by Duplicate,
  exported and imported. Saved as `"note"` in `macros.json` and exports, only when there is one
  (additive, the format stays 1). `Tree::CleanNote` cleans it, also when it's read from a file:
  "\r\n" and "\r" become "\n", other control characters (tabs, C1) become spaces, at most 10
  lines (later breaks become spaces) and 1000 bytes (cut on a character boundary; a longer one
  from a file is shortened with a warning), no spaces at the end of a line, no blank lines at
  the end. The editor's box keeps what's typed while it's being edited and shows a warning past
  1000 bytes. Folders have no note. Not behind Advanced options: never sent, useful to anyone.

- Per-line channel dropdown plus message box (the "fancy" editor). It has add, remove and
  reorder buttons.
- **Whisper** lines have a recipient field. **Squad** lines have a "broadcast" checkbox, which
  only takes effect when the player is the commander (`Mumble::Identity.IsCommander`).
- **Raw edit mode**: one line per row, written as you would type it in game (`/s hi`,
  `/w [Name] hi`, `/d ! broadcast`). Switching between the two editors converts losslessly.
  English commands are accepted, and so are the short and long forms in the German, French and
  Spanish clients (taken from bhm's localized resources).
- **Filters**: game mode (PvE/WvW/PvP) and an optional list of map ids. A macro is *active* when
  it matches the current map. Inactive macros never fire from a hotkey.
  *(Built.)* Rules, in `MacroTree` (unit tested in `tests/FilterTests.cpp`):
  - The game mode comes from Mumble's map type. PvP: PvP, GvG and tournament maps. WvW: the WvW
    maps, Edge of the Mists and Armistice Bastion. PvE: instance, public, tutorial, public-mini and
    big-battle maps. Redirects and character creation are "no mode", where only macros active
    everywhere match.
  - A macro needs at least one game mode (the editor refuses to untick the last one). An empty
    map list means any map; otherwise the current map id must be listed (at most 50 ids).
  - A hotkey only counts for active macros, so two macros can share a hotkey if their filters
    never overlap (for example one WvW and one PvE). The editor warns only about overlapping ones.
  - The quick menu lists only active macros, and hides folders without any (except the
    Favourites at its top, shown everywhere, faded). The library tree
    shows every macro, with inactive ones dimmed. **Send now** in the library always works.
  - **Folder filters** (built 2026-11-24 from the todo list; owner's decisions): a folder has
    game modes and a map list too, and **they add up** with the macros' own: a macro (or
    folder) is active only where its own filter and every folder above it allow. Game modes:
    every one on the way up must allow the mode. Maps: every list that isn't empty must have the
    map (an empty list = any map). `MacroTree::ReachOf` combines them (`Reach`: modes, any map or
    the maps in common), used by `IsActive`, `NeverActive` and `FiltersOverlap` (hotkey clashes,
    in the editor and the import preview), so hotkeys, the quick menu, favourites' fading and
    **Only active here** all follow folders. A macro moved into a filtered folder follows it.
    - Why add up and not replace: a folder can only narrow things, so "WvW only" on a folder
      guarantees nothing inside fires in PvE, and a macro's own filter is never silently
      ignored. The catch, filters with nothing in common (a PvE macro in a WvW folder), is shown:
      the editor says "can't be active anywhere".
    - **Where it's set:** the name pop-up (new folder, rename a folder) has **Active in:** PvE /
      WvW / PvP (at least one stays ticked) and says the maps are in the folder's details. The
      folder's details pane has the same **Where it's active** section as a macro (game modes,
      maps, map search, "Active here"). Both editors list "Also limited by the folders above it:
      Raids (PvE), ..." and warn when the node can't be active anywhere.
    - **In the tree:** a folder with its own filter shows a tag after its name, `[PvE]`,
      `[WvW, PvP]`, `[3 maps]`, `[WvW, 2 maps]` (no tags on macros: they already dim). A folder
      that isn't active here (its filter or one above it) is dimmed like a macro, and so is
      everything inside it.
    - **macros.json:** a folder writes `"game_modes"` and `"map_ids"` only when it has a filter,
      so folders without one look as before; they're read like a macro's. No migration: there's
      no release yet, and the owner starts with a fresh library (planning for future format
      changes is a todo item).
    - **Import / export:** an exported folder carries its filter. An imported new folder, or a
      folder that **Replace**s one, brings its filter; **Merge** keeps the existing folder's. A
      too-deep folder that's left out with its contents moved up (**Move the contents of
      too-deep folders up a level**) loses its filter, so those macros are less limited.
  - Map names (GW2 API) come with phase 6; for now maps are entered by id or with "Add this map".
  - **Map picker** (built 2026-11-23 from the todo list, section 2): under the map buttons, a
    "Find a map by name or id" box lists up to 12 matches from the GW2 API's full map list
    ("Name - Region (id)", case and accents ignored; maps you've been to first, then by name), and
    a "Maps you've been to" dropdown lists the last 30 maps you visited (every map change is
    remembered, at most 200, in `settings.json` as `visited_maps`). Clicking one adds it; one already in the list is
    shown greyed. A map id the full list doesn't have is drawn in yellow with "(!)" and a tooltip:
    removed or replaced in a game update (the filter then never matches) or an instance the API
    doesn't list. Filters keep storing ids, so a rename only changes the label. Rules in
    `src/MapCatalog.*` (tested in `tests/MapCatalogTests.cpp`); network and threads in
    `src/MapNames.*`. Not done: the GW2 wiki as a fallback (the API covers the maps people use;
    the wiki refuses automated requests).
- **Quick menu**: the Quick Access right-click menu and a hotkey-opened pop-up show the tree as
  nested menus, with only the active macros listed. *(Built: folders without macros are hidden;
  macros are coloured by channel, show their hotkey, and preview their lines on hover. The pop-up
  is opened by a Nexus InputBind, "Open Chat Messages quick menu", registered with `"(null)"`. Menu
  sends report failures as alerts. Until filters exist, every macro is listed.)*
- **Placeholders** (decided 2026-11-20: **no `{wp}`, `{poi}` or `{area}`**; GW2 API map data is
  only used as a cache, for map names):
  - Built (`src/Placeholders.*`, unit tested in `tests/PlaceholderTests.cpp`): `{time}` (21:05),
    `{hour}`, `{min}`, `{today}` ("Friday, 20.11.2026", weekday in the Windows language),
    `{random}` (0-100), `{random max}` (0-max), `{random min max}` (inclusive, swapped if
    reversed), and `{nexus}` (bhm's `{blish}`: "Chat Messages 2026.11.21.1412").
  - Also built: `{map}` (the current map's name).
  - **Removed (owner, 2026-11-23): `{txt file}` and `{json path url}`.** A shared or imported macro
    could use them to type out a file from the addon folder or to make the PC fetch an address
    (SEC-012, SEC-013). A line that still has one is refused when sent (`Expand` gives an error;
    nothing is typed, and it's never sent as plain text), the editor shows a red note under it,
    and the import preview marks the macro REMOVED PLACEHOLDER (`Placeholders::UsesRemoved`).
    `Http::GetPublic` and `src/NetAddress.*` went with `{json}`; `Http::Get` stays for map names,
    with an address built into the addon.
  - Map names: `src/MapNames.*` asks `https://api.guildwars2.com/v2/maps?ids=...&lang=<lang>` (no
    API key) and caches the names in `<GW2>\addons\GW2_Chat_Messages\maps.json`. The current map is
    looked up in the background whenever it changes; ids the API doesn't know aren't asked again
    for 5 minutes. A bad cache file is just rebuilt. The filter editor shows names instead of ids.
  - **Names follow the addon's language** (2026-11-23): German, French, Spanish and Chinese where
    the API has them, English otherwise (`MapCatalog::ApiLang`). `{map}` types the name in that
    language. Changing the language throws the names away (the visited maps, in `settings.json`, stay) and fetches
    them again.
  - **The full list** (2026-11-23): `/v2/maps` (every id), then the names 200 ids at a time with a
    short pause between requests, on a background thread: on the first run (10 seconds after
    load, so the language has settled), when the list is a week old, when the language changes,
    and with **Refresh map list** on the options page (which also shows how many maps and from
    when, or why the last refresh failed). The list and names are only replaced when every
    request worked. `maps.json` is format 2: `lang`, `maps` (id, name, region), `listed`,
    `listed_at` (UTC seconds); a file in another format is rebuilt. The maps visited moved to
    `settings.json` (`visited_maps`, 2026-11-26): `maps.json` is only a cache. Names and regions must
    pass `Localization::SafeText` and be at most 200 bytes; the file is read only up to 4 MB.
  - **After a game update** (built 2026-11-26 from the todo list): once a minute the render thread
    passes MumbleLink's `Context.BuildID` to `MapNames::Check`. A new build (`MapCatalog::NoteBuild`)
    fetches the full list again a minute later (past the loading screen), and once more a day
    after (the API may list a new map a little after the patch); the weekly refresh goes on. The
    first build ever seen (a first run, or an older addon's `maps.json`) is only remembered, so a
    first start doesn't fetch twice; 0 (MumbleLink not filled in yet) is ignored. A failed fetch
    is tried again after 30 minutes. `maps.json` gains `build` (the last build seen),
    `build_seen_at` (when it was first seen, UTC seconds) and `listed_build` (the build the list
    was fetched under), written when not 0 and kept on a language change (additive). Not behind
    Advanced options: automatic and invisible.
  - Syntax: `{name arg arg}`, case-insensitive, arguments separated by spaces.
  - Differences from bhm, on purpose: an unknown `{word}` is sent as typed (bhm drops the whole
    line), and a known placeholder that fails stops the whole macro with a message (bhm silently
    drops that line).
  - Filled in on the sender's worker thread (`{map}` may wait on the network), before the plan is
    built, so the 199-unit check uses the real text and nothing is typed if a placeholder fails.
    The status shows "Preparing..." meanwhile. A value isn't expanded again. The editor shows "~" on lengths of lines with placeholders.
  - A value can't add a key or a command (SEC-013). Its control characters (C0, DEL, C1) become
    spaces. `SendPlan::Build` refuses typed text with any control character, and a "/" that came
    from a value where chat reads a command: at the start of a box we type into (after any kind of
    space, even after our own `/s `), or right after a command word and its spaces. The game reads
    commands as the text arrives and a channel command empties the box, so in `/g {map}` a value
    `/w Name` would whisper. Kept after `{txt}`/`{json}` were removed: `{map}` and `{today}`
    still bring in outside text. `Placeholders::Result::FromValue` marks the bytes that came from values.
  - Waypoint and other chat links (`[&BDAEAAA=]`) need no feature: they're typed as text and the
    game turns them into links.
- **Preview** (built 2026-11-23): a button next to **Send now** shows what it would type, line by
  line, without sending anything. It goes through `SendPlan::Prepare` (fill in placeholders, then
  `Build` with their origins), the same function a real send uses, so every check runs (199
  units, control characters, SEC-013 commands, an empty whisper recipient or one over
  `ChatLine::kMaxRecipientLength`, 29 units: SEC-035). `SendPlan::Describe`
  turns the plan's steps into the text per box: `/s hello`; for a whisper `/w Name`, then Tab,
  then the message; for a squad broadcast (as commander) just the message. On the render
  thread `{map}` uses only the map name cache (`Sender::Preview`): an unknown name is requested in
  the background and the preview says to try again, so the game never waits on the network. An
  error opens the error window ("Clicked Preview for ... (nothing was sent)"). The preview stays
  under the button until the macro's lines change, another macro is selected, or **Close
  preview**. `{random}` and the time are filled in again on the real send, and the preview says
  so.
- **`.txt` link file**: optional two-way sync of one macro with a text file in raw format.
  *(Built in phase 7 part 2; `src/LinkSync.*`, unit tested in `tests/LinkSyncTests.cpp`.)*
  - Set in the macro editor ("Text file link"). A path without a drive is relative to
    `<addon>\links\`; it must end in `.txt`. Two macros can't link the same file.
  - Linking: a file that already has lines replaces the macro's lines; a missing or empty file is
    created from the macro.
  - The render thread checks linked files once a second (a stat each; a file is only read when
    its last-write time changed). A file changed since the last sync wins over the macro (it's
    the newer edit); otherwise a macro edited in the addon is written to the file (CRLF, atomic
    temp + rename). Formatting-only differences never cause a write. At load, the file wins.
  - A deleted file is never recreated behind the user's back: the editor says so and offers
    "Recreate the file". A file that can't be read is never overwritten. Over 50 lines: the first
    50 are used and the file's extra lines are kept until the macro is edited.
  - The sync state is in memory only. Unload does a last sync.
  - An advanced option (see "Advanced options"): hidden, not synced and not sendable while the
    box is off. The sync state is kept meanwhile, so turning it back on in the same session
    resolves as usual (a file changed meanwhile wins, otherwise the macro is written).
- **Advanced options** (2026-11-25): one checkbox on the options page (General tab),
  settings.json `"advanced_options"`, with **[?]** opening the wiki page `Advanced-Options`.
  Features most players never need sit behind it, so the editor stays short and nothing
  surprising happens unless the user turned it on. *(`src/Advanced.*`, tested in
  `tests/AdvancedTests.cpp`.)*
  - Behind it now, and what "off" means for each:
    - text file links: hidden, not synced, and a linked macro is blocked (below);
    - a macro's hotkey cooldown: the row is hidden (a grey line shows a set value) and the
      cooldown is ignored (`Advanced::CooldownSec`); the 1-second guard still applies;
    - the Raw text tab: hidden; the editor is always on Lines;
    - Import's **A whole library**: hidden, macros only;
    - Import's **Keep hotkeys**: hidden and forced off;
    - **Refresh map list**: hidden (the automatic refreshes go on), and the map picker's hint no
      longer points at it;
    - the **frame recorder** (2026-11-28), only in builds made on the owner's PC: hidden, and a
      recording stops when the box is turned off. Not per-macro; behind the box because it's a
      developer's tool (`docs/performance.md`, "The frame recorder").
    - the **test checklists** (2026-12-02), in the same local builds only: the buttons on the
      options page and the two Quick Access menu items are hidden, and the windows close. A tool
      for testing, not a feature (see "Test checklists").
    The options page counts the macros that use one (linked, with a cooldown) while it's off.
  - Your own language files were behind it from 2026-11-25 to 2026-11-26; they now have their
    own opt-in next to the Language dropdown ("Languages"), since players who use a language file
    don't need the other advanced features.
  - Planned behind it (owner, 2026-11-25; each in `docs/todo.md`): timed lines, scheduled and
    repeating macros, copy to the clipboard as a fallback, and your own text values (`{v:...}`).
    Reading the player's real keybinds was on this list too; on 2026-12-03 the
    owner took it off: it only makes the hotkey warnings right, so it works with the box off
    (`docs/todo.md`, section 1). `{pick a|b|c}` was on it too; on 2026-12-06 the owner took it off
    with "Send one line at random" (neither is behind the box: one press still sends one
    message). A per-macro feature (a placeholder,
    timed or scheduled lines) goes into `Advanced::Uses`, so a macro using it is blocked while
    the box is off; one that isn't per-macro (the clipboard offer) is simply hidden
    and not used while it's off. A placeholder behind the box is left as typed while it's off,
    so the macro is blocked rather than sending a raw `{v:guild}`.
  - Off: the feature's UI is hidden, and a macro that uses one is blocked: its hotkey never
    fires (one Nexus alert per press when no other macro takes the key), the quick menu shows it
    faded and unclickable (search Enter skips it), Send now shows the error window, and the
    library dims it with a note in its editor. Its settings, hotkey included, are kept; the
    hotkey still counts in the "Also set on" warning.
  - Default: off, for everyone (owner, 2026-11-25: there are no users yet, so no update rule).
    Only a saved `true` turns it on.

## Macro editor layout (decided and built 2026-11-26)

*(Owner's pick from five drawn options, to-do "Look at the layout of the macro settings": layout
B, one column, most-used first. Built in `Ui.cpp` (`DrawDetailsHeader`, `DrawMacroEditor`,
`DrawAdvanced`); the folding state is `src/EditorLayout.*`, saved as `"editor_sections"` in
`settings.json` (`where`, `hotkey`, `note`, `advanced`; Hotkey and Note open by default). A tabbed layout as a choice on the options page is in `docs/todo.md`, section
5.)*

The details pane for a selected macro, top to bottom:

- **Header:** the name, with **Send now**, **Preview** and a **...** menu (Rename, Delete,
  Duplicate) on the same row (they wrap under it when the pane is narrow). Under it one grey
  line: the folder path, the hotkey and where it's active ("Examples > Basics · Ctrl+F1 ·
  Everywhere"). It replaces today's "Macro" / name / "In: ..." / Rename and Delete rows.
- **Lines** first, under a "Lines (n)" header with **Placeholders (?)** on its right. One row per
  line: its number, the channel drop-down (in the channel's colour), the message box, the
  character count, move up/down arrows and a delete **x**. A Whisper line has a narrow
  **Recipient** box in the same row, a Squad line its **Broadcast** tick box. A line over 199
  characters gets a red count and one red sentence under the row. A wide **+ Add line** below.
  A macro made with **New macro** starts with one empty line to Current, its message box focused
  (owner, 2026-12-02; only there: imports, the examples and Duplicate keep their own lines).
  Today each line takes three rows (arrows, channel and Remove; the text; the count).
- **Three folding sections**, each showing a summary in its header when closed:
  **Where it's active:** Everywhere / PvE, 3 maps ...; **Hotkey and favourite:** Ctrl+F1;
  **Note:** its first words. A warning shows in the closed header too (a shared hotkey, "can't
  be active anywhere"), so folding never hides a problem.
- **Advanced**, one folding section at the bottom, only while the Advanced options box is
  ticked: the Lines / Raw text choice, the cooldown and the text file link (later timed lines,
  a schedule ...). With the box off it isn't there at all, with no gap. A macro that uses an
  advanced feature while the box is off keeps its yellow note under the header and a faded
  **Send now**, as today, and a cooldown keeps its grey "kept, ignored" line.

Defaults (owner, 2026-11-26):

- **Folding:** each section's open or closed state is remembered between macros (one state per
  section for the whole library, not per macro), saved in `settings.json`.
- **Send now and Preview** stay in the header only (no second copy under the lines).
- **Moving lines:** the up/down arrows, and a grab handle at the start of each row (built
  2026-12-01, "Grab handles").
- **Folders:** the same header (name, **...** menu, path and summary) plus **Where it's active**
  and the folder's other settings; a folder has no lines, hotkey or note.
- Works at small window sizes and big text sizes: one column, rows wrap (`UiFont::Row`), sizes
  from `Px()` or measured text.
- When built: new screenshots of the pane with the box off, and with it on where it differs;
  the in-game checks for the screens it changes.

## Library look (UI review, built 2026-11-30)

From the frontend-design skill's review of the UI (owner, 2026-11-29: build them all; todo
section 2 until 2026-11-30). Looks and wording only: nothing behind Advanced options, and each
works with the box off and on.

- **Kept as they are, on purpose:** Nexus' ImGui theme (every addon shares it, so a palette of
  our own would look foreign; Pie UI's theme is the player's own opt-in, see "Pie UI theme"), Nexus' fonts
  (until a font of our own, `docs/todo.md` section 4), and no animation (it would cost frames).
  The one bold touch is meant for the preview in the game's chat look (`docs/todo.md`, section 3).
- **Toolbar** (`DrawToolbar`), in groups with a wider gap between them (`UiFont::Px(10)` more
  than the item spacing, none at the start of a wrapped row): **New folder**, **New macro** |
  **Expand all**, **Collapse all**, **Sort A-Z** | **Import and export** | **Send log** (2026-12-02)
  and the gear. **Import and
  export** opens a small menu (`##import_export`, at the library window's level): **Import...**,
  **Export all**, **Export some...**, **Exports folder**, each with its old tooltip. The **Text
  size** dropdown left the toolbar (it's in Settings > Look and language). The tour's toolbar step says
  "Import and export shares macros with other players."
- **Blocked macros** (linked to a file while Advanced options are off) stay dimmed like inactive
  ones, and say why: "(advanced option)" in `ImGuiCol_TextDisabled` after the row's label in the
  tree (drawn on the window's draw list, after the channel tag when that's on; the label's width
  is measured once per row and font size and kept with the cached label), and
  `"%s (advanced option)"` as the quick menu entry's label (built only for blocked entries).
  Not part of the cached row label, so it needs no cache rule for the checkbox.
- **Hover preview in the tree:** a macro row shows `MacroPreviewTooltip` (note, then up to 8
  lines with their channels) after 0.4 s of hovering (`HoveredIdTimer`), not while dragging; a
  blocked macro shows why instead, as in the quick menu. No "not set for this map" line: the
  tree's dimming says so, and clicking a row selects it instead of sending. Only the hovered row
  builds a tooltip.
- **Send progress** ("Preparing...", "Sending line %zu of %zu...") is in the normal text colour;
  `kWarnColor` is for warnings only.
- **Empty states:** library "No macros yet. Click New macro, or add the example macros in
  Settings."; quick menu "No macros yet: open the library to make one." (its **Open macro
  library** item is right under it); details pane "Select a folder or macro, or make one with New
  macro.".
- **Header line** (grey, under the name): whole sentences, no middle dots. `HeaderWhere`: "At the
  top level." or "In %s." (the folders, joined by " > "); "Hotkey %s." for a macro with a hotkey;
  `ActiveSentence`: "Active everywhere.", "Active in %s." (modes), "Active on %s." (maps), "Active
  in %s on %s.". Each is a `T()` sentence; they're joined with a space.

## Grab handles (built 2026-12-01)

From the todo list (section 1, owner: the lines and the library tree together). Not behind
Advanced options: plain editing. Works with the box off and on (Raw text has no rows to drag).

- **One look for both lists** (`GripHandle`, `DrawDropLine`, `DrawDropInto` in `Ui.cpp`): a
  handle of 2 x 3 dots (`GripWidth()`, from the font size), grey, white while hovered (the hand
  cursor), faded when dragging is off. A drop shows a line between rows with a dot at its start,
  or a light fill and a frame on a folder it goes into (`ImGuiCol_DragDropTarget`), sizes from
  the font size.
- **The library tree** (owner, 2026-12-01: the handle at the left, in a column of its own): the
  rows are indented past a handle column at the tree's left edge (`s_TreeGripX`), so the handle
  stays in view at any depth and while the tree scrolls sideways is the only thing in that
  column. Dragging the handle and dragging the row start the same drag (`DragSourceFor`), with
  the same rules (`Tree::CanMove`) and the same `Action` queue. Clicking the handle selects the
  row. While searching or with "Only active..." ticked, the handle is faded and its tooltip says
  what to clear. The drag tooltip's second line says what the drop will do ("Into %s", "Above
  %s", "Below %s", "At the end of the top level", "Into the trash bin") or why it can't
  (`s_DragHint` / `s_DragError`: the targets set the next frame's text while the tree is drawn,
  so it shows whichever row the tooltip is drawn on). The empty space under the tree and the
  trash bin show the same markers.
- **The editor's lines** (owner, 2026-12-01: the handle at the start of the row, the arrows
  kept): a handle before the line number; a macro with one line has it faded. Its drag
  (`kLinePayload`: the macro's id and the line's index) only drops in the same macro: the top
  half of a row puts it above that row, the bottom half below; no marker where it wouldn't
  move. A drag never starts from the message box. The move is applied after the rows are drawn.
  The up/down arrows and **X** stay at the end of the row (they work at big text sizes and in
  small windows, where dragging is fiddly).
- **Frame rate:** one more invisible button per tree row and per line; markers and hints only
  while something is dragged. No new loop over the library.

## Folder colours (built 2026-12-04)

From `docs/todo.md` 2.1 (owner, 2026-12-04: a palette of 8). A folder's name can be drawn in a
colour of its own, so *Raids*, *WvW* or *Guild* stand out in a big tree.
- **Palette, not free colours:** `src/FolderColours.*` has eight entries (red, orange, yellow,
  green, teal, blue, purple, pink), each a saved key, a `TX` label and an RGB light enough to
  read on Nexus' and Pie UI's dark backgrounds. Free RGB was left out: it would allow colours
  that can't be read on a dark theme.
- **Saved:** `"colour": "<key>"` on the folder in `macros.json` and exports (left out for the
  default). Additive: `kFormatVersion` stays 1. Keys are 1 to 24 of `a-z`, `0-9`, `_`, `-`
  (`MacroTree::ValidColourKey`); anything else is dropped on load with a warning. A key this
  version doesn't know (a newer version's colour) is kept and saved as it is, and drawn in the
  default colour, with a grey line in the folder's details. Read and written on macros too, so
  a later macro colour isn't lost, though this version never sets or draws one. Never rename or
  reuse a key: a new colour gets a new one.
- **Picker:** a **Colour:** row in the folder's details (under **Favourite**): **Default**, then
  the eight swatches (`ColorButton`, the frame height square, a `UiFont::Row` that wraps), each
  with its name as a tooltip; the chosen one has a frame in the text colour.
- **Where it shows** (`FolderColourVec`): the tree row, favourite folders and folders in the
  quick menu, the Import preview, the Export window and **Move to...** (a folder it can't go into is faded in its own colour). Dimming for "not active here" still
  applies. Not inherited: the folders inside keep their own colour, and macros keep their
  channel's colour. Sort, search and the settings headings are unchanged.
- **Duplicate** copies macros only (a macro's kept colour goes along). Import keeps the colour,
  also on a replaced folder, and a key this version doesn't know marks the item **NEWER
  VERSION** in the preview (`MacroTree::HasUnknownColour`); the Blish HUD import sets none.
- **Advanced options:** no. It only changes how a folder looks, for everyone.
- **Render-thread budget:** per drawn folder row, at most eight string compares; nothing cached
  or written per frame. A change marks the library dirty like any edit.

## Pie UI theme (built 2026-12-04)

From `docs/todo.md` 2.2 (owner, 2026-11-29, and 2026-12-04: a checkbox to turn it on, always
shown). [Pie UI](https://github.com/PieOrCake/pie_ui) is a Nexus addon with themes of its own; it
publishes its palette for other addons over the Nexus event bus (its `PieUiAPI.h` and
`INTEGRATION.md`, API version 1). Our side is written from that contract, not copied.
- **The setting:** **Use Pie UI's colours in this addon's windows** in Settings > **Look and
  language** > *Colours* (the tab with Text size, the other setting about how our windows look;
  the tab was renamed from "Text and language" for it), with a **(?)**. Saved as
  `"pie_ui_theme"` in `settings.json` (additive; off unless saved as true,
  `PieTheme::FromSettings`). Always shown, so it can be found and ticked before Pie UI is
  installed: a grey line says "Pie UI isn't loaded..." until Pie UI answers, and "...hasn't sent
  its colours yet" while it's ticked and no theme has come.
- **Events** (`src/PieUi.*`): `PieUi::Init` (in `AddonLoad`) subscribes to `EV_PIE_UI_READY` and
  `EV_PIEUI_THEME`, then raises `EV_PIE_UI_PING` and `EV_PIEUI_REQUEST_THEME`; Pie UI answers at
  once if it's loaded, and raises both itself when it loads later. `PieUi::Shutdown`
  unsubscribes, first thing in `AddonUnload`. Subscribing doesn't depend on the checkbox:
  without Pie UI nothing ever arrives.
- **Untrusted payload** (`docs/security-review.md`): `PieTheme::Copy` refuses null, a version other
  than 1 (reading only its 4 bytes first) and a count of 0 or above 96, and copies at most our
  `ImGuiCol_COUNT` (53 in ImGui 1.80) colours. The pointer is never kept. A refused theme logs
  one warning and leaves the last good one.
- **Threads:** the handlers may run on any thread. They copy the checked palette under a mutex
  and bump a generation counter; the render thread (`PushPieTheme`) takes a copy only when the
  generation changed.
- **Where it applies:** pushed with `PushStyleColor` right after `UiFont::Push` in `Ui::Render`
  and popped before `UiFont::Pop`, so it covers every window we draw there (the library, the
  quick menu pop-up, Settings, Import, Export, Move to..., the send log, the welcome and tour,
  What's new, the error window) and nothing else. Never written into Nexus' shared `ImGuiStyle`.
  Not on our page in Nexus > Options and not in the Quick Access right-click menu (both are
  Nexus' windows).
- **Kept:** our own colours (channels, folders, warnings, the tour's yellow, dimming). `accent`
  isn't used yet. Fonts aren't shared, so **Text size** is unchanged.
- **Not handled:** Pie UI has no "unloaded" event, so if it's unloaded while the game runs, our
  windows keep its last colours until the box is unticked or the game restarts.
- **Advanced options:** no (owner, 2026-11-29): its own opt-in, off by default, only colours.
- **Render-thread budget:** per frame while ticked, one atomic read and about 53 pushes and one
  pop; a copy of about 400 bytes only when the theme changes. No disk or network.
- **Credit:** README and wiki Home, "Credits" (owner requirement).

## Starter library

Built 2026-11-23 (todo section 2). On the **first run** (no `macros.json` yet) an **Examples**
folder, with nested folders, is added without asking, so new users see what a macro can do and
the tour has something to show (see "First-run welcome and tour"). From 2026-11-26 to 2026-11-28
the welcome asked first; the owner chose to add them unasked again (2026-11-28), since they have
no hotkeys and are easy to delete:

```
Examples
├── Hello                      Say: "Hello everyone!"
├── Basics
│   ├── Two channels           Say, then Party
│   ├── Whisper a friend       a whisper to "Friend Name"
│   ├── Wave                   an emote
│   └── Welcome (random)       one of three greetings, picked at random
├── Placeholders
│   ├── Roll a die             {random 1 6}
│   ├── Time check             {time}
│   └── Where am I             {map}
└── Filters
    ├── In WvW
    │   └── Stack on tag       squad (broadcast as commander), WvW only
    └── In Lion's Arch
        └── Meet at the bank   map chat, only in Lion's Arch
```

- **In the addon's language** at the moment it's added (names and lines are `TR` texts, so
  de/fr/es get their own; map names in the lines are written per language). No hotkeys and no
  cooldowns: nothing fires until the user sets a key.
- **Once only:** `settings.json` gets `"examples_added": true` when they're added, and the first
  time the addon loads with a library already there, so a `macros.json` removed on purpose later
  starts empty, as before (no welcome either: `"welcome_shown"`). A library restored from the `.bak` doesn't get examples either, and a
  missing `macros.json` with its `.bak` still there isn't a first run (saving the examples
  would soon overwrite that backup).
- **Getting them back:** the options page has **Add the example macros** (decided by the owner
  2026-11-23: ask first, replace, never merge). The button only opens the library; the library
  window asks, at its own ID level:
  - **An Examples folder exists** (`Examples::Find`, by the reserved id, so a renamed or moved
    one counts): "Replace the examples?", with how many folders and macros go and that macros
    the user added or changed there go too. **Replace** puts a fresh copy in the old one's place
    (same folder and position; the top level if its sub-folders wouldn't fit within 6 levels).
    The old folder goes to the trash bin when the bin is on (as an ordinary folder: it gives up
    the reserved id first, so a restore never brings back a second tracked one), otherwise it's
    deleted for good, and the prompt says which. No merge and no "Examples (2)" beside it.
  - **None in the tree, but `"examples_added"` is set** (added at the first run or by the button
    before): "Add the examples again?". An old one in the trash bin gives up the id to the new
    one and stays there as an ordinary folder.
  - **Never added** (a library from before the starter library): added at once, and the setting
    is set.
  The new folder is selected and shown, with a status line. `Examples::AddAgain`, `Replace` and
  `Tree::ReleaseReservedId`, tested in `tests/ExamplesTests.cpp`.
- `src/Examples.*` builds it (no Nexus or ImGui), tested by `tests/ExamplesTests.cpp`: the shape,
  every line within 199 units with no removed placeholder, a save and load round trip, and the
  "(2)" names. It's an ordinary folder: edit, move or delete it like any other.
- **A reserved id** (decided by the owner, 2026-11-23), so the addon can always find the
  Examples folder it made, even after a rename or a language change (for the "ask first,
  overwrite" idea in `docs/todo.md`). The top Examples folder gets
  `MacroTree::kReservedExamplesId` (`Examples::kFolderId`, `4558414d504c4531` in
  `macros.json`), and nothing else can ever hold it:
  - `Tree::NewId` never returns it (nor 0), so no folder or macro the user or the addon makes
    gets it. Only `Tree::ClaimReservedId` gives it out, to a folder in the tree, and only while
    no folder in the tree or the bin has it.
  - Loading keeps it only on a folder, and only once (like any id); a macro with it, or a second
    folder, gets a new id with the usual "Gave new ids" warning. A hand-edited or damaged file
    can't move it onto something else.
  - Imports and copies always get new ids, so someone else's exported Examples folder comes in
    as an ordinary folder.
  - In the trash bin it still counts (a new copy gets an ordinary id), and restoring the folder
    keeps it. A folder rebuilt by a restore (for an item whose folder is gone) never takes it.
  - A second copy ("Examples (2)") has an ordinary id.
  Tested in `tests/ExamplesTests.cpp`.

## First-run welcome and tour

Built 2026-11-26 (todo section 1, decided by the owner the same day); reworked 2026-11-28
(owner): the examples are added without asking, and the welcome only offers the tour. Not behind
Advanced options: it's for everyone, and the tour never points at anything behind the box.

- **When:** only on a real first run: no `macros.json`, no `.bak`, nothing loaded, and none of
  `"examples_added"`, `"welcome_shown"` or `"welcome_pending"` saved (`Welcome::Decide`). Then
  `Ui::Init` adds the Examples folder (selected, open; saved on the first frame) and saves
  `"welcome_pending": true`. Anyone updating with a library already gets no welcome and no
  examples; `"examples_added"` and `"welcome_shown"` are saved then, so it never shows later.
  The library window opens by itself once the game is in gameplay (not on the loading screen
  or character select), with the welcome in front of it.
- **The welcome** (a window of its own, `###chatmsg_welcome`, centred, with no close button: it
  stays until it's answered), one page: what the addon keeps, the Examples folder ("Try them,
  change them or delete them. The addon's options page can add them again."), and "Take a short
  tour of the library window?" **Take the tour** or **Not now**. Either answer saves
  `"welcome_shown": true` and `"welcome_pending": false`. Closing the game before answering
  shows it again next time (`"welcome_pending"`), without adding the examples again. It was a
  pop-up until 2026-11-28; in game it never showed, because every addon shares ImGui's pop-up
  stack and another window taking focus closes an open pop-up. The window stays in front of our
  other windows, as the error window does, waits while a tour runs, and has the tour's look (a
  solid background and the yellow border, `PushStandOut`; it blended into the library in game,
  2026-11-30), and closing the library
  leaves it open.
- **The tour** (`Welcome::Steps`, 8 steps; texts are `TX`): the tree, the toolbar (New folder,
  New macro), the search box, the selected macro's header (Send now, Preview, "..."), the lines,
  the folding sections, then two steps in words: the quick bubble icon and the quick menu, and the
  options page (naming the Advanced options box once). Each step:
  - outlines its part of the library window (a yellow frame on the foreground draw list; the
    parts call `TourMark` after drawing, so the frame follows the window, the text size and
    the layout), clipped to the window;
  - puts a small box beside it (below, else above, right, left; else in the middle of the window)
    with the title, the text, "Step n of 8", **Back**, **Next** (**Finish** on the last) and
    **Skip the tour**. The box stays in front of our windows without taking the keyboard, as
    the error window does, and hides while a pop-up is open. It has the outline's yellow as a
    border, as thick, and a solid background (2026-11-30: with Nexus' thin grey border and
    see-through background it looked like part of the library under it).
  - The tree step opens the Examples folder (and the folders above it), so the tree shows it.
  - The editor steps need a macro: with none selected, the tour selects the first example with
    several lines ("Two channels"), else the first example, else the first macro in the
    library; with none, the step explains in words ("Make a macro, or select one...").
  - Closing the library window ends the tour. The same tour runs with Advanced options on or off.
- **Again:** **Take the tour** on the options page (General tab) opens the library and starts it.
- `src/Welcome.*` (no Nexus or ImGui) holds `Decide`, the steps and `NeedsMacro`, tested by
  `tests/WelcomeTests.cpp`.

## Update notes

Built 2026-11-26 (owner): "What's new" once after an update. Not behind Advanced options: it has
its own box.

- **The notes are `CHANGELOG.md`**, built into the DLL (resource type `NOTES`, `IDR_CHANGELOG`),
  since the updater only ships the DLL. They're in English; the window says so in other
  languages. `tools\set_version.ps1` moves the `[Unreleased]` notes under the new version
  (`## [2026.11.21.1412] - 2026-11-21 (Dev)`) with a new empty `[Unreleased]` above, so a
  release's DLL carries its own section.
- **By channel** (owner, 2026-11-27): each heading ends with its release's channel, and a build
  shows the releases its channel follows: a **Rel** build the Rel releases only, a **Beta** build
  Beta and Rel, a **Dev** build all of them. A heading without a channel (written by hand, or any
  other word in the parentheses) shows on every channel (`ReleaseNotes::ParseChannel`,
  `ChannelShows`; the running channel is `CHATMSG_VER_CHANNEL`). Considered and not built: fetching
  the notes from the GitHub releases (they could be edited after a release, but it needs the
  network, a new host and a new untrusted input, with the built-in notes as the fallback).
- **When:** at load, `ReleaseNotes::Decide` compares `"notes_seen"` (in `settings.json`, the
  version tag whose notes were last shown) with the running version:
  - newer than the one seen, with a section to show: the window opens once in gameplay, with
    every version on a channel this build shows that's newer than the one seen (the version that
    was running before, so never the older notes again) up to this one, newest first; only the
    running version's for an update from before this feature, which has no `"notes_seen"`. `"notes_seen"` is saved when it's
    closed;
  - a first run (the welcome shows instead), notes turned off, or no section with notes to show
    (a Dev build between releases; an empty section, or only other channels' releases, counts as
    none): nothing shows and `"notes_seen"` is set now;
  - the same version: nothing; an older DLL: nothing, and its version is set now, so
    `"notes_seen"` is always the version that was running last.
- **The window** (`###chatmsg_notes`, about 540x440, resizable): the notes in a scrolling box
  (each version's title, its `###` headings, bullets with their indent, wrapped; `**`, backticks
  and links shown as plain text), **Show what's new after each update** and **Close**.
- **The setting:** `"show_update_notes"` (on unless saved as false), the same box on the options
  page (General tab).
- `src/ReleaseNotes.*` (no Nexus or ImGui): versions, sections, `Since`, `Decide` and
  `ToBlocks`, tested by `tests/WelcomeTests.cpp`. The changelog is built in, so it isn't an
  untrusted input; `"notes_seen"` is read as a string and anything that isn't a version counts
  as none.

## Settings window

*(Built 2026-11-28; in `Ui.cpp`: `DrawSettings`, `DrawSettingsWindow`, `GearButton`.)*

Nexus has no "open my options" API (as of API v6), so the addon has a **Settings window** of its
own (`Chat Messages settings###chatmsg_settings`) next to the page in Nexus > Options.
- **One function for both places:** `DrawSettings(bool aOwnWindow)` draws the settings (the
  tabs, then the version and links at the bottom: see "Settings tabs" below). `Ui::RenderOptions` calls it
  for Nexus' page and `DrawSettingsWindow` for ours, so both always show the same settings and
  read and write the same values; a setting added later appears in both, and a change in one
  shows in the other at once (ImGui keeps each window's widgets apart). Nexus' page keeps the
  full settings, since players go there for every addon. The only differences: a grey line on
  Nexus' page ("These settings are also under the gear..."), and the Text size note (ours uses
  the addon's text size, Nexus' page Nexus' font).
- **Pop-ups** opened from the settings (the Restore tab's confirmation) open and draw inside
  the same function, so they're at the calling window's ID level in both places. "Add the
  example macros" and "Take the tour" only set requests that the library window handles.
- **Ways to open it** (each toggles the window): a **gear** at the end of the library's toolbar
  (a button the frame's height with the gear picture `resources/icons/gear.png`, made by
  `tools/draw_gear_icon.ps1`: white, tinted with the text colour, built in as `IDB_GEAR` and
  loaded with `Textures_LoadFromResource` in `AddonLoad`. The toolbar looks it up with
  `Textures_Get` at most twice a second until it's there, and draws a gear from shapes until
  then; that drawn gear alone looked like a sun in game, 2026-11-30; tooltip "Settings: the same as this addon's page in
  Nexus > Options."), **Settings** at the end of the Quick Access right-click menu, and the Nexus
  keybind **Show/hide Chat Messages settings** (`KB_CHATMSG_SETTINGS`, `"(null)"`, no default
  key; the handler only sets an atomic). The welcome has a line pointing to the gear and the
  right-click menu.
- **The window:** resizable, remembers its place (`UiFont::WindowFit`, starts at 620 x 640),
  no collapse, our text size, text wraps at its edge; it's one of our windows the error window
  stays in front of. It's closed at each start.
- **Not done (docs/todo.md had them):** links that open it at the right tab where a setting
  matters (later), a Settings view in the details pane, and a gear in the quick menu (both
  skipped).
- **Advanced options:** not behind the box (everyone needs the settings). It shows the box
  itself, so it works with the box off and on. **Render-thread budget:** the options page's own;
  nothing runs while the window is closed.
- **Settings tabs** (2026-12-01; before, one long General tab held everything but Backups and
  Restore). By what they're about, in this order:
  - **General** (`###chatmsg_tab_general`): *Your library* (where it's saved, **Open macro
    library**, **Take the tour**), *Updates* (**Show what's new after each update**), *Check my
    setup* (see "Check my setup"), *Game keys* (see "Game keys"), *Sending macros* (**Wait until
    I've finished typing in chat**, see "Waiting for chat"), and *Advanced options* last, since it changes what the other tabs show (with the frame recorder
    in builds that have it);
  - **Look and language** (`###chatmsg_tab_text`; "Text and language" until 2026-12-04): *Text
    size*, *Colours* (**Use Pie UI's colours in this addon's windows**, see "Pie UI theme"),
    *Language*, and *Your own language files* (the opt-in and its buttons);
  - **Library** (`###chatmsg_tab_library`): *How macros look* (**Show each macro's channels after
    its name**, see "Channel names after macros"), *Trash bin*, *Example macros* (**Add the example
    macros**), *Quick menu* (how to open it, Recently sent, **Clear the list**), *Map list*
    (with **Refresh map list** while Advanced options is on);
  - **Backups** and **Restore**, as before.

  Each group has a title in the folder colour with a line under it (`SettingsHeading`; ImGui
  1.80 has no `SeparatorText`). Long explanations (the trash bin's, Recently sent's, the map
  list's, What's new's) are a grey **(?)** after the setting with the text in a tooltip
  (`HelpMarker`); a one-line summary stays where it helps. The tab bar scrolls when the tabs
  don't fit (`ImGuiTabBarFlags_FittingPolicyScroll`), and ImGui remembers the chosen tab per
  window while the game runs. Nothing opens a tab by name.
- **Framed tabs** (owner, 2026-12-04, look "A" of three: framed, underlined, a label; with Nexus'
  style the tabs read as a line of text). `SettingsTabStyle` is pushed around `BeginTabBar` and
  each `BeginTabItem` (`SettingsTab`), never the tabs' contents: tab colours from the style in
  use (`Button` at least 45% opaque, `ButtonHovered` 80%, `ButtonActive` opaque for the selected
  tab), a border in the text colour at 45%, and sizes from the font in use (not `Px()`: Nexus'
  page draws with Nexus' font): `TabRounding` a quarter of the font size, `FramePadding` half and
  a quarter of it, `TabBorderSize` at least 1 px (no style var in ImGui 1.80: saved and put back). After `EndTabBar` a
  2 px line in the selected tab's colour is drawn across the bar's bottom edge, so the selected
  tab joins it. Works with Nexus' style and Pie UI's (both give the button colours), in both
  places the settings are drawn. The library and the other windows have no tab bar.
- **Version and links at the bottom** (owner, 2026-12-04): the version, the build, the two links
  and the macro policy line are drawn after the tabs, under a `Separator`
  (`DrawSettingsFooter`); Nexus' page keeps its grey "also under the gear" line at the top.
- **Advanced options:** neither is behind the box (looks; everyone sees the settings).

## Tooltips and the cursor

*(Built 2026-12-04; `src/CursorSize.*`, `src/GameCursor.*`.)*

ImGui 1.80 keeps a tooltip out of a box of `24 * style.MouseCursorScale` px right of and below
the mouse's hotspot (`FindBestWindowPosForPopup`; it tries right of the box, then below, above,
left). GW2's cursor grows with the interface size and the mouse contrast setting, so at a big
interface size it covered the start of the text (owner's report, 2026-12-04).
- **The real cursor:** GameCursor's own thread (started in `GameCursor::Init`, joined in
  `Shutdown`) calls `GetCursorInfo` every 100 ms. A cursor handle not seen before is measured
  there once (`GetIconInfo` + `GetDIBits` of its bitmaps, at most 512 px) and kept (up to 32 handles, forgotten every 30 s, since a new cursor made after
  an interface size or contrast change could get a freed handle's value); `CursorSize` finds how far its visible pixels
  reach right of and below the hotspot (alpha; for a cursor without alpha the masks, or its
  non-black colour when the mask is all black) and
  turns that into a scale (`ScaleFor`: reach + 6 px over 24, at least 1, reach capped at 256).
  Hidden cursor before any was seen, or a failed read: Windows' cursor size
  (`SM_CXCURSOR`/`SM_CYCURSOR`) instead. The thread hands the scale over in an atomic, which
  `GameCursor::NewFrame` reads once a frame; a changed cursor's size shows within 100 ms.
  **Why a thread** (X6): reading a new cursor's bitmap took up to 42 ms in one frame (`9b2c948`,
  2026-12-06), and with that moved off, `GetCursorInfo` itself still took up to 19 ms while the
  game changed its cursor (`2912e26`, 2026-12-07).
- **Where it applies:** `GameCursor::Push`/`Pop` around our windows in `Ui::Render`, the Quick
  Access menu and Nexus' options page set `style.MouseCursorScale` (never lower than Nexus'
  value) and put it back, so every tooltip of ours clears the cursor with no change where it's
  made; Nexus and other addons keep their own. ImGui's own software cursor isn't used in GW2.
- **Not done:** anchoring the (?) tooltips beside the marker (the pointer sits on the marker, so
  the cursor would still cover it), and a table by MumbleLink's interface size (guessed numbers,
  and it can't see the contrast setting).
- **Render-thread budget:** two atomic reads a frame; no cursor call on the render thread
  (since 2026-12-07).
- **Advanced options:** not behind the box (a look every player needs).

## Text size

*(Built 2026-11-21; `src/TextSize.*` (rules, unit tested in `tests/TextSizeTests.cpp`) and
`src/UiFont.*` (ImGui side).)*

- A **Text size** dropdown in the settings' Look and language tab (the Settings window and the addon's
  Nexus options page; it left the library toolbar on 2026-11-30) lists the
  fonts Nexus gives addons: the default ImGui font as Nexus set it up, and NexusLink's `Font`,
  `FontUI` and `FontBig`. Each entry shows its size in pixels, smallest first; one font offered
  under two names is listed once. The choice is saved as `text_size` in `settings.json`.
- **Start size (owner, 2026-11-29):** with no `text_size` saved, the addon starts with the
  **Nexus font** (`TextSize::kStart`, NexusLink's `Font`, about 20 px with Nexus' default
  settings), so our windows match Nexus' text, not the smaller default ImGui font. While Nexus has
  no such font, the default one is drawn (`Pick`). A saved choice, `"default"` included, is kept;
  nothing is written until the player picks a size. Fixed sizes are still designed for the
  default font and scaled up (`Px`), so the windows start bigger by the same ratio.
- The chosen font is pushed around our own windows, popups, menus and tooltips (the library, the
  Import window, the quick menu pop-up, our part of the Quick Access menu and the Settings
  window). Nexus' options page keeps Nexus' font. Fonts are read from NexusLink every time and never kept; while Nexus rebuilds
  its fonts (null pointers) the default font is drawn and the last scale is kept.
- **Scale** = chosen size / default size. Fixed widths and window sizes were laid out for the
  default font and are multiplied by it (`UiFont::Px`); widths next to text (the length label,
  the Link/Load buttons) are measured from the text instead.
- **Window sizes follow:** when the scale changes, an open window's size is multiplied by the
  new scale over the old one, from its top-left corner, kept within the screen and moved back on
  screen if needed. Minimum sizes scale too. A window that was closed is resized when it's next
  shown.
- **Nothing runs off a window:** text wraps at the window's (or pane's) edge; tooltips wrap at
  about 35 characters' width; rows of buttons continue on the next line when the next button
  doesn't fit (`UiFont::Row`); the tree, the details pane, the Import window and its lists scroll
  sideways for names and rows that can't wrap.
- Later (see `docs/todo.md`): more sizes than Nexus offers, from a font of our own.

## Languages

*(Built 2026-11-21 from the todo item; rules and checks in `src/Localization.*`, tested in
`tests/LocalizationTests.cpp`; loading and the Nexus side in `src/Languages.*`; files in
`localization/`, kept in step with the code by `tools/localization.ps1`.)*

- **The English text is the key** (gettext style). UI code writes `T("Open macro library")`;
  `T` looks the literal up in the active language and caches the result by the literal's
  address. Texts in tables are marked `TX("...")` (an identity macro, so the tool finds them)
  and looked up with `Localization::Lookup`. A `##id` / `###id` suffix is split off before the
  lookup and put back after, so ImGui IDs never change with the language; window and pop-up
  titles use `###stableid`. Lookups are render-thread only. Formatted texts use
  `Fmt(T("Sent %s"), ...)`.
- **Files:** one `.json` per language with `Format` (see "Language file format" below), `Identifier` (`de`, `pt-br`), `DisplayName` (the
  language's own name), `AddonVersion` (what it was translated for), an optional `About`, and
  `Texts` (English → translation). An empty translation shows the English text.
  `localization/en.json` (every text, written from the code) and `template.json` (empty, for
  translators) are generated by `tools/localization.ps1 -Write`, which also adds new texts to
  the other files and moves translated texts the code no longer uses to `Unused` (below);
  without `-Write` it checks, and `run_tests.ps1` runs it.
- **Language file format** (added 2026-11-26, the same care as "Saved files" for `macros.json`):
  - `"Format": 1` (`Localization::kFormat`), written by the tool into every file. It's raised
    only by a breaking change (a field whose meaning changes, or a text that's no longer plain
    text); adding a field never raises it. A file without `Format` is format 1.
  - A newer file (a higher `Format`) is never refused: everything this version understands is
    used, the Nexus log says so, and the options page shows "made for a newer version" while it's
    the active language. A non-number `Format` counts as 1; huge values are clamped, never
    wrapped.
  - Fields this version doesn't know (`About`, `Unused`, or anything a newer version adds) are
    ignored, never an error.
  - A text this version doesn't use (its English was reworded or removed, or it's new in a newer
    version) is left out quietly: counted as `Unused` in the log, not as a problem, and no error
    window. In a newer file, a text stored another way (not a string) counts as `Unused` too;
    in a format-1 file it's a problem (`Skipped`). Everything else in the file is used, text by text; a text without a translation
    shows English.
  - No stable ids: the English text stays the key. When an English text is reworded, `-Write`
    moves the old pair to `"Unused"` (sorted, after `Texts`), so a translator can reuse the old
    translation for the new text; if the exact text comes back, its translation comes back too.
    The built-in files are kept with an empty `Unused` (the new text is translated in the same
    PR). Translators delete entries there when they're done with them.
  - Tested by `tests/LocalizationTests.cpp` (`TestFormats`) with
    `tests/samples/language_format1.json`, every field a format-1 file can have; a breaking
    change adds a sample of the new format.
- **Built in:** `en`, `de`, `fr`, `es` are embedded in the DLL (resource type `LOCALE`), since the
  updater ships only the DLL. The tests require every built-in language to translate every text.
- **Extra languages:** read only after the "Use language files from the localization folder"
  box under the Language dropdown is ticked (`"own_language_files"` in `settings.json`, off
  unless saved as true; `Localization::OwnFilesFromSettings`). While it's off the folder isn't
  read at all, **Open localization folder**, **Reload language files** and the text about adding
  a language are hidden, a grey line says what the box is for, and a language chosen from a file
  shows English (the dropdown shows its id with "turn on language files below"). Not behind
  Advanced options (2026-11-26): useful to many players, nothing surprising once chosen, and it
  has this small opt-in of its own because the files are an untrusted input. Then: `.json` files in `<addon>\localization\` (only regular files, no links, at
  most 32, read in name order). A file may replace a built-in language with the same id (to test
  a correction), but never English; two folder files with the same id: the second is refused.
  The repository's `localization/` folder is the place to get them; the addon never downloads
  anything. Files from the folder are marked "file from your localization folder" in the list.
- **Choosing:** the Language dropdown (options page) offers "Follow Nexus (language)" (the
  default) and every loaded language, with how much of it is translated. The choice is saved as
  `language` in `settings.json`. Nexus' language is found by giving Nexus a probe text in each of
  its languages and asking for it once a second; Nexus itself follows the game's language only
  with the Unofficial Extras addon. A language without a file shows English. The keybind names
  and the Quick Access tooltip are given to Nexus in every loaded language (`Localization_Set`),
  so Nexus shows them in its language.
- **Checks on every file, built in or not** (a file is untrusted input, see
  `docs/security-review.md`): at most 512 KB (read capped), JSON nesting at most 4 (checked
  before parsing), parsed without exceptions, a UTF-8 BOM allowed. `Identifier` must match
  `^[a-z]{2,3}(-[a-z0-9]{2,8})?$`; `DisplayName` at most 64 bytes, one line. At most 4000 texts of
  at most 2048 bytes; only keys that exist in English are used. Each text must be valid UTF-8
  (no overlong forms, surrogates or values above U+10FFFF) with no control characters except
  `\n`, no DEL or C1 controls, no bidi or invisible marks (U+061C, U+200B, U+200E/F,
  U+202A–202E, U+2066–2069, U+FEFF) and no `##`. Its printf codes must be the English text's,
  in the same order: flags `-+ #0`, width and precision of at most 2 digits, length
  `hh h l ll z`, conversions `s d i u x X f g c`; `%n`, `%p`, `%*` and `%1$` are refused, `%%` is
  ignored. A failing text is skipped (English is shown) and counted; the error window names the
  file and the count, and the Nexus log lists the first 5. A file that fails the file-level
  checks isn't loaded, and the error window says why.
- **Core modules and worker threads** (built 2026-11-23 from the todo list): messages built in
  the modules with no UI dependency or on another thread (tree rules, import, sender status and
  errors, link files, hotkey refusals, placeholders, map lookups, the web request errors, loading
  `macros.json`) use `TR("...")`. `Localization::Translate` is thread-safe: `SetActive` keeps a
  copy of each language's texts that lives until `ClearShared` in `AddonUnload` (after every
  thread has stopped), so a text handed to the sender stays valid if the language changes; going
  back to a language reuses its copy. Messages are whole sentences with `%`-codes (no English
  pieces glued together), and "folder"/"macro" variants are separate texts for languages with
  gender. Code that checked a message's English text now checks a flag (`AddTextMacro`'s
  `aTooBig`) or the translated format (`MacroTree::IsNewIdsWarning`).
- **Key names** are shown translated (`Hotkey::Display`, `DisplayKeyName`: "Maus 4", "Bild auf");
  `Hotkey::ToString` stays English, because that's what `macros.json` and exports store. The
  library search matches both forms. Ctrl, Alt and Shift keep their names in every built-in
  language (the existing texts already write them that way).
- **Not translated:** the Nexus menu names quoted in texts (Nexus > Options > Game Keybinds), and
  the headings of the error report copied to the clipboard ("What I did:", "Error:"), which are
  meant for bug reports.
- **Fonts:** Nexus' fonts cover Latin with accents. Other scripts need fonts of their own
  (todo).

## Trash bin

*(Built 2026-11-21 from the todo item; rules in `MacroTree` (`MoveToTrash`, `Restore`,
`DeleteFromTrash`, `EmptyTrash`), tested in `tests/TrashTests.cpp`; UI in `Ui.cpp`.)*

- **Setting:** "Use a trash bin for deleted folders and macros" on the addon's Nexus options page,
  with a description under it. Saved as `trash_bin` in `settings.json`. **On by default.**
- **On:** Delete (toolbar of the details pane, right-click > "Delete (to trash bin)", or dragging
  an item onto the bin) moves the item to the bin with no question, and says so under the
  toolbar. **Off:** Delete asks first and removes it for good, as before. Items already in the
  bin stay, and the bin stays visible, until it's emptied.
- **Where:** a "Trash bin (F/M)" node at the bottom of the library tree (F folders / M macros,
  counting everything inside deleted folders; the tooltip spells it out), closed by default,
  newest first. Each entry shows its name (folders: "(folder, N inside)") and, on hover, when it was
  deleted and from where. Stored in `macros.json` under `"trash"` (left out when empty), each
  with the item, the ids and names of the folders it was in, its place there and the time.
- **In the bin, an item can't be used:** it's out of the tree, so it can't be sent, edited, found
  by a hotkey or the quick menu, or exported. Selecting it shows a read-only view (its lines, or
  what a folder holds) with **Restore** and **Delete permanently...**.
- **Restore** (button, or right-click the item): back into the folder it came from, at its old
  place. If that folder is gone, a pop-up asks: **Recreate the folders** (by name, reusing any
  that still exist, with their old ids where free) or **Put it at the top level**. A name already
  taken there gets " (2)" etc., and the message says so. If restoring would nest folders more
  than 6 deep, it's refused (error window) and stays in the bin; the top level always works.
- **Delete permanently...** and right-click the bin > **Empty trash bin...** ask first ("can't
  be undone").
- No size or age limit: items stay until restored or deleted.
- Undo import puts the bin back as it was before the import too (the whole library is restored).

## Backups

*(Built 2026-11-23 from the todo item "Daily rolling backups", widened by the owner. Rules in
`src/Backups.*` (schedule, file names, which copies go, the setting), tested in
`tests/BackupsTests.cpp`; files in `Storage` (`BackupNames`, `WriteBackup`, `DeleteBackup`,
`ReadBackup`); UI in `Ui.cpp`.)*

- **Options page tabs:** **Backups** and **Restore**, next to the other settings tabs (see
  "Settings window").
- **Setting** (`settings.json` `"backups"`: `enabled`, `unit` `hours|days|weeks|months`,
  `every`, `keep`). Off by default; when turned on: every 1 day, keep 7. `every` is 1-48 hours,
  1-30 days, 1-8 weeks or 1-12 months; `keep` 1-50. Anything out of range is brought into range,
  anything unreadable falls back to the default.
- **Where:** `<addon>\backups\`, created at load. File names carry the time in UTC:
  `macros_backup_YYYY-MM-DD_HH-MM-SS_UTC.json`, and `macros_safety_..._UTC.json` for the safety
  copies. Only names of exactly that form are backups: nothing else in the folder is listed,
  read or deleted, and a name is checked before every read or delete.
- **Content:** the library as `macros.json` would be written (with the trash bin), from memory,
  so unsaved edits are in it too. Written via a temp file and rename; an existing name is never
  overwritten.
- **When:** once a minute the folder is listed in the background (the render thread only looks
  at the result; the copy itself is written in the background too, from a snapshot of the
  library taken on the render thread). Due when there's no copy of that kind yet, or
  the newest is `every` units old (months are calendar months in UTC, clamped to the month's last
  day). A copy dated in the future (clock changed) waits. An empty library, or one identical to
  the newest copy of that kind, isn't copied; it's looked at again after the next change. A
  failed write is retried after an hour (logged).
- **Off:** a safety copy once a week, the last 4 kept, without any message. The two kinds are
  pruned separately: turning backups off or on never deletes the other kind.
- **Keeping:** after each new copy, the oldest of the same kind beyond `keep` are deleted (never
  the one just made).
- **Back up now:** a backup at once, even if unchanged; counts toward `keep`. A second one in the
  same second is refused (error window).
- **Restore tab:** every backup and safety copy, newest first: Date (UTC), Time (UTC), Folders,
  Macros (the tree, not the trash bin), Type, and **Restore...**. Hovering the date shows the file
  name. The files are read in the background, one job each (at most 32 MB each); one that can't be read shows
  "Can't be read" with the reason, and no button. **Refresh** reads the folder again.
- **Restore:** a pop-up asks first (date, time, counts; "the trash bin too"). The file is read
  and checked into a new tree before anything changes; then the whole library is replaced, the
  library window opens, and **Undo restore** (the Undo import bar) puts the old one back until
  the game closes. Link files sync as at a start (the file wins), so a restore never writes old
  lines into a linked `.txt`.

## Search

*(Decided and built 2026-11-21 from the todo list; matching in `src/Search.*`, tested in
`tests/SearchTests.cpp`; UI in `Ui.cpp`.)*

- A **Search (Ctrl+F)** box above the tree, in the tree pane's width, with an **x** button while
  it holds text.
- **What matches:** a folder by its name; a macro by its name, the text of any line, a whisper
  recipient, its hotkey's text (`ctrl+f1`), or its note. The whole trimmed query is looked for as one piece
  of text. Case and accents are ignored (`Search::Fold`: Latin-1 letters and œ lose their accents,
  ß is `ss`). The trash bin isn't searched.
- **Results: a filtered tree.** Only matches, the folders above them and everything inside a
  matching folder are shown. Folders above a match are held open while searching without changing
  their saved open state, so clearing the search brings the tree back as it was. Matched text in
  a name is highlighted; a macro found by its lines, hotkey or note gets "(found in its lines)" /
  "(found in its hotkey)" / "(found in its note)" (a macro also matches by its note, 2026-11-26). A line above the tree counts folder and macro matches, or says nothing
  matches.
- **While searching:** dragging and dropping, Move up and Move down are off (hidden neighbours);
  the trash bin is hidden; a selected item that's no longer shown is unselected. Editing still
  works and the results update every frame.
- **Keys:** Ctrl+F while the library window is focused puts the cursor in the box; Escape in the
  box clears it. It's a text box, so macro hotkeys are ignored while typing in it.
- **Only active here** (added 2026-11-22): a checkbox under the search box, saved as
  `active_only` in `settings.json` (off by default). Its label names where you are: "Only active
  in WvW on Eternal Battlegrounds (38)" (the mode from `GameModeOfMapType`, the map name from the
  map cache), or "Only active here (no game mode right now ...)" on character select or loading,
  where only macros active everywhere count. When ticked, only macros that `IsActive` here are
  shown, with the folders above them opened; folders without one are hidden. With search text
  too, an active macro shows when it matches or sits in a matching folder (`Search::Where`). It
  follows map changes live; dragging and Move up/down are off as when searching. The line above
  the tree says "N macro(s) active here", "No macros are active here.", or the search counts
  with ", active here".
- **Favourites and recently sent** (built 2026-11-23 from the todo list): the quick menu (both
  the pop-up and the Quick Access menu) lists, above the folders, **Favourites** (folders and
  macros marked as favourite, in tree order) and **Recently sent** (the last sent, newest first,
  without the favourite macros), each as "Name  (A > B)" like search results. Both are hidden
  while the menu's search box has text. Rules in `src/QuickLists.*` (no Nexus or ImGui, tested
  in `tests/QuickListsTests.cpp`).
  - **Favourites everywhere** (owner, 2026-11-23): favourites are listed on every map, whatever
    their game mode and map filters. One that isn't active here is drawn faded (alpha 0.45,
    like the library's dimmed macros), its preview says so, and clicking still sends it.
    **Hotkeys still follow the filters.** A favourite folder is a sub-menu with everything
    inside it, at any depth, whatever the filters (inactive entries faded, sub-folders with no
    macro left out); the folder is faded when nothing inside is active here. A favourite inside
    a favourite folder is listed on its own too. The quick menu shows its lists whenever a
    favourite exists, even on a map where nothing is active. Recently sent and the menu's search
    still show only what's active here.
  - **At most 10** (`QuickLists::kMaxFavourites`; folders and macros together, trash bin not
    counted). Marking one more is refused through the error window, saying to untick one
    first. A hand-edited `macros.json` with more keeps them all marked; the first 10 in tree
    order are listed.
  - **Favourite:** `"favourite": true` on a folder or macro in `macros.json` (left out when
    false; any other value is dropped with a warning). Set by the **Favourite** box (a macro's
    editor, a folder's details) or the tree's right-click **Favourite** (a check mark; a queued
    action). The tree shows `  *` after the name. Exports leave it out at every level, and
    imports never set it (a replaced macro keeps its own).
  - **Recently sent:** every send that starts (hotkey, quick menu, Send now) moves the macro to
    the front; at most 10 ids are kept, in `settings.json` `"recently_sent"` (16-digit hex ids,
    like `macros.json`). Ids that are gone or in the trash bin are skipped. The Library tab's
    **Recently sent in the quick menu** sets how many show, 0-10 (`"recent_count"`, 5 by
    default), with **Clear the list**.
- **Quick menu search** (added 2026-11-22): a search box at the top of the quick menu (the pop-up
  and the Quick Access right-click menu each have their own, cleared whenever the menu closes).
  With text, the nested menus are replaced by a flat list of the matching macros **active here**
  (the same matching as the library, always with the filter), each as "Name  (A > B)" with its
  folders, coloured, hotkey and preview as usual, at most 30 ("...and N more"). **Enter** sends
  the highlighted one and closes the menu. Only the pop-up opened by its key puts the cursor in the box
  (you can type at once); in the Quick Access menu you click the box first. Hotkeys don't fire
  while typing in it (ImGui text input).
  - **Arrow keys** (built 2026-12-02 from the todo list, 2.3): while the box has the keyboard, the
    highlight (a filled `ImGuiCol_Header` box behind the entry, drawn on a split draw-list
    channel) starts on the first result that can be sent, and **up/down** move it, round the list,
    skipping blocked macros; the highlighted entry scrolls into view. A new text starts again at
    the first. With nothing sendable there's no highlight and Enter does nothing (the menu stays
    open, faded). The box's hint is "Search (arrows pick, Enter sends)". The keys can't reach the
    game: the box holds the keyboard (ImGui wants text input, so Nexus keeps keys from the game),
    and the box claims up/down from ImGui's keyboard navigation (`ActiveIdUsingNavDirMask`) so
    they never move focus out of it. A mouse click still sends the clicked entry. Not behind
    Advanced options: plain menu keys.

## Character counter

*(Built 2026-11-21 from the todo item; levels in `ChatLine::LengthLevel`, tested in
`tests/ChatLineTests.cpp`.)*

- In the Lines editor the counter sits **under** each message box (the box now uses the full
  width): `23/199 characters`. In Raw text it's next to each row of the "Will send" list.
- It counts what's typed into chat, including the channel command (`/s `), as the game does.
- Colours: grey; **yellow from 150**; **bright red from 180** ("nearly at the limit"); over 199
  stays bright red with "too long, this line won't be sent". With placeholders it starts with "~".

## Split a long line

*(Built 2026-11-28 from the todo item; the rule is `ChatLine::SplitLong`, tested in
`tests/ChatLineTests.cpp`; the button is in `Ui.cpp`'s Lines editor.)*

- A line over 199 characters shows **Split into two lines** under its red "Over 199
  characters" message. A click replaces it with two lines: the first keeps as much of the
  message as fits with its channel command, and the new line under it gets the rest, on the same
  channel with the same whisper recipient and **Broadcast** box. If the rest is still too long,
  it gets the button too.
- **Where it breaks:** at the last space that fits; the spaces at the break are dropped. Never
  inside `{ }` (a placeholder, even one with spaces like `{random 1 100}`) or `[ ]` (a chat
  link), and never so the new line starts with `/`, which would type a command (a channel
  command empties the box, so the next `/` starts a new one), even after invisible or other
  spaces (`ChatLine::IsSpaceLike`, SEC-038). With no such space it cuts after the last whole
  character that fits, never before an accent or other combining mark, next to a zero-width
  joiner (emoji sequences) or inside a flag. Only what could be a placeholder or a link is kept
  whole: a `{ }` of at most 64 bytes, a `[ ]` with no space in it; an unclosed `{` or `[` and
  longer text in brackets are ordinary text. No place to break (one long chat link): no button.
- **Emotes on Current:** a Current line that starts with a command such as `/e` keeps it on the
  first line only; the new line is plain text in the active chat tab. The editor shows it, so
  you can add the command to it yourself.
- **Placeholders:** the length is counted on the raw text, as the counter does; what they're
  filled in with is only known when sending.
- A macro already at its line limit shows "To split it, make room..." instead of the button.
  A newer version's channel (`Line::UnknownChannel`) is never split. The second line doesn't
  take the first one's `Extra` fields from a newer version.
- Only in the Lines editor: in Raw text, a row is split by typing a new row.
- **Advanced option?** No (2026-11-26): it only fixes a line that can't be sent as it is.

## Send one line at random

*(Built 2026-12-06 from the todo item, owner's decisions of 2026-12-06; the rule is
`src/RandomLine.*`, tested in `tests/RandomLineTests.cpp`; the pick is in `Ui.cpp`'s `SendMacro`.)*

A macro with **Send one line at random** ticked sends **one** of its lines each time it's sent,
for greetings, thank-yous and the like with some variety.

- **The tick box** is directly above the lines (the Lines and the Raw text tab), with a grey hint:
  "Each send picks one of these lines", or "Add more lines: each send picks one" while fewer than
  two lines have text (no error: one line is simply sent each time). The lines themselves are the
  choices; each keeps its own channel. Not behind Advanced options (one press still sends one
  message, as any macro does, and it's useful to every player).
- **Every way of sending:** a hotkey, Send now, the quick menu and a favourite all go through
  `SendMacro`, which picks there, once. A macro held by "Wait until I've finished typing in chat"
  picks when it's really sent. The cooldown and the 1-second guard work as for any macro.
- **The pick** (`RandomLine::Pick`): one line with text, never the one picked last time while
  another can be picked, so two lines take turns. Empty lines are never picked. The last pick is
  kept per macro in memory only (`s_LastPick`): never saved, so after a restart any line can come
  first.
- **How it's sent:** `RandomLine::Only` empties every other line, and the sender gets the macro's
  lines like that. `Sender` and `SendPlan` are unchanged (they already skip empty lines), and
  "Line 3" in an error is still line 3 in the editor. Placeholders are filled in for the picked
  line only.
- **Every line is checked first:** before the pick, `SendPlan::Build` checks all the lines as
  written (too long, a whisper with no recipient, a control character, a newer version's
  channel), so a broken line stops the macro every time and the error names it, instead of only
  when it happens to be picked. A line that only goes over 199 characters once a placeholder is
  filled in (`{map}`) can only be caught when it's picked.
- **What it shows:** the status line after a send and the send log say "Sent line 3 of 5 (picked
  at random)." (the line's number in the editor). Preview lists every line under "One of these
  lines is sent, picked at random."; the tree's and the quick menu's hover previews say "Sends
  one of these lines, picked at random." The library and the quick menu show `random (5)` (the
  lines with text) after the name, before the channel tags, and also with the channel tags off.
- **Split a long line** is hidden in random mode (the halves would be two choices, so a press
  could send half a message): the red message says "Shorten it" instead.
- **Exporting as text:** a `.txt` file and "Copy the lines as text" keep only the lines, so the
  macro would come back sending every line. Both menu items say so when hovered, and so does the
  status line after the export, pointing to the `.json` export. JSON exports, imports (Replace
  too), Duplicate and link files keep the tick (it's saved in `macros.json`, not in a link file).
- **Saved files:** `"random_line": true` on the macro, left out when off; anything but true or
  false is dropped with a warning (the macro sends every line). **Additive.** Built before the
  first release, so no released version reads the field and ignores it (which would send every
  line at once); after a release the same kind of change would need a format bump.
- **Starter library:** Examples > Basics > **Welcome (random)**, three greetings to Say.

## Error window

*(Built 2026-11-21, from in-game testing; `src/ErrorReport.*` (queue and clipboard text, unit
tested in `tests/ErrorReportTests.cpp`), window in `Ui.cpp`.)*

- Every error the addon shows opens the **error window**: the error in red, "What you did: ..."
  (written at the place the error happens, e.g. `Created a folder named "test" in "Raids"`), an
  **OK** button and **Copy to clipboard**.
- The copied text has the addon name and version (with the build stamp and the Nexus version),
  a "System:" line (Windows or Wine, Nexus' and the addon's language; 2026-12-03), the local
  time, what was done, the error and where in game (mode and map), one per line. Unknown parts
  are left out. `src/HostInfo.*` finds the Nexus version (the file version of the DLL that holds
  Nexus' API functions, read once on the writer thread: Nexus has no version call) and the
  system (ntdll's `RtlGetVersion`, and Wine's `wine_get_version` / `wine_get_host_version`
  exports, at load, no disk). The game's own language isn't known to addons.
- Errors queue (oldest first, at most 20; the same action and error twice in a row is kept once).
  OK removes the one shown; "Error 1 of N" shows when more wait.
- It's a normal window, not an ImGui pop-up: an open pop-up takes every mouse click, which would
  block the game after a hotkey error. Errors from our own windows bring it to the front; errors
  from hotkeys, the quick menu and failed saves don't (they also keep their Nexus alert).
- Inside the Name pop-up (a modal, which blocks other windows) the error is a pop-up inside it;
  OK goes back to the name box.
- **Check my setup** (2026-12-02): on a send failure the window adds a line and a **Check my
  setup** button, and Copy to clipboard adds the setup list (see "Check my setup").
- **Send log** (2026-12-02): on a send failure the window also has a **Send log** button, and
  Copy to clipboard adds the log's last 10 entries after the setup list (see "Send log").
- **Report it on GitHub?** (built 2026-11-30 from the todo list): every **Copy to clipboard**
  opens a small window of its own (`###chatmsg_report`, centred, not a pop-up), asked every time
  (owner: no "Don't ask again", Copy already means they want to report it). **Open the bug report
  form** opens the built-in address
  `https://github.com/Marthisdil/GW2_Chat_Messages/issues/new?template=bug_report.yml`
  (`Storage::OpenWebPage`, https only) and closes it; **Not now** and the x close it. Nothing from
  the error goes into the address: the user pastes it. It's drawn after the error window and kept
  in front of it (not over an open pop-up); while the error is a pop-up inside the Name pop-up
  (a modal), it waits until that closes. The text says a GitHub account is needed and that in
  full screen the browser opens behind the game (Alt+Tab). Not behind Advanced options: errors
  are for everyone, and it only opens an address after a click. The issue forms and how reports
  are handled: `docs/issues.md`.
- Not errors, so they stay where they are: good news (exported, sent), warnings next to what they
  are about (line length, whisper recipient, hotkey conflicts, link state, import notes), and the
  "couldn't be saved, retrying" line, which stays until a save works.

## Check my setup

*(Built 2026-12-02 from the todo list (2.2); `src/SetupCheck.*` (the list, unit tested in
`tests/SetupCheckTests.cpp`), `Storage::CheckFolderLater` (the test write), the section and the
error window's button in `Ui.cpp`.)*

"Why doesn't it type?" answered in the addon, without the wiki: a list of what sending and saving
need, each with a plain-word state and what to do.
- **Where:** a *Check my setup* section in the settings' **General** tab (between *Updates* and
  *Advanced options*): a grey line, a **Check now** button, then the last check's list and "Checked
  at <time>". Nothing runs until it's clicked. When a **send fails** (the sender refused to start,
  or failed on the way), the error window adds a line and a **Check my setup** button: it opens
  our Settings window in front at the General tab, scrolled to the section, and runs the check.
  On Nexus' page the section works the same, without the jump.
- **The checks, in order** (`SetupCheck::Build`, what sending needs first):
  1. the **Chat key** set in Nexus (`GameBinds_IsBound(GB_UiChatFocus)`): Problem when not;
  2. the **Squad Broadcast key**: a Note when not set and some macros have a squad broadcast line
     (`CountBroadcastMacros`, the trash bin not counted, with how many), OK otherwise (with a
     word that it's only for broadcast lines);
  3. **game data (MumbleLink)**: Problem when Nexus doesn't share it, Later on a loading screen or
     at character select, Problem when its tick hasn't moved for 3 seconds in gameplay (tracked
     each frame: one compare), OK with "You're in <map>";
  4. the **addon folder**: a test file (`setup_check.tmp`) written, its size read back and
     deleted on the writer thread; "checking..." (Later) until it's back, then OK or Problem with
     a translated reason (the system's own text goes to the Nexus log only, since it's in the
     system's code page);
  5. **your library**: a Note when it's read-only (from a newer version), a Problem when the
     last save failed, OK otherwise;
  6. **hotkeys** (2026-12-03): the library's keyboard hotkeys that fire
     (`KeyboardHotkeyMacros`, the trash bin not counted, at most `Hotkey::kShortcutListMax`
     distinct ones) checked with `Hotkeys::WindowsShortcut`, and (since "Game keys") every one
     against the game keys, the Nexus keybinds and the other macros active in the same place
     (`Facts::HotkeyClashes`). A Note "Hotkeys: N clash(es)" lists each as "Ctrl+F1 (macro): ...",
     the ones that never fire first (another program's Windows shortcut, a Nexus keybind that
     keeps the key, a shared hotkey), then the ones that do both (a game key with its source and
     date, a Nexus keybind that lets the key through). Later while Windows answers are out and
     there's no clash yet (rebuilt when one comes back: `Hotkeys::ShortcutGen`, or when new key
     files arrive: `KeyFiles::Gen`), OK otherwise; not listed without any keyboard hotkey;
  6b. **game keys** (2026-12-03): where they come from ("from your saved bindings (date)", "from
     Nexus (date)") and a Note when only GW2's defaults are known, when the file is older than
     30 days (`GameBinds::Stale`), or when a key file can't be used (named, with why), with the
     steps to save the bindings;
  7. **Advanced options off**: a Note with how many linked macros can't be sent (only listed
     then);
  8. the **map list**: OK with how many maps, a Note when it isn't loaded (with the last error).
- **States:** OK (green), Note (yellow), Problem (red), Later (grey). `Worst` gives the list's
  worst, which the Nexus log gets one line of ("Check my setup: Problem").
- **In the error report:** **Copy to clipboard** on a send failure adds "Setup check:" and the
  list, one item per line ("Problem: Chat key: not set in Nexus - Set ..."), gathered at that
  moment (no disk work; the folder line is the newest test write's result).
- **Read-only:** it never presses a key, opens chat or changes a setting. (The test write
  creates the addon folder when it's missing, as the first save would.)
- **Advanced options:** not behind the box. It's for everyone, most of all new players whose
  first send fails, and it only reads. It works the same with the box off and on (with the box
  off it adds the linked-macros line when there are any).
- **Render-thread budget:** nothing per frame but the MumbleLink tick compare and, while a test
  write is out, one look at its result (`LastFolderCheck`: a mutex the writer only
  holds to store the result, never during file work). Gathering the facts on click walks the tree
  twice (broadcast macros, linked macros): only on a click or a Copy. **Saved files:** no change
  (the test file is deleted at once).

## Game keys

*(Built 2026-12-03 from the todo list (1.3, design agreed with the owner the same day);
`src/GameBinds.*` (the parsers and the table, unit tested in `tests/GameBindsTests.cpp` with
made-up samples), `src/KeyFiles.*` (the reads on the writer thread), the warnings, pop-ups,
settings section and Check my setup lines in `Ui.cpp` and `src/SetupCheck.*`. Wiki: Game-Keys.)*

The hotkey warnings used to know only GW2's default keys (`GameKeys`), so a key the player had
rebound got no warning (or a wrong one), and a key that a Nexus keybind keeps never reached us.
The game can't be asked (no API, MumbleLink has no binds, Nexus API v6 has `GameBinds_IsBound`
but no getter), so the keys are read from files:
- **Sources, newest wins** (`GameBinds::Pick`, by the file's last change; a tie goes to the
  game's file; a file that can't be used never wins):
  1. the game's **saved bindings**, the newest `*.xml` in `Documents\Guild Wars 2\InputBinds`
     (the Known Folder, so a moved Documents folder is followed; at most `kMaxSavedFiles` names
     looked at), written by Options > Control Options > **Save Bindings**. It lists only the
     actions changed from the defaults, each slot (primary, secondary) only when changed, names
     in the game's language: applied by id on top of `GameBinds::Defaults` (`FromSaved`);
  2. **Nexus' copy**, `<GW2>\addons\Nexus\GameBinds.xml` (`Paths_GetGameDirectory`): every
     action, Nexus' internal names (`FromFull`);
  3. **GW2's defaults** (`GameKeys::DefaultUse`, as before) when neither can be used.
  - **Other addons' keys:** `<GW2>\addons\Nexus\InputBinds.json`, each keybind's `Identifier`,
    `Code` (a keyboard scan code: `MapVirtualKeyW(..., MAPVK_VSC_TO_VK_EX)`, a code above 0xFF
    taken as an extended key), Ctrl/Alt/Shift, `Type` (1 = keyboard; others skipped) and
    `Passthrough`. One that doesn't let the key through keeps it from us: the hotkey never fires.
  - **Never read:** `%AppData%\Guild Wars 2\Local.dat` (binary, undocumented, changes with
    patches, open while the game runs, holds account data) and the game's memory.
- **The XML format:** `<action name=".." id="N" device="Keyboard|Mouse|None" button="N"
  mod="N" device2=".." button2=".." mod2=".."/>`. `mod` is Shift 1, Ctrl 2, Alt 4 (checked
  against the defaults: Shift+T Alert target is 84 mod 1, Ctrl+Shift+H 72 mod 3, Alt+Shift+1 49
  mod 5). `button` is the game's own key code: letters and digits are ASCII, F1-F12 32-43, and a
  table of the others each checked against a real GameBinds.xml (`KeyToVk`). An unknown code is
  left out, never guessed; mouse buttons aren't mapped until checked (`MouseToVk`).
- **Names:** ours (TX, translated) by action id where `Defaults` has one, else the file's: the
  game's name from the saved bindings, Nexus' internal name made readable from its copy
  (`((UiFoo))` -> "Ui Foo", the mounts named). Spectator-mode actions (ids 102-113, 121-127) and
  keys a hotkey can't be (`Hotkey::Fires`) are left out.
- **Untrusted input** (`docs/security-review.md`): each file at most `kMaxFileBytes` (1 MB, the
  size checked before reading), at most `kMaxActions` / `kMaxAddonBinds` entries, names cut at
  `kMaxNameBytes` with control characters dropped. The XML is read by our own attribute-only
  parser: only `<action>` elements inside `<InputBindings>`, comments and `<?...?>` skipped, any
  other `<!` (DOCTYPE, ENTITY, CDATA) refuses the file, only the five named entities decoded,
  numbers at most 6 digits. The JSON is depth-checked (`kMaxJsonDepth`) before nlohmann parses it
  without exceptions.
- **Read only (owner):** opened with `std::ifstream` for reading, never written, moved, renamed,
  deleted or copied; nothing from them is saved or sent.
- **When they're read** (on the writer thread, `Storage::Post` keyed "game_keys"): at load, on
  **Read them again** and **Done, read them now**, on **Check now**, and when **Set...** is
  clicked or a hotkey is on screen and the last read started over `KeyFiles::kMaxAgeSec` (60 s)
  ago. A file whose time and size didn't change isn't read again, and a new table (with
  `KeyFiles::Gen`) only comes when something changed. A request made while a read runs makes it
  read once more (a just-saved file is never missed). The Documents folder is looked up once at
  load, never per frame. The render thread only swaps a
  `shared_ptr` to the finished table (a mutex never held during file work) and reads it.
- **Every warning names its source and date:** `Ctrl+F1 is "Profession skill 1" in your game
  keys (from Nexus, 2026-02-24)`; with only the defaults, the old "In GW2's default keys..." text.
  Dates are local, `YYYY-MM-DD`.
- **Setting a hotkey (owner): a warning the player must acknowledge, never a refusal.** When the
  captured combo is a game key or a Nexus keybind (`OtherUses`), the pop-up "This key is already
  used" lists what uses it, with **Use it anyway** (saves it) and **Pick another key** (starts the
  capture again). Nothing is saved before **Use it anyway**. Another program's Windows shortcut
  can't be in it: such a key never reaches **Set...** (the hint covers it), and neither does a
  Nexus keybind that keeps the key: that one ends in the missed-key error, which now names the
  keybind. The editor's line stays under the hotkey afterwards (yellow; red when it never
  fires), and the section title says "(it's a game key)", "(a Nexus keybind keeps the key)" or
  "(it's a Nexus keybind too)".
- **The first Set... (owner):** a pop-up "Your game keys" with the steps to save the bindings,
  **Done, read them now** and **Not now**; shown once (`settings.json` `"game_keys_asked"`,
  additive), then that capture starts (if the macro is still on screen). Not in the welcome
  (owner).
- **Settings > General > Game keys** (after Check my setup): the source and date (or "Only GW2's
  default keys are known"), a yellow line when over 30 days old, how many Nexus keybinds were
  read, each file that can't be used and why, **How to save them...** (the same steps pop-up),
  **Read them again** and **Open the folder** (the InputBinds folder once a file is in it, else
  `Documents\Guild Wars 2`: the folder is never created).
- **Advanced options (owner, 2026-12-03): no.** It only makes the hotkey warnings right for
  everyone; the same with the box off and on.
- **Render-thread budget:** per frame, only while a hotkey is on screen: one `shared_ptr` copy
  under a mutex, a look at the time for `Refresh`, and a linear search of about 200 game keys and
  the Nexus keybinds for that one combo. Check my setup's clash list groups the hotkeys once per
  build (no tree walk per macro). **Saved files:** `"game_keys_asked"` in `settings.json`
  (additive).
- **Later:** ask RaidCore for a Nexus API call that returns a game bind's key; check the
  remaining key codes (number pad, Insert/Delete/Home/End, punctuation) and the mouse buttons
  against a saved file, and add them to `KeyToVk`/`MouseToVk`.

## Channel names after macros

*(Built 2026-12-02 from the todo list (2.1); `SendLog::ChannelSummary` (unit tested in
`tests/SendLogTests.cpp`), the setting and the drawing in `Ui.cpp`.)*

A macro's channel was shown by colour alone (its first line's), with the hover preview for the
rest. **Show each macro's channels after its name** (Settings > Library > *How macros look*,
`"channel_tags"` in `settings.json`, off by default) adds them in words, for colour-blind
players and for macros whose first line isn't the whole story.
- **Text** (`ChannelSummary`): the channels in line order, each once, joined with " + ":
  `[Squad]`, `[Party + Say]`, `[Squad broadcast]` (a broadcast line counts apart from a plain
  squad line), `[W: Name]` (each recipient once; "Whisper" when it has none yet), an unknown
  channel (from a newer version) as it was written; past three, "+ N more". Translated (`TR`),
  including the `W: %s` abbreviation (German `F:`, French `M :`, Spanish `S:`).
- **Library tree:** in `ImGuiCol_TextDisabled` after the row's label (name, hotkey, search note,
  favourite mark), before "(advanced option)" on a blocked row. Built once with the cached row
  label (`RowLabel::Tag`, so it follows the library's changes, the language and the search like
  the label); the label's and the tag's widths are measured once per font size and kept with it.
  Drawn on the window's draw list, so the row stays the item for the click, drag and menu, and
  the sideways scrollbar reaches the end of the tag. Folders have none. Ticking the box clears
  the row labels.
- **Quick menu:** after the entry's name, in its colour (a `MenuItem` has one text colour), e.g.
  "Pull  [Squad broadcast]", in the folders, Favourites, Recently sent and the search results.
  Kept per macro (`s_MenuTags`) until the library (`s_TreeGen`) or the language changes.
- **Advanced options:** not behind the box: a display preference for everyone. **Saved files:**
  additive (one new boolean in `settings.json`; an older version ignores it). **Render-thread
  budget:** nothing new per frame while it's off; while on, the tree draws one more text per
  visible macro row (no measuring after the first frame) and the quick menu one string per entry
  drawn (as before for its labels).

## Send log

*(Built 2026-12-02 from the todo list (2.4); `src/SendLog.*` (the entries, the text and the
channel summary, unit tested in `tests/SendLogTests.cpp`), the window and the entries in
`Ui.cpp`.)*

"Did my hotkey fire?" and "why didn't it send?" in one place, instead of a toast that's gone:
- **Where:** the **Send log** window (`###chatmsg_sendlog`), opened by the **Send log** button in
  the library's toolbar (before the gear), **Send log** in the Quick Access right-click menu, and
  the error window's **Send log** button after a send failure. A normal window (size kept like the
  others, `UiFont::WindowFit`); the error window stays in front of it.
- **What's listed** (newest first, at most 50 (`kMaxEntries`), the oldest dropped): the local time
  (`14:03:22`), the macro's name when sent, how it was started (**Send now**, **Hotkey** with its
  key, **Quick menu**), its channels (`ChannelSummary` without whisper names, since the log can
  be copied into a bug report) and the result with its detail:
  - **Sent** (green) with the sender's message ("Sent 2 lines.");
  - **Failed** (red): the sender stopped, with its reason ("Line 2: chat didn't open. ...");
  - **Refused** (yellow): it never started (the game wasn't ready, a text box was open, an
    advanced option is off), with the reason;
  - **Ignored** (grey): a hotkey press that started nothing: another macro was still sending,
    its cooldown wasn't over, or it was pressed again within a second of its last send. The same
    ignored press repeated (same macro, start and reason, in a row) counts up ("Ignored x3") with
    the newest time instead of filling the log;
  - **Sending** while it runs.
  A hotkey pressed while a text box is open never reaches the addon's matching (`Hotkeys.cpp`
  ignores it), so it can't be listed; the empty log says so.
- **How it's built:** on the render thread only, from what `SendMacro` knows when a send starts
  or is refused or ignored, and from the sender's status when it ends (`PollSender`:
  `SendLog::Log::Finish` gives the newest *Sending* entry of that macro the result). The sender
  (`Sender.*`, the input path) is unchanged: it already reported every end through its status.
- **Never the text:** the message text, placeholders' values and whisper names are never kept,
  and nothing is written to a file. The log lives in memory until the game closes (cleared on load
  and unload). **Clear** empties it.
- **Copy to clipboard** copies the whole log as text, one line per entry
  (`14:03:22  Sent  "Pull" (Hotkey Ctrl+1, Squad broadcast): Sent 1 line.`), and a send
  failure's copied error ends with "Last sends (newest first):" and the last 10
  (`ErrorReport::ToText`'s new `aSendLog`).
- **Advanced options:** not behind the box: a read-only list for everyone, with nothing behind
  it that sends. **Saved files:** no change. **Render-thread budget:** an entry is added or
  finished only when a send starts, is refused or ignored, or ends (a few short strings); the
  window draws at most 50 table rows, only while it's open.

## Waiting for chat

*(Agreed with the owner 2026-12-03, from the todo list (1.3, "Wait for the player to finish
typing in chat"); `src/ChatWait.*` (the rules, unit tested in `tests/ChatWaitTests.cpp`), the
box, the setting and the log entries in `Ui.cpp`.)*

Today a macro started while the game's chat box is open (MumbleLink `IsTextboxFocused`: the player
is typing) is refused ("A text box is open in game..."). With this setting on, it's held instead
and sent once the player has finished typing.

- **The setting:** settings window, **General** tab, a new **Sending macros** heading just above
  "Advanced options" (which stays last): the checkbox **Wait until I've finished typing in chat**
  (off by default) and, next to it, a number box **2 to 10 seconds** (default **2**), the delay.
  Saved in `settings.json` as `"wait_for_chat"` (bool) and `"wait_for_chat_sec"` (int, clamped
  to 2-10 on load): additive. The delay box is greyed out while the checkbox is off.
- **What's held:** a macro started by **Send now** (button or the tree's right-click), a click
  in the quick menu or its search, when the setting is on and the game's chat box is open at that
  moment. **Hotkeys are never held**: while chat is open their keys are letters being typed
  (`Hotkeys.cpp` ignores them, as before). A macro linked to a text file while Advanced options
  are off is refused at once, as today, never held.
- **One at a time:** one macro may wait. Starting another (Send now, the quick menu) while one
  waits is refused with the reason ("Say hello is waiting for chat. Cancel it first."); the same
  macro again: "It's already waiting for chat." A hotkey pressed while a macro waits (chat
  closed, the delay running) is ignored and logged ("A macro is waiting for chat."), like a press
  while sending.
- **When it's sent:** the delay starts when the chat box closes and the game is in front and in
  gameplay; when the delay is over and all of that still holds, it's sent through the normal path
  (`SendMacro`, then `Sender::Start`, which checks everything again; `Sender` and `SendPlan` are
  unchanged). If chat opens again, the game goes to the background or a loading screen comes up
  during the delay, the delay **starts over** once things are back (the player always gets the
  full delay after coming back). It's sent with the rules of the place it was started from: Send
  now ignores filters, as today. What's sent is what the macro holds when it goes out (an edit
  during the wait counts). MumbleLink only says that *a* game text box is focused, not which, so
  typing in another one (the Trading Post's search) counts as chat too; the help text and the
  wiki say so. Not held while a macro is being sent (the chat box is then ours: `Sender::Start`
  refuses as before).
- **When it's dropped** (never sent, with a Nexus alert "Say hello wasn't sent: ..."):
  - **the map changed** (MumbleLink's map id differs from the one it was started on);
  - **60 s** after it was started, if it's still waiting for anything (chat still open, game in
    the background, loading). A delay already running when the 60 s pass still finishes, so a
    macro is never dropped a second before it would have gone out;
  - **Cancel** in the box;
  - the macro was deleted (or moved to the trash bin) meanwhile;
  - the setting was turned off.
  Unloading the addon drops it silently.
- **The box** (`###chatmsg_chatwait`): a small window with no title bar, sized to its text, shown
  only while a macro waits: "Say hello: waiting for chat to close..." and, once the delay runs,
  "Say hello: sends in 2 s", with a **Cancel** button. It starts at the top centre of the screen
  the first time; the player can drag it and ImGui remembers where (like our other windows). It
  uses the addon's text size and colours, and shows whether the library is open or not.
- **Send log:** one row per held macro (`SendLog::EResult::Waiting`, "Waiting for chat"), which
  becomes **Sending** when it goes out and then **Sent** or **Failed** as today, with the wait
  added to the detail ("Sent 2 lines. (Waited 7 s for chat.)"), or **Not sent** with the reason
  (cancelled, map changed, chat open 60 s, the macro deleted, the setting turned off).
- **Recently sent** (quick menu) and the cooldown count the macro only once it actually goes
  out.
- **The rules** (`ChatWait`, no Nexus or ImGui): `Hold` (the macro id, where it was started from,
  the start time and map), `Cancel`, and `Tick(facts, now)`, given whether chat is open, the game
  is in front and in gameplay, the map id and whether the macro still exists, and answering
  **wait** (with the seconds left once the delay runs), **send** or **drop** with the reason. Times
  are `ImGui::GetTime()`.
- **Advanced options:** no. It only makes sending safer and is its own opt-in, off by default.
  **Saved files:** `settings.json` gains two fields (additive). **Render-thread budget:** nothing
  while no macro waits; while one does, one `Tick` per frame (a few comparisons) and the small box.
  **Input path:** the wait is on the render thread; no new thread; `Sender`/`SendPlan` unchanged.

## Test checklists

Owner, 2026-12-02 (todo 3.1). Two windows for working through `docs/in-game-tests.md` and
`docs/screenshots.md` without tabbing out of the game. *(`src/Checklist.*`, the rules, tested
by `tests/ChecklistTests.cpp`; the windows are in `Ui.cpp`.)*

- **Only in builds made on the owner's PC,** like the frame recorder: the same
  `CHATMSG_PERF_RECORDER` define (also passed to the resource compiler), so no published release
  has them. `tools\check_no_recorder.ps1` also looks for `Checklist::kMarker` and the resource
  types `TESTLIST` and `SHOTLIST` in every DLL CI builds.
- **The lists are the docs as they were at build time:** the `.rc` builds both files in (types
  `TESTLIST` and `SHOTLIST`), parsed once when a window first opens. Tests: the sessions under
  the "Priority" headings up to "Report template", each check's id, title and text, a session's
  "needs" from the Progress table, and the template. Screenshots: the rows not yet "Captured",
  plus the retakes with their reason, in their groups. The unit tests parse the real files, so
  a change that breaks the format fails `run_tests.ps1`.
- **Behind Advanced options:** buttons under the frame recorder (General tab) and two items in
  the Quick Access right-click menu, only while the box is on.
- **In-game tests:** one folding header per session; per check Pass / Fail / Skip, Clear and an
  optional note (500 bytes). A check marked **Pass** is hidden at once (and a session whose
  checks all passed): it moves to Done in the doc with the next update. **Show passed checks**
  shows them again (to clear a mistaken Pass); **Hide marked checks** also hides Fail and Skip
  (owner, 2026-12-02). A check moved back from Done starts with `*(re-test, date: why)*` after
  its title (`Check::Retest`) and shows a yellow **Re-test** tag. **Copy report** fills in the report template:
  the Build line gets this build's stamp, the Nexus version, the system and Nexus' and the
  addon's language (only "Game language:" is left for the tester), each id gets " ok", " FAIL", " skip" or " changed",
  and the notes follow as `[id: note]`.
- **Screenshots needed:** a "taken" tick per picture, and a copy of the taken pictures' list.
- **Saved in `<addon>\checklist.json`** (`"format"` 1, local builds only, never in a release):
  per check id its result, note, the build stamp it was marked with and a hash of the check's
  text; per picture file name the same for its row. A mark whose hash no longer matches the
  built-in text shows as changed (check it again); marks for ids that are gone are kept. Read and
  written on the writer thread (`Storage::ReadAddonFile`, `Storage::Post` with a key), never on
  the render thread; a change is saved a second later, and on unload. A file that can't be read
  is never overwritten: the window says so and nothing is saved until it's fixed or deleted.
- **`<addon>\checklist_report.txt`** (owner, 2026-12-02): written by the same save job, after
  checklist.json: a line with when it was written (UTC), the report as **Copy report** gives it,
  a blank line and the pictures taken. A copy to read or paste after a crash, never read back
  (`Checklist::ReportFile`). Built on the render thread once per save (a second after a mark),
  not per frame. Also written while checklist.json couldn't be read (which is then never
  written): its first line says it only has the marks made since the game started.

## Import / export

*(Built in phase 7 part 1; `src/Exchange.*`, unit tested in `tests/ExchangeTests.cpp`.
Decisions 2026-11-20: no Windows file dialog (a modal dialog over the game is risky); exports
go to `<addon>\exports\` (never overwritten: `Name (2).json`), and the Import window lists
`<addon>\imports\`, takes a typed path, or pastes from the clipboard. Undo is an in-memory
copy of the library from just before the import, kept until dismissed, the next import, or
unload. Hotkeys are kept only if "Keep hotkeys" is ticked; it starts unticked for every
import, each time a source is loaded (changed 2026-11-22, security review: a shared file's
hotkey would send its macro on an ordinary key press). While it's ticked, the preview shows
each macro's hotkey as `Name  [key]`. Link files are never exported or imported. A Replace
keeps the existing item's id and place.

**Note where it came from** (owner, 2026-12-06): an import option, ticked again each time a source
is loaded, that puts one line at the top of every imported macro's note:
`Imported 2026-12-05 23:41 UTC from Blish HUD (Chat Shorts).` (`Exchange::SourceNoteLine`: one
whole sentence per kind of source, `Package::Kind`: an export file, a text file, the clipboard,
someone's library, Blish HUD; in the language active at the import; the time in UTC, as the
import is applied). Only the kind of source, never a file name or path. A first line that
is one of these sentences, in English or the active language, with a ` YYYY-MM-DD HH:MM UTC` time
in it (`IsSourceLine`, at most 200 bytes) is replaced, not stacked, so re-importing your own exports
keeps one line; a line of the user's own that only has a time in it is kept (review, 2026-12-06:
matching the time alone would have deleted it). A line in another language is kept below the new
one. The note is then cleaned as always (10 lines, 1,000 bytes): past the size limit its end is
cut, and a note already at 10 lines gets its last two lines joined; either way the preview marks
the macro **NOTE SHORTENED** with a count above it. Folders have no
note. Not behind Advanced options: it's harmless (never sent, the line can be deleted), useful to
every player, and can be unticked for your own backups. No saved-file change: it only writes the
existing note field. Since 2026-11-23 the addon creates `imports\` and
`exports\` when it loads (`Ui::Init`), the toolbar has **Exports folder** (in its **Import and
export** menu since 2026-11-30), and the "Exported to
..." message has **Open exports folder**; the Import window already had **Open imports
folder**.)*

- **Export**: the whole tree, one folder, one macro, or a selection. The format is
  `ChatMessages.export.json` (`{ "format": 1, "saved_by": ..., "kind": "export", "root": Node }`;
  see "Saved files"). A single macro can also be
  exported as raw `.txt`.
  - **A selection** (built 2026-11-24 from the todo list): **Export some...** in the toolbar's
    **Import and export** menu, or
    right-click > Export > **Choose more to export...**, opens the **Export** window (it starts
    with the selected or right-clicked item ticked). It shows the library as a tree with a tick
    box per folder and macro, **Select all** / **Deselect all**, "N folder(s) and M macro(s)
    ticked", a file name (`Chat Messages selection` by default; `.json` is added, a taken name
    gets " (2)") and **Save as a .json file** / **Copy to the clipboard** / **Exports folder** /
    **Close**. The ticks follow the import preview's rules: a folder's tick ticks or unticks
    everything inside; ticking an item ticks the folders above it; a folder whose contents are
    all unticked is unticked (an empty folder keeps its own tick). The file holds the ticked
    items in library order, in their folders: a part-ticked folder holds only its ticked
    contents. Link files, favourites and the trash bin stay out, as in every export. No `.txt`
    here (that's right-click > Export on one macro). The ticks are ids
    (`Exchange::Pick`), so editing the library while the window is open is safe; items that are
    gone are ignored. Rules in `src/Exchange.*` (`SetPicked`, `ExportPickedJson`), tested in
    `tests/ExchangeTests.cpp`.
- **Import sources**: our JSON format, a raw `.txt` (becomes one macro), or a folder of `.txt`
  files (sub-folders become folders).
  - Raw text (`.txt` imports, pasted text and link files) is read as UTF-8. Bytes that aren't
    UTF-8 (an ANSI file, say) become U+FFFD, with a warning (`ChatLine::RepairUtf8`); they're
    not guessed from the ANSI code page. So the library always saves as valid JSON. For a link
    file the repair alone never writes the file back. Text over its limit once repaired (each
    byte becomes three) is refused: a `.txt` import is left out, a link file isn't read, and a
    macro whose file text would be over 256 KB isn't written to its link (a warning) (SEC-023).
  - A folder import reads at most 2000 `.txt` files and 16 MB of text (`kMaxFolderBytes`,
    SEC-025). Anything that throws while reading becomes the package's error; if `Apply` throws
    (out of memory), the library is put back from the copy made for Undo import and the error
    window says nothing was imported.
  - At most 200 warnings (`kMaxWarnings`) are kept from one file, then "...and N more problem(s)
    like these." (SEC-022). File names and typed paths go through `PathText`, which never
    throws (SEC-020, SEC-024).
- **Preview step** (always shown):
  - A tree showing the result, with the new folders, new macros and merged folders marked.
  - The user picks the target folder.
  - For name conflicts the user can choose Rename (`Name (2)`), Skip or Replace. This can be set
    per item or for all items.
  - Depth violations are flagged. Those items are blocked, or flattened to the deepest allowed
    level if the user chooses that.
  - **Flags** (added 2026-11-23, `PlanItem` and `Plan` counts): imported macros that still use
    the removed `{txt}` or `{json}` (`Placeholders::UsesRemoved`, the same name parsing as
    `Expand`) in a message or whisper recipient, marked REMOVED PLACEHOLDER (they won't send); with Keep hotkeys ticked, hotkeys with no Ctrl/Alt/Shift
    (`EHotkeyRisk::NoModifier`) or equal to one of the user's library hotkeys where both can be
    active (`Clash`, `FiltersOverlap` as in the editor, since such a key sends nothing; not the
    macro being replaced, nor anything inside a folder being replaced). **Replace never brings
    a risky hotkey** (`HotkeyCleared`, owner 2026-11-23: only on a clash, not always); a replaced
    macro losing its own hotkey is shown too (`LosesOwnHotkey`). New macros keep a flagged
    hotkey (only marked). Each flag has a row mark with a tooltip and a counting line above the
    preview; after Import, the undo line counts the replaced macros whose hotkey changed.
  - Nothing is written until the user clicks **Import**. Import can be undone once (the `.bak`
    file).
  - **Choosing items** (added 2026-11-21): every row has a checkbox, all ticked at first.
    Ticking or unticking a folder does the same to everything inside it; ticking a macro also
    ticks the folders above it. A folder whose contents are all unticked is unticked too, and a
    folder with only some contents ticked shows "[some]" and imports just those. **Select all**
    and **Deselect all** above the preview. Unticked items stay listed as "not selected" and
    aren't counted as name conflicts. The button is **Import selected**. Rules in
    `Exchange::SetSelected`/`SelectAll` (`Options::Unselected`), tested.
  - Taken names are marked **NAME TAKEN** (yellow) next to the item, with what will happen and a
    choice box.
- **A whole library** (decided 2026-11-21, from the todo list): someone else's `macros.json`
  (or `.bak`), imported as a copy. Rules in `Exchange::FromLibraryFile`, `LibraryFolderName`
  and `WrapInFolder`, tested.
  - The Import window's step 1 has two choices: **Macros** (as before) and **A whole library**.
    In library mode the imports list shows only `.json` and `.bak` files, the path box reads one
    file, and Paste reads JSON only.
  - Everything at the file's top level is put into **one new folder at the top level** (never
    the Import window's target folder), so it can't mix into the user's folders. Its name is
    editable in step 2: `From <file name>` (`From Alex` for `Alex.json`), or `Imported library`
    for a file still called `macros.json`, pasted text, or an empty name. A taken name gets
    " (2)" (folder conflicts default to Keep both, not Merge; the per-item choice box still
    offers the others).
  - **Keep hotkeys** starts unticked. Their trash bin and link files are left out, as for any
    import. Their folders are one level deeper, so the usual too-deep rules apply.
  - Not taken: their `settings.json` (text size and the trash bin setting are personal).
  - Switching modes, or closing the window, clears what was loaded; the window opens on Macros.
- **From Blish HUD** (built 2026-11-28 from the todo list; owner's choices that day): the macros
  someone made in Blish HUD's Chat Shorts module (`bhm-chat-macros`), so moving to Nexus doesn't
  mean typing them again. Rules in `src/LiteDb.*` (the file), `src/ChatShorts.*` (the mapping)
  and `Exchange::FromChatShorts`, tested in `tests/LiteDbTests.cpp` and
  `tests/ChatShortsTests.cpp` (with `tests/samples/chatshorts_macros.db`: a real file, its text
  replaced by filler).
  - **The file:** Chat Shorts keeps everything in `macros.db`, a LiteDB 5 database, in Blish HUD's
    module folder (`Documents\Guild Wars 2\addons\blishhud\chat_shorts\` unless Blish HUD's
    settings were moved). `src/LiteDb.*` is a small read-only reader of our own (no .NET
    library): page by page, slot by slot, following each document's blocks, every offset and
    length checked, at most 16 MB, 1 MB a document and 20,000 documents. Only the documents are
    read: not the indexes and not LiteDB's `macros-log.db`; a non-empty `macros-log.db` next to
    it adds a warning (Blish HUD still running or not closed cleanly: the newest changes may be
    missing). A password-protected file or another LiteDB version is refused.
  - **Where it's read from:** step 1's **From Blish HUD** choice has a **Load from Blish HUD**
    button (the usual folder, from Windows' Documents folder), and the imports list shows `.db`
    files (not `*-log.db`), for a copy from a moved Blish HUD folder; the path box takes the file
    or its `chat_shorts` folder. No **Paste from clipboard** (it isn't text).
  - **The mapping:** a flat list of macros (`chat_macros`), each pointing at its lines
    (`chat_lines`) by id. Title -> name (empty: "Imported macro"; a repeated title gets " (2)"),
    lines in the macro's order, the same 16 channels (by name or number), whisper recipient (only
    on Whisper lines), squad broadcast (only on Squad lines). Game modes from its flags ("PvE,
    WvW"; none = all). Maps: when a macro has maps, Chat Shorts ignores its game modes, so it
    becomes all modes + those maps (at most `kMaxMapIds`). Hotkey from its `key_binding`
    (`PrimaryKey` = Windows key code, `ModifierKeys` Ctrl 1 / Alt 2 / Shift 4), kept only with
    **Keep hotkeys** as for every import. `{blish}` becomes `{nexus}`; `{wp}`, `{poi}` and
    `{area}`, which this addon doesn't have, stay as typed with a warning; `{txt}`/`{json}` are
    marked REMOVED PLACEHOLDER as usual. Lines no macro points at (Chat Shorts leaves them
    behind) are ignored; a missing line, an unknown channel or more than 50 lines is a warning;
    a macro with no lines is left out. Voice commands and linked text files aren't taken
    (counted in a warning). Text that isn't UTF-8 is repaired. Each line is read once, however
    many macros take it, and one import takes at most 16 MB of line text in all, a line counting
    each time a macro takes it (`ChatShorts::kMaxLineTextBytes`, the biggest file read): past that,
    the rest of the macros are left out, with a warning.
  - **Where they go:** one new folder at the top level, **Imported** (editable in step 2, like a
    whole library; a taken name gets " (2)"), the macros in it sorted A to Z by title, no
    sub-folders (owner: flat, sort them afterwards).
  - **Advanced option?** No (owner, 2026-11-26): players moving from Blish HUD are new users, with
    the box off. **A whole library** stays behind it.
- **The trash bin is never exported or imported** (2026-11-21): exports are built from tree nodes,
  so the bin isn't in them, and while the bin holds anything, export messages, the Export submenu
  and the Export all tooltip say "Items in the trash bin (F/M) aren't exported". Importing a
  whole `macros.json` drops its bin, with a warning in the Import window.

## Saving off the render thread (2026-11-27)

*(From the frame-rate review. `src/WorkQueue.*`, tested by `tests/WorkQueueTests.cpp`; used by
`Storage`, `Ui.cpp` and `MapNames`. The render-thread rules for future changes are in
`docs/performance.md`.)*

Nothing the game's frame waits for touches the disk, except reading a link file that changed.

- **One writer thread** (`Storage::Init` starts it, `Storage::Shutdown` drains it and joins it,
  last in `AddonUnload`). Jobs run in order. A job with a key replaces the waiting job with the
  same key, keeping its place in the line, so ten quick saves are one write. A job's exception is
  caught and counted (logged at unload), never fatal. Before `Init` and after `Shutdown` a job
  runs at once on the caller's thread.
- **Jobs only use `Storage`/`Backups` and what they were given:** never the tree, ImGui or
  another module's state. The render thread hands them a copy (`shared_ptr<const json>`, or for
  the library `shared_ptr<const Tree>`).
- **`macros.json`:** the render thread copies the tree a slice a frame (`MacroTree::TreeCopier`,
  about 0.25 ms of copying a frame; 2026-12-05, after X6: building the JSON there took 6 ms with
  1,000 macros), and the writer turns the finished copy into JSON and writes it (key `macros`).
  A change to the library while it's copying drops the copy, and the save is asked for again
  once the change has settled. A backup takes the same copy. Each save has a number; the render thread checks the
  result once a frame (`Storage::LastMacrosSave`). A failed save shows the error once and is
  tried again 5 seconds later. A newer-version library is still never saved.
  `Storage::SaveMacros` (unload, restore, import) copies the whole tree at once and waits for
  its write.
- **`settings.json`:** kept in memory. `LoadSettings` returns the copy (the file is read once);
  `SaveSetting` changes the copy and asks for one write (key `settings`), which copies it under
  a lock and writes it.
- **Backups:** the due check, the copy and the pruning, the folder listing and the Restore tab's
  reads are writer jobs; their results come back to the render thread under a lock.
- **`maps.json`:** written by MapNames' own lookup thread, outside its lock (a copy is taken
  under the lock), so the render thread never waits on a lock held during a write.
- **Per-frame work is cached:** what's active here (per map, mode and library change), the
  library search and the quick menu search (per text, filter, map and change), the tree's row
  labels, and the editor's shared-hotkey check. Every cache is also rebuilt at least twice a
  second, so a missed change only lasts half a second. Link files are checked a couple per frame,
  a round each second.

## Input safety (highest priority)

bhm-chat-macros sometimes leaves Tab (Target Nearest Enemy) not working. These are the likely
causes in its code (`Blish_HUD.Extended.ChatUtil` / `KeyboardUtil`):

1. It sends keys with **`SendInput`**, which goes into the *system-wide* input stream. That
   changes the OS keyboard state, and the user's real key presses can mix with the injected ones.
2. It presses **LCtrl** for Ctrl+V and Ctrl+A, then releases it after a `Thread.Sleep`. If a step
   fails, or a real key press happens in between, the game can believe a modifier is still held.
3. For whispers it presses **Tab** inside the chat box. If the game keeps focus in the whisper
   box (the code has a workaround for exactly this), later Tab presses go to the chat box instead
   of targeting.
4. Before opening chat it force-releases the user's physical Shift keys.

Rules this addon follows:

- **Never use `SendInput` / `keybd_event`.** Keys and text go only to the game window, through
  `WndProc_SendToGameOnly` (or `PostMessage` to the game HWND). The OS keyboard state is never
  touched.
- **Type text with `WM_CHAR`**, not the clipboard. This leaves the user's clipboard alone and
  needs no Ctrl presses. If testing shows the game ignores `WM_CHAR`, the fallback is
  clipboard + paste with the clipboard restored afterwards. Any modifier we press is released in
  a scope guard, whatever happens.
- **Typed as code page bytes (SEC-045, 2026-12-09).** GW2's window isn't a Unicode window: a
  keyboard's characters reach it as the PC's code page bytes (Windows converts them), and Nexus'
  `WndProc_SendToGameOnly` passes our `WM_CHAR` on unconverted, so the game read a UTF-16 unit's
  low byte (č U+010D was typed as Enter). So the sender types `CodePage::ToBytes` of the text:
  the bytes a keyboard would give (East Asian code pages: two per character). A character the
  PC's code page doesn't have (★, ♥, emoji on a Western PC) can't be typed at all:
  `SendPlan::Build` refuses the line and names the characters, the editor marks them under the
  line, and the sender refuses again before typing. Only pasting could send them (Blish HUD
  does); that's an idea in `docs/todo.md`, not built. **Not checked yet** (code review of
  SEC-045, 2026-12-09; only a Western PC with code page 1252 was tested):
  - Windows converts an ANSI window's `WM_CHAR` with the code page of the active keyboard
    layout, and we use the PC's ANSI code page (`GetACP`). A player whose layout's code page
    differs (Western Windows with a Polish or Russian layout) may see other letters, or have a
    letter they can type refused. Never a control byte either way.
  - Windows' "Use Unicode UTF-8" option (code page 65001): every character passes and goes as
    UTF-8 bytes, one `WM_CHAR` each; how the game reads them isn't known.
  - East Asian code pages: a character's second byte can be in the ASCII range (`\`, `[`, `|`),
    sent as its own `WM_CHAR`; the game must pair the bytes, as it does for a keyboard.
  If a player reports wrong letters, these are the places to look (and the keyboard layout's
  code page the likely fix).
- **Open chat through Nexus game binds** (`GameBinds_Press/Release` with `GB_UiChatFocus` /
  `GB_UiSquadBroadcastChatFocus`), using the user's real game keys. If a bind is not set, show an
  alert telling the user to set it in Nexus. Never guess a key.
- **Never touch the user's physical modifiers.** If any modifier is physically held when a macro
  fires (for example the macro's own CTRL+… hotkey), wait up to 500 ms for it to be released.
  If it is still held, abort.
- **Don't fire** when a text box is already focused (`Mumble IsTextboxFocused`, meaning the user
  is typing), when the game is not focused, or when not in gameplay (`NexusLink.IsGameplay`).
  With **Wait until I've finished typing in chat** on, a macro started from Send now or the
  quick menu while chat is open is held on the render thread and sent later through the same
  checks (see "Waiting for chat"); hotkeys are never held.
- **Every step is verified.** After opening chat, wait (bounded) for `IsTextboxFocused`. After
  each Enter, wait for it to clear. If anything fails, close chat with a single Escape (only if
  the box is still focused, and only if we opened it: a chat box the user opened is never
  touched) and abort the rest of the macro.
- **Tab only for whispers, only inside chat.** The game needs Tab for whispers (in-game check C2,
  2026-11-25): it doesn't split `/w Name message` on a space, typed or pasted, so there's no way
  around it. Tab is only sent while a chat box is focused, and focus is verified as released
  afterwards (the Enter's wait).
- **Whispers wait for the game's boxes.** `/w ` opens the recipient box and Tab moves to the
  message box, and each takes the game a few frames: text typed sooner is lost (C1 failed on
  2026-11-25 this way: the name went in, the message didn't, and Enter sent nothing). The plan
  pauses 100 ms and 2 drawn frames after `/w `, and 200 ms and 3 drawn frames after Tab
  (`SendPlan`, `kPauseAfterWhisperCommandMs`, `kPauseAfterTabMs` and their `kFrames...`), so a
  low frame rate still gets enough time. The sender counts frames from the render callback
  (`Sender::FrameRendered`); if none are drawn for 1.5 s it closes chat and stops with an error.
  To be tuned in game.
- **Leftover text is cleared first.** The game keeps what was typed in a chat box closed with
  Escape, and our text went after it: `/s test 1` was no longer at the start, so it wasn't a
  command, and `leftover/s test 1` went to the channel the box was on (in-game check B4,
  2026-12-03). A whisper would have gone out in the open. So the first time a macro opens each
  box (chat, squad broadcast), the plan presses **End** and then **Backspace** 200 times (more
  than a line's 199), in 4 chunks of 50, each followed by a drawn frame (`kClearBackspaces`,
  `kClearChunk`, `EStep::KeyEnd`, `EStep::ClearBox`). Only while the box is focused; no Ctrl, no
  clipboard (Ctrl+A was ruled out: a posted Ctrl doesn't reach the game's key state, and we
  never press modifiers). After our own Enter the box is empty, so later lines skip it.
- **One macro at a time** runs on a dedicated sender thread. Triggers that arrive while a macro
  is sending are ignored. A 50 ms gap is left between lines (bhm uses 20 ms; to be tuned in game).
  Unload waits for the thread to finish.
- **Keys reach the game on its own window thread.** The sender thread posts a private message
  (`RegisterWindowMessageW`) to the game window. Our WndProc hook runs the queued step there,
  calls `WndProc_SendToGameOnly`, and consumes the message; every other message passes through
  untouched. Key presses are sent as `WM_KEYDOWN`, `WM_CHAR`, `WM_KEYUP`. At most one Escape is
  sent per macro, because Mumble lags a frame and a second Escape would open the game menu.
- The step sequence is built by `src/SendPlan.cpp` (no Nexus code, unit tested) and executed by
  `src/Sender.cpp`. In-game checks: `docs/in-game-tests.md`.
- **Hotkeys are built in (decided 2026-11-20), not Nexus InputBinds.** Each macro's hotkey is
  set in the macro editor ("Set...", then press the key) and saved in `macros.json` as text
  (`"hotkey": "Ctrl+Shift+F1"`), so it travels with import/export. A macro has no hotkey until the
  user sets one. Rules (`src/Hotkey.*`, unit tested; `src/Hotkeys.*` reads the presses):
  - Presses are read in a WndProc hook and **never blocked or changed**: the key still reaches the
    game. The user picks keys they don't use in game; plain letters and numbers get a warning.
  - **GW2's default keys** (built 2026-11-23 from the todo list, the "fallback" option): when a
    hotkey is one of the game's default binds (`src/GameKeys.*`, tested in
    `tests/GameKeysTests.cpp`: about 90 combos from the GW2 wiki's Options page, PC with a US
    keyboard, checked 2026-11-23), the editor says so in yellow ("In GW2's default keys, F1 is
    \"Profession skill 1\"...") and that the user's own keys may differ. Exact matches only
    (Ctrl+1 isn't Weapon skill 1). Plain Tab, Enter, Space and Backspace aren't listed: they're
    refused anyway. It replaces the plain-letters warning for those keys; other plain letters and
    numbers still get it. Since 2026-12-03 it's only the fallback: the player's own keys come
    from their files when they can be read (see "Game keys").
  - Keyboard keys plus Mouse 3, 4 and 5, with Ctrl, Alt and Shift. Refused: left/right mouse,
    Escape, modifier keys alone, and plain Tab, Enter, Space and Backspace.
  - **Mouse 3/4/5 need Ctrl, Alt or Shift** (decided 2026-11-21, from the todo list): plain mouse
    buttons are often dodge or a skill, so they'd send a macro by accident. A plain mouse hotkey
    saved by an older build is kept in `macros.json` (`Hotkey::KeepOnLoad`, no load warning) but
    never fires (`Hotkey::Fires`); the tree shows `[Mouse 4: off, needs Ctrl/Alt/Shift]`, the
    editor shows it in red with a note to change it, and the quick menu doesn't show the key.
    Ctrl/Alt/Shift + left/right click stay refused (they do things in GW2). Decided for good by
    the owner on 2026-11-23 (todo list): never left or right mouse, with or without a modifier,
    as a safety measure; the README and the wiki say why.
  - Ignored: auto-repeat, a focused game text box (Mumble), ImGui text input in any addon
    (`WantTextInput`), and outside gameplay.
  - The window thread only queues the press. The render thread matches it against the tree and
    starts the sender. A hotkey set on more than one macro sends nothing and shows an alert.
  - **Cooldown** (built 2026-11-23 from the todo list): each macro has a cooldown, 0 to 600
    whole seconds, **off (0) by default**, saved as `"cooldown_sec"` in `macros.json` only when it's
    on (exported and imported with the macro). Longer values are cut to 600 and anything else is
    dropped on load, each with a warning. It counts from the **start** of the macro's last send,
    from anywhere, but **only the hotkey waits**: Send now and the quick menu always send (the
    user chose them on purpose). On top of that, a **1 second guard** after any send of the macro
    ends stops a bounce or a second press from sending it twice, cooldown or not. A press that's
    ignored by the cooldown shows **one** Nexus alert per cooldown ("Say: cooldown, wait 3 s."),
    later presses are silent; the guard alone is always silent. A failed send starts no cooldown,
    only the guard. The editor has a **Cooldown:** box under the hotkey row and shows "(N s left)"
    while it runs. Rules in `src/Cooldown.*` (no Nexus or ImGui, tested by
    `tests/CooldownTests.cpp`); times are `ImGui::GetTime()` and aren't saved (a reload clears
    them).
  - A hotkey send that fails shows a Nexus alert, since the library window may be closed.
  - Only the addon's own window keybinds (show/hide the library, open the quick menu) stay Nexus
    InputBinds (`"(null)"`).

## Policy note

Raidcore's guide quotes ArenaNet's macro policy ("one user action may lead to one game action"),
and Raidcore has a "Macro Usage" label. Sending several lines from one key press is how bhm
works and is what the user wants. When registering with Raidcore, mention the multi-line
sending.

**Checked 2026-11-23** ([Policy: Macros and Macro Use](https://help.guildwars2.com/hc/en-us/articles/360013762153-Policy-Macros-and-Macro-Use)):
attended macros are allowed if they give no unfair advantage; unattended ones never are. The
examples of what isn't allowed are all gameplay (skills, skill chains, farming, events, several
accounts, bots), and each macro should be a single action that needs the user to start it
again. The addon fits that: the user starts every send, one press sends the macro once, and it
only types chat. So that users know, the policy is linked:
- on the options page, under the version and build (`kMacroPolicyUrl` in `Globals.h`, opened by
  `Storage::OpenWebPage`, which only opens `https://` addresses built into the addon), with a
  line saying the addon only sends messages the user starts and mustn't automate gameplay;
- in the README ("Macro use and ArenaNet's policy") and the wiki's
  [ArenaNet's policies](https://github.com/Marthisdil/GW2_Chat_Messages/wiki/ArenaNet-Policies)
  page (the macro and third-party program policies, what the addon is and isn't for, and the
  disclaimer).
The options page also links the repository (`kRepositoryUrl`).

## Versioning

*(Decided 2026-11-21.)*

- Format: **`YYYY.MM.DD.HHMM`**, numbers only, the date and time the version was set, **both in UTC** (24-hour; the date is the UTC date too,
  so late-evening US releases carry the next day's date). Example: `2026.11.21.1412`.
- **Numbers only (owner, 2026-12-09):** until 2026.12.09.0548 the text form ended in the channel
  (`2026.12.09.0548.Rel`). From the next release on, the channel (`Dev`, `Beta` or `Rel`) is kept
  apart in `src/Version.h` (`CHATMSG_VER_CHANNEL`): it decides what "What's new" shows, ends the
  changelog heading (`(Rel)`) and makes Dev and Beta releases GitHub pre-releases, but it's never
  in the version text. Older texts with a suffix (in `saved_by`, language files, `notes_seen`)
  are still read: `ReleaseNotes::ParseVersion` takes any suffix.
- `tools\set_version.ps1 [-Channel Dev|Beta|Rel]` sets it to now and writes `src/Version.h`
  (plain `#define`s), used by `Globals.h` and by the `.rc` file. Run it once per release and
  commit the header.
- Nexus gets the four numbers (`AddonVersion_t`: 2026, 11, 21, 1412; each fits 16 bits). The
  text form is shown in the Nexus log, the library window, `{nexus}` and error reports.
- The DLL's version resource (Properties > Details): File version and Product version are the
  text form, the fixed file version is the four numbers.
- **Build stamp** (added 2026-11-21): the version is set per release, so test builds in between
  share it. Every build therefore also carries a stamp, written fresh before each build by
  `tools\build_stamp.ps1` (a pre-build step; the header lives under `build\`, never committed):
  git's short SHA, `+changes` if tracked files had uncommitted edits (untracked files don't
  count), and the UTC build time, e.g. `db84a1e+changes, 2026-11-21 19:20 UTC`. Shown in the Nexus
  log (`Loaded 2026.11.21.1412 (build ...).`), under the version on the options page, in the
  error report's first line, and as **Comments** in the DLL's Properties > Details. `{nexus}`
  stays the version only (it goes into chat). Without git the commit is `unknown`.
- **GitHub release tags** are the numbers only (`2026.11.21.1412`): Nexus' updater ignores tags
  with a suffix, and the tag must match the DLL's version or Nexus keeps re-downloading it. `Dev`
  and `Beta` builds are published as GitHub pre-releases (Nexus offers those only to users who
  allow pre-release updates for the addon); `Rel` builds as normal releases.
- **Which channel (owner, 2026-12-07):** releases for players are `Rel`, starting with the first
  public release (presented to players as a beta: expect rough edges, please report them). Test
  builds between them are `Dev` pre-releases, with a higher version than the last `Rel` (the
  date does that). `Beta` isn't used for now: under `docs/security-audit.md` every Beta needs
  the full audit, which is too much for test builds.
- **Releases are built by CI** (owner, 2026-11-27): pushing the tag on a merged commit runs
  `.github/workflows/release.yml`, which builds, tests, uploads the DLL to VirusTotal and
  publishes the release with the changelog section, the DLL's SHA-256, the scan's result and
  link, and the build stamp. More than `VT_MAX_FLAGS` engines (default 3) flagging it, or a scan
  that doesn't finish in 20 minutes, saves it as a draft for the owner to check and publish.
  Setup, the false-positive steps and reuse in other projects: `docs/virustotal.md`.

## Implementation phases (one small PR each)

1. Scaffolding: submodules, VS project, CI, an addon that loads and shows an empty window. *(done)*
2. Data model, JSON storage, tree editor (create, rename, delete, drag-drop, depth limit). *(done)*
3. Macro editor: fancy and raw modes, parser and serializer, character count. *(done)*
4. Sender: the safe input pipeline (focus, `WM_CHAR`, verification), test button. *(done; not yet
   tested in game)*
5. Per-macro hotkeys, Quick Access and pop-up nested menus, game-mode and map filters. *(done;
   not yet tested in game)*
6. Placeholders, with a cached GW2 API map-name lookup. *(done; not yet tested in game)*
7. Import/export with preview, `.txt` import/export and link-file sync. *(done; not yet tested
   in game)*
8. Text size setting for the addon's windows (Nexus' fonts). *(done; not yet tested in game)*
9. Error window: every error in its own window with OK and Copy to clipboard. *(done; not yet
   tested in game)*
10. Trash bin (with its setting) and the character counter under the message box. *(done; not
    yet tested in game)*
11. Search box, importing a whole library, and mouse hotkeys needing a modifier. *(done; not yet
    tested in game)*
12. "Only active here" filter in the library and a search in the quick menu. *(done; not yet
    tested in game)*
13. Languages: English, German, French and Spanish built in, Nexus' language followed, extra
    language files from the localization folder. *(done; not yet tested in game; the German,
    French and Spanish texts need a native speaker's review)*
