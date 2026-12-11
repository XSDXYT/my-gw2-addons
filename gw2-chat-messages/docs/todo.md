# To-do and ideas

A place to collect ideas, brainstorming and possible features before they are designed or built.
Items here are **not decided**. Once an item is agreed, move it into `docs/design.md` (or a PR)
and remove it here.

The sections are in priority order: what comes next after the first release, then quick wins,
bigger features, later items, and new ideas still to discuss. Within each section, items are in
priority order too.

## 1. Next, after the first release

The first public release, 2026.12.09.0548.Rel, came out on 2026-12-09 (a regular GitHub release,
presented as a beta). These are left over from getting there:

### Frame rate: the library window and a small library (added 2026-12-07)

The results are on the wiki page `Frame-Rate.md` (2026-12-07: X6 passed with `b01dbfd`, 0.96%
of the frame; a table instead of a chart, so no screenshot). Left from it:
- the library window costs about 0.55 ms a frame while it's open (0.04 ms while you play with it
  closed): see what it draws each frame that could be kept, then record X6 again;
- a recording with a small, everyday library (a few dozen macros), whose numbers go on the page
  next to the sample library's.

**Advanced option:** no. It's how the addon works for everyone.

### In-game testing

Work through `docs/in-game-tests.md`. Everything the first release needed has passed (all of
priority 1, and priorities 2 and 3 but for the checks below). Still to run, none of them holding
anything up:
- **X1** again, on a build made on your own PC (now a Rel version: the recorder must still show);
- **W4** (needs a test build with a changelog section), **G3** (action camera), **R7** (needs
  session K), **I6** (offline), **J9** (crafted files);
- the **J12** re-test (the Blish HUD import, rewritten for SEC-041, SEC-043 and SEC-044);
- then sessions Z, H, U, K, S and priority 4.

The "Progress" table has where each session stands.

### Cleanup PR for `Ui.cpp` after the in-game testing (added 2026-11-24)

**Reminder (owner):** once every session in `docs/in-game-tests.md` has been run and passed,
make one cleanup PR for `src/Ui.cpp` alone (about 4,200 lines, no unit tests): run `/simplify`
on it, with no feature changes in the same PR. Rules from `CLAUDE.md` ("`/simplify`"): behaviour
stays the same (texts, popup IDs, JSON keys, the `Action` queue), the input path is left out,
then the build, the tests, `/code-review`, and the in-game checks of every screen it touched,
named in the PR. Not before the in-game testing, so a break can't be mixed up with a feature
bug.

## 2. Quick wins

Small, low-risk items, smallest and safest first. Everything built from this section so far is
in `docs/design.md`, under the names the items had here.

Dropped 2026-12-03 (owner): "Brainstorm: catch keys that Windows gives to other programs" (find
which key another program's Windows shortcut took during **Set...**). Not worth it: Windows never
passes such a key on, so a sweep of about 500 combos could only list the taken keys, not the one
pressed, and still miss programs that use keyboard hooks; a system-wide hook looks like a
keylogger to anti-virus tools, and raw input would replace the game's own. The **Set...** hint
already tells the player to pick a different key, and a set hotkey that's taken still gets the
editor's red line and the Check my setup line.

### Pin to Favourites (added 2026-12-07, owner)

**Not built yet:** decided, next to build. It also covers "Favourites in your own order"
(suggested 2026-11-23, removed from section 5 on 2026-12-09): pinned items keep an order you
choose.

Pin folders and macros to the top of the quick menu's **Favourites**, in an order you choose, and
pin or unpin them straight from the menu instead of only from the library.

What's there today (`docs/design.md`, "Favourites and recently sent"): the quick menu (the pop-up
and the Quick Access right-click menu) lists **Favourites** (at most 10 folders and macros, in tree
order, on every map), then **Recently sent** (its own 0-10 setting; favourite macros are left out
of it, so the two limits are separate). Favourites are set only in the library (the **Favourite**
box, or the tree's right-click menu).

Decided (owner, 2026-12-07):
- **Part of Favourites, not a new list.** Pinned items sit at the top of **Favourites**, above the
  favourites that aren't pinned (those keep tree order). The list keeps its name.
- **A small pin icon** at the far left of each pinned row.
- **Where you pin or unpin:**
  - right-click an entry in the quick menu (the pop-up and the Quick Access right-click menu): **Pin
    to Favourites** / **Unpin**;
  - right-click a result of the quick menu's search (pin something deep in a folder without
    opening the library);
  - a **Pin to Favourites** box in a macro's editor and a folder's details, next to **Favourite**.
- **Your own order:** pinned items are in the order you pinned them, changed with **Move up** /
  **Move down** (right-click) and grab handles (dragging). Pinned items always stay above the
  ones that aren't pinned.
- **The limit stays at 10** for the whole Favourites list, pinned and not together.
  **Recently sent** keeps its own limit, as now.
- **When the 10 are full**, **Pin to Favourites** is greyed out, with a tooltip saying to unpin or
  untick a favourite first (not the error window).
- **Advanced options: no.** Favourites aren't behind it, it isn't a rare need or surprising, and
  it's nowhere near ArenaNet's macro policy.

Proposed, to confirm when it's built (my calls):
- **Pinned means favourite.** Pinning ticks **Favourite** too, and unticking **Favourite** unpins
  it, so nothing can be pinned without being in the list. Unpinning leaves it a favourite (in tree
  order); untick **Favourite** to take it out of the list.
- **Where the order is saved:** a top-level `"pinned"` list of ids in `macros.json` (16-digit hex,
  like `"recently_sent"`), in order. Additive: an older version ignores it and shows the favourites
  in tree order. Ids that are gone, in the trash bin or not favourites are skipped. Exports leave
  it out and imports never set it, like `"favourite"`. Duplicate doesn't copy it.
