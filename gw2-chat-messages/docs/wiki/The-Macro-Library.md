# The macro library

The library window holds all your macros. Open it by left-clicking the chat bubble icon in the Nexus
bar, from the addon's page in Nexus options ("Open macro library"), or with the "Show/hide Chat
Messages library" keybind.

The window has two parts: the **tree** on the left, and the **details** of the selected item on
the right (laid out as described in [Editing macros](Editing-Macros#the-editor)). A folder's details show its level, what's in it, a **Favourite** box (see
[Favourites and recently sent](Sending-Macros#favourites-and-recently-sent)), **Where it's
active** (its [filter](Filters#filters-on-folders), for everything inside it) and buttons for a
new folder or macro inside it.

![The library window, with the tree and the editor](../images/library-window.png)

## The welcome and the tour

The first time the addon starts (with no library yet), your library starts with the
[Examples folder](#the-examples-folder), and the library window opens by itself once you're in
game, with a welcome in front of it (framed in yellow, like the tour). The welcome asks **Take a short tour of the library
window?** It stays until you answer it (closing the library leaves it open), and if you close
the game first, it asks again next time.

The tour has eight steps. Each one outlines a part of the window in yellow (the tree, New
folder and New macro, the search box, a macro's **Send now** and **Preview**, its lines and its
folding sections) with a box beside it, framed in the same yellow; the last two tell you about the quick menu and the
options page. It opens the Examples folder and shows you one of its macros (**Two channels**).
**Back** and **Next** move between the steps, and **Skip the tour** stops it. Closing the
library window stops it too.

To take the tour again, click **Take the tour** on the addon's page in Nexus options. If you
update from an older version and already have macros, you don't get the welcome.

![The welcome on a first run](../images/welcome.png)

![A step of the tour, with Send now and Preview outlined](../images/tour-step.png)

## The Examples folder

A new library starts with an **Examples** folder that shows what a macro can do. None of them has a hotkey, so nothing is sent until you choose to. Select a macro to see how it's made, try **Preview** or **Send now**, and change or
delete anything you like. It's an ordinary folder.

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

- The examples are in the addon's language at the time, and none has a hotkey.
- The welcome only asks once. If you delete the examples, or start over by removing
  `macros.json`, they don't come back by themselves.
- To get them back, click **Add the example macros** on the addon's page in Nexus options. The
  library opens and:
  - **If you still have the Examples folder** (even renamed or moved), it asks whether to
    **replace** it with a fresh copy, in the same place. The old folder goes to the trash bin
    (or, with the trash bin off, is deleted for good), with everything in it, including macros
    you added or changed there. The two are never merged.
  - **If you had the examples before** but deleted them, it asks whether to add them again.
  - Otherwise it adds them at once.
  Your other macros are never changed.

![The "Replace the examples?" prompt](../images/examples-replace.png)

![The library on a first run, with the Examples folder open](../images/starter-library.png)

## Folders and macros

- Folders can be nested up to **6 levels** deep, for example *Raids › Wing 3 › Escort*. Macros can
  sit in any folder, or at the top level.
- Names are up to 100 characters. Two items in the same folder can't have the same name.
- **New folder** and **New macro** at the top create the item in the folder shown as "New items
  go into: ..." (the selected folder, or the top level).
- A new macro starts with one empty line to **Current** (the chat tab that's open), with the
  cursor in its message box: type the message, or pick another channel first.
- **New folder** is refused where the folder would go past level 6.
- When you create or rename a folder, the name box also has **Active in:** PvE, WvW, PvP: the
  game modes everything in the folder is limited to (see
  [Filters on folders](Filters#filters-on-folders)).

![The New folder name box with "Active in:"](../images/new-folder-modes.png)

### Folder colours

Select a folder and pick a colour in its **Colour:** row: **Default** (the usual pale yellow) or
one of eight colours (red, orange, yellow, green, teal, blue, purple, pink). The folder's name
is drawn in it in the library, the quick menu, **Move to...** and the Import and Export windows, so *Raids*,
*WvW* or *Guild* stand out in a big library. Only that folder's name changes: the folders inside
it keep their own colour, and macros keep their channel's colour. A folder that isn't active
where you are is still dimmed.

The colour is saved with the folder in `macros.json` and goes along when you export it.

<!-- screenshot: folder-colours.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: coloured folders in the library, and a folder's Colour row.*

## Search

The **Search (Ctrl+F)** box above the tree finds folders and macros in a big library. Type part
of:

- a folder's or macro's **name**,
- the **text of a macro's lines**, or a whisper's **recipient**,
- a **hotkey**, like `ctrl+f1`,
- a macro's [note](Editing-Macros#note).

Case and accents don't matter: `cafe` finds `Café`. While you search:

- The tree shows only what matches, with the folders above each match opened. Matched text in a
  name is highlighted; a macro found by its lines, hotkey or note says "(found in its lines)",
  "(found in its hotkey)" or "(found in its note)". A matching folder shows everything inside it.
- A line above the tree counts the matches, or says nothing matches.
- Dragging, **Move up** and **Move down** are off, because the tree isn't complete. The trash bin
  isn't searched or shown.
- A selected item that no longer shows is unselected.

Click **x** next to the box, or press **Escape** in it, to clear the search: the whole tree is
back, with the same folders open and closed as before. **Ctrl+F** anywhere in the library window
puts the cursor in the box. Hotkeys don't fire while you type in it.

### Only what's active here

Under the search box, the checkbox shows only the macros your hotkeys and the quick menu would
use where you are now. Its label says where that is, for example **Only active in WvW on
Eternal Battlegrounds (38)** or **Only active in PvE on Queensdale (15)**, and it follows you as
you change maps. Folders with nothing active are hidden, and the line above the tree says how many
macros are active here. It works together with the search text, and the addon remembers it.
Like searching, it turns off dragging and **Move up** / **Move down** while ticked. (See
[Filters](Filters) for setting where a macro is active.)

![The library while searching, with a highlighted match](../images/search.png)

## Right-click menu

Right-click any item in the tree for:

- **New folder inside** / **New macro inside** (folders)
- **Send now** (macros)
- **Duplicate** (macros): a copy right below it, without the hotkey, see
  [Editing macros](Editing-Macros#duplicate)
- **Favourite**: ticks or unticks it (folders and macros, up to 10), see [Favourites and recently sent](Sending-Macros#favourites-and-recently-sent)
- **Rename**
- **Move up** / **Move down** (not while [searching](#search)): one place up or down. On the
  first item in a folder, **Move up** takes it out of the folder, just above it (click again to
  keep climbing to the top level); **Move down** on the last item takes it out just below it.
- **Move to...**: a window lists **Top level** and all your folders, with a search box. Pick
  one and click **Move** (or double-click it): the item goes to the end of that folder. Places
  it can't go (inside itself, too deep, a name already used there, where it is now) are greyed
  out; hover one to see why.
- **Export**: save as a .json or .txt file, or copy to the clipboard (see
  [Import and export](Import-and-Export))
- **Import into this folder...** (folders)
- **Sort contents A-Z**, **Expand all inside**, **Collapse all inside** (folders)
- **Delete (to trash bin)**: moves it, and everything inside a folder, to the
  [trash bin](#trash-bin). If you turned the trash bin off, this is **Delete...**: it asks first,
  says how many folders and macros are inside, and can't be undone.

![The right-click menu of a folder](../images/tree-context-menu.png)

<!-- screenshot: move-to.png (docs/screenshots.md) -->
*Screenshot to come: the Move to... window.*

Right-click the **empty space** under the tree for **New folder at the top level**, **New macro
at the top level**, **Expand all**, **Collapse all** and **Sort A-Z** (the same as the toolbar's
buttons, but new items always go to the top level).

## Trash bin

Deleted folders and macros go to the **Trash bin** at the bottom of the library tree, so a
mistake can be undone. You can also drag an item onto the bin. Its counter shows folders/macros:
**Trash bin (1/4)** is 1 folder and 4 macros, counting everything inside deleted folders.
The trash bin is never exported, and isn't imported from someone else's `macros.json`.

- Click an item in the bin to see what it is, when it was deleted (in your local time) and where from. Items in the
  bin can't be sent, edited or used by a hotkey, and don't show in the quick menu.
- **Restore** (button, or right-click the item): it goes back where it was. If its folder has
  been deleted since, you choose: **Recreate the folders** or **Put it at the top level**. If an
  item with the same name is already there, the restored one gets " (2)" added (a very long name
  is shortened so it fits).
- **Delete permanently...** removes one item for good. Right-click the bin > **Empty trash
  bin...** removes everything in it. Both ask first and can't be undone.
- Items stay in the bin until you restore them or empty it.
- To turn the bin off: the settings' **Library** tab (Trash bin), untick **Use a trash bin for
  deleted folders and macros**. Delete then asks first and removes items for good. Anything
  already in the bin stays there until you empty it.

![The trash bin opened, with an item selected](../images/trash-bin.png)

## Drag and drop

Every row has a small dotted **grab handle** at the left edge of the tree. Drag an item by its
handle, or by its name, to move it:

- Drop it on the **middle of a folder** to put it inside that folder.
- Drop it **above or below an item** to place it next to that item.

While you drag, a line shows where the item will land, or a frame shows the folder it will go
into, and the tooltip says what the drop will do ("Into Raids", "Above Stack", "At the end of the
top level"). A move is refused if it would put a folder deeper than level 6, or if the target
already has an item with the same name: the tooltip tells you why. Drop an item on the **Trash
bin** to delete it (with the bin on).

Dragging is off while you [search](#search) or have **Only active...** ticked: the handles are
faded, and hovering one says what to clear.

<!-- screenshot: tree-grab-handles.png (docs/screenshots.md) -->
*Screenshot to come: dragging a macro by its handle, with the drop line and the tooltip.*

## Toolbar

The buttons are in groups:

- **New folder** / **New macro**: they go into the selected folder (the line under the toolbar
  says which).
- **Expand all** / **Collapse all**, and **Sort A-Z**: sorts every folder, folders first and then
  macros, each alphabetically.
- **Import and export**: a menu with **Import...**, **Export all**, **Export some...** and
  **Exports folder** (see [Import and export](Import-and-Export)).
- **Send log**: your last sends and what happened to each (see
  [Sending macros](Sending-Macros#send-log)).
- **The gear** (last): opens and closes the [Settings window](#settings).

With nothing in the library yet, the tree says so and points to **New macro**, and to the
example macros in the settings (**Add the example macros**, Library tab).

## Settings

The addon's settings are on its page in **Nexus > Options > Addons > Chat Messages**, and also in
a **Chat Messages settings** window of its own, so you don't have to go through Nexus. Open it with:

- **the gear** at the end of the library's toolbar;
- the Quick Access menu: right-click the chat bubble icon and pick **Settings**;
- a key, if you set one for **Show/hide Chat Messages settings** in Nexus > Options > Keybinds
  (none by default).

Both show the same settings, in five tabs: a change in one shows in the other at once.

- **General:** **Open macro library**, **Take the tour**, **Show what's new after each update**,
  [Check my setup](Safety-and-Troubleshooting#check-my-setup), [Game keys](Game-Keys),
  [Wait until I've finished typing in chat](Sending-Macros#waiting-until-youve-finished-typing),
  and the [Advanced options](Advanced-Options) box (last, since it changes what the other tabs
  show).
- **Look and language:** [Text size](#text-size), [Pie UI's colours](#pie-uis-colours), the
  [Language](Languages), and your own language files.
- **Library:** [channel names after macros](#channel-names), the [trash bin](#trash-bin),
  **Add the example macros**, the quick menu (**Recently sent**), and the map list the filters
  use.
- **Backups** and **Restore:** see [Backups and Restore](Backups-and-Restore).

The tabs are framed boxes at the top; the selected one is filled and joins the line under them.
Each tab is split into titled sections. Where a setting has a longer explanation, hover the grey
**(?)** after it: the explanation opens beside or below the mouse cursor, never under it, at any
interface size and with any mouse contrast setting (this goes for all of the addon's tooltips).

<!-- screenshot: tooltip-cursor.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: a (?) tooltip beside the big cursor, at a large interface size.*

The addon's version, its build, the links to this project and to
[ArenaNet's macro policy](ArenaNet-Policies) are at the bottom, under a line.
The window uses the addon's text size; Nexus' page keeps Nexus' font.
The window remembers where you put it and how big it was.

<!-- screenshot: settings-window.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the gear in the toolbar and the Settings window.*

## Text size

The **Text size** dropdown (in the settings' **Look and language** tab: the gear at the end of the toolbar)
sets how big the text is in all of this addon's windows: the library, the Import window, the
quick menu, the Settings window and their tooltips. Nexus' own options page isn't changed.

- The sizes are the fonts Nexus provides, shown with their size in pixels, for example
  "Default (15 px)", "Nexus font (20 px)" and "Nexus large font (24 px)". How many there are
  depends on Nexus.
- The addon starts with **Nexus font**, the size Nexus' own text uses. Pick **Default** for
  smaller text, or a bigger one.
- Open windows grow or shrink to match, and stay on screen.
- Long text wraps at the edge of the window. Buttons that don't fit move to the next line. If a
  name is too long for the tree, scroll it sideways.
- Your choice is saved in `settings.json` and used again next time.

![The library at a large text size, with the Text size dropdown open in the settings](../images/text-size.png)

## Pie UI's colours

[Pie UI](https://github.com/PieOrCake/pie_ui) is another Nexus addon, with themes of its own. If
you use it, tick **Use Pie UI's colours in this addon's windows** in the settings' **Look and
language** tab (*Colours*). This addon's windows (the library, the quick menu, the Settings
window and the others) then take the colours of the theme you picked in Pie UI, and change when
you change it there. It's off by default: like other addons, this one uses Nexus' look.

- Only the colours change, not the text size or anything you send. Channel colours, folder
  colours and the yellow and red warnings stay as they are.
- The addon's page in Nexus > Options, Nexus' own windows and other addons aren't changed.
- You can tick it before Pie UI is installed. A grey line under it says when Pie UI isn't
  loaded; the windows keep Nexus' look until it is.

<!-- screenshot: pie-ui-theme.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the library and the Settings window in a Pie UI theme.*

## Dimmed macros

Macros that aren't active where you are right now (see [Filters](Filters)) are shown dimmed.
They still work with **Send now**. A macro that's dimmed with "(advanced option)" in grey after
its name is linked to a text file while [Advanced options](Advanced-Options) are off: it can't be
sent anywhere until you turn them on.

Hover over a macro for a moment to see its lines, each with its channel (and its note, in grey,
above them), the same preview as in the [quick menu](Sending-Macros#quick-menu).

<!-- screenshot: tree-preview.png (docs/screenshots.md) -->
*Screenshot to come: a macro's lines shown on hover in the library.* A folder whose own filter (or a folder above it) is off here
is dimmed too, with everything inside it. A folder with a filter shows it after its name, like
`Roaming  [WvW, 2 maps]`.

## Channel names

A macro takes the colour of its first line's channel. To see its channels in words too, tick
**Show each macro's channels after its name** in the settings' **Library** tab. Each macro then
shows them in grey after its name, in line order and each once, for example `[Squad]`,
`[Party + Say]`, `[Squad broadcast]` or `[W: Name]` (after three, "+ 2 more"). The quick menu
shows them after the name too. It's off by default.

<!-- screenshot: channel-tags.png (docs/screenshots.md) -->
*Screenshot to come: the library with channel names after the macros.*
