# Safety and troubleshooting

## How sending stays safe

Some chat macro tools can leave game keys stuck, for example Tab no longer targeting. This addon
is built so that can't happen:

- Keys and text are sent **only to the game window**, never into Windows' keyboard input. Your
  real keyboard state is never changed.
- Chat is opened with **your own Chat key** from Nexus. The addon never guesses a key.
- Your Shift, Ctrl, Alt and Tab are **never pressed or released for you**. If you're holding a
  modifier when a macro starts, it waits briefly and otherwise doesn't send.
- Text is typed character by character. Your clipboard is never used.
- If you left text in the chat box (typed, then closed chat with Escape), the addon clears it with
  End and Backspace before typing, so your line isn't added to the end of it.
- Every step is checked (chat opened, line sent, chat closed). If something goes wrong, it stops,
  closes chat with one Escape **only if it opened chat itself**, and sends nothing more.
- Hotkeys only listen: your key presses always reach the game as normal.

## The error window

When something goes wrong, a small **Chat Messages: error** window opens with the error, what
you did to get it, and two buttons:

- **OK** closes it. If more errors are waiting it says "Error 1 of 3", and OK shows the next.
- **Copy to clipboard** copies the error for a bug report: the addon version and build stamp,
  the Nexus version, your system (Windows, or Wine or Proton) and the languages, the time, what
  you did, the error, and where you were in game.

When a macro couldn't be sent, the window also has a **Check my setup** button (see
[below](#check-my-setup)) and a **Send log** button (your last sends and what happened to each:
see [Sending macros](Sending-Macros#send-log)), and **Copy to clipboard** adds the setup check's
list and your last 10 sends to the copied text.

The window stays in front of the library until you click **OK**, even if you click in the
library meanwhile. Errors from a hotkey or the quick menu also show a Nexus alert, and their
window opens without taking focus, so you can keep playing and read it later.

<!-- screenshot: error-window.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: the error window.*

## Check my setup

In the settings' **General** tab (the gear at the end of the library's toolbar), **Check my
setup** lists what the addon needs, each line with its state and what to do. Click **Check now**;
nothing is checked until you do, and it never presses a key.

| Line | OK means | If not |
|---|---|---|
| Chat key | Nexus knows the key you open chat with | **Problem:** set "Chat" in Nexus > Options > Game Keybinds. Nothing can be sent without it. |
| Squad Broadcast key | Nexus knows it, or none of your macros needs it | **Note:** set "Squad Broadcast" there too, if you send squad broadcasts. |
| Game data (MumbleLink) | The game shares where you are | **Later** on a loading screen or at character select: check again in game. **Problem** if it's missing or not updating: restart the game, and check that no other program uses MumbleLink. |
| Addon folder | A test file could be written and deleted | **Problem:** your macros and settings can't be saved. Check that the folder isn't read-only and the drive has space. |
| Your library | It's saved | **Note** when it's read-only (saved by a newer version of the addon), **Problem** when the last save failed (see the Nexus log). |
| Hotkeys | No hotkey clashes with anything (only listed when you have keyboard hotkeys) | **Note:** each clash is listed with its macro, the ones that never fire first: another program's Windows shortcut, a Nexus keybind that keeps the key, a hotkey shared by macros active in the same place; then a game key or a Nexus keybind that lets the key through (pressing it does both). Give the macro another hotkey, or change the other key. **Later** for a moment while they're checked. See [Game keys](Game-Keys). |
| Game keys | Where the game keys in the hotkey warnings come from, and their date | **Note** when only GW2's defaults are known, when the file is over 30 days old, or when a key file can't be used: save your bindings in the game (Options > Control Options > Save Bindings), then **Read them again** in the settings. See [Game keys](Game-Keys). |
| Advanced options | (only listed when off and it matters) | **Note:** macros linked to a text file can't be sent while it's off. See [Advanced options](Advanced-Options). |
| Map list | It's loaded from the GW2 API | **Note:** map names show as numbers until it loads. |

When a macro can't be sent, the error window's **Check my setup** button opens the settings at
this section and runs the check.

<!-- screenshot: setup-check.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: Check my setup in the settings' General tab, after Check now.*

## Messages you may see

| Message | What to do |
|---|---|
| Nexus doesn't know your "Chat" key | Set the Chat key in Nexus > Options > Game Keybinds to match the game. [Check my setup](#check-my-setup) lists what else is missing. |
| Nexus doesn't know your "Squad Broadcast" chat key | The same, for Squad Broadcast. Only needed for broadcast lines. |
| Chat didn't open | Check that the Chat key in Nexus matches your game setting. |
| A text box is open in game | You were typing in chat or another text box. Close it and try again, or tick **Wait until I've finished typing in chat** in the settings ([Sending macros](Sending-Macros#waiting-until-youve-finished-typing)). |
| ... wasn't sent: you changed map / chat was open too long | A macro waiting for you to finish typing was dropped. Send it again. |
| ... is waiting for chat. Cancel it first. | Another macro is waiting for you to finish typing. Wait for it, or click **Cancel** in its box. |
| A Shift, Ctrl, Alt or Windows key is held down | Release it and try again. |
| Already sending a macro | Wait for it to finish. |
| Chat closed while typing | You clicked away or pressed Escape. Send it again. |
| Not in game (loading screen or character select) | Wait until you are in the game world. |
| The game window isn't focused | Click into the game first. |
| Line 2: {random}: ... | A placeholder failed, so nothing was sent. The message says why. |
| Line 2: {txt} isn't available any more ... | The line still uses `{txt}` or `{json}`, which were removed. Edit the line to remove it. See [Placeholders](Placeholders). |
| Line 2: a placeholder would start a chat command ... | A placeholder's value would have put a `/` where chat reads a command, so nothing was sent. See [Placeholders](Placeholders). |
| Line 2: it has a control character ... | The line's own text has a tab, line break or another control character (for example from an imported file). Edit the line and send it again. |
| Line 2: it has characters that can't be typed into chat on this PC: ★ (U+2605) ... | The game only takes typed characters from your Windows code page. Take the named characters out (see [Special characters](Editing-Macros#special-characters)). |
| ... the GW2 API couldn't be reached | `{map}` needs the internet for a map it hasn't seen before. |
| ... is set on 2 macros | Two active macros share this hotkey. Change one, or set filters that don't overlap. |
| Your macros couldn't be saved | See the Nexus log. The addon keeps retrying. |

<!-- screenshot: send-alert.png (docs/screenshots.md) -->
> 📷 *Screenshot to come: a Nexus alert from a hotkey that couldn't send.*

## A hotkey does nothing

- Is the macro active here? Check **Where it's active** (see [Filters](Filters)).
- Are you typing in chat, or in a text box in another addon? Hotkeys are ignored then.
- Is another active macro using the same key? You'll see an alert.
- Is the key a Nexus keybind (Nexus > Options > Keybinds) that keeps the key? Then the addon
  never sees it. The editor says so in red, and [Check my setup](#check-my-setup) lists it.
- Holding the key down doesn't repeat it: press it again.

## A whisper arrives without its message

The addon can't see which chat box the game is typing into, only that a chat box is open. If the
game is slow to move from the name box to the message box, the message can be lost, and the
whisper goes out empty (or not at all) **without an error**. The addon waits for the game after
`/w` and after Tab to prevent this. If it still happens, for example at a very low frame rate,
please report it with your frame rate and where you were (see below).

## Getting help

Open an issue on the project's GitHub page, with what you did, what happened, and the lines from
the Nexus log that mention Chat Messages. If the error window was shown, click **Copy to
clipboard** and paste that in too.
