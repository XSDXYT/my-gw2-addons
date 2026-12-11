# Performance: keeping the game's frame rate

The addon draws inside the game's frame: everything `AddonRender` (and the options page, the
Quick Access menu and the WndProc hooks) does is time the game waits for. The goal (owner,
2026-11-27) is that loading the addon costs no frames you can notice, with the library closed
or open, while sending, and with a big library.

## What runs on the render thread

Every frame, `Ui::Render`:

- polls the sender (`Sender::StatusSeq` first: no copy, no lock, unless a send ended), the
  keybind flags and the hotkey queue;
- works out where you are (MumbleLink, no file or network);
- checks results from the background: the last `macros.json` save, backups, the Restore tab's
  reads;
- checks a couple of link files (a round each second; a file is only read when it changed);
- draws the open windows. The tree draws only the rows in view (one out of view only reserves
  its measured height, `RowOutOfView`; an open folder's children are still walked, cheaply), with
  cached row labels and a cached search; the quick menu
  uses a cached "active here" list and a cached search. Both searches look in folded text kept
  per node (`Search::FoldCache`): a node is folded again only when one of its texts changed, so a
  key typed in a search box, an edit to one line or the twice-a-second refresh no longer folds
  the whole library (with 1,046 macros: 0.95 ms a search before, 0.32 ms after). A node is
  checked by a fingerprint of its texts, not a copy of them, and while the library's
  generation hasn't changed (`FoldCache::SetGen`: `s_TreeGen`, and the language) a search checks
  only one node in eight, a different eighth each time: a change that skipped `MarkDirty` is
  still found within 4 s, and any `MarkDirty` checks every node again. The search itself still
  runs twice a second. With the CPU's caches emptied first, as the game leaves them, a search of
  1,046 macros went from 0.72-0.98 ms to 0.46-0.71 ms (2026-12-05); in game it measured 2.2-3.5
  ms before (X6 with `aa8bd12`). The rest is the search reading every folded text. The cache is
  filled ahead of the first search (`FoldCache::Warm`, `WarmSearch` in `Ui.cpp`): 32 nodes a
  frame while the library or the quick menu is open, listed again after each library change;
  before, the first search folded all 1,065 macros in one frame (2.6 ms, X6 with `b01dbfd`).
- Saves and backups: the tree is copied a slice a frame (`MacroTree::TreeCopier`, about 0.25 ms
  a frame, three or four frames for 1,046 macros); the writer thread turns the copy into JSON
  (6-8 ms on the render thread before, 2026-12-05).

It never writes a file. The only file work left on the render thread is reading a link file that
changed, and the actions you click (import, export, restore), which you'd wait for anyway.

## Rules for changes

1. **No disk, network or slow lock in a frame.** Writes go to `Storage::Post` (the writer
   thread). Reads that can wait go there too, with the result picked up on the render thread
   under a small lock (see the backups in `Ui.cpp`). The network is only used on MapNames' own
   thread.
2. **A lock the render thread takes is never held during file or network work.** Copy under the
   lock, then do the slow part (MapNames' `SaveOutsideLock` is the pattern).
3. **No whole-library work every frame.** A loop over the tree, a search, or strings built per
   macro is cached: key it on what it depends on (`s_TreeGen` for the library, the map and mode,
   the language, the text typed) and rebuild it at least every `kCacheRefreshSec` (0.5 s). Any
   change that alters the tree must go through `MarkDirty()` so `s_TreeGen` moves.
   This is also a memory-safety rule: the link round (`s_LinkRound`) keeps `Node*` pointers
   only while `s_TreeGen` is unchanged, so a change that frees nodes without `MarkDirty()`
   would leave it pointing at freed memory.
4. **Spread bursts.** Work that grows with the library or the number of links runs a few items
   per frame (link files: `kLinksPerFrame`).
5. **Avoid per-frame allocations in hot paths** when it's easy: reuse a vector, return a const
   reference, skip a copy when nothing changed.
6. **Writer jobs only touch what they were given** and `Storage`/`Backups`: never the tree,
   ImGui or another module's state.

## Checking a change

- **The PR body** has a line "Render-thread budget: ..." for every code PR: what the change adds
  to a frame (and why it's cheap or cached), or "no change".
- **Code review** (`/code-review`) looks for file, network or lock work reached from
  `AddonRender`, the options page, the Quick Access menu or a WndProc hook, and for loops over the
  library without a cache.
- **In game:** the checks in `docs/in-game-tests.md` that say "without a stutter" (P9, R8, K7)
  with a big library, and a recording with the frame recorder (below, session X).

## The frame recorder

A tool for the owner, to measure the addon in game instead of guessing. *(`src/Perf.*`, the
rules, tested by `tests/PerfTests.cpp`; `src/PerfRecorder.*`, the timing and the file;
`tools\perf_report.ps1`, the summary.)*

- **Only in builds made on the owner's PC.** The `.vcxproj` defines `CHATMSG_PERF_RECORDER`
  unless the build runs on GitHub Actions (`GITHUB_ACTIONS`), or `/p:ChatMsgNoPerfRecorder=true`
  is passed (CI passes it too). So no published release has it: not Rel, not Beta, and not the
  Dev pre-releases (owner, 2026-11-28). `tools\check_no_recorder.ps1` looks for its marker text
  in every DLL CI builds, and the Release workflow runs it before publishing. Without the define
  `PerfRecorder.h` is empty inline functions and nothing of it is in the DLL. Any version
  channel works: a local build keeps it when `Version.h` says Beta or Rel (owner, 2026-12-02;
  it needed a Dev version before), like the test checklists.
- **Behind Advanced options:** on the options page (General tab, under the Advanced options
  box), only while the box is on. Turning the box off stops a recording.
- **What it measures, every frame while recording:** the game's frame (from one `AddonRender`
  to the next), the addon's time in it (`AddonRender`, the options page and the Quick Access
  menu), and the sections: languages, poll (sender, map, link files, hotkeys), library window,
  quick menu, other windows, saves (saves, backups, map list check), options page, and the test
  checklist windows (`tests_ms`: timed but left out of the addon's time, `Perf::Counted`, since
  they're open while testing and no player's game has them; 2026-12-05). Since 2026-12-05 also
  the game's cursor (`cursor_ms`: `GameCursor::NewFrame`, with a `new cursor` event when its
  thread measured one not seen before; since 2026-12-07 `GetCursorInfo` and the measuring
  both run on that thread, so `cursor_ms` is only reading its answer) and the search (`search_ms`: both searches, timed inside the
  library or the quick menu, so `perf_report.ps1` doesn't add it to them: `Perf::Nested`). The
  report shows what's left as **in no part**: the addon's time outside every section. The
  recorder's own once-a-second work (the second's row) isn't counted as the addon's. Also the
  slowest pass through the hotkey hook (`Hotkeys.cpp`) each second (not Sender's hook: its
  passes are the send steps, mostly the game handling our keys). Not recording costs one `bool` check
  per scope.
