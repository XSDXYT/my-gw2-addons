# Editing macros

Select a macro in the library to edit it on the right. Changes are saved automatically.

A macro has a **title**, one or more **lines**, an optional **hotkey** (see
[Sending macros](Sending-Macros)), a **Favourite** box (favourites are at the top of the
[quick menu](Sending-Macros#favourites-and-recently-sent)), **where it's active** (see
[Filters](Filters)) and a **note**.

## The editor

From top to bottom:

- **The header:** the macro's name, with **Send now**, **Preview** (see
  [Sending macros](Sending-Macros)) and **...** on the same row. **...** has **Rename**,
  **Duplicate** and **Delete**. Under the name, in grey, in a few words: the folder it's in, its
  hotkey and where it's active, for example "In Examples > Basics. Hotkey Ctrl+F1. Active
  everywhere."
- **Lines (n):** one row per line (see [Lines](#lines)), and **Add line** under them.
- Three sections that fold open and closed, each showing a summary when closed:
  **Where it's active** (see [Filters](Filters)), **Hotkey and favourite**, and **Note**. A
  problem shows in yellow even when its section is closed, like "(the hotkey is shared)" or
  "(can't be active anywhere)". The addon remembers which sections you keep open, for every
  macro.
- **Advanced**, at the bottom, only with [Advanced options](Advanced-Options) ticked: Raw text,
  the hotkey cooldown and the text file link.

<!-- screenshot: editor-advanced.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Advanced section of a macro, with Advanced options ticked.*

A folder's details have the same header (with **...** for Rename and Delete), then its level,
what's in it, **Favourite** and **Where it's active**.

## Note

The **Note** section is a box for what the macro is for, or when to use it ("Before each boss,
needs a commander tag"). It's never typed into chat. You see it in grey above the lines when you
hover over the macro in the [quick menu](Sending-Macros#quick-menu), and the library's
[search](The-Macro-Library#search) finds it. A note can have up to 10 lines and 1000 bytes
(about 1000 letters, fewer with accents); it's exported and imported with the macro.

<!-- screenshot: editor-note.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: a macro's editor with a note.*

## Duplicate

Right-click a macro in the library > **Duplicate** to make a variant of it. The copy goes right
below it and is selected, named "Hello (2)" (a copy of "Hello (2)" is "Hello (3)", or the next
free number). It has the same lines, filters, cooldown and note. It has **no hotkey** (a hotkey
belongs to one macro), isn't a favourite, and isn't linked to a text file. Folders can't be
duplicated.

## Lines

Each line is one chat message, sent to its own channel. When the macro is sent, the lines go
out one after another, in order. A macro can have up to 50 lines.

There are two ways to edit lines. Switching between them loses nothing.

### Send one line at random

Tick **Send one line at random** (just above the lines) and the macro sends **one** of its lines
each time, instead of all of them: good for greetings and thank-yous with some variety. Say it
has 5 lines: each send picks one of the 5.

- It never sends the same line twice in a row, so with two lines they take turns.
- Empty lines are never picked. Each line keeps its own channel.
- Every line is still checked on every send: if one is too long or a whisper has no name, the
  macro isn't sent and the error says which line, even if that line wasn't going to be picked.
- **Split into two lines** isn't offered in this mode (half a message could be picked): shorten
  a long line instead.
- The library and the quick menu show `random (5)` after its name, and after a send the status
  line and the [Send log](Sending-Macros#send-log) say which line went ("Sent line 3 of 5").
- To share it, export it as a **.json** file: a .txt file only keeps the lines (see
  [Import and export](Import-and-Export)).

The starter library has one to try: Examples > Basics > **Welcome (random)**.

<!-- screenshot: random-line.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the editor with Send one line at random ticked, and the tag in the library.*

### The "Lines" tab

Each line is one row: a grab handle, its number, a channel dropdown, the message box, its
[character count](#the-199-character-limit), arrows to move it up or down, and **X** to remove
it. Drag a line by its handle (the dots at the start of the row) to move it: a line shows where
it will go, and the tooltip says "Above line 2" or "Below line 3". The arrows do the same one
step at a time. A whisper line has its **Recipient** box in the row, and a squad line its **Broadcast** box.
In a narrow window the message box gets a row of its own. **Add line** adds one at the end, on
the same channel as the last line.

<!-- screenshot: macro-editor-lines.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Lines tab.*

<!-- screenshot: line-drag.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: dragging a line by its handle, with the drop line and the tooltip.*

| Channel | Command | Notes |
|---|---|---|
| Current | (none) | Whichever channel chat opens on. Game commands like `/wave` go here. |
| Say | `/s` | |
| Map | `/m` | |
| Party | `/p` | |
| Squad | `/d` | Has a **Broadcast** box, see below. |
| Team | `/t` | PvP and WvW team chat. |
| Guild | `/g` | Your represented guild. |
| Guild 1–6 | `/g1` … `/g6` | A guild slot. |
| Whisper | `/w` | Has a **Recipient** box. |
| Reply | `/r` | Replies to the last whisper. |
| Emote | `/e` | |

- **Whisper:** type a character or account name in **Recipient** (at most 29 characters; a
  longer recipient gets a red note and the line isn't sent).
- **Squad broadcast:** tick **Broadcast** on a squad line. It's only sent as a broadcast while
  you're the commander; otherwise it's a normal squad message. It needs the Squad Broadcast chat
  key (see [Installation](Installation)).

### The "Raw text" tab

> **Advanced option:** only with **Advanced options** ticked on the addon's options page; see
> [Advanced options](Advanced-Options). Pick it in the editor's **Advanced** section, under
> **Edit the lines as:**.

Type one message per row, the way you'd type it in game:

```
/s Hello everyone!
/w [Some Name] Thanks for the help.
/d ! Stack on the commander
/g2 Guild missions in 5 minutes
Just a line in the current channel
```

<!-- screenshot: macro-editor-raw.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Raw text tab and its "Will send" list.*

- `/w [Name] message` whispers to Name.
- `/d ! message` is a squad broadcast.
- A row without a known channel command goes to the current channel, as typed.
- German, French and Spanish commands work too (`/sagen`, `/karte`, `/dire`, `/carte`, `/mapa`,
  `/gruppe`, `/groupe`, `/grupo`, ...).
- Below the box, **Will send:** shows how the rows were understood.

## The 199-character limit

GW2 chat takes at most 199 characters per message, counting the channel command. Next to each
message box a counter shows `23/199`. It turns **yellow from 150** and **bright red from 180**,
so you see the limit coming. A line over 199 gets a red line under it, "Over 199 characters: this
line won't be sent", and is refused. In Raw text the count is next to each row of **Will send**. If a line has
placeholders, the count is shown with "~", because the real length is only known when it's sent.

### Splitting a long line

(Not in a macro that [sends one line at random](#send-one-line-at-random).)

Under a line that's too long, **Split into two lines** moves the end of the message to a new line
under it, on the same channel (a whisper keeps its recipient, a squad line its **Broadcast** box).
It breaks at the last space that fits, so words stay whole. It never breaks inside `{ }` (a
placeholder) or `[ ]` (a chat link), and never so the new line starts with `/`, which the game
would read as a command. A message with no space where it's needed is cut after the last
character that fits. If the new line is still too long, split it again. A macro already at its
line limit says so instead. In Raw text, just start a new row.

On the **Current** channel, a command at the start of the line (like `/e` for an emote) stays on
the first line only: the new line is plain chat in whichever tab is open. Add the command to it
yourself if you want both lines as emotes.

<!-- screenshot: split-long-line.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: a line over 199 characters with its Split into two lines button.*

## Special characters

The game only takes typed characters from your Windows code page, the set your keyboard types
(on most Western PCs, "Western European": letters with accents, – , “ ” and €). The addon types
every character of that set as written. A character outside it, like ★, ☀, ♥ or an emoji on a
Western PC, can't be typed into chat at all, so a line with one isn't sent: a red line under it
names the characters (for example "★ (U+2605)"), and **Preview** and **Send now** say the same.
Take them out, or use other characters.

Blish HUD's Chat Shorts can send some of them because it pastes the line from the clipboard.
This addon never touches your clipboard, so it can't; the game itself also drops some of them
(☀, for example) even when pasted.

## Chat links

Waypoint, item and other chat links (like `[&BDAEAAA=]`) work as they are: paste them into the
message, and the game turns them into links when it's sent.

## Text file links

A macro can be kept in step with a `.txt` file, so you can edit it in Notepad while the game
runs. This is an advanced option: it only shows when **Advanced options** is ticked on the
addon's options page. See [Advanced options](Advanced-Options#text-file-links).

## Placeholders

Words in `{ }` like `{time}` or `{map}` are filled in when the message is sent. Hover over
**Placeholders (?)** in the editor for the list, or see [Placeholders](Placeholders).
