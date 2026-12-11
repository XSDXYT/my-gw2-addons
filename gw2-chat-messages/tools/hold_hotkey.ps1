# SPDX-License-Identifier: LGPL-3.0-only
<#
.SYNOPSIS
  Holds a key combination as a Windows global shortcut until you press Enter, the way an overlay
  or a voice chat does, so in-game check F10 can be run on any PC.

.DESCRIPTION
  While it runs, Windows gives the combination to this window: the game (and the addon) never get
  it. Press Enter here to let it go. Nothing is pressed or sent; it only reserves the key.

.EXAMPLE
  powershell -NoProfile -ExecutionPolicy Bypass -File tools\hold_hotkey.ps1 -Key F11 -Ctrl
#>
param(
    [Parameter(Mandatory = $true)][string]$Key, # a System.Windows.Forms.Keys name: F11, K, NumPad5, ...
    [switch]$Ctrl,
    [switch]$Alt,
    [switch]$Shift
)

Add-Type -AssemblyName System.Windows.Forms
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class HoldHotkey {
  [DllImport("user32.dll", SetLastError=true)] public static extern bool RegisterHotKey(IntPtr h, int id, uint mods, uint vk);
  [DllImport("user32.dll")] public static extern bool UnregisterHotKey(IntPtr h, int id);
}
'@

$vk = [uint32][System.Windows.Forms.Keys]$Key
$mods = [uint32]0x4000 # MOD_NOREPEAT
if ($Alt)   { $mods = $mods -bor 1 }
if ($Ctrl)  { $mods = $mods -bor 2 }
if ($Shift) { $mods = $mods -bor 4 }
$name = (@(if ($Ctrl) { 'Ctrl' }; if ($Alt) { 'Alt' }; if ($Shift) { 'Shift' }; $Key) -join '+')

$id = 0x4D44
if (-not [HoldHotkey]::RegisterHotKey([IntPtr]::Zero, $id, $mods, $vk)) {
    $err = [Runtime.InteropServices.Marshal]::GetLastWin32Error()
    if ($err -eq 1409) { Write-Host "$name is already another program's Windows shortcut." }
    else { Write-Host "Couldn't hold $name (error $err)." }
    exit 1
}
try {
    Write-Host "Holding $name as a Windows shortcut. Press Enter here to let it go."
    [void][Console]::ReadLine()
}
finally {
    [void][HoldHotkey]::UnregisterHotKey([IntPtr]::Zero, $id)
    Write-Host "$name let go."
}
