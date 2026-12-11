# Game keys

When you give a macro a hotkey, the addon checks what else that key does: a game key (Ctrl+T is
"Call target"), a Nexus keybind (Ctrl+O opens Nexus' menu), or another of your macros. It warns
you if there's a clash. To know your own game keys, not only GW2's defaults, it reads them from
files on your PC. This page says which files those are, what's in them, what the addon does with
them, and how to keep them up to date.

**In short:** the addon only reads these files. It never writes to, moves, renames, deletes or
copies them, and nothing from them is sent anywhere or leaves your PC.

## Where the keys come from

| What | File | Written by | What's in it |
|---|---|---|---|
| Your saved bindings | `Documents\Guild Wars 2\InputBinds\*.xml` (the newest one) | The game, when you click **Save Bindings** | The game actions you changed from the defaults, with their keys |
| Nexus' copy of your game keys | `<GW2>\addons\Nexus\GameBinds.xml` | Nexus, when you set keys in **Nexus > Options > Game Keybinds** | Every game action Nexus knows, with its keys |
| Nexus keybinds | `<GW2>\addons\Nexus\InputBinds.json` | Nexus, when you set keys in **Nexus > Options > Keybinds** | The keybinds of Nexus and of every addon (this one too) |

`<GW2>` is your game folder. The usual full paths:

| Install | Game folder (`<GW2>`) |
|---|---|
| Standalone (ArenaNet's installer) | `C:\Program Files\Guild Wars 2` |
| Steam | `C:\Program Files (x86)\Steam\steamapps\common\Guild Wars 2` |

Your saved bindings are in the same place for both: `C:\Users\<you>\Documents\Guild Wars 2\InputBinds`.
If Windows moved your Documents folder (to OneDrive, say), the addon follows it there.

**Which game keys are used:** the newer of your saved bindings and Nexus' copy, by the file's
date. When neither can be read, the addon falls back to GW2's default keys (PC, US keyboard).
Every warning says where its keys came from and how old they are, for example
`Ctrl+F1 is "Profession skill 1" in your game keys (from Nexus, 2026-02-24)`, so an old file never
looks like the truth.

## What's never read, and why

- **`%AppData%\Guild Wars 2\Local.dat`**, where the game keeps your live settings. It's a binary
  file in a format ArenaNet doesn't document, it changes with game updates, the game has it open
  and rewrites it while it runs, and it also holds account details. Reading it would be fragile
  and isn't the addon's business.
- **The game's memory.** Reading or changing it is tampering with the game client, which
  [ArenaNet's policies](ArenaNet-Policies) don't allow.

That's why the addon asks you to save your bindings: it's the game's own, supported way to write
your keys to a file.

## What each file contains

**Your saved bindings** list only what you changed. Each action has an id (the same in every
language), its name in your game's language, and up to two keys (a primary and a secondary). A
key the file doesn't mention keeps its default; `device="None"` means you removed it.

```xml
<InputBindings>
    <action name="Autorun" id="7" device="Keyboard" button="4" mod="6"/>
    <action name="Turn Left" id="4" device="None"/>
    <action name="Strafe Left" id="2" device2="Keyboard" button2="81"/>
</InputBindings>
```

Here Autorun is on Ctrl+Alt+\ (`button` is the game's own key code; `mod` adds Shift 1, Ctrl 2,
Alt 4), Turn Left has no key any more, and Strafe Left got Q as its second key.

**Nexus' copy** has the same layout, but lists every action with Nexus' own English names:

```xml
<action name="((MoveForward))" id="0" device="Keyboard" button="87" device2="Keyboard" button2="31" />
```

**Nexus keybinds** is a list of each keybind's name, its key and Ctrl/Alt/Shift, and whether it
lets the key through to the game (`Passthrough`):

```json
{ "Identifier": "KB_MENU", "Code": 24, "Ctrl": true, "Alt": false, "Shift": false, "Type": 1, "Passthrough": false }
```

That's Nexus' menu on Ctrl+O. A Nexus keybind that doesn't let the key through keeps it: a macro
hotkey on the same key never fires.

## What the addon uses them for

- **When you set a hotkey:** if the key you press is a game key or a Nexus keybind, a pop-up says
  what uses it, with **Use it anyway** and **Pick another key**. The hotkey is only saved after
  **Use it anyway**. It's a warning, not a refusal: the files can be out of date, and you may know
  better.
- **In the macro editor:** a yellow line under the hotkey says what else the key does (red when
  the hotkey can never fire), and the section's title gets a short note, for example
  "(it's a game key)".
- **In [Check my setup](Safety-and-Troubleshooting#check-my-setup):** the **Hotkeys** line
  compares every macro's hotkey with your game keys, the Nexus keybinds, other programs' Windows
  shortcuts and your other macros, and lists each clash. The **Game keys** line says where the
  keys come from and how old they are.
- If **Set...** never gets the key you pressed because a Nexus keybind keeps it, the error names
  that keybind.

What it doesn't do: nothing from these files is sent to chat, to the internet or anywhere else,
it isn't saved in the addon's own files, and none of your keys are changed. The addon keeps what
it read in memory while the game runs, only to show these warnings.

<!-- screenshot: key-clash.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the pop-up after pressing a key that's already a game key.*

## Saving your bindings

The first time you click **Set...** on a hotkey, a pop-up shows these steps (once; it's always in
the settings too):

1. In the game, open **Options** (F11) > **Control Options**.
2. At the bottom, click **Save Bindings** and save them under any name.
3. Back in the addon, click **Done, read them now** (in the pop-up), or **Read them again** in the
   settings.

Do it again whenever you change your keys. If you set your game keys in Nexus instead (Nexus >
Options > Game Keybinds), Nexus' copy is newer and is used; there's nothing to save.

<!-- screenshot: key-steps.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the "Your game keys" pop-up with the steps.*

## In the settings

**Settings > General > Game keys** (the gear at the end of the library's toolbar) shows where the
game keys come from now ("From your saved bindings (My keys.xml, 2026-12-03)", "From Nexus' copy
of your game keys (2026-02-24)", or "Only GW2's default keys are known"), how many Nexus keybinds
were read, and any file that couldn't be used. Its buttons:

- **How to save them...** shows the steps above.
- **Read them again** reads the files now (after you saved new bindings).
- **Open the folder** opens the saved bindings' folder (or `Documents\Guild Wars 2` until you've
  saved some).

The files are also read when the game starts, when you click **Set...** or look at a hotkey and
the last read is over a minute old, and when you click **Check now** in Check my setup. A file
that hasn't changed isn't read again.

<!-- screenshot: game-keys-settings.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the Game keys section in the settings' General tab.*

## When they're out of date

If the file the keys come from is more than 30 days old, the settings show it in yellow and Check
my setup gives a **Note**: if you've changed keys since, save your bindings again. The same Note
shows when only GW2's defaults are known.

## When a file is missing or can't be read

- **Missing** (you never saved bindings, or Nexus has no copy): nothing to warn about; the other
  file or GW2's defaults are used, and the settings say which.
- **Can't be used** (damaged, edited by hand, too big): it's skipped, the other file or the
  defaults are used instead, and the settings and Check my setup name the file and why ("isn't
  valid XML", "too big"). The Nexus log has the same line.
- The addon never tries to repair such a file. To fix it, save your bindings again in the game
  (or set your keys in Nexus again).

## Limits

- **Only keys the addon knows.** The game stores keys as its own codes. The addon knows the
  letters, numbers, F1-F12, the arrows, Page Up/Down, Num Lock, Num + and Num -, Enter, Tab,
  Space, Backspace, Print Screen and the `` ` `` `-` `=` `\` `/` keys, each checked against a
  real file. A key it doesn't know yet (for example most of the number pad, or Insert and Delete)
  is left out, never guessed, so it gets no warning.
- **Mouse buttons** in the game's keys aren't read yet, for the same reason.
- **Names:** actions the addon knows get its own name, in your language ("Call target"). Others
  keep the file's name: from your saved bindings that's the game's own name in your game's
  language; from Nexus' copy it's Nexus' English name, made readable ("Ui Something").
- These files are treated as untrusted (anyone can edit them): they're size-limited (1 MB) and
  read by a small reader of the addon's own that only understands this one format.