- **Dragging in the quick menu:** grab handles only on pinned rows, and only while the menu's
  search box is empty; dropping above or below another pinned row. If dragging inside an ImGui
  menu proves unreliable (menus close on some clicks), the order is set with Move up/down there and
  by dragging in a short **Pinned** list on the library's Favourites setting instead.
- **A favourite folder that's pinned** opens as a sub-menu, as now; a pinned item inside a pinned
  or favourite folder is listed on its own too.
- **Faded when not active here**, as favourites are now; pinning doesn't change the filters, and
  hotkeys still follow them.
- In-game checks: a new session for pinning (the menus, the boxes, the order, the 10 limit, with
  Advanced options off and on); screenshots of the pinned rows with their icon.

## 3. Bigger features

Medium and large items. Order (owner, 2026-12-04): chained macros first (they replace the
step-by-step macros), then what most players see or use, then the bigger pickers, then the
items that need more brainstorming and sit closest to ArenaNet's macro policy.

### Chained macros: one button that steps through a list (added 2026-12-04, owner)

A **chain** is a named, re-orderable list of macros with one button to send the current one,
and smaller **Prev** / **Next** buttons that move along the list. For meta trains and other
community events: a series of messages sent to the group, squad or guilds in order, each when
the commander is ready. It **replaces the step-by-step macros item** (owner, 2026-12-04: that
item's open points are answered below, so it was removed).

**The owner's request (2026-12-04, verbatim):**

```text
chained macros (it's own section in the library, down towards the bottom, above the trash bin) - used for having a number of macros in a re-orderable list but only 1 button to push.  smaller NEXT button below the main button showing the title of the next macro (that when clicked, changes the main button's macro to the next one) along with a PREV button (to take back to the previous).  useful for things like meta trains where you have a series of instructions you wish to send to your group/squad/guild.  each macro in the chained macro list would have the same features/functions as any other standalone macro EXCEPT that they cannot have hotkeys assigned to them (to prevent sending out of order).

allow the possibility to have multiple chained macro buttons displaying on the screen (perhaps each with a title bar stating the name of the chained macro series with the macro button and PREV and NEXT buttons under OR a chained macro window where you can assign the macros used for that window and the window shows all buttons as appropriate?  need to brainstorm this one) - again, use case example:

community with multiple guilds in it needs the following for a 4 event meta event train community event:

  guild spams to all 3 guilds (its own chained macro window/button):
    macro 1 - initial formup message with event name, starting waypoint/info for 1st sub-event, etc.
    macro 2 - formup message with event name (possibly different from macro 1), waypoint/infi for 2nd sub-event
    macro 3 - formup message with event name (possibly different from macro 1/2), waypoint/info for 3rd sub-event
    macro 4 - formup message with event name (possibly different from macro 1/2/3), waypoint/info for 4th sub-event
  - each macro is setup with sending a message to /g1, /g2, and /g3 with the contents of each macro above

  instruction messages (in its own/separate chained macro window/button):
    macro 1a - instructions for 1st event phase 1a
    macro 1b - instructions for 1st event phase 1b
    macro 1c - instructions for 1st event phase 1c
    macro 2 - instructions for 2nd event
    macro 3a - instructions for 3rd event phase 3a
    macro 3b - instructions for 3rd event phase 3b
    macro 4a - instructions for 4th event phase 4a
    macro 4b - instructions for 4th event phase 4b
    macro 4c - instructions for 4th event phase 4c
    macro 4d - instructions for 4th event phase 4d
    macro 4e - instructions for 4th event phase 4e
  - each macro is setup with sending a message to /g1, /g2, /g3, /squad (or broadcast), and /map with the contents of each macro above

the commander would see the buttons for each chained macro setup, each with their own PREV/NEXT buttons underneath, would use them as appropriate, and when ready, click NEXT to move to the next macro in the chain - clicking the chained macro button would send messages as configured.

mousing over the buttons will show their respective messages that would be sent in a tooltip window as a review (in case someone mistakenly clicks prev/next and gets themselves "off script"

review the above feature request, analyze its feasibility, ask me as many clarifying questions that you need to get full understanding, present options for the display and use of this feature on the screen - it shouldn't go against ArenaNets macro policy because it's only sending messages when you click the button (like clicking any other macro)
```

**Decisions (owner, 2026-12-04, from the brainstorm's questions):**
- **Step-by-step macros:** chains replace that item (merged here).
- **In the library:** a **Chains** node at the bottom of the tree, just above the Trash bin.
  Folders are allowed inside it, to group chains (for example per community or per meta).
  Under each chain its macros are listed in order and can be dragged into a new order.
- **Position** (which macro is current): **kept always**, across map changes and restarts (a
  meta train crosses maps). A **Start over** button goes back to the first.
- **End of the chain:** it **stops on the last** macro: the main button keeps it, Next is greyed
  out, and **Start over** shows.
- **Moving on:** **only Next moves** the chain. The main button sends the current macro and stays
  on it, so it can be sent again; Prev goes back one.
- **Quick menu:** yes, **the current macro only**: a Chains submenu lists each active chain as
  "Meta formups: 2/4 Formup: Tangled Depths"; a click sends the current macro (and doesn't
  move). Prev/Next aren't in the menu: they're on screen.
- **Filters:** a chain, and a folder inside Chains, has a filter like a folder, and each macro's
  own filter **adds to it** (the folder rules in `docs/design.md`, "Folder filters"). A current
  macro that isn't active here shows dimmed, and its button doesn't send.
- **Cooldown:** none in chains (there are no hotkeys); the 1-second guard after a send still
  applies.
- **Hotkeys:** **none**, neither on the macros inside a chain nor on the chain itself: chains are
  click-only (their window, the quick menu, the library).
- **On screen: one window per chain.** Each chain that's turned on gets its own small window,
  titled with the chain's name, moved and placed on its own:

  ```text
  ┌ Meta formups ───────────────────┐
  │ ┌─────────────────────────────┐ │
  │ │ 2/4  Formup: Tangled Depths │ │   <- sends this macro
  │ └─────────────────────────────┘ │
  │ [◀ Formup: Auric]  [Formup: C…▶]│   <- only move; titles cut to fit
  └─────────────────────────────────┘
  ```
  The other layouts offered were one shared Chains window (every chain stacked, one thing to
  move) and a compact strip (one row per chain, Prev/Next titles only on hover).
- **Hover, the review against going off script:** the main button shows the exact lines it would
  send (with channels, as **Preview** shows them); Prev and Next show their macro's lines. All
  three also show the chain's list of titles with "► you are here".
- **Send now / Preview in the library** on a macro inside a chain: they work and **don't move**
  the chain. A separate **Make this the current step** button moves it there.

**Feasibility (checked 2026-12-04):** it fits the current design.
- **Saved files:** an older build skips a tree node of a type it doesn't know (`ParseNode`:
  "Skipped an entry of unknown type"), so a chain stored inside `root` would be lost when that
  build saves. Stored as a top-level `"chains"` (a folder tree of its own, like `"trash"` sits
  next to `"root"`), it's **additive**: an older build keeps it as an unknown field
  (`MacroTree::Extra`; within its size limits). The macros in it are ordinary macros (same
  fields, no `hotkey`/`cooldown_sec`). The position is the player's, so it goes in
  `settings.json` (`"chain_positions"`: chain id -> macro id; a macro id, so a reorder keeps the
  place). Exports carry chains (and folders of chains) the same way; the Blish HUD import has
  no chains.
- **Sending:** the main button sends the current macro through `SendMacro`, like **Send now**.
  `Sender` and `SendPlan` don't change; one macro at a time, the send log, "Wait until I've
  finished typing in chat" and the 1-second guard all apply. Prev/Next/Start over only change
  the position, and never send.
- **Frame rate:** a chain window draws one button and two titles: constant work per chain,
  whatever its length. The tooltips (lines and the list of titles) are built only while hovered.
  Which chains are active (filters) is cached on `s_TreeGen` and the map, like the quick menu.
- **ArenaNet's macro policy:** each click sends one macro once, started by the player, the same
  as the quick menu or Send now. Nothing sends on its own or moves by itself, and there are no
  hotkeys. Mention chains with the multi-line sending when registering with Raidcore.
- **Related:** the on-screen icon bar (below) is also a small window with a button per macro;
  build the two with the same window rules (move, lock, hide during loading screens and
  cutscenes, a click never reaches the game).

**Still to settle when we build it:**
- The folder depth inside Chains: does the 6-level limit count the Chains node and the chain?
- Moving and copying a macro between the tree and a chain (it loses its hotkey and cooldown
  going in), and turning a folder of macros into a chain.
- Where a chain's window is turned on (a checkbox in the chain's details, the quick menu, or
  both), whether it can be locked or made smaller, and whether it hides while the macro isn't
  active here.
