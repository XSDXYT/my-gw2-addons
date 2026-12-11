# Sending macros

There are three ways to send a macro. All of them type the lines into chat the same way.

## Send now

**Send now**, next to the macro's name at the top of the editor (or in a macro's right-click
menu), sends it straight away.
It always works, even where the macro's [filters](Filters) say it isn't active.

The editor shows the progress ("Preparing...", "Sending line 2 of 3...") and the result under
its name.

<!-- screenshot: send-status.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the status line after Send now.*

### Preview

**Preview**, next to **Send now**, shows what Send now would type, without sending anything:

- each line with its channel, as it goes into the chat box (`/s hello`, `/g3 see you`), with
  [placeholders](Placeholders) filled in;
- for a whisper, `/w Name`, then Tab, then the message;
- for a squad broadcast (when you're the commander), just the message.

It runs the same checks as a real send. If one fails (a line too long once filled in, a whisper
with no recipient, a placeholder that can't be filled in), the error window says why, exactly as
Send now would, and nothing is shown.

For a macro that [sends one line at random](Editing-Macros#send-one-line-at-random), it lists
every line and says one of them is sent.

The preview stays under the buttons until you change the macro's lines, pick another macro or
click **Close preview**. `{random}` and the time are filled in again when you really send, so
they can differ. `{map}` only uses map names the addon already knows: the first time on a map,
the preview may ask you to try again in a moment while the name is looked up.

<!-- screenshot: send-preview.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the preview under Send now.*

## Hotkeys

Each macro can have its own hotkey. In the macro editor, open **Hotkey and favourite**, click
**Set...** (or **Change...**) next to **Hotkey:** and press the key you want.

- You can add **Ctrl**, **Alt** or **Shift**. **Mouse 3** (middle), **Mouse 4** and **Mouse 5**
  work too, but only together with Ctrl, Alt or Shift (for example **Ctrl+Mouse 4**): on their
  own they're often dodge or a skill, so they'd send the macro by accident.
- Escape cancels. **Clear** removes the hotkey.
- Not allowed: left and right mouse buttons, Escape, a modifier key on its own, plain Mouse 3/4/5,
  and plain Tab, Enter, Space or Backspace.
- **Why never the left or right mouse button?** Not even with Ctrl, Alt or Shift. You click them
  all the time (to move the camera, target, use the UI), and in GW2 Ctrl+click and Shift+click
  already do things: they put chat links into chat and target or call targets. A macro on them
  would go off by accident, so the addon refuses them as a safety measure.
- A plain mouse hotkey set with an older version of the addon is kept but **doesn't work any
  more**: the tree shows it as `[Mouse 4: off, needs Ctrl/Alt/Shift]` and the editor in red.
  Click **Change...** to set a new one.
- **The key still does its normal job in game.** The addon only listens; it never blocks a key.
  Pick a key you don't use in game. Plain letters and numbers get a warning, because they're
  usually game keys; adding Ctrl, Alt or Shift is safer.
- **Game keys and Nexus keybinds:** if the key you press is a game key or a Nexus keybind, a
  pop-up says what uses it, for example `F1 is "Profession skill 1" in your game keys (from Nexus,
  2026-02-24)`, with **Use it anyway** and **Pick another key**. The hotkey is only saved after
  **Use it anyway**. The editor then keeps a yellow line under the hotkey (red for a Nexus keybind
  that keeps the key, because then the hotkey never fires). The addon reads your game keys from
  your saved bindings or Nexus' copy of them, and the Nexus keybinds from Nexus' file, only ever
  reading them: see [Game keys](Game-Keys). The first time you click **Set...**, a pop-up shows
  how to save your bindings in the game. Without either file it uses GW2's default keys and says
  so (`In GW2's default keys, F1 is "Profession skill 1"`).
- **A key that never arrives:** if **Set...** keeps waiting after you press a key, something
  ahead of the addon is using that key and doesn't pass it on: Nexus, another addon, or another
  program's shortcut (an overlay, a voice chat, your graphics card's software). After about a
  second the error window says so, and names the Nexus keybind when it's one: look for that key
  in Nexus' **Options > Keybinds**, your other addons' settings and those programs, or pick
  another one.
- **Another program's Windows shortcut:** some programs take a key for themselves as a Windows
  shortcut, and then Windows never passes it to the game at all, so the addon can't tell which
  key you pressed. If **Set...** still waits a few seconds after you pressed a key, a yellow line
  says so: find the program that uses it (an overlay, a voice chat, your keyboard's or graphics
  card's software) and change its shortcut, or try another key. A hotkey that's already set and
  becomes another program's shortcut gets a red line under it ("(another program uses the key)"
  on the section's title), and [Check my setup](Safety-and-Troubleshooting#check-my-setup) lists
  it. The addon checks this by asking Windows for the key for an instant (never while you hold
  that key or its Ctrl, Alt or Shift), then letting it go; it never presses anything. Some
  programs take keys in a way Windows can't report: then only the **Set...** hint shows.

<!-- screenshot: hotkey-game-key.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the hotkey row with the yellow note saying what the key does in the game.*
- Hotkeys don't fire while you're typing in chat or in any text box, or outside gameplay
  (loading screens, character select).
- A hotkey only sends a macro that's **active where you are** (see [Filters](Filters)). So two
  macros can share a key if they're never active in the same place, for example one for WvW and
  one for PvE.
- If a key is set on two macros that are both active, it sends nothing and shows an alert. The
  editor warns you about this ("Also set on: ...").
- If a hotkey send fails, a Nexus alert says why, since the library may be closed, and the
  [error window](Safety-and-Troubleshooting) opens (without taking focus) with the details.

<!-- screenshot: hotkey-set.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: a macro's hotkey row.*

### Cooldown

> **Advanced option:** only with **Advanced options** ticked on the addon's options page; see
> [Advanced options](Advanced-Options). While it's off, a
> cooldown you set is kept but ignored.

In the editor's **Advanced** section at the bottom, **Cooldown:** sets how many seconds the hotkey waits before it sends that
macro again: 0 (off, the default) up to 600 (10 minutes).

- It counts from when the macro was last sent, **from anywhere**: a hotkey, the quick menu or
  **Send now**.
- **Only the hotkey waits.** Send now and the quick menu always send, because you picked the
  macro on purpose.
- The first press during the cooldown shows one Nexus alert, for example `Say: cooldown, wait
  3 s.`; more presses during the same cooldown are ignored without an alert.
- While it runs, the editor shows how long is left, for example `(12 s left)`.
- If the send failed, there's no cooldown, so you can try again.
- Even with no cooldown, a hotkey ignores presses for **1 second** after its macro was sent, so
  a bouncing key or a double press doesn't send it twice.
- The cooldown is saved with the macro and comes along in exports. The time left isn't saved:
  after a reload, the hotkey works at once.

<!-- screenshot: hotkey-cooldown.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Cooldown row with "(12 s left)".*

## Quick menu

The quick menu shows your library as nested menus, so you can pick a macro with the mouse.

- **Right-click the chat bubble icon** in the Nexus bar, or
- set a key for **Open Chat Messages quick menu** in Nexus > Options > Keybinds, to open it as a
  pop-up.

It lists only the macros that are active where you are, and hides folders with none. Macros are
coloured by channel, show their hotkey, and preview their lines when you hover over them (with
the macro's [note](Editing-Macros#note) in grey above them, if it has one). The
bottom item opens or hides the library.

### Favourites and recently sent

Above the folders, the quick menu lists:

- **Favourites:** the folders and macros you marked as a favourite, in library order, on
  **every map**, whatever their filters. Mark one with the **Favourite** box (in a macro's editor
  or a folder's details), or right-click it in the library > **Favourite** (click again to
  unmark it). Favourites have a `*` after their name in the library.
  - A favourite that isn't [active where you are](Filters) is **faded**. Clicking it still sends
    it; its hotkey still follows its filters.
  - A favourite **folder** opens as a sub-menu with everything inside it, whatever the filters
    (what isn't active here is faded).
  - You can have up to **10** favourites (folders and macros together). To mark another,
    untick one first: the addon tells you if you try.
- **Recently sent:** the macros you sent last, newest first, from anywhere (a hotkey, the quick
  menu or Send now). A favourite isn't listed here again. It shows 5 by default; set 0 to 10, or
  **Clear the list**, in the settings' **Library** tab, under **Quick menu** (**Recently sent in the quick
  menu**). The list is kept when you restart the game.

Recently sent only shows macros that are active where you are. Both lists show each item with
its folders in brackets, and deleted macros drop out. A macro you export or import isn't a favourite on the other side:
favourites are your own.

<!-- screenshot: quick-menu-favourites.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the quick menu with Favourites and Recently sent above the folders.*

**Searching the menu:** type in the box at the top to swap the folders for a flat list of the
macros active here that match (by name, line text, whisper recipient or hotkey), each with its
folders in brackets. Click one, or use the keyboard: the first one you can send is highlighted,
**up** and **down** move the highlight, and **Enter** sends the highlighted one. When you open the
menu with its key, you can type at once; in the right-click menu, click the box first. The box is
empty again each time the menu opens. While you type in it, your keys (arrows and Enter included)
go to the box, never to the game.

<!-- screenshot: quick-menu-search.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the quick menu with a search typed and its flat result list.*

![The quick menu with a macro's line preview](../images/quick-menu.png)

## One at a time

Only one macro is sent at a time. A trigger that comes in while a macro is still being sent is
ignored (the [send log](#send-log) lists it).

## Waiting until you've finished typing

Normally a macro you send while the game's chat box is open (you're typing) isn't sent: the
addon tells you "A text box is open in game". With **Wait until I've finished typing in chat**
ticked (settings, **General** tab, **Sending macros**; off by default), it waits instead and goes
out once you're done:

- It's for **Send now** and the **quick menu**. **Hotkeys never wait**: while you type, their
  keys are letters going into chat, so they're ignored as before.
- The wait starts when you **close chat**. The macro goes out after the delay you set next to
  the checkbox, **2 to 10 seconds** (2 by default). If you open chat again, switch to another
  window, or a loading screen comes up during the delay, the delay starts over once you're back.
- A small box shows the waiting macro, `"Say hello": waiting for chat to close...`, then the
  countdown, `"Say hello": sends in 2 s`, with **Cancel**. It starts at the top centre of the
  screen; drag it anywhere and it stays there.
- **It isn't sent**, and an alert says why, if you **change map** while it waits, if it's **still
  waiting after 60 seconds** (chat stayed open, or you were away), or if you delete the macro.
  **Cancel** and turning the setting off drop it too, without an alert.
- The game only tells addons that *a* text box of its own is open, not which one: typing in
  another one (the Trading Post's search, for example) counts as chat too.
- **One at a time:** while one macro waits, starting another is refused ("... is waiting for
  chat. Cancel it first."), and hotkeys are ignored.
- When it's due, everything is checked again, as for any send: the game in front, in
  gameplay, chat closed. What goes out is the macro as it is then, so an edit you make while it
  waits counts. Send now still ignores the macro's filters, as always.
- The [send log](#send-log) shows it as **Waiting for chat**, then **Sent** with how long it
  waited ("Sent 1 line. (Waited 7 s for chat.)"), or **Not sent** with the reason.

<!-- screenshot: chat-wait-box.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the waiting box with its countdown and Cancel.*

<!-- screenshot: chat-wait-setting.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Sending macros setting in the General tab.*

## Send log

"Did my hotkey fire?" The **Send log** window lists your last 50 sends since the game started,
newest first. Open it with **Send log** in the library's toolbar, in the Quick Access menu
(right-click the chat bubble icon), or in the error window after a macro couldn't be sent.

Each row has the time, the macro, how you started it (**Send now**, **Hotkey** with its key, or
**Quick menu**), its channels and what happened:

- **Sent** (green): every line went out (for a macro that sends one line at random: which line,
  like "Sent line 3 of 5").
- **Failed** (red): it stopped part-way, and why (for example "Line 2: chat didn't open").
- **Refused** (yellow): it never started, and why (a text box was open, the game window wasn't
  focused, an advanced option is off...).
- **Ignored** (grey): a hotkey press that didn't start anything, because another macro was still
  being sent or [waiting for chat](#waiting-until-youve-finished-typing), its cooldown wasn't
  over, or you pressed it again within a second. The same press repeated shows once, as
  "Ignored x3".
- **Waiting for chat** (grey): held until you've finished typing; it changes to **Sent**,
  **Failed** or **Not sent** (yellow, with the reason: you cancelled it, changed map, chat was
  open too long...).

A hotkey pressed while a text box is open (chat, or a box in the addon) goes to that box, so it
isn't listed.

**Copy to clipboard** copies the list for a bug report, and **Clear** empties it. It's kept only
until the game closes, and what your lines say is never kept: only the macro's name and its
channels (whispers without the name).

<!-- screenshot: send-log.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Send log window with a few sends.*

## While a macro is sent

- Don't type or press keys until it's done. If you open chat yourself, click away or press
  Escape, the macro stops with a message.
- Don't hold Shift, Ctrl, Alt or the Windows key: the addon waits briefly for them to be
  released, and otherwise doesn't send.

See [Safety and troubleshooting](Safety-and-Troubleshooting) for the messages you may see.
