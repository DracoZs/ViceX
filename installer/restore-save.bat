@echo off
rem =================================================================================================
rem  ViceX: put back a copy of your saves
rem
rem  ViceX copies the game's saves when the game starts and before an option that changes them, into
rem  %LOCALAPPDATA%\ViceX\save-copies. This puts one of those copies back. Close the game first: a running
rem  game would write over it. Nothing is changed until you say yes.
rem
rem  What it does, and nothing else:
rem   - shows the copies there are, and you pick one;
rem   - checks that the copy is whole;
rem   - copies the saves you have now, as one more copy ("before-restore"), so you can change your mind;
rem   - puts the copy in their place. If anything fails, the saves you had stay.
rem  No administrator rights, no changes to the registry, no internet.
rem
rem  Options (double-clicking needs none):
rem    restore-save.bat larp               that build's copies (also darner, tequila, darlinglucia, bogdy,
rem                                        bogdy-nvidia,
rem                                        vodka, suspect, suspect-native, coroq, kelvaroq or mandy)
rem    restore-save.bat larp <copy>        that copy, by its folder's name; "newest" is the last one
rem    /list       prints every copy, one line each: build|copy|files|bytes; changes nothing
rem    /y          doesn't ask (needs the build and the copy)
rem    /nopause    doesn't wait for a key at the end
rem
rem  It is the PowerShell below the marker line, run by the Windows PowerShell every Windows 10 and 11 has;
rem  these lines only start it. It is read from this file and run as text, so no execution policy is changed.
rem =================================================================================================
setlocal EnableExtensions DisableDelayedExpansion
title ViceX: put back a copy of your saves
set "VICEX_BAT=%~f0"
set "VICEX_ARGS=%*"
rem PowerShell 7 hands its own modules down, which 5.1 can't load: without this, 5.1 looks in its own folders.
set "PSModulePath="
where powershell.exe >nul 2>&1 || (echo  This needs Windows PowerShell, which Windows 10 and 11 have. & pause & exit /b 1)
powershell.exe -NoProfile -Command "$t=[IO.File]::ReadAllText($env:VICEX_BAT); $i=$t.IndexOf('#'+'##VICEX-RESTORE###'); if ($i -lt 0) { exit 9 }; . ([ScriptBlock]::Create($t.Substring($i)))"
exit /b %ERRORLEVEL%

###VICEX-RESTORE###
# Test hook, never set by players: VICEX_INSTALLER_HOME stands in for %LOCALAPPDATA%\ViceX, and running games
# aren't looked for.
$ErrorActionPreference = 'Stop'
$Testing = [bool]$env:VICEX_INSTALLER_HOME
$Root = Join-Path $(if ($Testing) { $env:VICEX_INSTALLER_HOME } else { Join-Path $env:LOCALAPPDATA 'ViceX' }) 'save-copies'
$Builds = [ordered]@{ vodka = 'vodka-continued or VODKA'; larp = 'LarpCity or LarpMoreBetter'; darner = 'darner'; tequila = 'Tequila or MERLIN'; darlinglucia = 'DarlingLucia'
                      bogdy = 'victory-bogdy'; 'bogdy-nvidia' = 'victory-bogdy (NVIDIA)'; suspect = 'Suspect (Classic)'; 'suspect-native' = 'Suspect (Native)'; coroq = 'CoroQ'; kelvaroq = 'Kelvaroq'; mandy = 'Mandy'; other = 'another build' }
$Reasons = @{ 'start' = 'when the game started'; 'before-change' = 'before an option that changes the save'
              'yours' = 'you asked for it'; 'before-restore' = 'before another copy was put back' }

$Yes = $false; $NoPause = $false; $List = $false; $Words = @()
foreach ($m in [regex]::Matches([string]$env:VICEX_ARGS, '"([^"]*)"|(\S+)')) {
    $a = if ($m.Groups[1].Success) { $m.Groups[1].Value } else { $m.Groups[2].Value }
    if ($a -match '^[/-]y$') { $Yes = $true }
    elseif ($a -match '^[/-]nopause$') { $NoPause = $true }
    elseif ($a -match '^[/-]list$') { $List = $true; $NoPause = $true }
    elseif ($a) { $Words += $a }
}

function Say([string]$text = '') { Write-Host " $text" }
function Finish([int]$code) {
    if (-not $NoPause) {
        Write-Host ''
        Write-Host ' Press any key to close this window.'
        try { if ([Console]::IsInputRedirected) { [void][Console]::In.ReadLine() } else { [void][Console]::ReadKey($true) } } catch {}
    }
    exit $code
}
function AskLine([string]$prompt) {
    Write-Host -NoNewline " $prompt"
    $line = [Console]::In.ReadLine()
    if ($null -eq $line) { return 'Q' }
    return $line.Trim()
}
function Size([long]$bytes) { return ('{0:N1} MB' -f ($bytes / 1MB)) }
function Files([string]$folder) { return @(Get-ChildItem -LiteralPath $folder -Recurse -File -Force) }
function Bytes($files) { $n = [long]0; foreach ($f in $files) { $n += $f.Length }; return $n }