- What the Trash bin does with a deleted chain or a macro deleted from a chain (restore into the
  chain at its old place), and with the saved position.
- Search, favourites and Recently sent: whether a chain's macros show there, and how.

**Advanced option?** No (owner, 2026-12-04): each click sends one macro the player started, like
the quick menu; nothing sends by itself, and a chain's window is off until the user turns it on.
Leading a meta train isn't a rare need.

### Preview in the game's chat look (added 2026-11-29, owner: from the UI review)

From the frontend-design review (the rest of it is built: `docs/design.md`, "Library look"):
spend the UI's one bold touch on the thing at the heart of the addon, the chat line in GW2's own
channel colours. Today **Preview** shows the command that gets typed (`/p I'll wait for you...`,
`DrawLinePreview`). Show each line the way it will appear in the game's chat, in its channel's
colour, with the typed command small and grey under it, so players see the result rather than
the mechanics. The line rows in the editor could use the same look. Needs an in-game look at the
chat first: how each channel's lines read (tags, name, whisper "To"), with a screenshot for
reference in `docs/reference/`, and what to show for the player's own name (the character name
from MumbleLink, or "You"). A new screenshot row and in-game check when built.
**Advanced option?** No: it's how Preview looks, for everyone.

### Share a macro as a short text (added 2026-12-02, brainstorm)

**Difficulty (2026-12-02):** **medium**. The export JSON and `Exchange::BuildPlan` exist; new are the compact text (a prefix, a version, base64, a size cap), a paste box in the Import window and its checks. The pasted text is a new untrusted input: tests, `docs/security-review.md`, and a quick audit.

**Copy share text** on a macro (or a folder) puts a compact, versioned text on the clipboard
(for example `CHATMSG1:` plus base64 of the export JSON), to paste into Discord or a guild
note. The Import window gets **Paste shared text**: a box to paste it into, then the usual
preview. Today sharing means files in the exports folder.
- **Player:** guilds and raid groups hand out their callouts in a message. **Developer:** reuses
  the export format and `Exchange::BuildPlan`; the pasted text is an untrusted input (size cap,
  same checks as an import file; add it to `docs/security-review.md`).
- Points to settle: a length limit that fits a Discord message, and no hotkeys in shared text
  (as with an export).

