# In-game tests

The unit tests cover the rules (tree, raw text, send plan, hotkeys, filters, placeholders,
import, link sync). These checks cover what only the game can tell us: whether GW2 takes our keys
and text, and whether normal game input is ever disturbed.

The sessions are in **priority order**: most important first. Run them from the top, and when
time is short, stop wherever you are: what's left matters less. A whole pass takes a few hours,
so spread it over several play sessions, and finish each play session with L1. If the text is
hard to read, do M1 first and pick a bigger size.

## How this list is ordered (keep it this way)

Owner, 2026-11-27. Every change that adds or changes a check follows these rules:

- **Four priority tiers**, the sessions in each in run order:
  1. **Game input and sending:** anything that could disturb normal game input (keys, Tab,
     modifiers, the mouse, typing reaching the game) or stop a macro from sending.
  2. **Your macros' safety, and what every player sees:** losing or damaging the library
     (saving, older and newer files, backups, the trash bin), the first run, the editor, the
     quick menu and the search boxes.
  3. **Everyday features**, and the Advanced options box with it off (the default).
  4. **Looks, languages and rare cases.**
- **Within a tier,** a session that sets something up for others comes before them, then the
  rest by how many players it touches.
- **A session keeps its letter** (A to W, then X, Y, Z, AA...): reports, the Done table and
  `docs\testing results.txt` use the letters, so they never change. A new session takes the next
  letter and goes into its tier; a new check goes into the session of its feature, numbered
  after the last one (B6, F10, ...), placed where it runs in that session.
- **Its row in the Progress table** says its tier and what it needs from other sessions, and
  the report template lists its checks in the same order.
