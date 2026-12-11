# Frame rate

Nexus addons are drawn inside the game's own frame, so any time an addon spends drawing is time
the game waits. My goal for this addon is that loading it costs no frames you can notice: with
the library closed or open, while a macro is being sent, and with a big library. This page
explains how the addon is built for that, how I measure it in game, what the measurements
showed, and how I keep it that way.

**In short:** in a 10-minute test with a library of 1,065 macros, the addon took **0.038 ms of
a 17 ms frame while you play** (about 0.2%), **0.96% of the frame over the whole test**, and
never more than 3.2 ms in any single frame. Getting there took six recordings and five rounds of
fixes, described [below](#how-the-testing-went).

## What the addon does in each frame

Every frame, the addon:

- checks whether a macro being sent has finished, and whether one of its keys or hotkeys was
  pressed;
- works out where you are (map and game mode, from the game's MumbleLink data, with no file or
  network use);
- picks up results from the background: a save that finished, a backup, the map list, the size
  of the game's cursor;
- checks a couple of [text file links](Advanced-Options) (a round each second; a file is only
  read when it changed);
- draws its open windows. With the library closed and the quick menu shut, that's nothing.

## The rules it follows

- **No disk or network in a frame.** Saving your macros, settings and backups is handed to a
  background thread of its own (the "writer"), so a slow disk or Dropbox never holds up a frame.
  Reads that can wait go there too. The GW2 API (map names) is only used on its own thread.
  The only file work left in a frame is what you click (import, export, restore), which you'd
  wait for anyway, and reading a linked text file that changed.
- **No waiting on the background.** When the frame needs a result from a background thread, it
  only takes a quick look: the background never holds the frame up while it reads or writes a
  file or waits for the network.
- **No slow Windows calls in a frame.** Asking Windows about the mouse cursor (so tooltips stay
  clear of it) can take many milliseconds while the game changes its cursor, so a thread of its
  own asks ten times a second and the frame only reads the answer.
- **Nothing walks the whole library every frame.** The tree's rows, the search results and the
  quick menu's list of what's active here are worked out once and kept. They're only worked out
  again when the library, your map or mode, the language or the search text changes (and at most
  twice a second).
- **Only the rows you can see are drawn.** In the library's tree, a row scrolled out of view only
  keeps its place, so a library of a thousand macros costs about the same as one screenful.
- **Bigger jobs are spread out.** Work that grows with the library, like checking many linked
  text files, does a few items per frame. Saving copies the library a slice per frame; turning
  that copy into the file happens in the background.
- **Searching doesn't start from scratch.** The text a search looks in is kept for each folder
  and macro, and only worked out again for one you changed, so typing in a search box doesn't
  redo the whole library each time. While the library or the quick menu is open, that text is
  prepared a few dozen macros a frame, so even the first search finds it ready.
- **No needless copies.** Lists are reused from frame to frame where that's easy.

Every change to the addon's code is checked against these rules: the pull request says what the
change adds to a frame ("Render-thread budget: ..."), and the code review looks for disk,
network or waiting in a frame and for loops over the library without a kept result.

## How it's measured: the frame recorder

To measure the addon in game instead of guessing, the developer builds have a **frame
recorder**. It's only in builds made on my own PC: **no published release has it** (not regular
releases, betas or Dev pre-releases). Every build GitHub makes is checked for it before it's
published.

While it records, for every frame it notes:

- how long the game's whole frame took, and how long the addon took within it;
- the addon's parts: the languages, the checks above, the library window, the quick menu, the
  other windows, saving, the options page, the game's cursor, and the search (timed on its own
  inside the library and the quick menu);
- the slowest pass through the addon's hotkey reader each second (it reads your key presses, so
  it must never slow them down);
- what you were doing: in game or not, the map, whether the library or the quick menu was open,
  whether a macro was being sent, and how many macros there were.

