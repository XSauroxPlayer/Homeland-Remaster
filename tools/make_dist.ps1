# Builds dist\Homeland-Remaster.zip: the game folder, complete and ready to play.
#
#   powershell -ExecutionPolicy Bypass -File tools\make_dist.ps1 [-Game run] [-NoBuild]
#
# Takes the game data from -Game (default run\: the original data plus the HD
# pictures of tools\hdui.py / hdsprites.py), rebuilds both languages there
# (tools\lang.py build), builds the exes (build.bat) unless -NoBuild, copies
# only what the game needs into dist\Homeland-Remaster\ and zips it with 7-Zip.
# Stops if any required file is missing.
param(
    [string]$Game = 'run',
    [switch]$NoBuild
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
Set-Location $repo
$game = (Resolve-Path $Game).Path
$stage = Join-Path $repo 'dist\Homeland-Remaster'
$zip = Join-Path $repo 'dist\Homeland-Remaster.zip'
$7z = Join-Path $env:ProgramFiles '7-Zip\7z.exe'
if (-not (Test-Path $7z)) { throw "7-Zip not found: $7z" }

if (-not $NoBuild) {
    & cmd /c "`"$repo\build.bat`""
    if ($LASTEXITCODE) { throw 'build.bat failed' }
}
foreach ($lang in 'en', 'it') {
    & python -I tools\lang.py build $game $lang | Out-Null
    if ($LASTEXITCODE) { throw "tools\lang.py build $lang failed" }
}

# what the game needs: scripts, movies, journal, manuals, pictures, sounds, the
# world new games start from, both languages
$scripts = 'AFOL', 'Books', 'Buolkaloch', 'Dead', 'Harbordale', 'Lauriston', 'Quests', 'Talk', 'Winds'
$files = @($scripts | ForEach-Object { "$_.smb" }) + 'Intro.avi', 'Credits.avi', 'FINAL.avi',
    'Journal.txt', 'Manual.html', 'Manuale.html'
$folders = 'Images', 'Images\HD', 'Images\HD\res', 'Sounds', 'original', 'Lang\en', 'Lang\it',
    'Lang\it\res', 'Lang\it\Images\HD\res'
$exes = @{
    'HomelandRemasterGame.exe' = 'build\x64\Release\Homeland.exe'
    'Homeland Remaster.exe'    = 'build\launcher\x64\Release\Homeland Remaster.exe'
}
$missing = @()
foreach ($f in $files) { if (-not (Test-Path (Join-Path $game $f))) { $missing += "$Game\$f" } }
foreach ($d in $folders) {
    $p = Join-Path $game $d
    if (-not (Test-Path $p) -or -not (Get-ChildItem $p -File | Select-Object -First 1)) { $missing += "$Game\$d\ (empty)" }
}
foreach ($s in $scripts) { if (-not (Test-Path (Join-Path $game "Lang\it\$s.smb"))) { $missing += "$Game\Lang\it\$s.smb" } }
foreach ($e in $exes.Values) { if (-not (Test-Path $e)) { $missing += $e } }
foreach ($f in 'docs\README-Remaster.txt', 'docs\Homeland.ini') { if (-not (Test-Path $f)) { $missing += $f } }
if ($missing) { throw "Missing:`n  " + ($missing -join "`n  ") }

if (Test-Path $stage) { Remove-Item -Recurse -Force $stage }
if (Test-Path $zip) { Remove-Item -Force $zip }
New-Item -ItemType Directory -Force $stage | Out-Null
foreach ($f in $files) { Copy-Item (Join-Path $game $f) $stage }
foreach ($d in 'Images', 'Sounds', 'original', 'Lang') {
    Copy-Item -Recurse (Join-Path $game $d) (Join-Path $stage $d)
}
foreach ($name in $exes.Keys) { Copy-Item $exes[$name] (Join-Path $stage $name) }
Copy-Item 'docs\README-Remaster.txt' $stage
Copy-Item 'docs\Homeland.ini' $stage
# the journal and its translation are made by lang.py; the game writes Journal.smb itself
Remove-Item -ErrorAction SilentlyContinue (Join-Path $stage 'Journal.smb')

& $7z a -tzip -mx=9 $zip "$stage\*" | Out-Null
if ($LASTEXITCODE) { throw '7-Zip failed' }
$size = (Get-Item $zip).Length / 1MB
$hash = (Get-FileHash $zip -Algorithm SHA256).Hash
'{0}  {1:N1} MB  SHA-256 {2}' -f $zip, $size, $hash