- A check that passes moves to [Done](#done-passed-checks); one a change makes due again moves
  back to its session and the Progress table.
- **Passed, then due again (owner, 2026-12-02):** a check that moves back from Done is labelled
  right after its title: `**A1. Loading.** *(re-test, YYYY-MM-DD: what changed)* ...`. The
  In-game tests window shows it with a yellow **Re-test** tag, and its old Pass shows as changed.
  Its Done table row goes, and its Progress row says what to re-test. When it passes again, the
  label goes with it back into Done.
- **Before a release (owner, 2026-12-05; renamed 2026-12-07):** every session has a **First
  release** cell in the Progress table: **Before** (it must pass before the first public
  release), **Can wait** (it can be tested after the release), or **Done**. A session that must
  pass first also says `(before release)` at the end of its heading, which the In-game tests
  window shows. A new session or check gets its label when it's added, by the rule in
  [What the first release needs](#what-the-first-release-needs).
- **The In-game tests window** (local builds) hides a check as soon as it's marked **Pass**: it
  moves to Done here with the next update, from the pasted report. **Show passed checks** brings
  them back, to clear a Pass made by mistake.

## What the first release needs

The first public release is a regular release on the **Rel** channel (owner, 2026-12-07), so
Nexus offers it to everyone, but it's presented to players as a beta: they should expect some
rough edges and report them. What had to pass first is what could hurt a player who just uses
the addon:

- **all of priority 1** (game input and sending): E only if you can tag up as a commander, and
  in X only X6, X12, X13 and X14, the frame rate with a big library (the recorder and the test
  windows themselves are never in a published build);
- **all of priority 2** (your macros' safety, the first run, the editor, the quick menu and the
  search boxes);
- from priority 3, the sessions that every player meets or that could send the wrong text or
  damage the library: **Y** (the Settings window), **N** (the error window: players report
  problems with it), **I** (placeholders: their text goes out in chat) and **J** (import and
  export: they read other people's files and add to the library).

All of that passed with `2ca43dd` except five checks, which the owner moved to **Can wait** on
2026-12-07 (still to run, not needed for the release): W4 (What's new, needs a test build with a
changelog section), G3 (action camera), R7 (a linked macro, needs session K), I6 (offline) and
J9 (crafted files). One check came back after that: **J12** (the Blish HUD import), a re-test
because PR #178 rewrote that import for SEC-041, SEC-043 and SEC-044. The owner decided on
2026-12-09 that it doesn't hold up the release either (Can wait).

The rest (**Can wait** in the Progress table) can be tested after the release: those six, Z, H,
U, K, S, and all of priority 4 (M, Q, AA, AC). Most of it is behind Advanced options or only
about looks. A failed check that comes up after the release is fixed in the next release like
any other.

Also before the release, outside this list: the security audit (`docs/security-audit.md`:
changes-only scans of areas A to D since their 2026-11-24 full scans) and the release steps in
`CLAUDE.md`.

## Progress

Results so far (keep your notes in `docs\testing results.txt`; it isn't committed). This table
and the sessions below only hold what is still to test, in run order. A check that passed, or
that failed and passed its re-check after the fix, moves to [Done](#done-passed-checks) at the
bottom. If a later change means a done check must be run again, it moves back here and into its
session. Everything after A2 is new since the PR #15 build that was tested: run it all with the
current build.

| # | Session | Priority | Needs | State | First release |
|---|---|---|---|---|---|
| 1 | A. Loading and the library | 1 | Nothing. A2 and A3 make the `Test` folder and macros the other sessions use. | Done: A1 and A1b passed (`fe94522`), A2 to A6 passed (`95b3a16`, A2 after the grab-handle fix). | Done |
| 2 | B. Sending: does the game take our keys? | 1 | A3. | Done: B1, B3, B3b, B5 passed (`95b3a16`); B4 passed after the fix (`757aa8a`); B2 passed again and B6 passed (`c474e28`, after SEC-045). | Done |
| 3 | D. Refusals and recovery | 1 | A3. | Done: D1 passed (PR #83), D2 to D6 passed (`757aa8a`). | Done |
| 4 | F. Hotkeys | 1 | A3 (`Fill` for F8). F9: Advanced options on. | Done: F2 to F9 passed (`bd31bfc`); F1 (with Ctrl+Shift+F1) and F10 to F15 passed (`dd81092`). | Done |
| 5 | AB. Waiting for chat | 1 | A3 (`Say`, `Two`), F1 (`Say` on Ctrl+Shift+F1). AB7: a waypoint to another map, and the trash bin on. Advanced options off, then on (AB8). | Done: AB1 to AB8 passed (`dd81092`). | Done |
| 6 | E. Commander | 1 | A3, and a commander tag (skip without one). | Done: E1 passed (`9b2c948`). | Done |
| 7 | AD. Send one line at random | 1 | A3, F1 (`Say` on Ctrl+Shift+F1, a free key for AD3). Advanced options off, then on (AD1). All new (2026-12-06). | Done: AD1 to AD8 passed (`9b2c948`). | Done |
| 8 | X. Frame recorder and test checklists | 1 | A build made on your own PC (not a GitHub download), Advanced options on, A3 (`Long`), the sample library (X7). | Done: X1 to X5 and X7 to X14 passed; X6 passed with `b01dbfd` after failing with `53ef2ff`, `864a8bf`, `aa8bd12`, `9b2c948` and `2912e26` (the library, saves, the search, the game's cursor). | Done |
| 9 | L. Final checks | 1 | A3 (`Long`). L1 again at the end of every play session. | Done: L1 to L3 passed (`2ca43dd`). | Done |
| 10 | W. First-run welcome, tour and What's new | 2 | A copy of the addon folder (W renames it). W4: a test build with a changelog section. | W1 to W3 and W5 passed (`2ca43dd`, in Done). W4 not run yet (needs a test build with a changelog section). | Can wait |
| 11 | V. The macro editor layout | 2 | A3, F1 (`Say` on Ctrl+F1). V5: Advanced options on. V6: nothing more. V7 (new, 2026-11-30): the trash bin on. V8 (new, 2026-12-01): a macro with 3 lines. V9 (new, 2026-12-02): nothing more. V7's toolbar has a **Send log** button now (2026-12-02). | Done: V9 passed (`757aa8a`), V1 to V8 passed (`2ca43dd`). | Done |
| 12 | G. Quick menu | 2 | A3, F1. | G1, G2, G4 to G6 passed (`2ca43dd`, in Done). G3 (action camera) not run yet. | Can wait |
| 13 | P. Search box | 2 | A3, F1. P7 changed and P10 new (2026-12-02): the quick menu's arrow keys. | Done: P1 to P10 passed (`2ca43dd`). | Done |
| 14 | T. Saved files: older and newer versions | 2 | A3. T3's link parts: K1 and Advanced options on (or skip them). | Done: T1 to T6 passed (`2ca43dd`). | Done |
| 15 | R. Backups and restore | 2 | A library with a few macros. R7: K (or skip it). | R1 to R6 and R8 passed (`2ca43dd`, in Done). R7 not run yet (needs session K's link). | Can wait |
| 16 | O. Trash bin | 2 | Nothing. | Done: O1 to O5 passed (`2ca43dd`). | Done |
| 17 | Y. The Settings window | 3 | A library with a few macros. Y4: a backup (R1, or **Back up now**). Y5, Y7: Advanced options off, then on. Y8 (new): your Chat and Squad Broadcast keys noted (they're cleared and put back), a macro linked to a text file (session K). Y9 (new, 2026-12-02): A3's macros (a whisper, `Two`), a squad broadcast line. | Done: Y1 to Y9 passed (`2ca43dd`). | Done |
| 18 | Z. Send log | 3 | A3, F1 (`Say` on Ctrl+F1), a macro with a whisper line (`Whisper` from A3). Z5: a macro linked to a text file (session K) and Advanced options off. All new (2026-12-02). | Not run yet | Can wait |
| 19 | H. Filters (where a macro is active) | 3 | A3, F2 (`Emote` on Ctrl+Mouse 4). H8: Advanced options on. | Not run yet | Can wait |
| 20 | I. Placeholders | 3 | A3 (`Fill`). I9: German (Q2 explains it). | I1 to I5 and I7 to I9 passed (`2ca43dd`, in Done). I6 (offline) not run yet. | Can wait |
| 21 | J. Import and export | 3 | A3, F1. J2, J7, J10: Advanced options on. J12: Blish HUD with Chat Shorts macros (or a copy of its `macros.db`). | J1 to J8, J10, J11 and J13 passed (`2ca43dd`, in Done). J9 (crafted files) not run yet. J12 re-test (2026-12-09: the Blish HUD import changed for SEC-041 to SEC-044). | Can wait |
| 22 | U. Duplicate, notes, and the map list after a game update | 3 | A3. U4 to U6 (moving items, new 2026-11-30): the `Test` folder. U7 (new, 2026-12-01): the `Test` folder and the trash bin on; its handle-column point is A2's re-check (2026-12-02). | U7 passed (`757aa8a`, in Done). The rest not run yet | Can wait |
| 23 | N. The error window | 3 | A3. N4 (new): a web browser, and a GitHub account to see the form. N5 (new; its Send log button added 2026-12-02): your Chat key noted (it's cleared and put back). | Done: N1 to N5 passed (`2ca43dd`). | Done |
| 24 | K. Text file links | 3 | A3, Advanced options on. | Not run yet | Can wait |
| 25 | S. Advanced options | 3 | K1 (`test.txt` linked to `Two`), F9 (`Say`'s cooldown). | Not run yet | Can wait |
| 26 | M. Text size | 4 | Nothing. | Not run yet | Can wait |
| 27 | Q. Languages | 4 | Nothing (Q6 to Q9 build on each other). | Not run yet | Can wait |
| 28 | AA. Folder colours and Pie UI's colours | 4 | A3's `Test` folder and a second folder. AA3 and AA4: [Pie UI](https://github.com/PieOrCake/pie_ui) installed (AA2 runs without it first). Advanced options off, then on. All new (2026-12-04). | Not run yet | Can wait |
| 29 | AC. Settings tabs and tooltips | 4 | Nothing. AC1: Pie UI for one point (or skip it), Advanced options off, then on. AC3: the game's Interface Size and mouse contrast changed (put back at the end). AC4: a backup and a safety copy. All new (2026-12-04). | Not run yet | Can wait |
| - | C. Whispers and Tab | 1 | A3 | All done (see [Done](#done-passed-checks)) | Done |

## How to report

For every check, write **pass**, **fail** or **skipped**, and for a fail (or anything odd):

- what you did and what happened, in your own words;
- the **exact error text**: click **Copy to clipboard** in the error window and paste it (for
  a hotkey error, the Nexus alert's text too);
- the Nexus log lines mentioning `Chat Messages` (Nexus > Log; filter by "Chat Messages");
- for anything visual, a screenshot (save it anywhere, not in `docs\images\`, which is for the
  README and wiki pictures).

Every refusal and error the checks expect ("refused", "says why", "a message") opens the
**error window**. Click **OK** to close it before the next step. Errors from a hotkey or the quick
menu also show a Nexus alert.

Checks marked **(question)** have no right answer yet: they decide how a feature will work, so
describe what you saw even if nothing went wrong. A copy-paste template is at the end.

## Before you start

1. Build Release and copy `build\Release\GW2_Chat_Messages.dll` into `<GW2>\addons\`. If you had
   an earlier build in game, back up `<GW2>\addons\GW2_Chat_Messages\` first.
2. In **Nexus > Options > Game Keybinds**, check that **Chat** matches your in-game chat key, and
   (for session E) **Squad Broadcast**. The addon uses these; it never guesses a key.
3. In **Nexus > Options > Keybinds**, set keys for **Show/hide Chat Messages library** and **Open
   Chat Messages quick menu** (any free keys, e.g. Ctrl+Shift+M and Ctrl+Shift+Q).
4. Stand somewhere quiet in the open world (PvE), near an enemy you can target with Tab, but not
   in combat.
5. On the addon's page in **Nexus > Options** (General tab), tick **Advanced options** (it's off
   on a new install). Several checks use a feature behind it: they're marked *(advanced
   option)*. Sessions that need it off say so (W, V and S check it off).
6. Run A2 and A3 first, whatever else you skip: the `Test` folder and its macros are used all
   through the list.

## Priority 1: game input and sending

If these fail, the addon can't be trusted in game: it might disturb normal input or not send. Run them first, in this order; if B1 fails, stop and report it.

### A. Loading and the library

Every A check passed (A2 to A6 with the `95b3a16` build): their text is in
[Done](#done-passed-checks). A2 and A3 made the `Test` folder and macros the other sessions use.

### B. Sending: does the game take our keys? (most important)

Every B check passed (B4 after the leftover-text fix in PR #142; B2 again and B6 after the code
page fix, SEC-045): their text is in [Done](#done-passed-checks).


### C. Whispers and Tab

*C1, C2 and C3 are done (see [Done](#done-passed-checks)).*

### D. Refusals and recovery

Every D check passed (D2 to D6 with `757aa8a`): their text is in [Done](#done-passed-checks).

### F. Hotkeys

Every F check passed (F2 to F9 with `bd31bfc`; F1, with Ctrl+Shift+F1, and F10 to F15 with
`dd81092`): their text is in [Done](#done-passed-checks). `Say` is on Ctrl+Shift+F1.

### AB. Waiting for chat

Every AB check passed (`dd81092`): their text is in [Done](#done-passed-checks).

### E. Commander

E1 passed (`9b2c948`): its text is in [Done](#done-passed-checks).

### AD. Send one line at random

Every AD check passed (`9b2c948`): their text is in [Done](#done-passed-checks).

### X. Frame recorder and test checklists

Every X check passed (X6 with `b01dbfd`): their text is in [Done](#done-passed-checks).

Only in a build made on your own PC: a DLL from GitHub (any release, or a CI artifact) doesn't
have them. A local build has them whatever the version says (Dev, Beta or Rel); after the
first release (a Rel version), re-check X1 on a local build. Turn **Advanced options** on (options page,
General tab). The recorder and the test checklists' buttons sit under the box. `docs/performance.md`, "The frame recorder", explains
the file; `docs/design.md`, "Test checklists", the checklists.

### L. Final checks

Every L check passed (`2ca43dd`): their text is in [Done](#done-passed-checks). L1 is still
worth a quick look at the end of any play session with a new build: game input works as
normal and no key feels stuck.

## Priority 2: your macros' safety, and what every player sees

Losing or damaging macros, and the screens every player meets: the first run, the editor, the quick menu and the search boxes (whose typing must never reach the game).

### W. First-run welcome, tour and What's new

Close the game first, and keep a copy of the addon folder (`<GW2>\addons\GW2_Chat_Messages\`).
Run W1 to W4 with **Advanced options** off (the default on a new install), then W5.

**W4. What's new.** Needs a build whose `CHANGELOG.md` has a section for its version (run
`tools\set_version.ps1` on a test branch and build, or wait for the first release). In
`settings.json` delete `"notes_seen"`, or set it to an older version (`"2026.11.21.1412"`). Start
the game and load a character:
- **What's new in Chat Messages** opens once in game (not at character select), about half the
  screen at most, with the version's title, headings, bullets (nested ones indented) and a
  scrollbar when it's long; no `**` or backticks show;
- in German, French or Spanish it says the notes are in English;
- **Close**: `"notes_seen"` is this version; restart: it doesn't open again;
- set `"notes_seen"` back, untick **Show what's new after each update** in the window and close:
  the options page's box is unticked too; set `"notes_seen"` back again and restart: it doesn't
  open, and `"notes_seen"` is updated;
- by channel: on a test branch, add hand-made sections to `CHANGELOG.md` between `"notes_seen"`
  and this version, one each ending `(Dev)`, `(Beta)` and `(Rel)`, plus one older than
  `"notes_seen"`, then run `tools\set_version.ps1 -Channel Beta` and build. The window shows the
  Beta and Rel sections and this version's, newest first, but not the Dev one or the older one.
  Set `"notes_seen"` back each time, and run it again with `-Channel Rel`: the Rel ones only;
  with `-Channel Dev`: all but the older one;
- an older DLL: with `"notes_seen"` set to a newer version (`"2099.01.01.0000"`), start the
  game: nothing opens, and `"notes_seen"` is now this version.

### V. The macro editor layout

Every V check passed (V9 with `757aa8a`, the rest with `2ca43dd`): their text is in [Done](#done-passed-checks).

The details pane was rearranged (`docs/design.md`, "Macro editor layout"). Run V1 to V4 and V6 to V9 with
**Advanced options** off, then V5 with it on.

### G. Quick menu

**G3. Action camera (question).** Turn on action camera (mouse hidden), press the quick menu key.
Where does it appear, and can you use it? We may need a "centre of the screen" option.

### P. Search box

Every P check passed (`2ca43dd`): their text is in [Done](#done-passed-checks).

Use the `Test` folder from A3 (with `Say` on Ctrl+F1 from F1, and the `Accents` macro).

### T. Saved files: older and newer versions

Every T check passed (`2ca43dd`): their text is in [Done](#done-passed-checks).

Run each check with **Advanced options** off, then once more with it on (T3's Raw text and link
file points only apply with it on). Close the game before each edit of `macros.json`, keep a copy
of the file first, and put it back after the check. Edit with Notepad and keep the JSON valid.

### R. Backups and restore

Open the addon's page in **Nexus > Options**. Keep a UTC clock at hand (search "UTC time" on the
web) to compare the times.

**R7. A linked macro.** With a macro linked to a `.txt` file (session K), edit the file, then
restore a backup from before the edit: the macro shows the file's text, and the file isn't
changed.

### O. Trash bin

Every O check passed (`2ca43dd`): their text is in [Done](#done-passed-checks).

Turn on (if you turned it off) Nexus > Options > Addons > Chat Messages > Library > **Use a trash bin for
deleted folders and macros**, and read its description. Make a scratch folder `Bin test` with a
sub-folder `Sub` and a macro `Junk` (one line) inside `Sub`.

## Priority 3: everyday features

Features many players use, and the Advanced options box with it off (the default).

### Y. The Settings window

Every Y check passed (`2ca43dd`): their text is in [Done](#done-passed-checks).

The addon's settings in a window of its own (new, 2026-11-28), the same as its page in Nexus >
Options. Start with **Advanced options** off.

### Z. Send log

All new (2026-12-02). The **Send log** lists your last 50 sends and what happened to each. Use
the `Test` folder from A3 (`Say` on Ctrl+F1 from F1, `Two`, `Whisper`).

**Z1. Opening it.** In the library's toolbar, **Send log** sits just before the gear; its tooltip
says "Your last sends and what happened to each: sent, or why not." Click it: the **Send log**
window opens in front, with a grey line saying what it lists and that it's kept until the game
closes without what your lines say, **Copy to clipboard**, **Clear**, and (before any send)
"Nothing sent yet." with a grey note about hotkeys pressed while a text box is open. Close it
with its x. Right-click the chat bubble icon: **Send log** is under **Settings** and opens it
too. Move and resize it, close it and open it again: it keeps its place and size. At the biggest
text size its text and buttons fit, and the window grows to match.

**Z2. Sends listed.** With the Send log open, send `Say` with **Send now**, `Two` from the quick
menu, and `Say` with Ctrl+F1. Newest first, each row has:
- the time (your clock, `14:03:22`), the macro's name, **Send now** / **Quick menu** /
  **Hotkey** with `Ctrl+F1` in grey under it, the channels (`Say`; `Two`'s two), and **Sent** in
  green with "Sent 1 line." or "Sent 2 lines.";
- while `Two` is going out, its row says **Sending** in grey, then turns into **Sent**;
- `Whisper` (send it): its channels say "Whisper", without the name;
- the game keeps its input while the window is open: move, turn the camera, use skills.

**Z3. Refused, failed and ignored.**
- Hold Shift and click **Send now** on `Say` (as in D2): a **Refused** row in yellow with the
  "Shift, Ctrl, Alt or Windows key is held down" reason (and the error window, as before);
- send `Two` and press Escape while it's going out (as in D5): its row becomes **Failed** in red,
  with the reason;
- send `Two` from the library and press Ctrl+F1 while it's still going out: a grey **Ignored**
  row for `Say` (Hotkey), "Another macro was still sending.";
- press Ctrl+F1 three times quickly: one **Sent** row, then one **Ignored x2** row ("Pressed again
  within a second of its last send."), not two rows;
- *(advanced option)* with **Cooldown:** 10 on `Say` (F9), press Ctrl+F1 twice: **Sent**, then
  **Ignored** "Its cooldown wasn't over yet."; set it back to 0;
- open chat and press Ctrl+F1 while typing: nothing is sent and nothing is listed (the hotkey
  went to the chat box).

**Z4. Copy, clear and privacy.** Click **Copy to clipboard** ("Copied." shows) and paste into
Notepad: one line per row, newest first, like `14:03:22  Sent  "Say" (Hotkey Ctrl+F1, Say): Sent 1
line.`; the text of your lines (`test 1`...) and the whisper's name appear nowhere. Click
**Clear**: "Nothing sent yet." again. Fill it again, then restart the game (or reload the addon in
Nexus): it's empty. In the addon folder, no new file holds the log.

**Z5. From a failed send.** *(Advanced options off)* **Send now** on a macro linked to a text file
(session K): a **Refused** row with the "advanced option" reason. Then do N5's failed send: the
error window's **Send log** opens the window in front of the library (or brings it forward if
it's open behind), and the error window stays in front of it until you click **OK**.

**Z6. Many sends.** Send macros (or press a hotkey) until the log has more than 50 rows' worth:
it shows 50, the oldest dropped, and the window scrolls with the column titles staying at the
top. With 50 rows shown, the game doesn't stutter while the window is open (watch the frame rate,
or use the frame recorder, session X).

### H. Filters (where a macro is active)

**H1. Game modes.** On `Emote`, open **Where it's active**: by default it's everywhere. Untick
PvE. In the open world: `Emote` is dimmed in the library, missing from the quick menu, and its
mouse hotkey does nothing; **Send now** still sends it. Unticking the last game mode is refused (error window).

**H2. Maps.** **Add this map** adds the map you're on, shown by name (and `maps.json` appears in
the addon folder). The macro is then active only on this map: check on another map, then remove it
with its **x**. While the current map is in the list, **Add this map** is greyed out, and
**Add id** with the same number opens the error window: it's already in the list.

**H3. Same hotkey, different modes.** Give `Say` a WvW-only filter and `Two` a PvE-only filter, both
with the same hotkey: no warning in the editor, and the hotkey sends the right one in each mode.
Make both PvE: now the editor warns, and pressing it in PvE shows the "set on 2 macros" alert.
Clear the filters and `Two`'s hotkey afterwards.

**H4. What mode is this map? (question)** The editor's "Active here (mode, map name (id))" line
shows the mode it thinks you're in. Visit as many of these as you can and note the mode and map number for
each: Heart of the Mists, Edge of the Mists, Armistice Bastion, a WvW borderland, a fractal, a
raid, a strike mission, your home instance, a guild hall, a story instance, a PvP match. Note
any that land in the wrong mode. On a map where no macro is active, the quick menu says "No macros
for this map."

**H5. Finding a map.** On `Emote`'s **Where it's active**, type `lions` in **Find a map by name or
id**: "Lion's Arch - ..." is listed with its region and id; click it and it's added. Type `15`:
Queensdale is found by its id. A map already in the list is greyed out. Type `zzzz`: nothing
listed, no error. Remove the maps afterwards.

**H6. Maps you've been to.** Visit two or three maps, then open **Maps you've been to**: they're
listed newest first, marked "(been there)" in the search results too. Picking one adds it.
Restart the game: the list is still there.

**H7. A map the API doesn't list.** **Add id** `99999`: it's shown in yellow with **(!)**, and
hovering it says the GW2 API doesn't list that map. Remove it.

**H8. The map list on the options page.** *(advanced option: Refresh map list)* On the addon's page in **Nexus > Options**: "Map list:
N maps, from (date)." Click **Refresh map list**: it says it's loading, then shows the new date,
and the game doesn't stutter. Disconnect from the internet and click it again: the old count stays
and a yellow line says the refresh failed and why. Reconnect.

**H9. Filters on folders.** **New folder** `Roam`: the name box has **Active in:** PvE, WvW,
PvP, all ticked; try to untick all three: the last one stays. Untick PvE and PvP and create it:
the tree shows `Roam  [WvW]`. In PvE it's dimmed, with everything in it. Move `Say` into it:
`Say` is dimmed in PvE, its hotkey does nothing there and it's gone from the quick menu, and its
editor says "Also limited by the folders above it: Roam (WvW)". Go to WvW (or Armistice
Bastion): all of it is active, not dimmed, and the hotkey sends. In `Say`'s filter, tick only
PvE: the editor warns it can't be active anywhere. Put it back to all modes.

**H10. Folder maps, sub-folders and sharing.** Select `Roam`, open **Where it's active** in its
details, and **Add this map**: the tag becomes `[WvW, 1 map]`. Make a sub-folder inside it with
the map of a different WvW borderland: the sub-folder and everything in it are never active
(its details warn), and it's dimmed everywhere. Remove that map again. Rename `Roam`: the name box
shows WvW ticked; tick PvE too and rename: the tag says `[PvE, WvW, 1 map]`. Give `Say` (in
`Roam`) and a macro outside it the same hotkey, the outside one PvE only, and untick PvE on
`Roam` again: no clash warning (they can never be active together). Export `Roam` and import
it as a copy (**Keep both**): the copy has the same tag. Restart the game: the folder filters are
still there. Move `Say` back out of `Roam` and delete the test folders.

### I. Placeholders

Use `Fill` from A3 and change its line for each check.

**I6. Offline.** Close the game, delete `maps.json`, disconnect from the internet, start the game
(Nexus may complain about updates; that's fine) and enter a map. `{map}` fails, the error window says the API
"couldn't be reached", and nothing is sent. The game doesn't stutter while it tries. Reconnect.

### J. Import and export

**J9. Crafted files.** Five files made to slow the game down; none should. Run these in
PowerShell in the addon folder:
- 5000 broken entries:
  `'{"format":1,"root":{"children":[' + ((1..5000 | % { '1' }) -join ',') + ']}}' | Set-Content -Encoding ascii imports\broken.json`.
  Open it in the Import window: it lists 200 warnings, then "...and 4800 more problem(s) like
  these.", and says there's nothing to import. The game doesn't slow down while the window is
  open. Close it.
- A line full of `{`: `'/s ' + ('{' * 200000) | Set-Content -Encoding ascii imports\braces.txt`.
  Open it in the Import window and leave the preview up for a few seconds: no stutter. Import it,
  select the macro so the editor shows it: still no stutter. **Send now**: refused at once as
  too long. Delete the macro.
- A line with a huge run of spaces *(new, 2026-12-09: SEC-040)*:
  `'/s x' + (' ' * 200000) + 'y' | Set-Content -Encoding ascii imports\spaces.txt`. Import it and
  select the macro: no stutter while the editor shows it, and **Split into two lines** is offered.
  Delete the macro.
- A macro with 100,000 lines (SEC-034):
  `'{"format":1,"root":{"children":[{"type":"macro","name":"Long","lines":[' + ((1..100000 | % { '{"channel":"say","message":"x"}' }) -join ',') + ']}]}}' | Set-Content -Encoding ascii imports\long.json`.
  Open it in the Import window: a warning says `"Long" has more than 50 lines. Only the first 50
  were kept.` Import it and select `Long`: the editor shows 50 lines and the game doesn't
  stutter. Delete the macro.
- A whisper with a 1,000,000-character recipient (SEC-035):
  `'{"format":1,"root":{"children":[{"type":"macro","name":"Far","lines":[{"channel":"whisper","whisper_to":"Bob' + ('x' * 1000000) + '","message":"hi"}]}]}}' | Set-Content -Encoding ascii imports\far.json`.
  Open it in the Import window: a warning says `"Far": a whisper recipient was longer than 29
  characters and was shortened.` Import it and select `Far`: the recipient is `Bob` and 26 `x`.
  Type one more letter in **Recipient**: a red note says it's longer than 29 characters, and
  **Send now** is refused without opening chat. Delete the macro.

Delete `broken.json`, `braces.txt`, `spaces.txt`, `long.json` and `far.json` afterwards.

**J12. From Blish HUD.** *(re-test, 2026-12-09: the import was rewritten for SEC-041, SEC-043 and SEC-044 (each line is read once, at most 16 MB of line text in all, repeated titles numbered a faster way); a real Chat Shorts file should import exactly as before)* You need Blish HUD's Chat Shorts module with a few macros (or a copy of
its `macros.db`). Close Blish HUD. With **Advanced options** off, open **Import...**: step 1
shows **Macros** and **From Blish HUD** (no **A whole library**). Choose **From Blish HUD** (no
**Paste from clipboard**), click **Load from Blish HUD**:
- step 2 asks for the new folder's name, filled in as `Imported`;
- the preview has one new folder, `Imported`, with every Chat Shorts macro in it, A to Z (make the
  window as short as it goes: the list stays at least eight rows tall and the window scrolls);
  untick one macro and import: it's left out; select
  one after importing and compare it with Chat Shorts: the same lines, channels (Guild 1-6,
  Squad, Map...), whisper names, squad broadcast, and where it's active;
- no hotkeys come along (turn **Advanced options** on and tick **Keep hotkeys**: a macro that had
  one in Chat Shorts shows it, e.g. `Name  [Ctrl+F1]`);
- with Blish HUD running (or a non-empty `macros-log.db` next to the file), a warning says the
  newest changes may be missing.
Click **Import selected**, then send one imported macro: it arrives as it did from Chat Shorts.
**Undo import**. Rename `Documents\Guild Wars 2\addons\blishhud\chat_shorts` for a moment and
click **Load from Blish HUD**: the error window names the path it looked in. Put a copy of
`macros.db` in `imports\`: it's listed (a `macros-log.db` isn't) and loads when clicked. Rename
the folder back. Keys and Tab still work in the game afterwards. Two macros with the same
title in Chat Shorts come in as `Title` and `Title (2)`.

### U. Duplicate, notes, and the map list after a game update

Run U1, U2 and U4 to U6 with **Advanced options** off, then once more with it on. U4 to U6
(moving items) run after U2, before U3 (which waits for a game update).

**U1. Duplicate.** Give `Say` a hotkey, tick **Favourite**, and add a game mode filter (untick
PvP). Right-click `Say` > **Duplicate** (hover first: the tooltip says what isn't copied):
- `Say (2)` appears right below `Say`, selected, with the same line and filter;
- it has no hotkey, **Favourite** is off, and with Advanced options on it isn't linked to a
  file even if `Say` is; `Say` keeps its hotkey and favourite;
- duplicate `Say (2)`: the new one is `Say (3)`; duplicate `Say` again: `Say (4)`, right below
  `Say`;
- a folder's right-click menu has no **Duplicate**;
- close the game and start it again: the copies are still there; delete them.

**U2. Notes.** Select `Two`. Open the **Note: none** section: a grey line says what it's for
(never typed into chat), with a box about 3 lines tall under it:
- type `Before each boss`, Enter, `Needs commander tag`; select another macro and come back:
  the note is still there; spaces you type at the end stay while you're typing;
- open the quick menu and hover `Two`: the note is in grey above the lines, with a line between
  them;
- search `commander`: `Two` shows with "(found in its note)"; search `test map`: "(found in its
  lines)";
- **Send now**: only the lines are sent, never the note;
- paste over 1000 letters into the box: a yellow warning says the rest isn't kept; click
  elsewhere: the note is cut;
- export `Two` (as .json), delete it, import the file: the note came back; close the game:
  `macros.json` has `"note"` for `Two` and none for macros without one.
- Fold the section: its header shows "Note: Before each boss..." (the first line, cut, with
  "...").
- With a big text size (Text size, the largest): the box and the warning fit the pane.

**U4. Move up and down out of a folder.** *(new, 2026-11-30)* In `Test`, make a folder `Sub`
with two macros `S1` and `S2`. Right-click `S1` (first in `Sub`) and hover **Move up**: the
tooltip says it moves out of the folder. Click it: `S1` is now in `Test`, just above `Sub`.
**Move up** again: `S1` is at the top level, just above `Test`. Hover a top-level item that's
first: **Move up** is greyed out. Do the same downwards with `S2` (last in `Sub`): just below
`Sub`, then below `Test`; on the last top-level item **Move down** is greyed out. Make a
macro `Say` at the top level and another `Say` in `Sub`, first: **Move up** twice: the second
click shows an error that the name is taken, and nothing moves. Search something: **Move up**
and **Move down** are greyed out. Tidy up afterwards (Move to... does it quickly).

**U5. The empty space's menu.** *(new, 2026-11-30)* Select a macro inside a folder, then
right-click the empty space under the tree: a menu with **New folder at the top level**, **New
macro at the top level**, **Expand all**, **Collapse all**, **Sort A-Z**. Both **New** items
make the item at the top level (not in the selected folder). **Collapse all** and **Expand
all** do what the toolbar's buttons do; **Sort A-Z** sorts every folder (hover: the tooltip).
Right-clicking an item still opens the item's menu; dragging onto the empty space still moves
to the top level.

**U6. Move to...** *(new, 2026-11-30)* Right-click `S1` > **Move to...**: a window **Move to...**
(its text names `S1`) with **Top level** and every folder, indented; the folder it's in is greyed out (hover:
"It's in this folder now."; for a top-level item, **Top level** says "It's at the top level
now."). Pick `Sub` and click **Move**: `S1` is at the end of `Sub`, which
opens, and `S1` is selected. Again with a double-click on a folder: it moves at once. Then:
- right-click the `Test` folder > **Move to...**: `Test` itself and the folders inside it are
  greyed out with the reason; a folder 6 levels deep is greyed out for a folder with
  subfolders ("more than 6 levels"); a folder holding a macro of the same name is greyed out;
- type part of a folder's name in the window's search box: a flat list of matching folders
  with their paths; type nonsense: "No folder has that in its name.", **Top level** stays;
- with nothing picked, **Move** is faint and does nothing (hover: "Pick a folder in the list
  first."); **Cancel** and the window's x close it, nothing moves;
- open it, then delete `S1` (to the trash bin): the window closes by itself;
- open it, close the library window, click **Move**: it moves (open the library to see);
- with a search typed in the library, **Move to...** still works;
- at the biggest text size: the window and its rows fit; with Advanced options on: the same.

**U3. The map list after a game update** (only on a patch day, or skip). Before the update, note
the map list's time on the options page. After the game updates and you're in a map for a
minute or two: the Nexus log (Advanced options on: **Nexus > Log**, filter "Chat Messages") says
"Map list: the game was updated (build ...)", and within a couple of minutes the options page
shows a new time. In `maps.json`, `"build"` and `"listed_build"` are the new build. A day later
the time changes once more. On a first start with no `maps.json`, the list is fetched only once.

### N. The error window

Every N check passed (`2ca43dd`): their text is in [Done](#done-passed-checks).

These look at the error window itself. The other sessions have already opened it many times:
note anything odd you saw there too.

### K. Text file links

Have Notepad ready. "Within a second" means after you save, not after you switch back. Text file
links are an advanced option: **Advanced options** must be ticked (see "Before you start").

**K1. New file.** On `Two`, open **Advanced** at the bottom; under **Text file link: none**, type `test.txt`, click **Link**:
`<GW2>\addons\GW2_Chat_Messages\links\test.txt` appears with `Two`'s lines, and the status says the
file was created.

**K2. Both ways.** **Open file**, add `/s from notepad` and save: within a second `Two` shows it
(Lines and Raw text). Edit `Two` in the addon: within a second the file changes (Notepad asks to
reload when you switch to it). Keep Notepad open on the file while you type in the addon's
message box: no stutter, nothing lost, hotkeys still work.

**K3. Existing file and duplicates.** Make `links\other.txt` with one line, link `Say` to it:
`Say` now has that line. Link `Emote` to `TEST.txt`: refused, the error window says it's "already linked".

**K4. Gone and back.** Delete `test.txt`: the editor says the file isn't there. Edit `Two`: the
file is **not** recreated. Click **Recreate the file**: it's back with `Two`'s lines.

**K5. Edited while closed.** Close the game, edit `test.txt`, start the game: `Two` has the new
lines. **Unlink**: the macro and the file both stay; editing either no longer changes the other.

**K6. A file that isn't UTF-8.** Make `links\ansi.txt` in Notepad with `/s Käse`, saved with
Encoding **ANSI**. Make a new macro `Ansi` in `Test` and link it to `ansi.txt`: it shows `�` (or
`?`) for `ä`, and the library still saves (no "couldn't be saved" message). Wait a few seconds
without editing: the file isn't rewritten (Notepad doesn't ask to reload). Edit `Ansi` in the
addon: the file is rewritten as UTF-8, with `�` for the `ä`. Delete `Ansi`.

**K7. Several links.** Link five macros to five files (`k1.txt` to `k5.txt`). Edit all five
files in Notepad and save them one after another: within about 2 seconds every macro shows its
file's text. Edit the five macros in the addon: every file changes within about 2 seconds. Unlink
one and delete another macro: no error, and the other three still follow their files.

### S. Advanced options

The checkbox at the bottom of the options page's **General** tab. Have K's `test.txt` linked to
`Two`, and `Say` with Ctrl+F1 and a **Cooldown:** of `10`.

**S1. Linked macros with the box off.** Give `Two` a hotkey (e.g. Ctrl+F7) and give `Emote` the
same one. Untick **Advanced options**:
- the options page shows two yellow lines: 1 macro linked to a text file, 1 macro with a cooldown;
- no macro's editor has the **Advanced** section any more (no text file link, cooldown or Raw text);
- `Two` is dimmed in the library, with "(advanced option)" in grey after its name (new,
  2026-11-30); hovering it says why it can't be sent; its editor shows the yellow note that it's linked to a text
  file and can't be sent, and **Send now** is faded. Click it: the error window explains, nothing
  is sent;
- `Two`'s **Hotkey and favourite** header still shows Ctrl+F7, and `Emote`'s says "(the hotkey is
  shared)" in yellow, even when folded;
- press Ctrl+F7 with the library closed: nothing is sent, and the alert says Ctrl+F7 is set on 2
  macros (`Two` still counts, as the warning says). Clear `Emote`'s hotkey and press Ctrl+F7
  again: nothing is sent, and a Nexus alert says `Two` is linked to a text file. Press it a few
  more times quickly: no new alert for 5 seconds;
- in the quick menu `Two` is faded, reads `Two (advanced option)` and can't be clicked; hovering it says why. Search for `Two`
  in the quick menu and press Enter: nothing is sent, and the menu stays open;
- edit `test.txt` in Notepad and save: `Two` doesn't change. Edit `Two` in the addon: the file
  doesn't change.

**S2. The other features with the box off.** Still unticked:
- `Say`'s editor has no **Cooldown:** row, only a grey "Cooldown: 10 s, ignored while advanced
  options are off." under the header. Press Ctrl+F1, wait 2 seconds, press it again: sent both times (only the
  1-second guard applies);
- no macro's editor has the **Edit the lines as: Lines / Raw text** choice (it's in Advanced): just
  the lines under **Lines (n)** and **Placeholders (?)**. If Raw text was showing before you
  unticked the box, the editor is back on Lines;
- **Import...**: **Macros** and **From Blish HUD** only (no **A whole library**), and no **Keep hotkeys**
  box. Import an export of `Say`: it comes without its hotkey;
- the options page has no **Refresh map list** button (the map list line is still there). The
  Language section still has **Use language files from the localization folder** (it has its own
  box now, not this one): ticked, its buttons show, and a file in the folder is listed;
- in a filter's map search with no map list loaded, the hint says "Try again later" instead of
  pointing at Refresh map list (only if you can make the list empty, e.g. offline on a first
  run: skip otherwise).

**S3. Back on.** Tick **Advanced options** again:
- within a second `Two` has the lines you saved in Notepad in S1 (the file wins, as when both
  change), the **Advanced** section is back at the bottom with its text file link, and Ctrl+F7
  sends it;
- `Say`'s **Cooldown:** row (in Advanced) shows `10` again, the grey line under the header is
  gone, and the hotkey waits 10 seconds;
- Raw text, A whole library, Keep hotkeys and Refresh map list are back; the language box and
  its buttons are as they were (this box doesn't change them);
- click **[?]** next to the box: the browser opens the wiki's **Advanced options** page.

**S4. Off by default.** Close the game. In `<GW2>\addons\GW2_Chat_Messages\settings.json`,
delete the `"advanced_options"` entry (keep the JSON valid). Start the game: **Advanced options**
is unticked, even though `Two` is linked (a new install, or a settings file without it, starts
with it off). Tick it again if you have more checks to do.

## Priority 4: looks, languages and rare cases

Text size and the languages. Rare cases inside other sessions (U3 on a patch day, the **(question)** checks) can be skipped when time is short.

### M. Text size

**M1. The choices.** On a first run (no `"text_size"` in `settings.json`; rename the addon folder
as in W1, or delete that line with the game closed), the library starts with **Nexus font** shown
in the **Text size** dropdown (the gear at the end of the library's toolbar > Look and language tab; it
left the toolbar on 2026-11-30), the same size as Nexus' own
text (about 20 px), not **Default** (new, 2026-11-29). On a small screen (or a small game
window), the library, Settings and Import windows open no bigger than the screen, with their
bottom edge and resize corner on screen. Open the dropdown. Note
every entry and its size (question: which fonts and sizes does your Nexus offer?). Pick the
biggest: within a frame the library's text, buttons, title bar and window all get bigger, and the
window stays on screen. Pick the smallest, then the biggest again: the window shrinks and grows
back to about the same size.

**M2. Everything follows.** At the biggest size, check: the tree, the macro editor (the header and its **...** menu, lines,
Where it's active, Hotkey and favourite, Note, and Advanced with Raw text and the text file link), the Rename and Delete pop-ups, the Import window, the
quick menu pop-up, the Quick Access right-click menu, the welcome window and What's new (session
W), the Settings window (session Y), the Send log window (session Z; new 2026-12-02), and tooltips (hover a macro in the quick menu, the Placeholders (?) label). All use the big text. Nexus' own options page doesn't.

**M3. Nothing cut off.** At the biggest size, make the library window narrow:
- toolbar buttons that don't fit move to a second row (fewer now: four groups, 2026-11-30);
- status messages, long hints and the error window's text wrap instead of running off the edge;
- a macro with 6+ maps in its filter shows the map buttons over several rows;
- a long macro name deep in the tree can be reached with the tree's sideways scrollbar;
- with **Advanced options** on, select `Two channels` and open its Hotkey and Note sections,
  then slowly make the library window taller and shorter: when the scrollbar of the macro
  editor comes or goes, the pane stays still (it jiggled every frame, 2026-11-30), and
  **Placeholders (?)** stays on one line.
Report anything that's still cut off, with a screenshot.

**M4. Saved.** Restart the game: the same size is used. `settings.json` in the addon folder has
`"text_size"`. Pick **Default** and restart: it stays on **Default** (a saved choice isn't
replaced by the start size). Change the size from the addon's page in Nexus options: the library follows.

**M5. Font reload.** Change Nexus' own font or UI settings (if it has any) while the library is
open: no crash, and the library keeps working (it may show the default size for a moment).

### Q. Languages

Languages are on the addon's page in **Nexus > Options** (the **Look and language** tab), under **Text size**. The German, French
and Spanish texts were made by AI: if you speak one of them, note any text that reads oddly.

**Q1. Following Nexus.** The **Language** dropdown shows **Follow Nexus (English (US))**. In
Nexus' own options, switch Nexus to Deutsch: within a second or two the addon's windows (library,
quick menu, this page) switch to German, and the dropdown shows **Nexus folgen (Deutsch)**. Switch
Nexus back to English: the addon follows. Set Nexus to a language the addon doesn't have (e.g.
Italiano): the addon stays in English, the dropdown shows **Follow Nexus (it)**, and a line under it says there's no translation yet. Set Nexus back.

**Q2. Picking a language.** Pick **Français**: everything switches to French at once, while
Nexus stays in English. Restart the game: still French. Pick **Follow Nexus** again afterwards.

**Q3. German in the windows.** With German on, open the library, the macro editor, the Import
window, the trash bin's pop-ups, the error window (e.g. a duplicate name), the tour (options
page, **Take the tour**) and the Send log (new 2026-12-02: its column titles, results and
reasons, after a send or two). With the channel names on (Y9), the tree shows German channel
names, and a whisper as `[F: Name]`. Note anything cut
off, overlapping or running out of a window, at the default and the biggest text size.

**Q4. Accented letters.** In French and German, letters like é, è, à, ç, ö, ü and ß show
correctly (no `?` boxes) in the library, the menus and the tooltips.

**Q5. Names in Nexus.** With Nexus set to Deutsch, **Nexus > Options > Keybinds** shows the
addon's two keybinds in German, and hovering the chat bubble icon shows a German tooltip.

**Q6. A file of your own.** Run it with **Advanced options** off (it no longer matters). Under the
Language dropdown, **Use language files from the localization folder** is unticked (the default),
with a grey line saying what it's for, and there's no **Open localization folder** or **Reload
language files**. Tick it: the two buttons and the text about adding a language appear. Click
**Open localization folder**: Explorer opens
`<GW2>\addons\GW2_Chat_Messages\localization\`. Copy `localization\template.json` from the
repository into it as `nl.json`, set `"Identifier": "nl"`, `"DisplayName": "Nederlands"`, and
translate one text, e.g. `"Open macro library": "Macrobibliotheek openen"`. Click **Reload
language files**: **Nederlands (0%) - file from your localization folder** is in the list. Pick
it: that one text is in Dutch, the rest in English.

**Q7. A bad file.** In `nl.json`, change a text with a `%s` so the `%s` is missing (e.g. `"Sent
%s from the quick menu": "Verzonden"`), then click **Reload language files**: the error window
says one text was left out, and that text shows in English. Then break the file (delete the last
`}`) and reload: the error window says the file wasn't loaded and why, and the dropdown falls
back. Put the last `}` back and reload, for Q9.

**Q8. Messages and key names.** With German on, the hotkey row and the tree show key names in
German: **Ctrl+Mouse 4** shows as `Ctrl+Maus 4` and Page Up as `Bild auf` (Ctrl, Alt and Shift
keep their names). Make a duplicate name, send a macro with the Chat key cleared, and import a
damaged file: each error window message is in German. Searching the library for `maus 4` and for
`mouse 4` both find the macro with that hotkey. `macros.json` still stores the hotkey in English.

**Q9. Files from other versions, and the opt-in (new 2026-11-26).** With Q6's `nl.json` (fixed
again) and **Nederlands** picked:
- in `nl.json`, change `"Format": 1` to `"Format": 2`, add `"Plurals": {"one": 1},` on the next
  line, and add a text this version doesn't have under `Texts` (`"A text from a newer version":
  "Nieuw",`). Click **Reload language files**: no error window; Nederlands is still picked, Q6's
  text is still in Dutch, and a yellow line under the box says `nl.json` was made for a newer
  version. Put `"Format": 1` back, take the two additions out again and reload: the yellow line
  is gone;
- change the English side of Q6's text (`"Open the macro library": "Macrobibliotheek openen"`) and
  reload: no error window, and that text is back in English (as for a text reworded in an update);
- untick **Use language files from the localization folder**: the buttons go, Nederlands isn't in
  the list any more, the addon is in English and the dropdown shows "nl (a language file: turn on
  language files below)". Restart the game: still unticked, still English. Tick it again:
  Nederlands is back and shown again. In `settings.json`, `"own_language_files"` is `true`;
- tick **Advanced options**, then untick it: the language box and Nederlands don't change.
Delete `nl.json`, reload, and untick the box afterwards.

### AA. Folder colours and Pie UI's colours

New, 2026-12-04. Start with **Advanced options** off; AA1 runs again with it on at the end. For
AA2, Pie UI isn't installed (or is turned off in Nexus' addon list); AA3 and AA4 need it.

**AA1. A folder's colour.** Select the `Test` folder. Under **Favourite** there's a **Colour:**
row: a pale yellow **Default** square with a frame around it, then eight squares (hover each: Red,
Orange, Yellow, Green, Teal, Blue, Purple, Pink). Click **Blue**: the frame moves to it and the
folder's name in the tree turns blue at once; the macros inside keep their channel colours, and a
folder inside `Test` (make one if there's none) keeps the default colour. Give a second folder
**Red**. Check the colours in: the quick menu (both folders), the quick menu's favourites (mark
`Test` as a favourite, then untick it), **Move to...** on a macro (both folders in colour),
**Export some...**, and importing that export (the preview and the imported folder: blue). Set a filter on the red folder that's off here: its name is dimmed red. At the
biggest **Text size**, make the library narrow: the squares wrap onto a second row, nothing is cut
off. Restart the game: both colours are kept (`macros.json` has `"colour": "blue"` on `Test`).
Click **Default** on the red folder: it's pale yellow again and its `"colour"` is gone from
`macros.json`. Tick **Advanced options** and check the row again: the same.

**AA2. Without Pie UI.** Settings window (gear), **Look and language** tab: after *Text size*
there's a *Colours* section with **Use Pie UI's colours in this addon's windows** (unticked) and a
**(?)** (hover it: what it does, and that Nexus' page isn't changed), and a grey line "Pie UI isn't
loaded, so this addon's windows keep Nexus' look." Tick it: nothing in our windows changes,
`settings.json` has `"pie_ui_theme": true`, and the addon's page in Nexus > Options shows it
ticked too. Untick it.

**AA3. With Pie UI.** Install Pie UI and pick a theme in it (a colourful one shows it best).
Restart the game. The grey "isn't loaded" line is gone. Tick the box: the library, the quick menu,
the Settings window, the send log, Import, Export and the error window (as in N1) take Pie UI's
colours (backgrounds, buttons, title bars, frames). The addon's page in Nexus > Options, Nexus'
own windows, the Quick Access right-click menu and other addons don't change. Channel colours,
folder colours (AA1), the yellow and red notes and the tour's yellow outline stay as they were
and are still easy to read. Change the theme in Pie UI (try **Nyan Cat** too): our windows follow
within a frame or two. Untick the box: back to Nexus' look at once. Tick it and restart: it's
still on, and the colours come back by themselves.

**AA4. Load order** (question). With the box ticked, in Nexus' addon list unload Pie UI, then load
it again while the game runs: do our windows get its colours back? While it's unloaded, do they
keep its last colours (expected: yes, until you untick the box or restart)? Then load our addon
after Pie UI (unload and load Chat Messages): the colours are there. Note anything in the Nexus
log mentioning Pie UI or `Chat Messages`.

### AC. Settings tabs and tooltips

New, 2026-12-04. Start with **Advanced options** off; AC1 runs again with it on at the end. AC3
changes the game's **Interface Size** and mouse contrast (Options > General): note yours first
and set them back at the end.

**AC1. Framed tabs.** Open the Settings window (gear). The five tabs at the top (General, Look and
language, Library, Backups, Restore) are boxes with a thin border and rounded top corners, with
a bit of space inside; the selected one is filled in a stronger colour and joins a thicker line
running under the whole bar, so it's plain they're tabs. Hover an unselected tab: it lights up.
Click each tab: the fill and the join follow. The same in the addon's page in Nexus > Options.
At the biggest **Text size**, make the Settings window narrow: the tabs scroll with arrows, the
line still runs under them, nothing is cut off. With Pie UI's colours on (session AA, if you
have Pie UI): the tabs take the theme's colours and are still easy to tell apart. Tick
**Advanced options** and check again: the same.

**AC2. Version and links at the bottom.** In the Settings window and in Nexus' page, the top
starts with the tabs (Nexus' page keeps its grey "also under the gear" line above them). At the
bottom of every tab, under a line: the version, "Build ...", **Chat Messages on GitHub**,
**ArenaNet's macro policy** and "This addon only sends chat messages you start yourself...".
Both links still open their pages (as in A1). On a long tab (General), scroll down to see them.

**AC3. Tooltips clear of the cursor.** Set **Interface Size** to **Larger** and mouse contrast
to **Low**. In the Settings window, **Look and language** tab, hover the **(?)** after **Use Pie
UI's colours in this addon's windows**: the tooltip opens beside or below the cursor, and none
of its text is under it. Do the same with mouse contrast on **High**, then off, and at
**Small** interface size (the gap gets smaller, but nothing is covered). Also try: a (?) in the
General tab, a toolbar button's tooltip in the library, a macro in the quick menu, and a (?) in
Nexus' page. Move the Settings window to the screen's right edge and bottom edge and hover a
(?): the tooltip flips to the left or above, still clear of the cursor. Nexus' own tooltips and
other addons' don't change. Set the interface size and contrast back.

**AC4. Restore tab columns.** *(new, 2026-12-04)* Needs at least one backup and one safety copy
(session R, or **Back up now**). At the biggest **Text size**, open the **Restore** tab and make
the Settings window narrow, then slowly wider. The last column is just as wide as the
**Restore...** button. Widening the window first widens **Type**, until "Safety copy" fits on
one line; only then does blank space grow after the button. Making it narrow again shrinks the
blank space first, then **Type** (it wraps between words while there's room for a word). The
columns never flicker while you hold the window still. Try the smallest Text size, German,
French and Spanish (session Q), and **Advanced options** on: the same.

## Report template

```
Build: (stamp from the log)   Nexus version: (Nexus version)   System: (system)   Nexus and addon language: (languages)   Game language:
W4
G3 (where did it appear?):
R7
Z1  Z2  Z3  Z4 (pasted log lines):  Z5  Z6
H1  H2  H3  H4 (map: mode, map id):  H5  H6  H7  H8  H9  H10
I6
J9  J12
U1  U2  U4 (did the name clash show an error?):  U5  U6  U3
K1  K2  K3  K4  K5  K6  K7
S1  S2  S3  S4
M1 (entries and sizes):  M2  M3  M4  M5
Q1  Q2  Q3 (anything cut off?):  Q4  Q5  Q6  Q7  Q8  Q9   Translations that read oddly:
AA1  AA2  AA3 (theme names tried; anything hard to read?):  AA4 (colours back after a reload?):
AC1  AC2  AC3 (any tooltip text under the cursor? which size and contrast?):  AC4
Nexus log warnings:
```

## Done (passed checks)

Checks that passed, or that failed and then passed their re-check after the fix. Nothing here
needs running again. If a later change affects one, it moves back up into its session and the
Progress table.

| Check | Result | Build | Notes |
|---|---|---|---|
| A1 | Passed | `fe94522` | Loading, the version and stamp, the icon, the options page and its links, the imports/exports folders. |
| A1b | Passed | `fe94522` | The examples on a first run, Add the example macros, Replace, and the trash bin. |
| A2 | Passed after a fix | `95b3a16` | Building the tree: folders 6 deep, name clashes, rename, move, sort, drag, delete. Dragging by the grab handles failed with `fe94522` (fixed in PR #140). |
| A3 | Passed | `95b3a16` | The test macros in `Test`. |
| A4 | Passed | `95b3a16` | The line editor: raw text, the counter (yellow and red are easy to see), 50 lines at most. |
| A5 | Passed | `95b3a16` | Saving: the tree, lines, expanded folders and selection after a restart; `macros.json.bak`. |
| A6 | Passed | `95b3a16` | A broken `macros.json`: restored from the backup, the error shown, the unreadable file kept. |
| B1 | Passed | `95b3a16` | Send now types `test 1` in Say and chat closes. |
| B2 | Passed | `c474e28` | Two lines in order and channels, an emote, a 196-character line; accents, – , “ ” and € typed as code page bytes (re-tested after SEC-045). |
| B3 | Passed | `95b3a16` | Right-click > Send now. |
| B3b | Passed | `95b3a16` | Preview: each line's channel and text, placeholders filled in, the too-long error. |
| B6 | Passed | `c474e28` | Characters the code page lacks (★ ♥ č): red line naming them (Advanced options off and on), Preview and Send now refused, chat never opened; `x!Hop` sent once they were taken out. |
| B4 | Passed after a fix | `757aa8a` | Leftover chat text is cleared before typing (failed with `95b3a16`: `leftover/s test 1` was sent; fixed in PR #142). |
| B5 | Passed | `95b3a16` | 4-5 lines to different channels, sent a few times: all arrive in order. |
| C1 | Passed after a fix | PR #83 (`7a24eb6`) | Failed with the PR #81 build (the message after Tab was lost); fixed in PR #82 with pauses after `/w ` and Tab. Whispers send properly (ping 65-68 ms). |
| C2 | Answered | PR #81 | The game needs Tab for whispers: a space or a pasted `/w Name message` doesn't move to the message box. |
| C3 | Passed | PR #83 (`7a24eb6`) | The error window stays in front of the library. |
| D1 | Passed | PR #83 (`7a24eb6`) | Refused with the error, shown in front of the library. |
| D2 | Passed | `757aa8a` | A held modifier: refused. |
| D3 | Passed | `757aa8a` | Chat key not set: refused. |
| D4 | Passed | `757aa8a` | Busy: the second click is ignored. |
| D5 | Passed | `757aa8a` | Interrupting with Escape. |
| D6 | Passed | `757aa8a` | Not in game: refused. |
| F2 | Passed | `bd31bfc` | Mouse hotkeys need Ctrl, Alt or Shift; left and right buttons refused. |
| F3 | Passed | `bd31bfc` | Using a hotkey (tested with Ctrl+Shift+F1): sent once when held or pressed twice; Ctrl+Mouse 4 while moving the camera. |
| F4 | Passed | `bd31bfc` | Not while typing in chat or a text box. |
| F5 | Passed | `bd31bfc` | A shared hotkey and a missing Chat key: nothing sent, explained. |
| F6 | Passed | `bd31bfc` | Hotkeys kept after a reload. |
| F7 | Passed | `bd31bfc` | An old plain Mouse 4 hotkey: shown in red, never fires. |
| F8 | Passed | `bd31bfc` | GW2's default keys noted under the hotkey. |
| F9 | Passed | `bd31bfc` | The hotkey cooldown and the 1-second guard. |
| F1 | Passed after a re-test | `dd81092` | Setting a hotkey, with Ctrl+Shift+F1 (Ctrl+F1 is another program's Windows shortcut on the tester's PC); the missed-key error. |
| F10 | Passed | `dd81092` | Another program's Windows shortcut: the Set... hint, the red line, Check my setup. |
| F11 | Passed | `dd81092` | The "Your game keys" steps pop-up on the first Set... |
| F12 | Passed | `dd81092` | The Game keys section: where the keys come from, Read them again, Open the folder. |
| F13 | Passed | `dd81092` | A game key: the clash pop-up, Pick another key, Use it anyway, the yellow line. |
| F14 | Passed | `dd81092` | A Nexus keybind on the key: the error and the red line. |
| F15 | Passed | `dd81092` | Check my setup: hotkey clashes and the game keys line. |
| AB1 | Passed | `dd81092` | The setting: off by default, the delay 2 to 10 s, kept after a reload. |
| AB2 | Passed | `dd81092` | Off: still refused, your chat text untouched. |
| AB3 | Passed | `dd81092` | Held while chat is open, then sent after the delay; your own text sent as typed. |
| AB4 | Passed | `dd81092` | The delay starts over when chat opens again or the game loses focus. |
| AB5 | Passed | `dd81092` | One macro at a time; hotkeys never wait. |
| AB6 | Passed | `dd81092` | Cancel, and turning the setting off. |
| AB7 | Passed | `dd81092` | Dropped with an alert: chat open too long, a map change, the macro deleted. |
| AB8 | Passed | `dd81092` | The box: shown with the library closed, movable, grows with the text size. |
| U7 | Passed | `757aa8a` | Grab handles in the tree, the handle column included. |
| V9 | Passed | `757aa8a` | A new macro starts with one empty Current line, its message box focused. |
| X1 | Passed | `53ef2ff` | The recorder is hidden while Advanced options are off. |
| X2 | Passed | `53ef2ff` | Start, mark and stop; the live line; the perf folder. |
| X3 | Passed | `53ef2ff` | No input disturbed while recording. |
| X4 | Passed | `53ef2ff` | Stops at the time limit, when Advanced options go off, and on unload. |
| X5 | Passed | `53ef2ff` | `perf_report.ps1`'s summary. |
| X7 | Passed | `53ef2ff` | The sample library: added before the recording starts, once. |
| X8 | Passed after a re-test | `53ef2ff` | The In-game tests window; re-tested for text that wraps at the window edge and headers cut with ... |
| X9 | Passed | `53ef2ff` | The Screenshots needed window. |
| X10 | Passed | `bd31bfc` | The report's first line: Nexus version (matches Nexus), system and languages filled in. |
| X12 | Passed | `aa8bd12` | A big library's tree: rows in place while scrolling, dragging far down, the sideways scrollbar, a search. |
| X13 | Passed | `aa8bd12` | Saving a big library: after a wait, straight after an edit (unload within a second), Back up now. |
| X6 | Passed after re-tests | `b01dbfd` | A 10-minute recording with the 1,065-macro sample library: 0.96% of the frame, the hook 45 us; one 3.18 ms frame from the first search (fixed after); the library open at 0.55 ms a frame, accepted by the owner. |
| E1 | Passed | `9b2c948` | As commander a Broadcast squad line goes out as a squad broadcast; otherwise as squad chat. |
| AD1 | Passed | `9b2c948` | The Send one line at random tick box, its tooltip and hint, with Advanced options off and on. |
| AD2 | Passed | `9b2c948` | Send now: one line each time, never the same twice in a row; the status line. |
| AD3 | Passed | `9b2c948` | A hotkey, the quick menu and waiting for chat: one line each; the send log. |
| AD4 | Passed | `9b2c948` | An empty line is never sent; two lines take turns. |
| AD5 | Passed | `9b2c948` | Every line checked: a too-long line refuses every send, no Split button. |
| AD6 | Passed | `9b2c948` | The random (3) tag in the library and quick menu; the hover previews and Preview. |
| AD7 | Passed | `9b2c948` | Kept after a reload, Duplicate, the .txt warning, a .json export and import. |
| AD8 | Passed | `9b2c948` | The Welcome (random) example. |
| X11 | Passed | `9b2c948` | Copy buttons for the PowerShell commands in the In-game tests window. |
| X14 | Passed after a re-test | `9b2c948` | Searching while you change things: a changed line, a renamed folder, the quick menu, a hotkey in another language (re-tested with `rally`). |
| L1 | Passed | `2ca43dd` | Game input after everything: movement, skills, Tab, modifier combos, hotkeys' own game actions, mouse, camera and chat; no key stuck. |
| L2 | Passed | `2ca43dd` | Unloading while sending `Long` and while a map name is looked up; five unloads and loads with nothing sending. |
| L3 | Passed | `2ca43dd` | Unloading within a second of a rename and a text size change: both kept. |
| W1 | Passed | `2ca43dd` | The welcome. |
| W2 | Passed | `2ca43dd` | The tour. |
| W3 | Passed | `2ca43dd` | An update. |
| W5 | Passed | `2ca43dd` | Advanced options on. |
| V1 | Passed | `2ca43dd` | The header. |
| V2 | Passed | `2ca43dd` | Line rows. |
| V3 | Passed | `2ca43dd` | Folding sections. |
| V4 | Passed | `2ca43dd` | Big text. |
| V6 | Passed | `2ca43dd` | Split a long line. |
| V7 | Passed | `2ca43dd` | Toolbar, hover preview and empty texts. |
| V8 | Passed | `2ca43dd` | Dragging lines. |
| V5 | Passed | `2ca43dd` | Advanced on. |
| G1 | Passed | `2ca43dd` | Right-click menu. |
| G2 | Passed | `2ca43dd` | Pop-up key. |
| G4 | Passed | `2ca43dd` | Favourites. |
| G6 | Passed | `2ca43dd` | Favourite folders and the limit. |
| G5 | Passed | `2ca43dd` | Recently sent. |
| P1 | Passed | `2ca43dd` | Finding by name. |
| P2 | Passed | `2ca43dd` | Lines, recipients, hotkeys, accents. |
| P3 | Passed | `2ca43dd` | While searching. |
| P4 | Passed | `2ca43dd` | Clearing and keys. |
| P5 | Passed | `2ca43dd` | Text size and narrow windows. |
| P6 | Passed | `2ca43dd` | Only active here. |
| P7 | Passed | `2ca43dd` | Search in the quick menu (pop-up). |
| P8 | Passed | `2ca43dd` | Search in the Quick Access menu. |
| P10 | Passed | `2ca43dd` | Arrow keys in the quick menu's search. |
| P9 | Passed | `2ca43dd` | Searching a big library. |
| T1 | Passed | `2ca43dd` | A newer library opens read-only. |
| T2 | Passed | `2ca43dd` | Fields from a newer version are kept. |
| T3 | Passed | `2ca43dd` | An unknown channel. |
| T4 | Passed | `2ca43dd` | Importing a newer export. |
| T5 | Passed | `2ca43dd` | Trash bin times and maps visited. |
| T6 | Passed | `2ca43dd` | A save that fails, then works. |
| R1 | Passed | `2ca43dd` | The tabs. |
| R2 | Passed | `2ca43dd` | The safety copy (backups off). |
| R3 | Passed | `2ca43dd` | Backups on. |
| R4 | Passed | `2ca43dd` | Only when changed. |
| R5 | Passed | `2ca43dd` | Restore. |
| R6 | Passed | `2ca43dd` | Other files in the folder. |
| R8 | Passed | `2ca43dd` | Backups in the background. |
| O1 | Passed | `2ca43dd` | Delete and restore. |
| O2 | Passed | `2ca43dd` | Folder gone. |
| O3 | Passed | `2ca43dd` | Name taken and drag. |
| O4 | Passed | `2ca43dd` | Empty and saved. |
| O5 | Passed | `2ca43dd` | Turned off. |
| Y1 | Passed | `2ca43dd` | Three ways in. |
| Y2 | Passed | `2ca43dd` | The same settings. |
| Y3 | Passed | `2ca43dd` | Buttons. |
| Y4 | Passed | `2ca43dd` | Pop-ups in both places. |
| Y5 | Passed | `2ca43dd` | Advanced options. |
| Y6 | Passed | `2ca43dd` | Window. |
| Y7 | Passed | `2ca43dd` | Tabs and sections. |
| Y8 | Passed | `2ca43dd` | Check my setup. |
| Y9 | Passed | `2ca43dd` | Channel names after macros. |
| I1 | Passed | `2ca43dd` | Time and random. |
| I2 | Passed | `2ca43dd` | Removed placeholders. |
| I3 | Passed | `2ca43dd` | Left alone. |
| I4 | Passed | `2ca43dd` | Too long once filled in. |
| I5 | Passed | `2ca43dd` | Map name. |
| I7 | Passed | `2ca43dd` | Typing while it prepares. |
| I8 | Passed | `2ca43dd` | A damaged map cache. |
| I9 | Passed | `2ca43dd` | Map names in another language. |
| J1 | Passed | `2ca43dd` | Export. |
| J2 | Passed | `2ca43dd` | Import with conflicts. |
| J3 | Passed | `2ca43dd` | Undo. |
| J3b | Passed | `2ca43dd` | Choosing items. |
| J4 | Passed | `2ca43dd` | Files and folders. |
| J5 | Passed | `2ca43dd` | Focus. |
| J6 | Passed | `2ca43dd` | Trash bin stays out. |
| J7 | Passed | `2ca43dd` | A whole library. |
| J8 | Passed | `2ca43dd` | A file that isn't UTF-8. |
| J10 | Passed | `2ca43dd` | Preview marks. |
| J11 | Passed | `2ca43dd` | Export a selection. |
| J13 | Passed | `2ca43dd` | Where it came from. |
| N1 | Passed | `2ca43dd` | Looks and buttons. |
| N2 | Passed | `2ca43dd` | Queue and the game. |
| N3 | Passed | `2ca43dd` | Text size. |
| N4 | Passed | `2ca43dd` | Report it on GitHub. |
| N5 | Passed | `2ca43dd` | Check my setup from a failed send. |

**A1. Loading.** Start the game. In the Nexus log: `Loaded 2026.MM.DD.HHMM (build abc1234, 2026-MM-DD HH:MM UTC).`
(the build's version and stamp; `+changes` after the commit if it was built with uncommitted
edits) and no warnings. Right-click the DLL > Properties > Details: File version and Product
version show the version, Comments shows the same stamp.
The chat bubble icon (a speech bubble with a lightning bolt, since 2026-11-25; re-check it with
a build from then on) is in the Nexus bar, sharp at the bar's size, and turns cream while the
mouse is over it. Clicking it opens and closes the library; so does your
library key. Nexus > Options > Addons > Chat Messages shows the version, the build stamp under it
("Build abc1234, ..."), and an **Open macro library** button that works.
Under the build stamp: **Chat Messages on GitHub** and **ArenaNet's macro policy** in the link
colour, underlined. Hovering one shows the hand cursor and its address; clicking it opens that
page in your browser (the repository; ArenaNet's "Policy: Macros and Macro Use"). Back in the
game, keys and Tab work. The line under them says the addon only sends messages you start.
In the addon folder, `imports\` and `exports\` exist (delete both before starting the game to
check they're created).

**A1b. Example macros.** Close the game. In the addon folder, rename `macros.json` to
`macros.keep.json` and `macros.json.bak` to `macros.keep.bak` (if you have them), and in `settings.json` delete the lines
`"examples_added": true`, `"welcome_shown": true` and `"welcome_pending"` (keep the file valid JSON). Start the game:
the examples are added without asking and the welcome offers the tour (session W); **Not now**: the library has an
**Examples** folder with Hello, Basics, Placeholders and Filters (Filters has In WvW and In
Lion's Arch inside), in the addon's language, and no macro has a hotkey. Preview `Two channels`
and `Roll a die`. In PvE, `Stack on tag` is dimmed (WvW only) and `Meet at the bank` too unless
you're in Lion's Arch. Delete the Examples folder and restart: it doesn't come back. On the
addon's page in Nexus options, click **Add the example macros**: the library opens and asks "Add
the examples again?" (they were added before); **Add**: a new Examples folder, selected. Rename it
to `Mine`, move it into another folder, and add a macro of your own inside it. Click the button
again: "Replace the examples?" names `Mine`, counts its folders and macros (yours included) and
says the old one goes to the trash bin. **Cancel**: nothing changes. Again, **Replace**: a fresh
Examples folder in `Mine`'s place (same folder), and `Mine` with your macro is in the trash bin.
No "Examples (2)" anywhere. Restore `Mine` from the bin: it comes back beside the new one; click
the button: the prompt names the new Examples folder, not `Mine`. Turn the trash bin off in the
options: the prompt says the old folder is deleted for good. Then close the game, delete
the new `macros.json` and `macros.json.bak`, put `macros.keep.json` and `macros.keep.bak` back
under their old names, and start again: your own library, no examples added.

**A2. Building the tree.** In the library:
- **New folder** (toolbar) → name `Test`. In it, **New folder inside** five times, one inside the
  next, so the deepest is 6 folders deep. A 7th folder inside the deepest one is refused with a
  "levels deep" message: "New folder inside" isn't offered there, so select the deepest folder
  and click **New folder** in the toolbar. A macro inside the deepest folder is allowed.
- A second folder or macro called `test` (any case) in the same folder is refused ("There is
  already a ..."). *Re-check: the error opens in a window and isn't cut off* (N1 looks at that
  window in detail).
- Rename (right-click > Rename), Move up / Move down, **Sort contents A-Z**, Expand all / Collapse
  all: each does what it says.
- Drag a macro into another folder, and drag a folder into a folder: both move. Dragging a folder
  into its own sub-folder, or so that it would end up more than 6 deep, is refused. (Dragging by
  the grab handle: U7.) With the `fe94522` build, dragging by the handles moved nothing (only a
  row's name took the drop); fixed in PR #140, passed with `95b3a16`.
- Delete a folder with macros in it: with the trash bin on (the default) it goes straight to
  the **Trash bin** at the bottom of the tree (session O tests the bin). *Re-check the old
  pop-up:* untick the trash bin in the addon's Nexus options, delete another folder with macros
  in it: it asks first, its text about what's inside wraps and can be read in full, then it's
  removed. Tick the trash bin again.

**A3. The test macros.** In `Test`, create these (you'll use them in later sessions):

| Name | Lines |
|---|---|
| `Say` | Say: `test 1` |
| `Two` | Map: `test map`, then Party: `test party` (Say twice if you're not in a party) |
| `Whisper` | Whisper to **your own character name**: `test whisper` |
| `Emote` | Current channel: `/wave` |
| `Long` | Say: 196 characters (paste `1234567890` 20 times and delete 4) |
| `Accents` | Say: `héllo wörld ñ ü – “quotes” €` |
| `Fill` | Say: `fill` (B3b, F8 and session I change its line) |

**A4. The line editor.** On `Two`:
- *(advanced option)* Open **Advanced** at the bottom and pick **Edit the lines as: Raw text**: it
  shows `/m test map` and `/p test party`. Add a row `/sagen hallo` (German) and a row
  `/dire salut` (French); back in **Lines** they show as Say lines.
- The counter is **right of** each message box: `23/199`. On `Long` it shows 199/199 (196 plus
  `/s `) in bright red. Delete characters: it's yellow from 150 to 179 and grey below 150
  (question: are yellow and red easy to see in game?). Type one more than 199: the count is red
  and a red line under the row says "Over 199 characters: this line won't be sent." Put `Long`
  back to 196 characters.
- **Add line** stops at 50 lines (try on a scratch macro, then delete it).

**A5. Saving.** Close the game normally (or unload the addon in Nexus > Addons), start it again:
the whole tree, every line, expanded folders and selection are as you left them.
`<GW2>\addons\GW2_Chat_Messages\` has `macros.json` and `macros.json.bak`.

**A6. A broken file.** Close the game. Open `macros.json` in Notepad, delete the first `{` and
save. Start the game: the Nexus log says the file couldn't be read and the macros were restored
from the backup, and the error window shows the same (What you did: "Started the game"); the
library shows your macros (maybe missing the very last change); a
`macros.json.unreadable-<date>` file is in the folder. Nothing is lost.

**B1. `Say`.** Click **Send now** with the mouse over the addon window. `test 1` appears in Say
chat and chat closes again; the status says "Sent 1 line." If it fails, the error window says why;
copy it, and say which part:
- chat didn't open at all ("chat didn't open"), or
- chat opened but stayed empty (the game ignores our typed text: we'd need the clipboard way), or
- the text was typed but not sent ("the game didn't take the message").

**B2. More lines and kinds.** `Two`: both lines arrive, in order, in the right channels. `Emote`: your character
waves. `Long`: arrives in full. `Accents`: every character arrives exactly as written, – , “ ”
and € included.

**B3. Right-click.** Right-click `Say` in the tree > **Send now**: same as the button.

**B3b. Preview.** Select `Two` and click **Preview** (next to **Send now**): under the buttons,
each line with its channel and exactly what would be typed (`/s ...`, `/p ...`); nothing appears
in chat. Change a line: the preview goes away. Preview a whisper macro: `/w Name`, then "then
Tab, then:", then the message. Preview `Fill` with `/s {map} {random 1 6}`: the map name and a
number. Preview a line over the limit once filled in (I4): the error window opens ("Clicked
Preview for ... (nothing was sent)"), the same message Send now gives. **Close preview** hides
it. Back in the game, keys and Tab work.

**B5. Many lines in a row (new 2026-11-25).** Make a macro with 4 or 5 lines, each to a
different channel you can use (for example Party, Squad, and `/g1` to `/g5` for the guilds
you're in), then send it a few times. Every line arrives, in order, each in its channel. If one
is ever missing, say which one and where you were: the gap between lines then gets longer.

**B6. Characters the game can't take.** With **Advanced options** off. In `Test`,
make a macro `Stars`, Say: `x!★Hop ♥ č`. Under the line, in red: "Characters that can't be typed
into chat on this PC: ★ (U+2605), ♥ (U+2665), č (U+010D). This line won't be sent." (on a
Western PC; the stars may show as `?` in the addon's font, the codes are right); its tooltip says
why. **Preview** and **Send now**: the error window ("Line 1: it has characters that can't be
typed into chat on this PC: ..."), chat never opens and nothing is sent. Take the three
characters out: `x!Hop` is sent. If you imported Blish HUD macros with ★ or ☀ (J12), they're
refused the same way. Then tick **Advanced options**: the same red line under the line in the
**Lines** tab.

**B4. Leftover text.** *(failed with `95b3a16`: `leftover/s test 1` was sent; fixed in PR #142, passed
with `757aa8a`)*
- Open chat yourself, type `leftover`, press Escape (GW2 keeps the text). Send `Say`: only
  `test 1` arrives, in Say. Then open chat yourself: the box is empty.
- Again, but type `leftover`, move the cursor to the middle with the left arrow key, then Escape.
  Send `Say`: only `test 1` arrives (End moves the cursor to the end first).
- With an empty box (nothing left over), send `Emote` (a **Current** line, `/wave`): your
  character waves. Then put chat on another channel yourself (type `/p ` or `/g ` and Escape, or
  pick it on the chat window's tab) and send a Current line like `Fill` set to Current: it goes to
  that channel, not Say. (Question: does Backspace in an empty box change the channel?)
- Type `/w YourName` yourself (the recipient box opens), Escape, then send `Say`: only `test 1`
  arrives, in Say. Tell what you saw if anything else happens.
- As a commander (skip if you can't tag up): type `leftover` in the squad broadcast box, Escape,
  send a broadcast line: only its message is broadcast.
- Watch for a hitch: sending with leftover text, and with an empty box, never freezes or
  stutters the game (the clear takes about 4 frames).

**C2. Whisper without Tab (answered 2026-11-25).** Typing `/w YourName test` by hand opens the
recipient and message boxes after `/w `, but a space after the name stays in the name box, and
pasting `/w YourName test` puts everything in the name box. So the game needs Tab, and the addon
keeps pressing it (only inside the chat box). Nothing to re-run.

**C1. Whisper.** Send `Whisper` (to yourself): it arrives as a whisper, with the whole message.
Then, with chat closed, press **Tab** a few times: it targets enemies as normal. Send `Whisper` 5
times in a row (wait for each), then Tab again: still normal. *Re-check (2026-11-25):* this failed
with the PR #81 build (the name went into the recipient box, the message box stayed empty,
nothing was sent and no error showed). The addon now waits for the game after `/w ` and after
Tab. Also try it in a busy place (a big meta event or a WvW zerg, low frame rate): if the message
is still lost there, say so, and the waits get longer. A lost message shows **no error**: the
addon can't see which box the game is typing into, and an empty Enter closes chat as if the
whisper went out. So check in chat that each whisper arrived with its message.

**C3. The error window stays in front.** With the library open, make a send fail: open chat
yourself (press Enter in game, leave it open), then click **Send now** on any macro. The error
window ("A text box is open in game...") shows **in front of** the library. Click in the library
(e.g. on another macro): the error window stays in front, and you can still type in the library's
search box. Click **OK**: it closes. (With the PR #81 build it opened behind the library.)

**D1. You're typing.** Open chat and type something. Move the mouse to the addon window and click
**Send now** on `Say` (the click takes focus from chat; if chat closes, say so). Expected: refused,
"A text box is open in game", and your own text is untouched.

**D2. Modifier held.** Hold Shift, click **Send now**, keep holding for a second: refused with
the "Shift, Ctrl, Alt or Windows key is held down" message. Repeat with Ctrl.

**D3. Chat key not set.** Clear **Chat** in Nexus Game Keybinds; send `Say`: refused with
"Nexus doesn't know your "Chat" key". Set it back afterwards.

**D4. Busy.** Click **Send now** on `Two` twice quickly: the second click is ignored ("Already
sending a macro.") and `Two` arrives once.

**D5. Interrupting.** Send `Two` and, while the first line is going out, press Escape yourself
(or click into the game). The send stops and the error window says why. The game menu must **not** open (we send
at most one Escape). Report what you see in chat.

**D6. Not in game.** Log out to character select, open the library from the Nexus bar and send
`Say`: refused, "Not in game". (If the bar isn't there on character select, mark skipped.)

**F1. Setting one.** *(passed with Ctrl+Shift+F1, `dd81092`)* First check Ctrl+F1 is free: run `tools\hold_hotkey.ps1 -Key F1 -Ctrl` beside the game. If it
says "already another program's Windows shortcut", use Ctrl+Shift+F1 wherever this list says
Ctrl+F1 (and try to find the program: report it); otherwise press Enter in it. On `Say`, open **Hotkey and favourite**, click **Set...** and press Ctrl+F1: the editor and the tree show
`Ctrl+F1`. **Set...** then Escape: cancelled, `Ctrl+F1` stays. **Set...** then plain Tab, plain
Enter or Ctrl+Escape: refused, with the reason in the error window. Closing the window while it waits for a key also
cancels it.
A key that never reaches the addon: if Ctrl+F1 still isn't recorded, about a second after you
press it the editor stops waiting and the error window says "Ctrl+F1 never reached this addon:
Nexus, another addon or another program's shortcut...". Then look for Ctrl+F1 in Nexus'
**Options > Keybinds** and in programs running beside the game (overlays, voice chat, your
graphics card's software; report what has it), and use Ctrl+Shift+F1 wherever this list says
Ctrl+F1. If Ctrl+F1 works now, give it to something in Nexus' Keybinds for a moment instead (any
addon's bind), try **Set...** with it to see the error, then put that bind back. No error for:
Alt+Tab away and back during **Set...** (also holding a key while you come back), a Windows-key
shortcut, Ctrl+Mouse 4 with the cursor outside the game's window (windowed mode, or over the
taskbar), and plain Escape (it cancels).

**F10. Another program's Windows shortcut.** *(new, 2026-12-03)* Run
`powershell -NoProfile -ExecutionPolicy Bypass -File tools\hold_hotkey.ps1 -Key F11 -Ctrl` beside
the game: it holds Ctrl+F11 the way an overlay does. On `Say`, click **Set...** and press
Ctrl+F11: nothing is recorded and no error shows, and about 4 seconds after **Set...** a yellow
line under the prompt says "Pressed a key and nothing happens? Windows may be giving it to another
program as a shortcut...". Escape cancels. Press Enter in the script's window, and set Ctrl+F11 on
`Two` (it's recorded). Start the script again and keep `Two` selected: within a minute the
**Hotkey and favourite** header says "(another program uses the key)" and a red line under the
hotkey says another program uses Ctrl+F11. In the settings, **Check my setup** > **Check now**:
"Hotkeys: 1 clash(es)" with "Ctrl+F11 (Two): another program's Windows shortcut" (it may say
"Hotkeys: checking..." for a moment). Press Enter in the script, wait a minute (or reselect `Two` after a minute): the
warnings go, and **Check now** says "Hotkeys: no clashes". Then clear `Two`'s
hotkey. With Advanced options on and off, the same.

The game-keys checks (F11 to F15, new 2026-12-03) need the game's **Options > Control Options**
and Nexus' **Options > Keybinds**. Note anything you change there and put it back at the end.
`docs/wiki/Game-Keys.md` explains the files.

**F11. The steps pop-up on the first Set...** *(new, 2026-12-03)* The first time you click
**Set...** with this build, a pop-up "Your game keys" lists the three steps (Options (F11) >
Control Options, **Save Bindings**, then **Done, read them now**), with **Done, read them now** and
**Not now**. Click **Not now**: it closes and the editor waits for a key; press Escape. Click
**Set...** again: no pop-up this time, it waits for a key at once (Escape). `settings.json` has
`"game_keys_asked": true`; after a game restart it still doesn't show. In the settings (**General**
tab, **Game keys**), **How to save them...** shows the same pop-up; **Done, read them now** closes
it. Did any key you pressed while it was open reach the game?

**F12. The Game keys section.** *(new, 2026-12-03)* In the settings' **General** tab, under
**Check my setup**, **Game keys** says where the keys come from: "From Nexus' copy of your game
keys (date)", "From your saved bindings (name.xml, date)" or "Only GW2's default keys are known...".
Note which, and the "Nexus keybinds: N read." count. Hover the (?): it names the three files. Then
in the game: **Options > Control Options > Save Bindings**, name it `Test keys`. Click **Read them
again**: within a second it says "From your saved bindings (Test keys.xml, today's date)". **Open
the folder** opens `Documents\Guild Wars 2\InputBinds` with `Test keys.xml` in it. The addon never
changed that file (its date stays the time you saved it). If the section showed a yellow "Over 30
days old" line before you saved, it's gone now.

**F13. A game key: the clash pop-up.** *(new, 2026-12-03)* In the game's Control Options, give an
action you rarely use the **secondary** key Ctrl+Shift+F3 (note which action), **Save Bindings**
(over `Test keys`), and **Read them again** in the settings. On `Two`, **Set...** and press
Ctrl+Shift+F3: nothing is saved yet; a pop-up "This key is already used" says "You pressed
Ctrl+Shift+F3 for "Two"..." and, in yellow, `Ctrl+Shift+F3 is "<the action>" in your game keys (from
your saved bindings, date), so pressing it does both`. Click **Pick another key**: the editor waits
for a key again; press Escape: `Two` still has no hotkey. **Set...**, Ctrl+Shift+F3 again, **Use it
anyway**: saved. The editor shows the same yellow line under the hotkey, and the folded **Hotkey and
favourite** header says "(it's a game key)". Press Ctrl+Shift+F3 in the game: `Two` is sent and the
game action happens too. Also: **Set...** on a macro and press plain `F` (Interact): the pop-up names
"Interact" (or what F is for you); **Pick another key**, Escape. Then in the game remove the
Ctrl+Shift+F3 binding again, **Save Bindings**, **Read them again**: the yellow line goes. Keep
`Two` on Ctrl+Shift+F3 for F15.

**F14. Nexus keybinds.** *(new, 2026-12-03)* In Nexus' **Options > Keybinds**, give any addon's
keybind (note which, and its old key) Ctrl+Shift+F4. Within a minute (or **Read them again**):
- on `Say`, **Set...** and press Ctrl+Shift+F4: the key doesn't reach the addon, and about a second
  later the error window says `Ctrl+Shift+F4 is the Nexus keybind "<its name>", which keeps the
  key...` (not the general "never reached this addon" text);
- with that keybind on the key, a macro that already has Ctrl+Shift+F4 (set it before you give it
  to Nexus) shows a red line under the hotkey, "is the Nexus keybind ... so this hotkey never fires",
  and the header says "(a Nexus keybind keeps the key)"; pressing it doesn't send the macro.
Put the Nexus keybind back as it was, then clear the macro's hotkey.

**F15. Check my setup: clashes and game keys.** *(new, 2026-12-03)* With `Two` on Ctrl+Shift+F3
(F13) and the Ctrl+Shift+F3 game binding back for a moment (save and **Read them again**), give
`Emote` the same hotkey as `Say` (both active everywhere), then **Check my setup > Check now**:
- "Hotkeys: N clash(es)" lists "Ctrl+F1 (Say): also on Emote (Ctrl+Shift+F1 if F1 uses it), active in the same place" (and the
  same for `Emote`) before `Ctrl+Shift+F3 (Two): game key "<the action>" (from your saved bindings,
  date)`;
- "Game keys: from your saved bindings (date)" is OK (green).
Remove the game binding again, **Save Bindings**, **Read them again**, clear `Emote`'s and `Two`'s
hotkeys, **Check now**: "Hotkeys: no clashes" (or only F10's line if its script runs). To see the
Note: rename `Test keys.xml` to `.txt` for a moment (and if Nexus' `GameBinds.xml` exists, skip
this part), **Read them again**: the section says where it now comes from, and Check my setup's
Game keys line follows it ("only GW2's defaults known" is a **Note** with the steps). Rename it
back. With Advanced options on and off, F11 to F15 look the same.

New 2026-12-03 (**Wait until I've finished typing in chat**, [Sending
macros](wiki/Sending-Macros.md#waiting-until-youve-finished-typing)). Have chat visible and the
send log open (library toolbar > **Send log**) to see each step. "Open chat and type" means: press
your chat key, type a few letters (`hello`), and leave the box open without sending.

**AB1. The setting.** Settings (gear) > **General**: a **Sending macros** section just above
*Advanced options*, with **Wait until I've finished typing in chat** unticked (the default) and,
greyed out, "Send it this long after chat closes: 2 seconds (2 to 10)". Tick it: the number box
works; type 1 (it becomes 2), 11 (it becomes 10), then 3. Reload the addon (or restart the
game): still ticked, still 3. The (?) explains it.

**AB2. Off still refuses.** Untick it. Open chat and type, then **Send now** on `Say`: refused
("A text box is open in game..."), nothing typed into your chat box (your `hello` is still
there, unchanged), the log says **Refused**, and no waiting box. Tick it again (3 s) for the rest.

**AB3. Held, then sent.** Open chat and type `hello`, then **Send now** on `Say` (click it with
the mouse while chat stays open). A small box appears near the top centre: `"Say": waiting for
chat to close...` with **Cancel**; nothing is typed into your chat box and the log shows **Waiting
for chat**. Press Enter to send your own `hello`: it goes out exactly as you typed it. The box
counts down (`sends in 3 s`, 2, 1), then `Say` goes out normally, the box goes away, and the log
row turns **Sent** with "(Waited N s for chat.)". Afterwards: Tab targets, movement and your
skills work as usual. **Question:** was the 3 s delay long enough, or did the chat box popping
open surprise you?

**AB4. The delay starts over.** Hold `Say` again as in AB3 and close chat with Escape this time
(the box counts down). During the countdown: open chat again: the box goes back to "waiting for
chat to close...". Close it: a full 3 s again. During the next countdown, Alt+Tab to another
window for a few seconds and back: a full 3 s again after you're back, never sent while you were
away. Then it goes out.

**AB5. One at a time, hotkeys never wait.** Open chat and type, then pick `Two` in the quick
menu (right-click the chat bubble icon): held, the box shows `"Two"`. While chat is still open,
press `Say`'s hotkey (Ctrl+Shift+F1): the letters/keys go to chat as usual and nothing is held or
listed. **Send now** on `Say`: refused (""Two" is waiting for chat. Cancel it first.");
**Send now** on `Two`: refused ("It's already waiting for chat."). Close chat and, during the
countdown, press Ctrl+Shift+F1: nothing extra is sent, and the log lists it **Ignored** ("A macro
was waiting for chat."). `Two` then goes out once.

**AB6. Cancel and turning it off.** Hold `Say` (chat open), click **Cancel** in the box: the box
goes, nothing is sent (not even after closing chat), no alert, and the log row says **Not sent**
"You cancelled it.". Hold it again, then untick the setting in the settings window: same, with
"Waiting for chat was turned off.". Tick it again.

**AB7. Dropped with an alert.** (a) Hold `Say` and keep chat open for over a minute: a Nexus
alert ""Say" wasn't sent: chat was open too long.", the box goes, the log says **Not sent**.
(b) Set the delay to 10, hold `Say`, close chat, and before the countdown ends take a waypoint
to another map: after the loading screen, an alert "...wasn't sent: you changed map." and
nothing is sent there. (c) Hold `Two`, then delete `Two` in the library (it goes to the trash
bin): an alert "...wasn't sent: it was deleted.". Restore `Two` from the bin, and set the delay
back to 3.

**AB8. The box itself.** Hold a macro with the library **closed** (from the quick menu): the box
still shows. Drag it to another place; the next time a macro waits it appears there (also after
reloading the addon). With a large text size (Settings > **Look and language**) the box grows
with its text and nothing is cut off. Do AB3 once more with **Advanced options** on: the same.

**E1.** Add a Squad line with **Broadcast** ticked. As commander it goes out as a squad broadcast;
when you're not commander, the same macro is sent as normal squad chat.

**AD1. The tick box.** Make a macro `Greet` in `Test` with three lines to Say: `hi one`,
`hi two`, `hi three`. **Send one line at random** is just above the lines, unticked. Hover it:
the tooltip explains it. Tick it: the grey line under it says "Each send picks one of these
lines." Remove two lines: it says "Add more lines: each send picks one." (no error); put them back.
The box and the hint look the same with **Advanced options** off and on.

**AD2. Send now.** Click **Send now** on `Greet` six times, a second or more apart: each time
exactly **one** line goes out in Say, never the same one twice in a row, and all three come up.
The status line under the buttons says "Sent line N of 3 (picked at random)." with the line that
went. Afterwards keys, Tab and typing in chat work normally.

**AD3. Hotkey, quick menu and waiting for chat.** Give `Greet` a free hotkey and press it a few
times (a second apart): one line each time. Send it from the quick menu: one line. Open the game's
chat, type a few letters, then **Send now** with "Wait until I've finished typing in chat" on:
after you close chat, one line goes. The **Send log** lists each send as "Sent line N of 3
(picked at random)."

**AD4. Empty lines and two lines.** Add an empty fourth line: send `Greet` several times, nothing
empty is ever sent and the tag still says `random (3)`. Delete the empty line and line 3: the two
lines take turns.

**AD5. Every line checked.** Paste text into line 2 until it's over 199 characters: the red
message under it says "Shorten it: this macro sends one line at random...", with no **Split into
two lines** button. **Send now** is refused **every** time (not only when line 2 would have been
picked), and the error names Line 2. Untick the box: the **Split** button is back. Put line 2
back and tick the box again.

**AD6. Tags and previews.** In the library, `Greet` shows `[random (3)]` after its name; with
**Show each macro's channels after its name** on (Settings), `[random (3), Say]`. The quick menu
shows the same, with the setting off and on. Hovering `Greet` in the library or the quick menu:
the preview says "Sends one of these lines, picked at random." above the lines. **Preview** in the
editor lists all three lines under "One of these lines is sent, picked at random."

**AD7. Kept and shared.** Restart the game (or reload the addon): `Greet` is still ticked.
Right-click > **Duplicate**: the copy is ticked. Right-click > Export: hovering **Save as a .txt
file** and **Copy the lines as text** warns that a .txt file doesn't keep it; save it as .txt
anyway: the status line says the same. Export `Greet` as .json and import it (keep both): the
copy is ticked.

**AD8. The example.** Settings > **Add the example macros** (or a first run): Examples > Basics
has **Welcome (random)**, ticked, with three greetings to Say and the `random (3)` tag. Send it
twice: two different greetings.

**X1. Hidden while the box is off.** With Advanced options off, the options page shows no
frame recorder. Turn the box on: it appears under it.

**X2. Start, mark and stop.** Pick **5 minutes**, click **Start recording**: no recording
starts yet. It asks "Add the sample library first?" with **Add it, then start**, **Start without
it** and **Cancel**. Click **Cancel**: nothing recorded, no file. Click **Start recording** again,
then **Start without it**: the recording starts. The live line
shows the time, the game's ms a frame and fps, and this addon's average and maximum, and
changes every second. Click **Mark** twice. Open the library, send `Long`, close the library,
open the quick menu and close it. Click **Stop recording**: "Last recording" names the file and
says "stopped by you". **Open the perf folder** opens `<addon>\perf\` with that
`perf_..._UTC.csv`.

**X7. The sample library.** *(new, 2026-11-28)* Stopped, click **Start recording** and then
**Add it, then start**:
- "the recording starts in a moment" shows; about 2 seconds later the live line starts;
- the library has a new top-level folder **Perf sample library** with Area 01 to Area 10, Area 01
  open down to Group A > Set 1 > Deeper > Deepest;
- the Nexus log says `added the sample library (1046 macros)`, and `macros.json` has it after
  the save;
- the first second of the file has no `save macros` event, and its addon time is like the rest.
Stop it. Click **Start recording** again: it now says the sample library is in your library,
with **Start recording** and **Cancel** only, and adds nothing more. Send one sample macro with a
hotkey (Ctrl+Alt+Shift+F1, on any map; F2 if one of your own macros already has F1): it goes to party (or "not in a party"), never to say or map. Delete
the folder afterwards (or keep it for X6). Also click **Add it, then start** and at once
**Cancel**: no recording and nothing added; turn Advanced options off while it waits: nothing
starts.

**X3. No input disturbed while recording.** During X2 and X4, play normally: movement, skills,
Tab targeting, chat, and a macro hotkey all work as usual, and `Long` arrives complete.

**X4. Stops by itself.** Start a 5-minute recording and wait: it stops at 5:00 and says
"stopped at the time limit". Start another and turn **Advanced options** off: it stops ("stopped
when Advanced options were turned off"). Turn the box back on, start one more and unload the
addon in Nexus > Addons: the unload finishes at once, and the file ends with a `stop: unload` event row.

**X5. The summary.** Run
`powershell -NoProfile -ExecutionPolicy Bypass -File tools\perf_report.ps1 -Dir <addon>\perf`
on the X2 file (move the later ones aside, or use `-File`): it shows the game and addon
numbers, the sections, "By what you were doing" with "library open" and "sending" rows, and
both marks.

**X9. The Screenshots needed window.** *(new, 2026-12-02)* Open **Screenshots needed** (from
the options page or Quick Access): it lists the pictures still needed or waiting on a retake,
group by group with what to set up first, each with its number, file name and what it shows (and
the retake's reason). Tick two as taken: the count changes, and **Copy the list of taken
pictures** copies their numbers and file names. Unload and load the addon: the ticks are kept.
Turn Advanced options off: both windows close and the buttons are gone.

**X8. The In-game tests window.** *(passed after a re-test, `53ef2ff`)* With Advanced options off, the options
page shows no checklist buttons and the Quick Access right-click menu has no **In-game tests**
or **Screenshots needed**. Turn the box on: both show. Open **In-game tests** (from either):
- it lists this file's sessions as it was when the DLL was built, tier by tier, each header
  with its letter, title, priority and "n of m marked", and inside it what the session needs;
- mark one check **Pass**, one **Fail** with a note, one **Skip**: the counts change ("... of
  them passed"); *(changed, 2026-12-02)* the passed one disappears straight away, and a session
  whose checks all passed is left out; tick **Show passed checks**: they're back, with their
  Pass, and **Clear** takes a mark off; **Hide marked checks** hides the Fail and Skip too;
- *(new, 2026-12-02)* add `*(re-test, 2026-12-02: test)*` after a check's title in
  `docs\in-game-tests.md` and rebuild: that check shows a yellow **Re-test** tag (its tooltip
  says it passed before); without the label no tag shows;
- **Copy report** and paste it into a text file: the report template, the Build line with this
  build's stamp, " ok", " FAIL" and " skip" after those ids, and the note after the Fail;
- close it, unload and load the addon, open it again: the marks and the note are still there
  (`checklist.json` in the addon folder);
- *(new, 2026-12-02)* a second after a mark, `checklist_report.txt` in the addon folder has a
  "written ... UTC" line, the same text as **Copy report** and the pictures ticked as taken; mark
  another check and open it again: it has that mark too, with a newer time; then unload, put a
  `{` at the start of `checklist.json`, load and open the window: it says the file wasn't read
  and that `checklist_report.txt` keeps a copy; mark a check: the report file's first line says
  it only has the marks made since the game started, and `checklist.json` is unchanged (take the
  `{` out again afterwards);
- change a marked check's text in `docs\in-game-tests.md`, rebuild and load the new DLL: that
  check says its text changed and shows " changed" in the report; the others keep their marks.
- *(new, 2026-12-05)* make the window narrow (drag its edge in) and then wide: the text of a
  session's intro and of each check fills the line and wraps only at the window's edge (no short
  lines, no line starting with a comma); list items (`- `) start on their own line, with their
  continuation joined to them; a session header that doesn't fit ends with `...` and shows its
  full text in a tooltip; open **Screenshots needed**: the same for its text and headers.

**X6. A recording of real use.** *(failed with `53ef2ff`, 2026-12-05: the addon took 2.6 ms a frame with the library open, 4.45% of the frame on average; failed again with `864a8bf`, 2026-12-05: the library open was down to 0.37 ms, but the save took 5.9 ms in one frame, a search about 2 ms a key and twice a second, and the open In-game tests window was counted as the addon's; re-run with the fixes: the save copies a slice a frame, searches keep their folded text, and the test windows are timed apart; failed again with `aa8bd12`, 2026-12-05: 1.27% of the frame on average, the library's search 2.2 to 3.5 ms twice a second while a search was typed, and about 110 spikes of 3 to 13 ms outside every timed part; re-run with the cursor and the search timed on their own and the search's check made cheaper; failed again with `9b2c948`, 2026-12-06: the search is fixed (0.001 ms a frame), but the addon took 1.31% of the frame on average and 127 frames over 2 ms, all of them in measuring a new game cursor (up to 42 ms in one frame, 52 cursors measured); re-run with the cursor measured on its own thread; failed again with `2912e26`, 2026-12-07: 1.16% of the frame and 78 frames over 2 ms, all in the cursor part: asking Windows which cursor shows (`GetCursorInfo`) took up to 19 ms while the game changed it; re-run with the cursor checked only on its own thread; passed with `b01dbfd`, 2026-12-07: 0.96% of the frame, the cursor 0.000 ms, the hook 45 us, one 3.18 ms frame from the first search filling its cache (fixed: the cache is now filled ahead of the first search), and the library open at 0.55 ms a frame against 0.04 ms in gameplay, accepted by the owner)* The recording to keep, for how much the addon costs while it's
used (the first one, on 2026-11-28, had an empty library that was never opened: 0.024 ms a frame,
which says nothing about the library or the quick menu). Use the sample library: pick **10
minutes**, click **Start recording** and **Add it, then start** (or **Start recording** if it's
there from X7). It's about 1,050 macros in 163 folders with 22 hotkeys, five to ten times a big
real library, so if it passes, a real one does. Clicking **Mark** before each step:
1. Two minutes of normal play with everything closed.
2. Open the library, click through a few folders and macros, type in the search box, then clear
   it. Leave it open for a minute while you play.
3. Open the quick menu (pop-up key and Quick Access icon) a few times; search in it once.
4. Send five macros: from the library, the quick menu and a hotkey (a sample one,
   Ctrl+Alt+Shift+F1); `Long` once.
5. Change a macro (a line's text) so it saves; open the options page for a moment.
6. Close everything and play until it stops.
Then run `powershell -NoProfile -ExecutionPolicy Bypass -File tools\perf_report.ps1 -Dir <addon>\perf`
(it reads the newest recording; the window's **Copy** button copies it with your addon folder filled in) and keep its output with the results. Passes when:
the addon's average stays under 1% of the frame; no frame over 2 ms in the addon whose sections
add up to it (one that doesn't is the system pausing the game, not the addon); the hotkey hook's
maximum stays under 1 ms (1000 us); and no `library open` or `sending` row is much slower than
`in gameplay`. You can keep **In-game tests** open to read the steps: its time is shown on a
line of its own (`Not counted above: the test checklist windows`) and isn't part of the addon's.
The report also says how many slow frames were **mostly in timed parts** (those count against
the check) and how many **mostly in no timed part**, and shows the cursor and the search on their
own lines: keep the whole output, it says where the rest of the time went.

**X11. Copy buttons for commands.** In **In-game tests**, open session X: under
X6's text a **Copy** button stands before its `powershell ... perf_report.ps1 ...` command.
Hover **Copy**: the tooltip
shows the command with `<addon>` replaced by your addon folder, in single quotes if the path has a space or other sign.
Click it and paste into a PowerShell window in the repository folder: it runs and prints the
summary of your newest recording. A check with no command shows no button.

**X14. Searching while you change things.** With the sample library (X7):
type `rally` in the library's search box. Select a macro whose line matches and change its line
so it no longer says rally: it leaves the results at once (it stays selected, or the selection
clears). Type rally back in: it's found again. Rename a folder to `Zebra stripes`, search `zebra`: it's
found. Open the quick menu, search `zebra`: the macros in it that are active here are listed.
Change the language (Settings > **Look and language**) and search a hotkey's name as it's shown
in that language (German: `Strg`): the hotkey macros are found.

**L1. Game input after everything.** Movement keys, skills, Tab targeting, Shift/Ctrl/Alt combos,
the keys you used as hotkeys (doing their normal game action), left/right click, camera turning,
and the chat key all work normally. No key feels stuck.

**L2. Unloading.** Send `Long` and, while it's sending, unload the addon in Nexus > Addons: the
game doesn't freeze and the unload finishes within about a second. Do the same right after sending
`{map}` on a map that isn't looked up yet (delete `maps.json` first): done within a few seconds. Load the addon again: everything's there.
Then unload and load it about five times with nothing sending (SEC-036): each unload finishes at
once.

**L3. Unloading saves what's waiting.** Saves are written in the background now. Rename a
macro and, right away (within a second), unload the addon in Nexus > Addons; do the same after
changing the text size on the options page. Load it again: the new name and the text size are
both there. The unload still finishes at once.

**W1. The welcome.** Rename the addon folder to `GW2_Chat_Messages.keep` (a real first run).
Start the game and load a character:
- on the loading screen and at character select nothing opens; once in game, the library opens
  by itself with the **Examples** folder already in it (selected and open), and the **Welcome to
  Chat Messages** window in front of it, in the middle of the screen, with the tour's look (a
  thick yellow border and a solid background, so it stands out from the library). It has one page: what the
  addon keeps, the Examples folder, "Take a short tour...?", a line saying the settings are under
  the gear or the chat bubble's right-click menu (new), and **Take the tour** and **Not
  now** (2026-11-28: the examples are no longer asked about, and the welcome is no longer a
  pop-up, which never showed);
- before answering: click the library, open and click another addon's window or Nexus' menu,
  and close the library: the welcome stays in front and open (it has no close button);
- close the game before answering: `macros.json` has the Examples folder, and `settings.json`
  has `"examples_added": true` and `"welcome_pending": true`. Start again: the welcome is back,
  and there's still only one Examples folder;
- **Not now**: the welcome closes. Close the game: `settings.json` has `"welcome_shown": true`,
  `"welcome_pending": false`, and `"notes_seen"` is this version. Start again: no welcome. Delete
  the Examples folder and remove `macros.json`: no welcome and no examples (they were added
  once); on the options page **Add the example macros** asks "Add the examples again?", and with
  the folder there it asks "Replace the examples?".

**W2. The tour.** Start a first run again (as in W1) and click **Take the tour** in the welcome
(later, also **Take the tour** on the options page, General tab):
- step 1 outlines the tree in yellow, with the Examples folder open in it (collapse it first
  when you start the tour from the options page: step 1 opens it again), and a box beside it:
  title, text, "Step 1 of 8", **Next**, **Skip the tour**. The box has a thick yellow border
  like the outline and a solid background, so it stands out from the library behind it, and
  no scrollbar inside it (one showed on 2026-11-30); then the toolbar, the search box, the
  selected macro's header (with the Examples folder selected, the tour selects `Two channels`,
  which has two lines), the lines and the folding sections, each outlined, the box never
  covering what it's about; steps 7 and 8 (quick menu, options) are boxes in the middle of the
  library, with no outline;
- **Back** goes back; **Finish** on step 8 ends it; **Skip the tour** ends it at once;
- click in the library while the box shows: the box stays in front; type in the search box: the
  keys go there;
- move and resize the library window during a step: the outline and the box follow; close the
  library: the tour ends;
- open a pop-up during the tour (right-click > Rename): the box hides, and comes back after it;
- with an empty library (no macros), steps 4 to 6 say "Make a macro, or select one..." in the
  middle of the window;
- select a long macro, scroll the details pane to its bottom, take the tour: at step 4 the pane
  scrolls up to the header, and no outline ever spills outside its pane;
- type `xyz` in the search box at step 3 (nothing matches), clear it and type `hello`, then
  **Next**: step 4 selects a macro the search shows;
- biggest text size: the box and the outline fit and wrap; with the game window made short (or a
  low resolution), a box taller than the screen gets a scrollbar so **Next** stays reachable.

**W3. An update.** Put your own folder back (`GW2_Chat_Messages.keep` to `GW2_Chat_Messages`;
no `"welcome_shown"` in it yet). Start the game: no welcome (you have a library), and
`settings.json` gets `"welcome_shown": true`. This Dev build has no section of its own in the
changelog, so What's new doesn't open and `"notes_seen"` is set to this version.

**W5. Advanced options on.** Tick **Advanced options** and take the tour again: the same 8
steps; none points at the Advanced section; step 8 names the box.

**V1. The header.** Select `Two`:
- the name is at the top, with **Send now**, **Preview** and **...** on its row; under it in grey,
  as sentences with no dots (changed 2026-11-30): "At the top level." or "In Test." (the
  folders), "Hotkey Ctrl+F1." if it has one, and "Active everywhere." (or "Active in WvW.",
  "Active on 2 maps."...);
- **...** opens a small menu: **Rename** and **Delete** open their usual pop-ups, **Duplicate**
  makes `Two (2)`; delete the copy;
- **Send now** sends both lines; **Preview** shows the preview under the header; sending shows
  "Sending line 1 of 2..." under the header, in normal text, not yellow (changed 2026-11-30);
- select a folder: the same header with only **...** (Rename, Delete), the grey path and where
  it's active, then the folder level, what it contains, **Favourite**, **Where it's active** and
  the New folder/macro buttons;
- rename `Two` to something long (80 characters): the buttons go under the name, nothing runs off
  the right; rename it back.

**V2. Line rows.** On `Two`:
- under **Lines (2)** (with **Placeholders (?)** on the right; hover it: the list), each line is
  one row: a grab handle (dots), its number, the channel, the message, the count, up/down arrows
  and **X** (handle new 2026-12-01: V8);
- hover the arrows and **X**: they say what they do; move line 2 up and back; **X** removes a
  line (add it back);
- change a line to **Whisper**: a **Recipient** box appears in the row; to **Squad**: a
  **Broadcast** box;
- **Add line** is as wide as the pane and adds a row with the last line's channel;
- make the library window narrow: the message box goes on its own row under the channel, the
  count and buttons stay at its right; nothing overlaps.

**V3. Folding sections.** Under the lines: **Where it's active: Everywhere**, **Hotkey and
favourite: no hotkey** (or `Ctrl+F1`, `Ctrl+F1, favourite`), **Note: none**:
- each opens and closes with a click; select another macro: the same sections are open; close
  the game and start it again: still the same (`settings.json` has `"editor_sections"`);
- give `Emote` the same hotkey as `Say` and fold **Hotkey and favourite**: its header still says
  "(the hotkey is shared)" in yellow; clear it again; give a macro plain `F` (a game key): a pop-up
  says what F does in the game, **Use it anyway**; the folded header says "(it's a game key)" ("(it
  may be a game key)" when only GW2's default keys are known); give it Ctrl+F1 again;
- give a macro the map list of another game mode so it can't be active anywhere (e.g. PvP only in
  a WvW-only folder): the folded **Where it's active** header says "(can't be active anywhere)";
  a macro that's only inactive on this map says "(not here)";
- open **Hotkey and favourite**, click **Set...**, then fold it while it waits for a key: it opens
  again so the prompt stays visible; press Escape.

**V4. Big text.** Pick the biggest text size: the header, rows and sections fit and wrap; nothing
is cut off.

**V6. Split a long line.** On a new macro (Advanced options still off):
- one Say line of 250 characters with spaces in it (paste a sentence a few times): the count is
  red, "Over 199 characters: this line won't be sent." is under it, with **Split into two
  lines** (hover it: the tooltip); click it: two Say lines, the first ending on a whole word,
  both counts 199 or under, nothing lost or doubled at the break;
- a Whisper line with a recipient, and a Squad line with **Broadcast** ticked: the new line has
  the same recipient, and **Broadcast** ticked;
- put `{random 1 100}` or a chat link `[&BDAEAAA=]` right where the break would be: it stays
  whole on one of the two lines; a 300-character line: split it twice;
- **Send now** the split macro in game: every line arrives, in order, as written;
- add lines until **Add line** is gone, then make one too long: "To split it, make room..."
  shows instead of the button; delete the macro.

**V7. Toolbar, hover preview and empty texts.** *(new, 2026-11-30)* Still with **Advanced
options** off:
- the toolbar is in groups with a wider gap between them: **New folder**, **New macro** | **Expand
  all**, **Collapse all**, **Sort A-Z** | **Import and export** | **Send log** and the gear. There's
  no **Text size** dropdown in it any more (it's in the gear's Look and language tab);
- **Import and export** opens a menu: **Import...**, **Export all**, **Export some...**,
  **Exports folder**; hovering each shows its tooltip, and each does what it did as a button
  (Import opens the Import window, Export all saves `Chat Messages library.json`, Export some
  opens the Export window, Exports folder opens Explorer). Escape or a click elsewhere closes it;
- hover a macro in the tree: after a moment its lines show, each with its channel (and its note
  in grey above them, if it has one), as in the quick menu. Not while dragging it;
- click the empty space under the tree: nothing is selected, and the details pane says "Select a
  folder or macro, or make one with New macro.";
- delete every top-level item (to the trash bin): the tree says "No macros yet. Click New macro,
  or add the example macros in Settings.", and the quick menu (right-click the chat bubble) says
  "No macros yet: open the library to make one." with **Open macro library** under it. Restore
  them from the trash bin;
- at the biggest text size, make the library narrow: a group that doesn't fit moves to the next
  row, with no gap in front of it.

**V8. Dragging lines.** *(new, 2026-12-01)* On a macro with 3 lines (Advanced options off):
- each row starts with a dotted handle; hover it: it lights up and says "Drag to move this line";
- drag line 1 by its handle over line 3: a line shows between the rows where it will go, and the
  tooltip shows "Line 1:", the line with its channel, and "Below line 3" (or "Above line 3" over
  its top half). Drop it: it's now the last line, nothing else changed. Drag it back to the top;
- over the line itself, or just under it, no marker shows and dropping changes nothing;
- dragging from the message box selects text and never moves a line; the arrows still work;
- a macro with one line: its handle is faded and doesn't drag;
- drop a line on the library tree or outside the editor: nothing changes;
- at the biggest text size and in a narrow window: the handle sits before the number, nothing
  overlaps, and dragging still works;
- with **Advanced options** on and **Raw text** chosen: no rows, no handles; back on **Lines**:
  the handles are back.

**V5. Advanced on.** Tick **Advanced options**:
- an **Advanced** section is at the bottom (folded at first): **Edit the lines as:** Lines /
  Raw text, **Cooldown:**, and **Text file link: none** with its box and **Link**;
- a linked macro whose file is missing: the folded **Advanced** header says "(needs attention)"
  in yellow;
- untick the box: the section is gone with no gap; a macro with a cooldown shows the grey "kept,
  ignored" line under the header instead.

**V9. A new macro's first line.** *(new, 2026-12-02)* Advanced options off:
- **New macro**, name it `First`, OK: it's selected and has one line, channel **Current**, empty
  message, and the cursor is already in that message box: type `hello` without clicking first;
- **Send now** with an empty first line (make another new macro and send it straight away): it's
  refused with "There's nothing to send: every line is empty.", and nothing is typed in chat;
- the same from the tree's right-click **New macro inside** and the empty-space **New macro at
  the top level**: each starts with one empty Current line;
- **Duplicate** a macro, and add the example macros again: they keep their own lines (no extra
  empty line);
- while the cursor is in the new line's box, a macro hotkey does nothing (text box focused);
  click elsewhere and it works again.

**G1. Right-click menu.** Right-click the chat bubble icon: the library shows as nested menus (empty
folders hidden). Hovering a macro shows its lines; clicking it sends it and closes the menu.
Put a folder and a macro with the same name in one folder: both work.

**G2. Pop-up key.** Press your quick menu key: the menu opens at the mouse pointer. Press it again,
or click outside: it closes. Send something from it.

**G4. Favourites.** In the library, tick **Favourite** in one macro's editor (under **Hotkey and
favourite**), and right-click
another > **Favourite**: both show `*` after their name. Open the quick menu: **Favourites** at
the top lists both (with their folders in brackets), above the folders. Untick one: it's gone
from the list. Give a favourite a filter that's off here (e.g. PvP only): it's still listed,
faded, its preview says it isn't set for this map, and clicking it sends it. Its hotkey doesn't
fire here.

**G6. Favourite folders and the limit.** Select a folder: its details have a **Favourite** box;
tick it (or right-click the folder > **Favourite**): the folder shows `*`. In the quick menu it's
under **Favourites** as a sub-menu with everything inside it, sub-folders too; macros filtered
out here are faded and still send. Give every macro in it a filter that's off here: the folder
itself is faded, and on a map where nothing at all is active the quick menu still shows
Favourites. Mark favourites until there are 10, then try an 11th from the box and from the
right-click menu: the error window says you can have up to 10, and nothing changes. Restart the
game: the folder is still a favourite.

**G5. Recently sent.** Send three macros that aren't favourites: one by hotkey, one from the
quick menu, one with Send now. **Recently sent** lists them newest first, under the favourites.
Send a favourite: it isn't added under Recently sent. Restart the game: the list is still there.
In the settings' Library tab (Quick menu), set **Recently sent in the quick menu** to 1: only the newest
shows; set 0: none. Set it back to 5, then **Clear the list**: it's empty. Delete a macro that
was listed: it drops out. Type in the menu's search box: both lists are hidden while you search.

**P1. Finding by name.** Type `say` in the **Search (Ctrl+F)** box above the tree: only `Say`
shows, with `Test` (and any folders above it) opened, and "say" highlighted in its name. The line
above the tree says "Found: 0 folder(s), 1 macro(s)". Type `SAY`: the same (case doesn't matter).
Type `test`: the `Test` folder matches and shows everything inside it. Type `zzz`: "Nothing
matches "zzz"."

**P2. Lines, recipients, hotkeys, accents.** `test map` finds `Two` with "(found in its lines)";
your own character name finds `Whisper` (its recipient); `ctrl+f1` finds `Say` with "(found in its
hotkey)"; `hello` finds `Accents` (its line says `héllo`: accents don't matter).

**P3. While searching.** With a search typed: dragging an item does nothing; right-click > **Move
up** and **Move down** are greyed out; the trash bin isn't shown. Folders that were closed before
the search open to show matches. Select `Say`, then change the search so `Say` no longer shows: it
isn't selected any more. Rename a match or edit its lines: the tree updates.

**P4. Clearing and keys.** Click the **x** next to the box: the whole tree is back, with the same
folders open and closed as before the search, and the trash bin shows again. Click into the
library window (not the box) and press **Ctrl+F**: the cursor goes into the box. Type something
and press **Escape**: the box is cleared and the full tree is back. **(question)** Does Ctrl+F or
that Escape also do anything in the game (Escape opening the game menu, for example)? While typing
in the box, macro hotkeys don't fire (try Ctrl+F1).

**P5. Text size and narrow windows.** At the biggest text size, make the library narrow: the box
and its **x** stay inside the tree pane, the box gets narrower, and nothing is cut off.

**P6. Only active here.** Give `Emote` a PvE-only filter (as in H1). In the open world, look at
the checkbox under the search box: it names where you are, e.g. **Only active in PvE on Queensdale
(15)**. Tick it: `Emote` still shows, and the line above the tree says how many macros are active
here. Go into WvW (or the Edge of the Mists): the label changes to **Only active in WvW on ...**,
`Emote` is gone, and folders with nothing active are hidden. With the box ticked, type `emo`:
"Nothing active here matches". Restart the game: the box is still ticked. Untick it and clear
`Emote`'s filter afterwards. On the character select screen (or while loading), note what the
label says.

**P7. Search in the quick menu (pop-up).** Open the quick menu with its key: the cursor is
already in the search box at the top, whose hint says "Search (arrows pick, Enter sends)". Type
`say`: the menu becomes a flat list, `Say  (Test)`, coloured by channel, with its hotkey on the
right and the line preview on hover; it's highlighted (the only result). Press **Enter**:
`Say` is sent and the menu closes. Open it again: the box is empty and the folders are back. Type
`zzz`: "No macro active here matches". **(question)** While typing in the box, did any letter, or
the Enter, also reach the game (chat opening, a skill, movement)?

**P8. Search in the Quick Access menu.** Right-click the chat bubble icon: the search box is there but
not focused. Click it and type `say`: the same flat list. Click `Say` to send it. Close and reopen
the menu: the box is empty. A macro that isn't active here (P6's `Emote` in WvW) never shows in the
results.

**P10. Arrow keys in the quick menu's search.** *(new, 2026-12-02)* Open the quick menu with
its key and type `t` (so `Test`'s macros all match: several results):
- the first result is highlighted (a filled box behind it, its text still readable); press
  **down**: the highlight moves to the next one; **up** goes back; up on the first goes round to
  the last, down on the last to the first. Press **Enter**: the highlighted macro is sent (check
  which one arrives in chat) and the menu closes;
- type a different text: the highlight starts on the first result again;
- hover a different result with the mouse and press Enter: the *highlighted* one is sent, not
  the hovered one; clicking sends the clicked one;
- with **Advanced options** off and a macro linked to a text file among the results (session K):
  the highlight skips it (it's faded with "(advanced option)"); if it's the only result, nothing
  is highlighted and Enter does nothing;
- with a few hundred matches (P9's library), arrow down past the bottom of the menu: the menu
  scrolls to keep the highlight in view (only the first 30 are listed);
- in the Quick Access menu (right-click the chat bubble), click the box, type and use the arrows:
  the same;
- **(question)** while pressing the arrows (hold one down too) and Enter in the box, does anything
  happen in the game: the character moving or turning, the camera, chat opening? Note if you use
  arrow keys for movement.

**P9. Searching a big library.** Import or make a library with a few hundred macros (copy a
folder several times with Duplicate). Type in the library's search box: the tree follows each
letter at once, without a stutter in the game. With a search showing, rename a matching macro:
its row shows the new name within half a second, highlighted where it matches. Switch the
language (session Q) with a search showing: the rows' hotkey labels change language too.

**T1. A newer library opens read-only.** In `macros.json`, change `"format": 1` to `"format": 2`.
Start the game and open the library:
- a yellow line under the toolbar says it's read-only (saved by a newer version), and the error
  window says the same once;
- send `Say` (Send now and its hotkey): it's sent;
- rename `Say` to `Say 2` and wait 10 seconds, then unload the addon (or close the game): the
  file still has `"format": 2` and the name `Say`;
- on the options page, **Back up now**: the new file in `backups\` is a copy of `macros.json` as
  it was (`"format": 2`);
- on the Restore tab, **Restore...** an older backup: the error window says the library is
  read-only and nothing is restored; `macros.json` still has `"format": 2`.

**T2. Fields from a newer version are kept.** Put `"format": 1` back. Add `"colour": "red",` to a
folder's object and `"delay_ms": 250,` to one of `Two`'s lines. Start the game, rename `Two` to
`Two b`, wait for the save, close the game: both fields are still in `macros.json`, unchanged.
The file starts with `"format": 1`, `"saved_by"` (this build's version) and `"kind": "library"`.

**T3. An unknown channel.** Change one of `Two`'s lines to `"channel": "guild_hall"`. Start the
game:
- that line's channel box shows **? guild_hall** in red, with an error under it: it won't be
  sent;
- **Send now**: nothing is sent, and the error window names the line and the channel; the
  hotkey and the quick menu send nothing either; the Send log (session Z) lists the try as
  **Failed** with the same reason;
- with the channel names on (Y9), `Two`'s grey text shows `guild_hall` as it was written;
- Advanced options on: the **Raw text** tab shows a note instead of the text; right-click >
  Export > as .txt is refused with its own message; if `Two` is linked to a file, the link
  section says it isn't kept in step (the file doesn't change); linking another macro with such
  a line to a new file is refused with its own message;
- the quick menu's hover preview and the trash bin show that line as **? guild_hall** in red;
- save something else, close the game: the line still has `"channel": "guild_hall"`;
- pick **Say** in that line's channel box: the error goes, and **Send now** sends both lines; if
  `Two` is linked, within a second its file gets the Say line (the macro wins, it isn't replaced
  by the file).

**T4. Importing a newer export.** Export `Two` (as .json). In the file, change `"format": 1` to
`"format": 2` and add `"pinned_at": 5,` to the macro. Import it: the import window warns it was
saved by a newer version, the preview marks `Two` **NEWER VERSION** (hover: why), and the line
above the preview counts it. Import it: it comes in, and after the next save `pinned_at` is in
`macros.json` with it.

**T5. Trash bin times and maps visited.** Delete a macro to the trash bin and click it there: the
time is your **local** time. In `macros.json`, its `"deleted_at"` is in UTC with a `Z`
(`"2026-11-26T18:03:00Z"`). Then change map once, close the game and delete `maps.json`: start
the game again, and a filter's **Maps you've been to** still lists your maps (they're in
`settings.json`, `"visited_maps"`); `settings.json` has `"format": 1`.

**T6. A save that fails, then works.** Close the game, make `macros.json` read-only (right-click
> Properties > Read-only), start the game and rename a macro: the error window says the library
couldn't be saved, once (not again every few seconds). Untick Read-only while the game runs:
within about 5 seconds the library saves (the file has the new name), with no new error. Restart
the game: the rename is kept.

**R1. The tabs.** The page has **General**, **Look and language**, **Library**, **Backups** and
**Restore** tabs (session Y7 checks the first three); the version, build and links stay above the
tabs. `<GW2>\addons\GW2_Chat_Messages\backups\`
exists.

**R2. The safety copy (backups off).** With **Make backups of my macros** unticked (the default)
and a library that isn't empty, play for a minute: `backups\` has one
`macros_safety_<date>_<time>_UTC.json`, with the current UTC date and time. The Backups tab says
backups are off, explains the weekly safety copy (4 kept), and shows "Last safety copy: ... UTC".
No message or alert appeared in game.

**R3. Backups on.** Tick **Make backups of my macros**, set **Back up every** 1 **hour(s)** and
**Copies to keep** 2. Within a minute a `macros_backup_..._UTC.json` appears and "Last backup"
shows it. Click **Back up now** three times, a few seconds apart: "Backed up as ..." each time,
and the folder keeps only the 2 newest backups (the safety copy is still there). Try out-of-range
values: **every** 0 becomes 1, 100 hours becomes 48, then switch to **month(s)**: it shows 12.
**Keep** 0 becomes 1 and 60 becomes 50. Set it back to 1 hour, keep 2, and restart the game: the
settings are kept.

**R4. Only when changed** (optional, takes an hour). With hourly backups on, change nothing for
just over an hour: no new backup. Then rename a macro: a new backup appears within a minute.

**R5. Restore.** On the Restore tab, the list is newest first, with the date and time (UTC),
folder and macro counts that match the library at that time, and the type (Backup or Safety
copy); hovering a date shows the file name. Rename a macro and delete another, then click
**Restore...** on a backup from before: it asks, with the date, time and counts. Click
**Restore**: the library window opens with the old library, and "Restored the backup from ..."
with **Undo restore** above the tree. Click **Undo restore**: your changes are back. Restore
again and restart the game: the library is still the restored one.

**R6. Other files in the folder.** Put a `notes.txt` into `backups\`, and a text file named
`macros_backup_2020-01-01_00-00-00_UTC.json` containing just `{`. Click **Refresh**: `notes.txt`
isn't listed, and the 2020 row shows **Can't be read** (hover: why) with no Restore button. Make
more backups than you keep: `notes.txt` is never deleted. Delete both files afterwards.

**R8. Backups in the background.** With 20 or more backups in `backups\` (set **Copies to
keep** to 25 and click **Back up now** repeatedly), open the Restore tab: the rows fill in
within a second or two, with no stutter, and the counts are right. Click **Back up now**: "Backed
up as ..." appears. Click it twice quickly: the second click makes another backup right after
the first ("Backed up as ..." again), or, in the same second, the "couldn't be written" error. Rename a macro and unload the addon at once: the next load shows no
backup error in the Nexus log.

**O1. Delete and restore.** Select `Junk`, click **Delete**: no question, it's gone from `Sub`, the
message under the toolbar says it's in the trash bin, and **Trash bin (1)** at the bottom of the
tree holds it, counted as **Trash bin (0/1)** (folders/macros). Click it: the details show when (your local time) and where from, its line, and no editor. Its
hotkey (give it one first, e.g. Ctrl+F11) does nothing and it's not in the quick menu.
Right-click it > **Restore**: it's back in `Sub`, in its old place, and its hotkey works again.

**O2. Folder gone.** Delete `Junk`, then delete `Sub` too. In the bin, right-click `Sub` >
**Delete permanently...** (it asks; confirm). Now restore `Junk`: a pop-up says its folder no
longer exists. **Recreate the folders**: `Bin test > Sub > Junk` is back.
Do it again and choose **Put it at the top level**: `Junk` is at the top level.

**O3. Name taken and drag.** Make a new macro `Junk` in `Sub`, delete it, make another `Junk`
there and restore the deleted one: it comes back as `Junk (2)` and the message says so. Drag a
macro onto **Trash bin**: it's moved to the bin.
*Long name:* name a macro with 100 characters (paste `aaaaaaaaaa` ten times), delete it, make
another with the same name and restore the first: the game doesn't freeze, and it comes back
named with 96 `a`s and ` (2)`. Export that macro and import the file into the same folder: the
preview offers it as a new name ending ` (2)` (or ` (3)`), and the import works.

**O4. Empty and saved.** Delete a couple of items, restart the game: they're still in the bin.
Right-click the bin > **Empty trash bin...**: it asks, then the bin is empty.

**O5. Turned off.** Untick the setting: Delete asks first and removes for good; items already in
the bin stay, and the bin still shows until emptied. Tick it again. Delete `Bin test` when done.

**Y1. Three ways in.** In the library, the last thing in the toolbar is a gear (a clear cog with
 six teeth and a hole, in the text colour, at every text size; not a sun-like shape): its tooltip says
"Settings: the same as this addon's page in Nexus > Options.". Click it: **Chat Messages
settings** opens, with the version, the links and the **General / Look and language / Library / Backups /
Restore** tabs; click
the gear again: it closes. Close the library, right-click the chat bubble icon: **Settings** is
at the end of the menu (under a line) and opens the window. In Nexus > Options > Keybinds, set a
key for **Show/hide Chat Messages settings**: it opens and closes the window, also while chat is
closed, and does nothing else in game. Clear the key afterwards.

**Y2. The same settings.** Open the window and the addon's page in Nexus > Options side by side:
- the page has a grey line "These settings are also under the gear in the library's toolbar.";
  the window doesn't;
- in the window, untick **Use a trash bin for deleted folders and macros** (Library tab): the page shows it unticked at
  once; tick it on the page: the window follows. Do the same with **Recently sent** and the
  **Language**;
- **Text size**: the window's note says "this one included" and the window's text changes size
  with it; the page's note says "(not this page)" and the page keeps Nexus' font.

**Y3. Buttons.** In the window, **Open macro library** opens the library; **Take the tour**
starts the tour (Skip it); **Add the example macros** asks "Add the examples again?" (or
"Replace the examples?") in the library window: answer **Cancel**.

**Y4. Pop-ups in both places.** Restore tab, click **Restore...** on a backup, in the window:
the confirmation opens and stays open until you click **Cancel** (it doesn't close by itself).
Do the same on the Nexus page. With both open side by side, click **Restore...** in each in
turn: the confirmation opens in the one you clicked, never in the other. Click into the game world, then into another addon's window,
while each one is up: report whether it closes.

**Y5. Advanced options.** With the box off, the window's General tab ends with **Advanced
options** unticked, and the Library tab's Map list section has no **Refresh map list** button;
tick it in the window: the button shows in the window and on the page, and the library's editor
gets its **Advanced** section. Untick it again.

**Y6. Window.** Resize and move the window, close it, restart the game and open it again: it
comes back where it was, at the same size (it's closed at start). Make it narrow: text and the
Backups tab's rows wrap, nothing runs off the edge. Open the error window (as in N1) while the
Settings window is in front: the error stays in front.

**Y7. Tabs and sections** (new, 2026-12-01). With **Advanced options** off, then on, in the
window and on the Nexus page:
- **General:** sections *Your library* (where the macros are saved, **Open macro library**,
  **Take the tour**), *Updates* (**Show what's new after each update** with a grey **(?)**),
  *Check my setup* (Y8), and *Advanced options* last;
- **Look and language** (renamed from "Text and language", 2026-12-04): *Text size* (the
  dropdown and its note), *Colours* (**Use Pie UI's colours in this addon's windows** with a
  **(?)**, session AA), *Language* (the dropdown), and *Your own language files* (the checkbox;
  ticked, its buttons and the folder text);
- **Library:** *Trash bin* (the checkbox, **(?)**, a grey line while it's on (none while it's
  off), and how many items it holds when it isn't empty), *Example macros* (the button and its tooltip), *Quick menu* (how to open
  it, **Recently sent** with **(?)** and **Clear the list** when it isn't empty), *Map list* (the
  count and date, **(?)**; **Refresh map list** only with the box on);
- each section has a title in the folder colour with a line under it, and some space above;
- hover each **(?)**: its tooltip has the long explanation and wraps (no text off the screen);
  in a narrow window a **(?)** that doesn't fit goes under its setting instead of off the edge;
- at the biggest text size, make the window narrow: the tab bar scrolls (arrows) instead of
  cutting tabs off, and nothing runs off the edge;
- pick the Library tab, close the window and open it again: it's still on Library (until the
  game restarts).

**Y8. Check my setup** (new, 2026-12-02). In the window's General tab, *Check my setup* shows a
grey line and **Check now**, and no list yet. Then:
- in game, click **Check now**: "Checked at <time>." and seven lines, each with a coloured word
  (OK green, Note yellow, Problem red, Later grey): Chat key, Squad Broadcast key, Game data
  ("You're in <this map>."), Addon folder (it may say "checking..." for a moment, then OK), Your
  library, Map list (with the count); the Nexus log has "Check my setup: OK". In the addon
  folder no `setup_check.tmp` is left;
- in Nexus > Options > Game Keybinds, clear **Chat** (note your key first), click **Check now**:
  the Chat key line is a red Problem saying where to set it. Put the key back, check again: OK;
- clear **Squad Broadcast**: with no squad broadcast lines in your macros it stays OK (with a
  grey line saying it's only for broadcast lines); add a squad line with **Broadcast** ticked to
  a macro and check again: a yellow Note naming 1 macro. Undo both;
- with **Advanced options** off and a macro linked to a text file (session K), a yellow
  "Advanced options: off" line names how many; with the box on it's gone;
- at character select, click **Check now** on the Nexus page: Game data says Later ("check again
  in game"); nothing is typed and no key is pressed;
- at the biggest text size, in a narrow window: the lines and their grey details wrap, nothing
  runs off the edge.

**Y9. Channel names after macros.** *(new, 2026-12-02)* In the Library tab, the first section is
*How macros look* with **Show each macro's channels after its name** (unticked) and a **(?)**
whose tooltip explains it. Before ticking it, the tree and the quick menu look as before. Tick it:
- in the tree, each macro has its channels in grey after its name (and hotkey): `Say  [Ctrl+F1]
  [Say]`, `Two  [Say + Party]` (or whatever its two channels are), `Whisper  [W: <your name>]`;
  folders have none. Add a squad line with **Broadcast** ticked to a macro: `[... + Squad
  broadcast]`. Give a macro lines in five different channels: three are named, then "+ 2 more";
- the grey text sits right after the name, on the same baseline, at every text size (M1);
  change the text size with the box ticked: it moves with the name, never overlapping it;
- a favourite (`*`), a search match (yellow highlight on the name, "(found in its lines)"),
  and a macro whose hotkey is off ("needs Ctrl/Alt/Shift", F7) all still read right, with the
  channels after them;
- with **Advanced options** off, a macro linked to a text file (session K) shows the channels,
  then "(advanced option)";
- make the library narrow: the tree's sideways scrollbar reaches the end of the longest grey
  text;
- dragging a row, clicking it, right-clicking it and the hover preview all work as before;
- edit a macro's line channel: its grey text changes within half a second;
- open the quick menu: each macro shows its channels after its name too (in its colour), in the
  folders, Favourites, Recently sent and the search results;
- untick the box: the grey text is gone in both places. Tick it and restart the game: still on.

**I1. Time and random.** `/s It's {time} on {today}, roll {random 1 6}`: the real time and date;
send it a few times, the roll stays 1-6. Note the date format as sent (question: is the weekday
in your Windows language, and is the format what you'd want?).

**I2. Removed placeholders.** `{txt}` and `{json}` were removed. Change `Fill`'s line to
`/s hello {txt names.txt}`: a red note under the line says they aren't available any more. Click
**Send now**: nothing is sent, and the error window says `Line 1: {txt} isn't available any
more: edit this line to remove it.` The same with `{JSON id https://api.guildwars2.com/v2/build}`
(any case). `/s {txts a}` is sent as typed (only those two names are refused). Hover
**Placeholders (?)**: neither is in the list.

**I3. Left alone.** `/s {smile} meet at [&BDAEAAA=]`: `{smile}` arrives as typed, and the code
arrives as a clickable waypoint link.

**I4. Too long once filled in.** Make `Fill`'s line 180 characters (paste `1234567890` 18
times) followed by ` {today}`: the counter shows `~` before the number. **Send now**: refused,
the error window says it's too long, nothing sent.

**I5. Map name.** `/s Hello from {map}`: sends the map name, also right after you arrive on a
map you haven't visited this session.

**I7. Typing while it prepares.** Close the game, delete `maps.json`, start it again and, as soon
as you're on a map, send `/s Hello from {map}`; while the status says "Preparing...", open chat
and start typing (if "Preparing..." is gone too fast to catch, mark this skipped). The send stops (error window: "A text box is open") and
**your chat box stays open with your text**. The error window doesn't take your typing away.

**I8. A damaged map cache.** Close the game. In `maps.json` in the addon folder, change
the number after `"format":` to `"x"` (with the quotes) and save. Start the game and enter a map: no error, and
`/s Hello from {map}` still sends the map name (the cache is rebuilt).

**I9. Map names in another language.** Set the addon's language to **Deutsch** (Q2) and wait about
10 seconds: in Lion's Arch, `/s Hello from {map}` sends `Löwenstein`, and the map search finds
`löwen`. Switch back to English: after a few seconds the names are English again.

**J1. Export.** Right-click `Say` > Export > **Save as a .json file**, twice: `exports\Say.json`
and `exports\Say (2).json` appear and the status names the file, with an **Open exports folder**
button under it that opens the folder (it goes away with the message). The toolbar's **Import
and export** > **Exports folder** opens it too. **Save as a .txt file** and
**Copy the lines as text** give the raw lines, one per row (paste into Notepad to check).

**J2. Import with conflicts.** *(advanced option: Keep hotkeys)* Right-click the `Test` folder > Export > **Copy to the clipboard**.
Then the toolbar's **Import and export** > **Import...** > **Paste from clipboard**, with `Test`'s parent as the target. The
preview shows `Test` as "goes into the existing folder" and the macros as conflicts. **Keep
hotkeys** is unticked and the preview shows no hotkeys. Tick it: each macro with a hotkey shows it
after its name (`Name  [Ctrl+F1]`). Click **Paste from clipboard** again: **Keep hotkeys** is
unticked again. Set `Say` to Replace (it's marked **YOUR HOTKEY GOES**: it has Ctrl+F1 from F1,
and the copy comes without it) and one other macro to Skip, and click **Import selected**. The
result matches the preview, and the imported macros (`Say` too) have no hotkeys.

**J3. Undo.** **Undo import**: the library is exactly as before (names, lines, hotkeys, filters).

**J3b. Choosing items.** Copy `Test` to the clipboard again and paste it into the Import window.
Every row has a checkbox, all ticked. Untick `Test`: everything inside unticks, rows say "not
selected", and the summary counts them. Tick just `Say`: `Test` ticks again with "[some]", and
only `Say` is ticked inside. Taken names show **NAME TAKEN** with their choice box. **Deselect
all**: **Import selected** is greyed out. **Select all**, then untick one macro and click **Import
selected**: everything but that macro arrives. **Undo import**.

**J4. Files and folders.** Copy `Say.json` into `imports\` and open **Import...**: it's listed and
loads when clicked. Make a folder in `imports\` with `.txt` files in two levels of sub-folders,
and import it into the deepest test folder (level 6): the preview leaves the too-deep folders
out, or with "Move the contents of too-deep folders up a level" ticked, their macros land one
level up. In the path box, paste a path with quotes (Explorer's "Copy as path") and press Enter:
it loads.

**J5. Focus.** **Open imports folder**: Explorer opens. Back in the game: keys and Tab work.
With the Import window open, hotkeys still work, and typing in its path box doesn't trigger them.

**J6. Trash bin stays out.** With something in the trash bin: right-click a folder > Export >
the menu says items in the trash bin aren't exported; **Export all**'s tooltip and the message
after exporting say the same. Then copy `macros.json` from the addon folder into `imports\` and
open it in the Import window: a warning says its trash bin isn't imported, and the preview shows
only the library. Cancel.

**J7. A whole library.** *(advanced option)* Copy `macros.json` from the addon folder into `imports\` and rename the
copy `Alex.json` (pretend a friend sent it; give one of its macros a hotkey first). Also copy
`macros.json.bak` into `imports\`. Open **Import...** and pick **A whole library**: the list shows
only `.json` and `.bak` files (no folders or `.txt`). Click `Alex.json`:
- step 2 asks for the new folder's name, filled in as `From Alex`; the "Import into" box and the
  "name is taken" choices aren't shown;
- the preview has one new folder, `From Alex`, with your whole library inside it, in order;
- **Keep hotkeys** is unticked; a warning says its trash bin isn't imported (if yours has items).
Rename it `Friend`, click **Import selected**: a top-level `Friend` folder holds the copy, with no
hotkeys and no text file links. Import `Alex.json` again with the name `Friend`: the preview
marks it NAME TAKEN, "new, as "Friend (2)"". Click `macros.json.bak`: it loads, named
`Imported library`. Pick a `.txt` file's path in the path box: refused ("A library file is a
macros.json..."). If your library is 6 folders deep, the deepest folder is shown as too deep (it
would be 7 deep inside the new folder). Switch back to **Macros**: the list shows `.txt` files and
folders again. **Undo import** removes the copies. Close and reopen the Import window: it's on
**Macros**.

**J8. A file that isn't UTF-8.** In Notepad, write `/s Käse für dich` and **Save as**
`imports\ansi.txt` with Encoding **ANSI**. Open it in the Import window: a warning says it isn't
saved as UTF-8, and the preview's macro has `�` (or `?`) where `ä` and `ü` were. Import it,
then rename any macro: no "couldn't be saved" message. Right-click the imported macro > Export >
**Save as a .json file** and **Copy to the clipboard**: both work, and the game stays open.
**Undo import**.

**J10. Preview marks.** *(advanced option: Keep hotkeys)* Give `Say` the hotkey Ctrl+F1. In `Test`, make these macros: `Old`
with the line `/s {txt notes.txt}`; `Key` with the line `/s key` and the plain hotkey F8; and
`Plain` with hotkey Ctrl+F1 too (yes, the same as `Say`) and the line `/s plain`. Export `Test`
to the clipboard, then delete `Old` and `Key` and change `Plain`'s hotkey to Ctrl+F2. **Paste
from clipboard** with `Test`'s parent as the target, and set macros to **Replace**:
- `Old` is marked **REMOVED PLACEHOLDER**, and a line above the preview counts it.
- Tick **Keep hotkeys**: `Key` (a new macro) is marked **KEY WITHOUT CTRL/ALT/SHIFT**; it would
  keep F8. `Plain` (Ctrl+F1, as `Say` has) is marked **COMES WITHOUT ITS HOTKEY** and **YOUR
  HOTKEY GOES**. Each mark has its line above the preview; hover each mark: a reason shows.
- **Import selected**: `Plain` has no hotkey now, `Say` keeps Ctrl+F1, and the line with **Undo
  import** says 1 replaced macro has no hotkey now, or a different one. Select `Old`: the red
  note shows under its line, and **Send now** refuses it. **Undo import**.
- Set macros to **Keep both (rename)** and paste again: `Plain (2)` is marked **YOUR HOTKEY**
  (it keeps it if imported). Close the window without importing. Delete `Old`, `Key` and `Plain`
  if they're still there.

**J11. Export a selection.** Select the `Test` folder and pick **Import and export** > **Export
some...** in the toolbar: the **Export** window opens with `Test` and everything in it ticked, and the count says
how many. Untick one macro inside `Test`: `Test` shows **[some]**. Tick `Say` (outside `Test`) and
a macro inside a sub-folder somewhere else: its folders tick too. Type `My pick` as the file
name and **Save as a .json file**: the window and the library say `Exported to ...My pick.json`;
save again: `My pick (2).json`. Open **Import...** with that file: the preview has exactly the
ticked items, in their folders, and nothing else. Close it without importing. Back in the Export
window, **Copy to the clipboard** and paste into **Import...**: the same. **Deselect all**: the
count is 0 and the save buttons are greyed out. Right-click a macro > Export > **Choose more to
export...**: the window starts again with only that macro ticked. While the window is open,
rename and delete a ticked macro in the library: nothing breaks, and the deleted one isn't
exported. Keys and Tab still work in the game afterwards.

**J13. Where it came from.** Right-click `Say` > Export > **Copy to the clipboard**. Open
**Import...** > **Paste from clipboard**: **Note where it came from** is ticked (with Advanced
options off and on). Import (keep both): the new `Say (2)`'s note starts with `Imported <today's
date and time> UTC from the clipboard.`, in UTC (compare with the clock in Windows: UTC is
not your local time), above the note `Say` had. Export `Say (2)` to the clipboard and import it
again: the new copy has one such line, with the new time (the old one is replaced, not stacked).
Give a macro a note of 10 full lines (paste the same long sentence until the editor stops),
export and import it: it's marked **NOTE SHORTENED**, with a line above the preview counting it;
after the import its note starts with the line and its end is cut. Untick **Note where it came
from** before importing: the notes come as they were. Load a `.txt` from `imports\`: the line says
`from a text file.` Switch the language to German and import again: the line is in German, and
importing that macro once more (still in German) replaces it. Give a macro the note
`Raid starts 2026-12-10 20:00 UTC`, export and import it: that line stays, below the new one.

**U7. Grab handles in the tree.** *(new, 2026-12-01)* In the `Test` folder:
- every row has a dotted handle at the tree's left edge, in one column whatever the depth;
  hover it: it lights up and says "Drag to move it"; clicking it selects the row;
- drag a macro by its handle over a folder's middle: the folder is framed and lightly filled,
  and the tooltip says "Into <folder>"; over the top or bottom of a row: a line between the rows
  and "Above <name>" / "Below <name>". Drop: it moves there. Dragging by the name still works
  the same way;
- *(re-check, 2026-12-02)* drag a handle straight down the handle column and let go over
  another row's handle, and over the empty indent left of a deep row's name: the marker shows
  there too, and the item moves (this failed in A2 with the `fe94522` build);
- drag a folder by its handle into its own sub-folder: no marker, the tooltip says why in red,
  and dropping does nothing;
- drag onto the empty space under the tree: a line under the last row, "At the end of the top
  level"; onto the **Trash bin** (bin on): it's framed, "Into the trash bin", and the item goes
  to the bin (restore it);
- type a search, or tick **Only active...**: the handles are faded, don't drag, and hovering one
  says to clear the search or untick the box;
- with a long name deep in folders, scroll the tree sideways: the handles scroll with the rows
  and stay lined up; at the biggest text size the handles grow with the text.

**N1. Looks and buttons.** In the library, make a second folder called `test` next to `Test`:
an error pop-up opens over the name box with the error (wrapped, not cut off), "What you did:
Created a folder named "test" in ...", **OK** and **Copy to clipboard**. Click Copy to
clipboard ("Copied." shows), paste into Notepad: the version with its build stamp, time, what you did, the error and
"In game: ..." are there (paste it in your report). *(new, 2026-12-03)* The first line also has
"Nexus" and a version (compare with Nexus' own version), and the next line is "System: Windows
10.0.... ; Nexus language en, addon en" (on Linux: "Wine ... on Linux ..."). OK: back in the name box.

**N2. Queue and the game.** Give macros `Say` and `Two` the hotkey Ctrl+F9, and two other macros
Ctrl+F10 (all active here). Close the library and press Ctrl+F9 twice, then Ctrl+F10: a Nexus
alert shows each time, and the error window appears without taking focus. While it's open the
game keeps all its input (move, click to target, turn the camera, skills). It says "Error 1 of
2" (the repeated Ctrl+F9 is kept once); OK shows the next one, OK again closes it. Put the
hotkeys back afterwards.

**N3. Text size.** At the biggest text size the error window and its text get bigger and nothing
is cut off.

**N4. Report it on GitHub.** *(new, 2026-11-30)* Make an error (N1's `test` folder). Click **Copy
to clipboard**: a small **Report it on GitHub?** window opens in front of the error window, in
the middle of the screen, saying the error is copied, that the form opens in your web browser
(a GitHub account is needed) and that in full screen the browser opens behind the game. Then:
- click the error window or the library: the question stays in front; **Not now** closes it,
  and the error window is still there;
- **Copy to clipboard** again: it asks again; **Open the bug report form**: the browser opens
  `github.com/Marthisdil/GW2_Chat_Messages/issues/new?template=bug_report.yml` (the **Bug
  report** form; nothing from the error in the address) and the question closes. Paste with
  Ctrl+V into **Error report**: the copied text is there. Don't submit it;
- in windowed full screen and in full screen: the game keeps its keys and mouse after
  switching back (Alt+Tab); nothing was typed into the game;
- make a duplicate name in the **New folder** box (the error shows inside it), **Copy to
  clipboard**: the question waits until you click **OK** in that error, then opens;
- at the biggest text size: the window and its buttons fit.

**N5. Check my setup from a failed send.** *(new, 2026-12-02)* Clear **Chat** in Nexus > Options
> Game Keybinds (note your key first) and send a macro from the library:
- the error window has a grey line about Check my setup and the send log, and the **Check my
  setup** and **Send log** buttons (an error that isn't a send, like N1's `test` folder, has
  none of them);
- **Copy to clipboard**, paste into Notepad: after "In game: ..." comes "Setup check:" and the
  list, one line each, with "Problem: Chat key: not set in Nexus - ...", then "Last sends (newest
  first):" with this send as "Failed" (or "Refused") and the reason, and up to 9 earlier sends;
- **Send log** opens the Send log window in front (session Z), with this send at the top;
- close the Settings window, click **Check my setup**: it opens in front at the **General** tab,
  scrolled to *Check my setup*, with the list just checked (Chat key: Problem). With the window
  already open on another tab, the button switches it to General;
- put the Chat key back, send again: it works.