Each second becomes one line of a file (the frames, the average, the slowest and the 99th
percentile, frames where the addon took over 2 ms). Slow frames are written out on their own,
with their parts, and so are events such as opening the library, sending a macro, a map change,
a save or a new game cursor. The lines are written by the background thread once a second, so
the recorder doesn't slow the frames it measures, and its own once-a-second work is left out of
the numbers. The test checklist windows (only in my builds) are timed but not counted as the
addon's. It stops by itself after the chosen time.

The addon's time that falls outside every timed part is shown as **"in no part"**. That line
matters: when slow frames show up there, something untimed is slow, and a new timed part is
added to find it (this is how the cursor problem below was found).

### The sample library

A real library can be small, so the recorder offers to add a **sample library** first: about
1,050 made-up macros in 163 folders, six levels deep, with long lines, placeholders, notes,
filters and a few hotkeys. Its lines only go to party, squad (without the broadcast) or a
whisper to a name no character can have, so a test send never reaches public chat. It's added
before the recording starts and saved first, so the save isn't in the numbers. It's an ordinary
folder after that, and is deleted when the test is done. With my own macros next to it, the
library in the test had 1,065 macros.

### The method

The test runs for 10 minutes with the sample library, and a **Mark** is put in the file before
each step:

1. two minutes of normal play with everything closed (the cost of just having the addon loaded);
2. the library open: clicking through folders and macros, typing in the search box and
   clearing it, then a minute of play with it left open;
3. the quick menu opened a few times (by its key and from the Nexus bar), and searched once;
4. five macros sent: from the library, from the quick menu and by a hotkey, one of them long;
5. a macro changed, so it's saved, and the options page opened for a moment;
6. everything closed, and play until the recording stops.

The sample library is five to ten times a big real one, so if it passes, a real library does.
A script (`tools\perf_report.ps1`) then sums the file up: the game's and the addon's average
and slowest frame, the addon's share of the frame, how many frames it took over 2 ms, each
part's average, the same numbers for each step, and the slowest frames with what happened
around them.

It passes when:

- the addon's average stays under 1% of the frame;
- no frame has the addon over 2 ms (a slow frame whose parts don't add up to it is the computer
  pausing the game, not the addon);
- the hotkey reader never takes over 1 ms;
- no step is much slower than plain play: not with the library open, and not while sending.

All recordings below were made on the same PC, in the same kind of play, at about 59 frames a
second (about 17 ms a frame).

## Results

The recording that passed was made with build `b01dbfd` on 2026-12-07: 601 seconds, 35,318
frames, 1,065 macros.

| | |
|---|---|
| The game's frame, on average | 17.02 ms (59 fps) |
| The addon, on average over the whole test | **0.163 ms (0.96% of the frame)** |
| The addon's slowest frame | 3.18 ms (the first search; fixed since, see below) |
| Frames where the addon took over 2 ms | 1 of 35,318 |
| The hotkey reader's slowest pass | 0.045 ms (45 microseconds) |
| Game frames over 50 ms (the game's own hitches) | 40, with the addon over 2 ms in none of them |

By what was going on:

| What you were doing | Time | The addon a frame | Share of the frame | 99th percentile (typical second) |
|---|---|---|---|---|
| Playing, library closed | 444 s | **0.038 ms** | 0.23% | 0.11 ms |
| Playing, library open | 146 s | 0.548 ms | 3.2% | 1.01 ms |
| Playing, library open, sending | 2 s | 0.637 ms | 3.7% | 1.17 ms |
| Loading screen or character select | 4 s | 0.022 ms | 0.1% | 0.16 ms |

Where the time went, averaged over the whole test: the library window 0.110 ms, the other
windows 0.031 ms, the per-frame checks 0.007 ms, the quick menu 0.004 ms, saving 0.002 ms, the
search 0.001 ms, the game's cursor 0.000 ms (it's on its own thread now), and 0.008 ms in no
part.