- **The file:** `<addon>\perf\perf_YYYY-MM-DD_HH-MM-SS_UTC.csv` (`..._SS_2_UTC.csv` for a
  second one started in the same second). A `#` line (version, build,
  limit), the column names, then rows:
  - `second`: once a second: frames, game and addon avg/max/99th percentile (ms), frames over
    2 ms in the addon, each section's average, the hotkey hook's maximum (us), and what the player
    was doing (gameplay, map id, library open, quick menu open, sending, macro count);
  - `spike`: a frame where the addon took over 2 ms or the game over 50 ms (at most 20 a
    second), with its sections;
  - `event`: library or quick menu opened or closed, send start and end, map change, gameplay
    on or off, a macros save handed to the writer, a backup, **Mark** (numbered), and the stop.
  The rows are built on the render thread and written by the writer thread (`Storage::Post`,
  `Storage::AppendText`) once a second. A failed write stops the recording.
- **Stops by itself** at the chosen length (5, 10, 30 or 60 minutes), at 50 MB, when the addon
  unloads, or when Advanced options are turned off. The options page shows a live line while it
  runs and the last file's name and how it stopped.
- **Asks about the sample library first.** **Start recording** doesn't start yet: it asks
  whether to add the sample library (**Add it, then start**, **Start without it**, **Cancel**),
  or, if it's there, just whether to start. Nothing is recorded until it's answered, so the
  question's frames aren't in the file. With **Add it, then start** the sample is added before
  the next library draw, saved at once, and the recording starts once that save is done plus
  2 seconds (`PerfSampleStep` in `Ui.cpp`), so neither the save nor the caches being rebuilt
  are in it. Turning Advanced options off while it waits starts nothing.
- **The sample library** (`src/PerfSample.*`, tested by `tests/PerfSampleTests.cpp`): a
  made-up top-level folder **Perf sample library**, 1,046 macros in 163 folders, every level
  down to 6 (Area 01 open all the way, so the tree has many rows to draw). 1-5 lines a macro and
  some with 20, long lines near the limit, `{time}`, `{random 1 100}` and `{map}`, notes, game
  mode and map filters on folders and macros, and 22 hotkeys (Ctrl+Alt+Shift with F1-F12 and
  Num 0-9; one the player already uses is skipped, since a shared key sends nothing; the macros
  with one have no filter of their own, so they work on every map). Its lines only go to party, squad without the broadcast, or a whisper to "Perf
  Nobody 1" (no such character can exist), so a send never reaches public chat. It's found by
  its name, added only once, and it's an ordinary folder after that: delete it when done. Like
  the recorder it's only compiled in with `CHATMSG_PERF_RECORDER` (and in the unit tests,
  `CHATMSG_UNIT_TESTS`); its texts are translated like the recorder's.
- **The summary:** `tools\perf_report.ps1 -Dir <addon>\perf` (the last one written) or `-File`:
  game and addon averages and maxima, the addon's share of the frame, frames over 2 ms, the
  sections, the same by what the player was doing, the slowest frames with the events around
  them, and the marks.
- Not in the changelog or the screenshots: players never get it. The wiki's **Frame rate** page
  (`docs/wiki/Frame-Rate.md`, owner, 2026-11-28) describes it as how the addon is measured,
  with the method (in-game check X6) and, once X6 has run, the results. Keep that page in step
  when the recorder, the sample library or the rules above change.

## The test checklists

The In-game tests and Screenshots needed windows (`docs/design.md`, "Test checklists") use the
same local-only define as the recorder, so no published release has them. While both windows
are closed the only per-frame cost is one compare (`ChecklistStep`, for a waiting save). The
lists come from the DLL's resources, parsed once; the marks are read and written on the writer
thread.