**Advanced option?** No: the same as export and import, in a handier form. (Clipboard use here is
the player's own copy and paste, never the sender.)

### Starter packs for roles (added 2026-12-02, brainstorm)

**Difficulty (2026-12-02):** **medium**, mostly content: each pack's macros written, filters set, and every name and line translated into German, French and Spanish; the code reuses `Examples` (one reserved id per pack, or plain copies with none).

Next to **Add the example macros**: optional packs a player picks from, for example *Commander
(WvW and squads)*, *Raids and strikes*, *Fractals*, *Trading and LFG*, each a folder of ready
lines with filters set (squad broadcasts for commanders, map-filtered callouts). Built in and
translated like the examples.
- **Player:** useful macros on day one. **Developer:** content work and translations; reuses
  `Examples` (each pack needs its own reserved id, or none and a plain copy).

**Brainstorm: a pack library to pick from (owner, 2026-12-02).** How players find and get packs,
and whether they must be built in. Three ways, which can be combined:
1. **Built in** (like the examples): the packs are resources in the DLL.
   - Works offline, nothing new to trust: the packs went through the same release, VirusTotal
     scan and review as the code. Translated with the rest (`TR`/`TX` texts, the tests require
     de/fr/es).
   - But every new or fixed pack needs a release, and the DLL grows with each (small: a pack is
     a few KB of JSON). A good fit for a handful of packs the project maintains.
2. **A list in a repository, downloaded on demand:** a `packs/` folder in this repository (or a
   repository of its own, `GW2_Chat_Messages_Packs`) with an `index.json` (each pack's id, name,
   description, language(s), version, size, SHA-256) and one export file per pack. A **Get packs**
   window fetches the index from a built-in address (`raw.githubusercontent.com/...`, the
   `Http` module, worker thread, as for the map list), lists the packs, and imports the one
   picked through the import preview (`Exchange::BuildPlan`).
   - Packs can change between releases, and players could send in packs as pull requests,
     reviewed before they're merged.
   - New: a network input and downloaded content, both untrusted (`docs/security-review.md`):
     the index and each pack get size caps, the pack's hash must match the index, the address is
     built in (never from the index), and a pack goes through the same checks as any import
     (what's refused, unknown channels, `{txt}`/`{json}`, control characters). A quick audit
     and a new area in the security scan.
   - Trust: anyone with write access to the repository can change what players download. Branch
     protection and review on `packs/` help; signing the index (a key built into the DLL, as
     under "Signed language files" in section 4) would make a changed index fail.
   - Offline or GitHub down: the window says so, and the built-in packs (if any) still show.
   - Translations: one file per pack and language (`commander.de.json`), or a pack with texts
     in several languages; the window shows the player's language first, then English.
3. **Shared by players, outside the addon:** packs as plain export files posted anywhere (a
   forum, Discord), imported with the Import window as today, or as a short text (see "Share a
   macro as a short text" above). No code beyond what's there, but nothing reviewed either.
- **Versions and updates:** a pack has a version; an import remembers which pack and version a
  folder came from (an optional field, additive), so the window can say "a newer version of
  Commander is available" and offer the import preview again (changed lines shown, the player's
  own edits kept or replaced: their choice).
- **Size and frame rate:** the index is fetched only when the window opens (and at most once an
  hour), never at start; the list is cached in memory; nothing runs per frame but drawing.
- **ArenaNet's macro policy:** packs hold ordinary macros, each line sent by the player; the
  list's rules would refuse packs that try to automate anything (timed or repeating lines).
- A start: built-in packs first (1), then the downloaded list (2) once there are more than a
  few, with the same index format so built-in packs can move there later.

**Advanced option?** No for built-in packs: they're ordinary macros. For the downloaded list,
to settle in the brainstorm (it fetches from the internet on the player's click, like the map
list, which isn't behind the box).

### Translator mode (added 2026-12-02, brainstorm)

**Difficulty (2026-12-02):** **medium**. Knowing which texts are untranslated is easy (`Localization`), but marking them where they're drawn isn't: `T()` returns plain text used by many kinds of widgets. A simpler first version: a window listing this language's missing and unused texts, with a search, and the key copied on click.

With **Use language files from the localization folder** on, a second box shows untranslated
texts in a marked colour and each text's English key on hover, so a translator sees in game what
is missing and where. `CONTRIBUTING.md` points to it.
- **Player:** none directly. **Developer/translators:** much quicker checks of a new language.

**Advanced option?** No: it sits under the language files' own opt-in.

### On-screen icon bar for macros (added 2026-11-20)

Explore a small on-screen window that shows macros as icons, so a macro can be sent with one
click.

- A set of icons to choose from (Claude designs up to 30 full-colour icons, embedded as
  resources). In the macro editor, the user can assign one to a macro.
- The user can turn the icon window on. It shows only the icons, nothing else.
- Hovering over an icon shows the macro's title (and maybe its lines, like the quick menu).
- Clicking an icon sends the macro, exactly like its hotkey or the quick menu.
- An icon only shows when the macro's filters say it's active on the current map, so the window
  changes as you move between maps and game modes.

Points to settle:
- Layout: a row, a column or a grid; icon size; whether the window can be moved, locked and
  made click-through when not hovered; its position saved.
- Order of the icons (tree order, or the user's own order), and what happens when none are
  active (hide the window, or show an empty frame).
- Whether it hides during combat, cutscenes or loading screens (like the rest of Nexus UI), and
  whether a click can ever reach the game behind it (it must not, and it must not steal camera
  or movement input).
- Icon style: which 30 icons (callouts, emotes, LFG, guild, trade, waypoint...), how they look
  next to the GW2 UI, and whether users may add their own images later.
- Whether the same icon may be used for several macros.

**Advanced option?** No (2026-11-26): a way to send, like the quick menu; it's off until the
user turns the window on anyway.

### A tabbed macro editor, chosen in the settings (added 2026-11-26)

**Difficulty (2026-12-02):** **medium to large**. Layout B's pieces can be shared, but every check and screenshot of the editor then needs both layouts, with Advanced options off and on; the warning marks on tabs and the folder view add design work.

From the layout brainstorm for "Look at the layout of the macro settings" (built 2026-11-26, `docs/design.md`): the owner
picked layout **B** (one column, most-used first: the lines, then folding sections for where
it's active, hotkey and favourite, and the note, with one Advanced section at the bottom) as the
default. Layout **C**, tabs, should be offered too, as a choice on the options page (e.g.
**Macro editor:** One page / Tabs), saved in `settings.json`.

- **Tabs:** the header keeps the name, **Send now** and **Preview**, and a summary line (folder
  path, hotkey, where it's active). Under it the tabs **Lines (n)**, **Where**, **Hotkey**,
  **Note**, and **Advanced** only while the Advanced options box is ticked. The shortest pane:
  good for small windows and big text sizes.
- Points to settle: a mark on a tab that holds a warning (a shared hotkey, "can't be active
  anywhere", a line over 199 characters), so a problem isn't hidden on a tab you're not on;
  whether the open tab is remembered between macros; what a folder shows (no Lines, Hotkey or
  Note tabs); and that a macro using an advanced feature while the box is off still shows its
  note and faded Send now above the tabs.
- Build it after layout B, sharing B's pieces (the line rows and each section's contents), so
  both layouts draw the same controls and only the arrangement differs. Every UI check and
  screenshot then needs both layouts, with the Advanced options box off and on.

**Advanced option?** No (2026-11-26): a display preference on the options page, useful to
anyone with a small window or a big text size; nothing surprising, and nothing to do with
sending.

### Emote list, and which emotes the player has (added 2026-11-21)

Start with a built-in list (no API key needed); the "which emotes the player has" part can come
later. Investigate pulling the list of emotes (from the wiki, or from the game/API directly), so
a line can pick an emote instead of typing `/wave` by hand. Also find out whether we can see
which emotes the player has: many have to be earned or unlocked. Then decide what to do about the
ones they don't have.

To look into (none of this is checked yet):
- **Where the list could come from:**
  - The GW2 API's `/v2/emotes` (no key needed, as far as I know) may list each emote's commands
    and the items that unlock it. It could be cached like `maps.json`.
  - The wiki's emote page as a fallback. Scraping a wiki page is fragile, so it's only for
    whatever the API lacks.
  - A built-in list, updated with addon releases.
  - Whether the game client itself exposes the list. Probably not, since MumbleLink has no emote
    data.
- **Emotes in the player's language:** the commands differ per language (`/wave`, `/winken` ...).
  Check whether the API gives every language's command.
- **Which emotes the player has:** the GW2 API's `/v2/account/emotes` may list the unlocked
  ones. It needs the player's API key with the `unlocks` permission. Nexus has no shared API key
  (as of API v6), so the addon would need a key field of its own, or
  another addon's shared key if one exists. The key must be stored safely, and never sent
  anywhere but the official API.
  - Without a key: the list is shown as "unknown" with no warnings, or only the default emotes
    are marked as known.
- **What to do about emotes they don't have (to decide):**
  - Show them greyed out with "Not unlocked" (and how to get it, from the API's unlock items).
  - Or hide them, or allow them with a warning. In game, a locked emote shows an error message
    in chat and does nothing.
  - Warn in the editor when a macro line uses a locked emote, the same way as the line-length
    warning.
  - Refresh the unlocked list now and then (unlocks change), like "Refresh map info".
- **UI idea:** an "Emote..." picker next to the line's message box (search box + list), which
  fills in `/command`. It could share the pop-up idea of the special character picker.

**Advanced option?** No (2026-11-26): a picker that fills in a normal chat command.

### Special character picker (added 2026-11-20)

Add an icon next to the message box that opens a small window of special characters, so they can
be clicked into a message.

- Research (2026-11-26): [docs/reference/gw2-chat-characters.md](reference/gw2-chat-characters.md)
  lists what the chat font draws, what it doesn't, and what that means for the picker.
- Only offer characters that actually show up correctly in Guild Wars 2's chat. This needed
  research: which symbols the game's chat font can draw (for example arrows, hearts, stars,
  music notes, box and block characters), and which ones show as empty boxes or get stripped.
- Points to settle:
  - Whether to test each character in game ourselves, or start from a community-tested list.
  - The addon's own window has to draw the characters too. That means adding those glyph ranges
    to the ImGui font, or the picker will show "?" boxes even when the game can show them.
  - Grouping (arrows, symbols, shapes...), a "recently used" row, and inserting at the text
    cursor rather than at the end of the message.
  - Each special character counts toward the 199-character limit (one or two units).
- **The picker's font (2026-11-26):** the game's own font can't be used: it's packed inside
  `Gw2.dat`, no API exposes it, and shipping it would mean handing out ArenaNet's files. What
  other players see depends only on their game's font, so what matters is offering only
  characters checked in game. For our own window:
  - Build in a font with an open licence (e.g. from the Noto family) as a resource and load it
    with `Fonts_AddFromResource`/`Fonts_AddFromMemory`, with ImGui glyph ranges set to just the
    picker's characters, so the window draws exactly those. Leave the CJK range out (atlas size).
  - At startup, test each picker character with `ImFont::FindGlyphNoFallback` and hide (and log)
    any the font lacks, so the picker never shows a "?" box. It may also show whether Nexus'
    own fonts already have them (not known yet).
  - Every tested character is one UTF-16 unit, which ImGui v1.80 handles as it is. Never keep the
    `ImFont*` (`CLAUDE.md`, Nexus addon rules).

**Advanced option?** No (2026-11-26): it only inserts text.

### A chat link picker (items, skills, waypoints) (added 2026-12-02, brainstorm)

**Difficulty (2026-12-02):** **large**. Skills are a manageable list, but the GW2 API has no search by name for items: it lists about 70,000 ids, fetched in pages of 200 per language, so the item list means a big download and cache (or only items the player looks up by id). Waypoint codes need the continent and floor data (shared with the location placeholders in section 5).

Waypoint and item links are typed as text today (`[&BDAEAAA=]`), which means finding the code
somewhere else first. A **Link...** button next to the message box: search the GW2 API's items,
skills or waypoints by name (in the player's language), and it inserts the chat code at the
cursor. Cached like `maps.json`, fetched on a worker thread.
- **Player:** trading, LFG and guild missions ("meet at [waypoint]") in seconds. **Developer:**
  medium; reuses `Http` and the map cache pattern. Waypoint codes need the map data (shared with
  the location placeholders below).
- Points to settle: how big the item list is (download on demand by search, not all of it), and
  that only the API's own codes are inserted (no free-form decoding).

**Advanced option?** No: it inserts ordinary chat text, like typing it.

### Timed lines ("Pull in 5... 4... 3...") (moved from section 5, 2026-11-23, for more discussion)

**Advanced option (owner, 2026-11-25):** when it's built, it goes behind the **Advanced options**
checkbox (`src/Advanced.*`; `docs/design.md`, "Advanced options"): hidden, and not working, while
the box is off.

A delay per line (e.g. one second between lines) for countdowns. Raid leaders would like it, but
it's the idea closest to ArenaNet's macro policy. The policy was read on 2026-11-23 (see the
wiki's ArenaNet's policies page): it's about gameplay (skills, farming, bots, playing while
away) and asks that each macro is a single action you start again. A countdown is still one
press sending chat lines once, but it runs on its own for several seconds, so decide with
care (and say so when registering with Raidcore).

### Scheduled and repeating macros (added 2026-11-24)

**Needs more brainstorming (owner, 2026-12-02):** if we look at building it, brainstorm it
further first; the points below are a start, not a design.

**Advanced option (owner, 2026-11-25):** when it's built, it goes behind the **Advanced options**
checkbox (`src/Advanced.*`; `docs/design.md`, "Advanced options"): hidden, and not working, while
the box is off.

- **Scheduled:** the user sets a date and time, and the macro sends itself then (for example a
  guild event reminder at 19:55).
- **Repeating:** the user starts the macro, and it sends again on a timer they set (every N
  minutes), either until they stop it or for X repeats.
- **Must (owner):** before every send, the addon checks that the chat box isn't open and the user
  isn't typing. If it is, the send **waits** until the box is free, and doesn't skip it or
  interrupt. All the existing send rules still apply on top (game focused, in gameplay, one macro
  at a time; see `docs/design.md`, "Input safety").
- Points to settle:
  - **ArenaNet's macro policy:** this is the closest idea to it, closer than timed lines. A
    macro that sends on its own, or again and again, is the "automation" and "while away" the
    policy warns about, and repeated chat can count as spam. Read the policy again (the wiki's
    ArenaNet's policies page), decide limits (for example a minimum interval, a maximum number of
    repeats, stop when the map changes or the player is idle), and say so when registering with
    Raidcore. This may decide whether it's built at all.
  - How long a waiting send may wait (the user typing for minutes), and whether it's dropped or
    still sent after that. Is a late scheduled message still useful?
  - What shows that something is scheduled or repeating: a line in the library, the quick menu,
    an on-screen marker, and a clear **Stop** (and whether a hotkey stops it too).
  - What happens on a map change, a loading screen, a character switch, alt-tab, or the game
    closing. Are schedules kept across restarts?
  - Times: the user's local time or UTC, and one-off dates versus "every day at".
  - Whether it shares the per-line delay with timed lines (above): both are "wait, then send".

## 4. Later, or when someone asks

### More text sizes from a font of our own (added 2026-11-21)

Build together with "Fonts for other scripts" (next). The Text size dropdown (built, see
`docs/design.md`, "Text size") offers only the fonts Nexus provides, so there are usually just
2-4 sizes. If that's not enough:

- Add a font of our own with `Fonts_AddFromFile`/`FromMemory` and change its size with
  `Fonts_Resize` (it arrives through a callback; never keep the `ImFont*`), offering for example
  12-28 px, or a slider.
- Whether to follow the game's own interface size (MumbleLink's identity `uisz`) as the default.

### Fonts for other scripts (added 2026-11-21)

Nexus' fonts cover Latin with accents. Chinese, Korean, Russian, etc. would show `?` boxes. Load a
font of our own with those glyph ranges (ties in with "More text sizes from a font of our own").

### Show every letter a player can type, in our own windows (added 2026-12-09, from B6)

Found in in-game check B6: `č` shows as `?` in the macro editor, so Nexus' font has Western
accents (Latin-1) but not the Central European letters (Latin Extended-A: č ě ł ő ś ž ...).
A Czech or Polish player, whose code page (1250) can type those letters, can't read their own
line in the addon, though it's sent correctly (SEC-045). Same for Cyrillic (1251), Greek (1253),
Turkish (1254) and the East Asian code pages.

- **First, measure:** with `ImFont::FindGlyphNoFallback`, log which ranges each Nexus font
  really has (Latin Extended-A, Cyrillic, Greek, ...), once at load. Maybe only some sizes lack
  them.
- **The ranges to cover:** at least the letters of the PC's own code page (`GetACP`), since only
  those can be typed (`CodePage::CanType`); Latin Extended-A covers 1250 and 1254 and most of the
  Baltic page (1257).
- **Fonts, if Nexus' lack them:** a font with an open licence (Noto Sans, OFL), embedded as a
  resource (the updater ships only the DLL), loaded with `Fonts_AddFromMemory` and merged into the
  font we use (`MergeMode`, glyph ranges limited to what's needed to keep the atlas small); the
  `ImFont*` arrives through a callback and is never kept (`CLAUDE.md`). Latin Extended-A, Greek
  and Cyrillic together add maybe 100-200 KB; East Asian fonts are several MB, so those need their
  own decision (see "Fonts for other scripts", "Brainstorm: languages that need other fonts").
- **Checks:** the font atlas size and the frame time (`docs/performance.md`), the Text size
  dropdown (each size), and that the game's own windows look the same (Nexus' atlas is shared).
- Together with the picker's font plan in section 3 and "More text sizes from a font of our own".
- **Advanced options:** suggested **no**: it's about reading your own text, for every player on
  such a PC, and changes no behaviour.

### Brainstorm: more languages that need no new fonts (added 2026-11-23)

Brainstorm a list of languages we could add easily because Nexus' fonts already cover their
letters (Latin with accents), for example which ones GW2 players are likely to want, and what
each needs (a translator, or AI with a native speaker to check).

### Brainstorm: languages that need other fonts (added 2026-11-23)

Brainstorm a list of languages that would need fonts of their own (for example Chinese, Korean,
Japanese, Russian and other Cyrillic, Greek, Arabic or Hebrew), and for each: where to get a font
with a licence that allows shipping it (Noto, for example), how big it is, how the addon would
store it (embedded as a resource, since the updater ships only the DLL, or downloaded into the
addon folder), and how it's loaded (`Fonts_AddFromMemory`, glyph ranges; see "Fonts for other
scripts" above).

### Signed language files (added 2026-11-21)

Security signatures on translation files where the checksum is checked to make sure the file
comes from our repository and not some random 3rd party (where the file is rejected if it
doesn't pass the test).

- Points to settle: a real signature (a private key kept by the maintainer, the public key in
  the DLL) versus a list of checksums built into each release (which only covers files that
  existed at release time); what happens to a translator's own file while they test it (an
  "unsigned, use anyway" switch?); and how the release workflow signs the files.

### The GW2 wiki as a map fallback (left from the map picker, 2026-11-23)

Old or removed maps the API doesn't list. The wiki refused automated requests when this was
tried (HTTP 403), so this needs another way in, or a list built into the addon.

### More mouse buttons as hotkeys (added 2026-11-20)

Mouse 3/4/5 now need Ctrl, Alt or Shift (built 2026-11-21, see `docs/design.md`, "Hotkeys").
The left and right mouse buttons stay refused, with or without Ctrl, Alt or Shift (decided by the
owner 2026-11-23, documented in the README and the wiki's Sending Macros page). Still to look at:

- Extra mouse buttons beyond 5 (gaming mice usually send them as keyboard keys, which already
  work).
- Depends on in-game check F2: whether mouse buttons reach our hook at all while the pointer is
  over the addon window.

## 5. New ideas to discuss

Re-ranked 2026-12-02 (brainstorm after #128-#132), most worth doing first. Each idea is weighed
for players (how many need it, how often) and for development (size, risk to game input, and
whether it helps finish section 1). In short: small things that
help new players and the in-game testing first (setup check, send log, test checklist, lock),
then sharing and everyday comfort, then looks, then the Advanced-only and big items, and last
what touches the input path the most. Earlier history: ranked 2026-11-23 and 2026-11-24;
Duplicate, the map refresh, own language files, notes, split a long line and the quick menu
keyboard moved to section 2, and the Blish HUD import to section 1 (2026-11-26); filters by
character or profession were dropped (not needed), and timed lines moved to section 3. On
2026-12-02 (owner) ten ideas were rated for difficulty and moved: the channel tags, the setup
check, folder colours and the send log to section 2; the test checklist, sharing as text, the
chat link picker, starter packs, the tabbed editor and translator mode to section 3.

### Lock the library (added 2026-12-02, brainstorm)

A padlock button in the toolbar: while locked, the tree and the editor can't be changed (no
drag, rename, delete, line edits; the grab handles are greyed), but everything can still be
sent, searched and previewed. With grab handles on every row, a stray drag in the middle of a
fight is now easy.
- **Player:** a library set up once stays as it is. **Developer:** small; one flag checked where
  actions are queued (`s_Pending`), plus greyed controls.
- Points to settle: saved in `settings.json` or only for the session; whether the quick menu's
  right-click Favourite still works while locked.

**Advanced option?** No: a simple, visible safety switch, off by default.

### Ask before sending to a big channel (suggested 2026-11-23)

A per-macro "ask first" box, so a macro for Map,
Squad broadcast or Guild shows a small Yes/No before it types anything. Guards against a wrong
click in the quick menu. Points to settle: whether hotkeys skip it, and where the question
shows (a Nexus alert can't take a click). Advanced option? No (2026-11-26): it's a safety
feature.

### Character placeholders: `{name}`, `{profession}`, `{spec}`

From MumbleLink's identity (already read for the map), e.g. "LF2M, {spec} here".

- Points to settle: profession and specialization names in the user's language (the GW2 API
  gives them; ids alone come from MumbleLink), and what to send when the identity isn't there
  yet (an error, like an unknown map).

**Advanced option?** No (2026-11-26): like `{map}`, it fills in text from MumbleLink.

### Keyboard shortcuts in the library (added 2026-12-02, brainstorm)

While the library window has focus (never while a text box is open, never reaching the game):
up/down to move the selection, left/right to fold folders, F2 to rename, Delete to delete (or to
the trash bin), Ctrl+D to duplicate, Ctrl+F to the search box. Not Enter to send.
- **Player:** big libraries without the mouse. **Developer:** small; the actions exist, only
  the keys are new. ImGui's own focus rules keep them out of the game.

**Advanced option?** No: standard list keys, only in our window.

### How often each macro is used (added 2026-12-02, brainstorm)

Count sends and the last send per macro (in `settings.json`, by id, like Recently sent), show
them in the editor's header ("Sent 34 times, last 3 days ago"), and add "Not sent in 30 days" to
the search's filters, to tidy a library that has grown.
- **Player:** find what's worth a hotkey and what to delete. **Developer:** small; one write
  per send through the writer thread.

**Advanced option?** No: read-only numbers. (Off switch in the settings for those who'd rather
not keep them.)

### Send to another channel once (suggested 2026-11-23)

Right-click a macro in the quick menu > "Send to..." with a
channel list, so a Say macro can go to Party once without editing it. Whisper lines keep their
recipient. Advanced option? No (2026-11-26).

### Paste lines the game can't take when typed (added 2026-12-09, from SEC-045)

The game only takes typed characters from the PC's code page, so a line with ★, ♥ or an emoji
(on a Western PC) is refused (`docs/design.md`, "Typed as code page bytes"). Blish HUD's Chat
Shorts sends such lines by pasting: clipboard, then Ctrl+V. The game still drops some characters
even when pasted (☀ in the owner's test), so pasting doesn't make every line work.

- **What it would take:** put the line on the clipboard, paste it into the focused chat box, put
  the user's clipboard back. Ctrl+V needs Ctrl held as the game sees it: `CLAUDE.md` forbids
  `SendInput` and pressing the user's modifiers, so this needs a way the game accepts from a
  posted message (to find out first), or an exception to the input rules, decided by the owner.
- **Risks:** the user's clipboard (other formats lost when it's put back; a clipboard manager
  records the line), a paste into the wrong place if focus changes, and the input rules.
- **Advanced option:** suggested yes: surprising (it touches the clipboard), and only for a few
  lines. Owner to decide.

### Copy to clipboard as a fallback

**Advanced option (owner, 2026-11-25):** when it's built, it goes behind the **Advanced options**
checkbox (`src/Advanced.*`; `docs/design.md`, "Advanced options"): hidden, and not working, while
the box is off.

When a send is refused (game not focused, a text box already open...), offer "Copy the text"
so the user can paste it themselves. The sender itself still never uses the clipboard; this is
only a user action, and only for one line at a time (or all lines joined).

### A random pick inside the macro: `{pick a|b|c}`

**Advanced options:** not behind them (owner, 2026-12-06, with "Send one line at random", built
the same day; it was planned behind them on 2026-11-25). A random choice inside one line sends no
more than the line itself.

Sends one of the choices at random, e.g. `/s {pick hi|hello|o/}`. It brings back the most-used
part of `{txt}` (a random line) with no file reading: every choice is written in the macro.

- Points to settle: the separator (`|`), how to write a literal `|`, whether empty choices are
  allowed, and a limit on the number of choices. The chosen text is a value, so the SEC-013
  mask applies (it can't start a command), and the length check uses the longest choice.

### Your own text values (suggested 2026-11-23)

Placeholders you define once on the options page, like
`{v:guild}` = "[TAG] My Guild" or `{v:raid}` = "Wing 4", used in many macros and changed in one
place. Text only, never files or addresses (the SEC-013 mask applies, as for `{map}`).
**Advanced option (owner, 2026-11-25):** behind the **Advanced options** checkbox when built.

### Fill-in values when sending: `{ask:Boss}` (added 2026-12-02, brainstorm)

A placeholder that asks for its value at send time: a small box over the game ("Boss:") with
the last value filled in; Enter sends, Escape cancels. For LFG and callouts that change each
time ("LFM {ask:Fractal level} T4").
- **Player:** one macro instead of ten. **Developer:** touches the input path (the prompt is on
  the render thread before the plan is built; the value gets the SEC-013 mask), so an Opus task
  with a high review.
- Points to settle: what a hotkey does (open the box, which takes the keyboard from the game
  until it's closed), and never more than one box.

**Advanced option?** Yes: it opens a text box from a hotkey, which surprises anyone who doesn't
expect it, and few players need it.

### Location placeholders: `{wp}`, `{poi}`, `{area}` (added 2026-11-28)

Chat Shorts (Blish HUD) has these three: the nearest waypoint's and point of interest's chat
link, and the name of the area you're in (check exactly what each sends in bhm-chat-macros'
source). Here they're sent as typed, and the Blish HUD import warns about them. This reopens
the "no `{wp}`, `{poi}` or `{area}`" decision of 2026-11-20 (`docs/design.md`, "Placeholders").

- Points to settle: where the positions come from (the GW2 API's continent and floor data, much
  bigger than the map list; fetched how, cached in `maps.json` or a file of its own, refreshed
  when), how the player's MumbleLink position maps onto those coordinates, what "nearest"
  means (straight line, same map only), and what to send while the data isn't there yet (an
  error, like an unknown map). Underwater and instanced maps, and areas the API has no name for.
- **If/when they're built:** update the Blish HUD import (`src/ChatShorts.cpp`,
  `FixPlaceholders` and its `kMissing` list) so they come through without the warning, and the
  tests, `docs/design.md` ("From Blish HUD") and the wiki's Import-and-Export page with it.

**Advanced option?** Suggested no (2026-11-28, owner to confirm): like `{map}`, it fills in text
from MumbleLink and the GW2 API, and a waypoint link is ordinary chat text.

### Undo for edits (suggested 2026-11-23)

Ctrl+Z in the library for the last few changes (rename, move, delete, line
edits), like Undo import but for everyday edits. Bigger; needs a snapshot or change list.
Advanced option? No (2026-11-26).

### A published schema for `macros.json` (added 2026-12-02, brainstorm)

A JSON Schema file for `macros.json` and exports in `docs/`, checked by the tests against
`tests/samples/`, so other tools (a web editor, a converter) can read and write the format, and a
format change shows up as a schema change.
- **Player:** none directly. **Developer:** the saved-file rules ("Saved files") become
  checkable; the YAML/JSON checker is already in use for the workflows.

**Advanced option?** No: documentation and tests, nothing in game.

### A screenshot mode (local builds only) (added 2026-12-02, brainstorm)

`docs/screenshots.md` asks for 55 pictures in set-ups that take time to arrange. A local-build
switch (like the frame recorder) that loads the sample library, opens the windows at fixed sizes
and positions for a chosen screenshot group, and hides the player's own character and account
names.
- **Developer:** consistent pictures and quicker retakes. **Player:** none, so never shipped.

**Advanced option?** Yes, as the frame recorder is: local builds only, behind the box.

### A radial quick menu (added 2026-12-02, brainstorm)

Hold the quick menu key and flick the mouse towards one of up to eight favourites, release to
send. Fast for a few callouts in combat.
- **Player:** the quickest way to send. **Developer:** bigger, and close to the input path: the
  hold-and-release reading must never block or swallow game input (Nexus InputBind events only),
  and a release outside a slice must send nothing.

**Advanced option?** Yes: rare need and surprising behaviour for anyone who presses the key
expecting the normal menu.