# A copy: <root>\<build>\2026-12-22_153000-start, with copy.txt (what it is) and saves\ in it.
function Read-Copy([string]$build, $dir) {
    if ($dir.Name -notmatch '^(\d{4}-\d\d-\d\d)_(\d\d)(\d\d)\d\d-([a-z-]+)$') { return $null }
    $day = $Matches[1]; $time = "$($Matches[2]):$($Matches[3])"; $why = $Matches[4]
    $file = Join-Path $dir.FullName 'copy.txt'
    if (-not (Test-Path -LiteralPath $file)) { return $null }
    $note = @{}
    foreach ($line in [IO.File]::ReadAllLines($file)) { if ($line -match '^([a-z]+)=(.*)$') { $note[$Matches[1]] = $Matches[2] } }
    return [pscustomobject]@{ Build = $build; Name = $dir.Name; Path = $dir.FullName; When = "$day $time"
        Why = $(if ($Reasons[$why]) { $Reasons[$why] } else { $why }); Files = [int]$note['files']; Bytes = [long]$note['bytes']; From = [string]$note['from'] }
}
function Read-Copies([string]$build) {
    $folder = Join-Path $Root $build
    if (-not (Test-Path -LiteralPath $folder)) { return }
    Get-ChildItem -LiteralPath $folder -Directory | Sort-Object Name -Descending | ForEach-Object { Read-Copy $build $_ } | Where-Object { $_ }
}
function Whole($copy) {
    $saves = Join-Path $copy.Path 'saves'
    if (-not (Test-Path -LiteralPath $saves)) { return $false }
    $files = Files $saves
    return $files.Count -gt 0 -and $files.Count -eq $copy.Files -and (Bytes $files) -eq $copy.Bytes
}
# Copies `from` to `to` and compares every file.
function Copy-Checked([string]$from, [string]$to) {
    if (Test-Path -LiteralPath $to) { Remove-Item -LiteralPath $to -Recurse -Force }
    New-Item -ItemType Directory -Force -Path $to | Out-Null
    foreach ($f in Files $from) {
        $target = Join-Path $to $f.FullName.Substring($from.Length).TrimStart('\')
        New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target) | Out-Null
        Copy-Item -LiteralPath $f.FullName -Destination $target -Force
        if ((Get-FileHash -LiteralPath $f.FullName).Hash -ne (Get-FileHash -LiteralPath $target).Hash) { throw "$($f.Name) didn't copy whole" }
    }
}
function Running { if ($Testing) { return @() }; return @(Get-Process -Name vodka, vodka-continued, vodka-native, larp, 'larp-*', MiniXS, darner, tequila, merlin, DarlingLucia, victory, victory-amd, bogdy, bogdy-engine, 'bogdy-engine-*', victory-suspect, 'victory-suspect-*', suspect-classic, 'suspect-classic-*', suspect-native, coroq-engine, 'coroq-engine-*', kelvaroq-engine, 'kelvaroq-engine-*', leonida, leonida-native-game -ErrorAction SilentlyContinue | Where-Object { $_.Name -notlike '*launcher*' }) }

if ($List) {
    foreach ($b in $Builds.Keys) { foreach ($c in @(Read-Copies $b)) { Write-Output "$($c.Build)|$($c.Name)|$($c.Files)|$($c.Bytes)" } }
    exit 0
}

Write-Host ''
Write-Host ' ViceX: put back a copy of your saves' -ForegroundColor Magenta
Say 'Close the game first. Nothing is changed until you say yes.'
Say

# ---- Which build -------------------------------------------------------------------------------------------
$have = @($Builds.Keys | Where-Object { @(Read-Copies $_).Count -gt 0 })
if ($have.Count -eq 0) {
    Say "There are no copies in `"$Root`"."
    Say 'ViceX makes them when the game starts (Tools > Save copies in its menu).'
    Finish 1
}
$build = $null
if ($Words.Count -gt 0) {
    $build = $Words[0].ToLowerInvariant()
    if ($have -notcontains $build) { Say "There are no copies for `"$($Words[0])`". There are for: $($have -join ', ')."; Finish 1 }
} elseif ($have.Count -eq 1) { $build = $have[0] }
elseif ($Yes) { Say 'Say which build:  restore-save.bat larp newest /y'; Finish 1 }
else {
    for ($i = 0; $i -lt $have.Count; $i++) { Say "  [$($i + 1)] $($Builds[$have[$i]])" }
    while (-not $build) {
        $k = AskLine 'Which game build? Type its number and press Enter (Q = quit): '
        if ($k -match '^[qQ]') { Say 'Nothing was changed.'; Finish 0 }
        if ($k -match '^\d$' -and [int]$k -ge 1 -and [int]$k -le $have.Count) { $build = $have[[int]$k - 1] }
    }
    Say
}

