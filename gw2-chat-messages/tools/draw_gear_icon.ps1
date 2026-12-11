# SPDX-License-Identifier: LGPL-3.0-only
# Draws the settings gear for the library's toolbar (64x64 PNG, transparent): resources\icons\gear.png.
# A bold, simple cog (six wide teeth, a clear centre hole) in plain white, so the addon can tint it
# with the text colour and it reads at toolbar size (docs/design.md, "Settings window"; it replaced
# a gear drawn from shapes that looked like a sun in game, 2026-11-30).
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File tools\draw_gear_icon.ps1 -OutDir resources\icons
param([string]$OutDir)
Add-Type -AssemblyName System.Drawing

$size   = 64
$c      = $size / 2.0
$body   = 19.0  # the ring's outer radius, where the teeth start
$outer  = 29.0  # the teeth's tips
$hole   = 8.5   # the centre hole
$teeth  = 6
$baseHalf = 17.0 # half a tooth's angle at its base, degrees
$tipHalf  = 11.0 # ... and at its tip (narrower: a slightly tapered tooth)

function Pt([double]$r, [double]$deg) {
    $a = $deg * [Math]::PI / 180.0
    return New-Object System.Drawing.PointF([single]($c + $r * [Math]::Cos($a)), [single]($c + $r * [Math]::Sin($a)))
}

$bmp = New-Object System.Drawing.Bitmap($size, $size, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
$g.Clear([System.Drawing.Color]::Transparent)

$white = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::White)
$path = New-Object System.Drawing.Drawing2D.GraphicsPath([System.Drawing.Drawing2D.FillMode]::Winding)
$path.AddEllipse([single]($c - $body), [single]($c - $body), [single]($body * 2), [single]($body * 2))
for ($i = 0; $i -lt $teeth; $i++) {
    $mid = -90.0 + $i * 360.0 / $teeth
    # The tooth's base sits a little inside the ring so the two join without a seam.
    [System.Drawing.PointF[]]$tooth = @(
        (Pt ($body - 2) ($mid - $baseHalf)), (Pt $outer ($mid - $tipHalf)),
        (Pt $outer ($mid + $tipHalf)), (Pt ($body - 2) ($mid + $baseHalf)))
    $path.AddPolygon($tooth)
}
$g.FillPath($white, $path)

# The hole: cut out (transparent), not painted over.
$g.CompositingMode = [System.Drawing.Drawing2D.CompositingMode]::SourceCopy
$clear = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::Transparent)
$g.FillEllipse($clear, [single]($c - $hole), [single]($c - $hole), [single]($hole * 2), [single]($hole * 2))

$g.Dispose()
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$bmp.Save((Join-Path $OutDir "gear.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()
