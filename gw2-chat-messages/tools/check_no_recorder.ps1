# SPDX-License-Identifier: LGPL-3.0-only
# Checks that a DLL doesn't contain the frame recorder (src/PerfRecorder.*) or the test
# checklists (src/Checklist.* and their two lists), which are only for builds made on the owner's
# PC. CI runs it on every DLL it builds, and the Release workflow before publishing, so no
# published release can have them.
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File tools\check_no_recorder.ps1 -Dll build\Release\GW2_Chat_Messages.dll
# Exits 1 if any of their marks is in the file. -ExpectRecorder turns the check around (for a
# local build, to see that the check would find every one of them).
param(
    [Parameter(Mandatory = $true)][string]$Dll,
    [switch]$ExpectRecorder
)
$ErrorActionPreference = "Stop"

# The same text as kMarker in src/PerfRecorder.cpp and in src/Checklist.cpp.
$marker = "CHATMSG-FRAME-RECORDER"
$checklistMarker = "CHATMSG-TEST-CHECKLIST"
# The checklists' resource types (src/GW2_Chat_Messages.rc), stored in UTF-16 in the DLL.
$checklistTypes = @("TESTLIST", "SHOTLIST")

if (-not (Test-Path -LiteralPath $Dll)) { throw "No such file: $Dll" }
$bytes = [System.IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Dll).Path)
# Latin-1 maps every byte to one character, so the marker's offset is the byte offset.
$latin = [System.Text.Encoding]::GetEncoding(28591)
$text  = $latin.GetString($bytes)

$marks = [ordered]@{
    "the frame recorder ($marker)"            = $text.Contains($marker)
    "the test checklists ($checklistMarker)"  = $text.Contains($checklistMarker)
}
foreach ($t in $checklistTypes) {
    $marks["the checklists' $t resource"] = $text.Contains($latin.GetString([System.Text.Encoding]::Unicode.GetBytes($t)))
}
$found   = @($marks.Keys | Where-Object { $marks[$_] })
$missing = @($marks.Keys | Where-Object { -not $marks[$_] })

if ($ExpectRecorder) {
    if ($missing.Count -eq 0) { Write-Host "The frame recorder and the test checklists are in $Dll (as expected for a local build)."; exit 0 }
    Write-Host "Not in ${Dll}: $($missing -join ', ')."; exit 1
}
if ($found.Count -gt 0) {
    Write-Host "::error::$Dll contains $($found -join ', '). They must never be in a CI or released build."
    exit 1
}
Write-Host "No frame recorder or test checklists in $Dll."
exit 0