# ---- Which copy --------------------------------------------------------------------------------------------
$copies = @(Read-Copies $build)
$copy = $null
if ($Words.Count -gt 1) {
    $copy = if ($Words[1] -ieq 'newest') { $copies[0] } else { $copies | Where-Object { $_.Name -ieq $Words[1] } | Select-Object -First 1 }
    if (-not $copy) { Say "There's no copy named `"$($Words[1])`"."; Finish 1 }
} elseif ($Yes) { Say "Say which copy:  restore-save.bat $build newest /y"; Finish 1 }
else {
    Say "Copies of your $($Builds[$build]) saves, the newest first:"
    for ($i = 0; $i -lt $copies.Count; $i++) { Say ('  [{0}] {1}   {2}   {3}' -f ($i + 1), $copies[$i].When, (Size $copies[$i].Bytes), $copies[$i].Why) }
    Say
    while (-not $copy) {
        $k = AskLine 'Which one? Type its number and press Enter (Q = quit): '
        if ($k -match '^[qQ]') { Say 'Nothing was changed.'; Finish 0 }
        if ($k -match '^\d{1,4}$' -and [int]$k -ge 1 -and [int]$k -le $copies.Count) { $copy = $copies[[int]$k - 1] }
    }
}
if (-not (Whole $copy)) { Say "The copy of $($copy.When) isn't whole, so nothing was changed. Pick another one."; Finish 1 }

# Where it came from: only ever the saves folder of the game's own data.
$saves = $copy.From.TrimEnd('\')
# Suspect 3.0's launcher gives the folder of the versions before a new name: the saves went with it.
if ($build -like 'suspect*' -and -not (Test-Path -LiteralPath (Split-Path -Parent $saves))) {
    $renamed = $saves -replace '\\VIctorySuspect\\', '\Suspect\'
    if (Test-Path -LiteralPath (Split-Path -Parent $renamed)) { $saves = $renamed }
}
if ($saves -notmatch '^[A-Za-z]:\\' -or $saves -match '\\\.\.(\\|$)' -or (Split-Path -Leaf $saves) -ine 'saves' -or -not (Test-Path -LiteralPath (Split-Path -Parent $saves))) {
    Say 'The folder this copy came from isn''t there any more, so nothing was changed. The copy itself is in:'
    Say "   `"$($copy.Path)`""
    Finish 1
}
$old = "$saves.vicex-old"; $new = "$saves.vicex-new"

while ((Running).Count -gt 0) {
    Say "$((Running)[0].ProcessName) is running: close the game first."
    if ($Yes) { Say 'Nothing was changed.'; Finish 1 }
    if ((AskLine 'Close it, then press Enter to go on (Q = quit): ') -match '^[qQ]') { Say 'Nothing was changed.'; Finish 0 }
}

Say
Say "Your saves go back to how they were on $($copy.When)."
Say 'What you played after that is replaced, but the saves you have now are copied first.'
if (-not $Yes -and (AskLine 'Go on? Type Y and press Enter: ') -notmatch '^[yY]') { Say 'Nothing was changed.'; Finish 0 }

# ---- The swap ----------------------------------------------------------------------------------------------
$swapped = $false; $safety = $null
try {
    # A run that was cut off between the two renames: what it had set aside are the real saves.
    if (-not (Test-Path -LiteralPath $saves) -and (Test-Path -LiteralPath $old)) { [IO.Directory]::Move($old, $saves) }
    if (Test-Path -LiteralPath $saves) {
        $now = Files $saves
        if ($now.Count -gt 0) {
            $stamp = Get-Date; $folder = Join-Path $Root $build
            do { $name = $stamp.ToString('yyyy-MM-dd_HHmmss') + '-before-restore'; $safety = Join-Path $folder $name; $stamp = $stamp.AddSeconds(1) } while (Test-Path -LiteralPath $safety)
            Copy-Checked $saves (Join-Path "$safety.part" 'saves')
            [IO.File]::WriteAllLines((Join-Path "$safety.part" 'copy.txt'), [string[]]@("made=$name", 'why=before-restore', "files=$($now.Count)", "bytes=$(Bytes $now)", "from=$saves"))
            [IO.Directory]::Move("$safety.part", $safety)
        }
    }
    Copy-Checked (Join-Path $copy.Path 'saves') $new
    if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old -Recurse -Force }
    if (Test-Path -LiteralPath $saves) { [IO.Directory]::Move($saves, $old); $swapped = $true }
    [IO.Directory]::Move($new, $saves)
    $swapped = $false
} catch {
    $why = $_.Exception.Message
    if ($swapped -and -not (Test-Path -LiteralPath $saves)) { try { [IO.Directory]::Move($old, $saves); $swapped = $false } catch {} }
    Say "Couldn't put the copy back: $why"
    if ($swapped) { Say "Your saves are in `"$old`": rename that folder to `"saves`"." } else { Say 'The saves you had are still in place.' }
    try { if (Test-Path -LiteralPath $new) { Remove-Item -LiteralPath $new -Recurse -Force } } catch {}
    Finish 1
}
try { if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old -Recurse -Force } } catch {}
Say
Say "Done: your saves are the ones of $($copy.When)."
if ($safety) { Say "The ones you had are the copy `"$(Split-Path -Leaf $safety)`": run this again to go back to them." }
Finish 0