**What this means for you:** while you play with the library closed, the addon costs about four
hundredths of a millisecond a frame, far too little to change your frame rate. With the library
window open it costs about half a millisecond a frame. At 60 fps that's about 3% of a frame, so
on a busy screen it could, at most, cost a frame now and then; I accepted it for now, and it's
the next thing to work on ([below](#keeping-it-that-way)).

The one slow frame (3.18 ms) was the very first search, which had to prepare the search text of
all 1,065 macros at once. Since build `31a57e7`, that text is prepared a few dozen macros a frame
while the library or quick menu is open, so the first search finds it ready.

The sample library is far bigger than most real libraries. With a few dozen macros, the library
window has fewer rows and less to search, so it costs less; I haven't made a separate recording
with a small library yet.

## How the testing went

The rules above were in the code before the first recording, but the recordings still found
five problems, each one hidden behind the last. Each time, I read the report, found which part
the slow frames were in, fixed that part, and recorded again with the same steps.

| Build | Addon on average | Frames over 2 ms | Slowest | What the recording showed | The fix |
|---|---|---|---|---|---|
| `53ef2ff` | 0.745 ms (4.45%) | 4,969 | 8.2 ms | The library window took 2.6 ms a frame when open: it drew every one of the 1,065 rows, even those scrolled out of view. | Draw only the rows in view. |
| `864a8bf` | 0.300 ms (1.77%) | 147 | 22.2 ms | The library open was down to 0.6 ms. Left: a save that turned the whole library into a file in one frame (5.9 ms), a search that read every macro's text each time (about 2 ms a key and twice a second), and the test checklist windows counted as the addon's. | Saves copy the library a slice a frame and write the file in the background; the search keeps each macro's prepared text; the test windows are timed apart. |
| `aa8bd12` | 0.214 ms (1.27%) | 120 | 13.4 ms | The search still took 2 to 3.5 ms twice a second while text was in the box, and about 110 slow frames were in no timed part. | The search checks a short fingerprint of each macro instead of re-reading its text; the cursor and the search got timed parts of their own. |
| `9b2c948` | 0.221 ms (1.31%) | 127 | 42.3 ms | The search was fixed (0.001 ms). All the slow frames were now in the new cursor part: measuring a new game cursor's picture took up to 42 ms. | Measure new cursors on a background thread. |
| `2912e26` | 0.195 ms (1.16%) | 78 | 19.5 ms | Still the cursor part: just asking Windows which cursor is showing took up to 19 ms while the game changed it. | Ask only from the cursor's own thread; the frame reads a number. |
| `b01dbfd` | **0.163 ms (0.96%)** | **1** | 3.2 ms | **Passed.** One slow frame from the first search. | Prepare the search text ahead of the first search (`31a57e7`). |

While you play with the library closed, the addon's cost went from 0.295 ms a frame in the
first recording to 0.038 ms in the last, about eight times less (the first two recordings also
counted my test checklist windows, so part of that drop is the measuring, not the addon); with
the library open, from 2.6 ms to 0.55 ms. The hotkey reader stayed far under its 1 ms limit in every recording (at most
0.12 ms).

A few things I learnt on the way, which now guide every change:

- **Measure the parts, not just the whole.** The cursor problem was invisible until the time
  "in no part" was split into new timed parts.
- **Windows calls can be slow at the worst moment.** Something that takes microseconds most of
  the time can take tens of milliseconds while the game is busy with the same thing.
- **The first time matters.** Caches make the second search free, but the first one still has to
  fill them, so the filling is now spread over frames.
- **A big test library finds problems early.** Every problem above grew with the library's size,
  so the 1,065-macro sample library made them obvious.

## Keeping it that way

Not costing the game frames is a standing rule for this addon, not a one-time test:

- **Every change** follows the rules above. The pull request says what it adds to a frame, and
  the code review checks it.
- **The recording is run again** after any change that adds work to a frame, touches the library
  window, the search, saving or the hotkey reader, or makes a new window. It has to pass the same
  rules again before a release.
- **Next:** the library window, at about half a millisecond a frame while it's open, is the
  biggest cost left. I'll look at what it draws each frame and keep what doesn't change. A
  recording with a small, everyday library is also still to do, and its numbers will be added
  here.

If you see the game slow down with the addon loaded, please [report it](Reporting-a-Problem)
with what you were doing: that's exactly the kind of problem this page is about.
