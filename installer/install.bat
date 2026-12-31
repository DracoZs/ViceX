@echo off
rem =================================================================================================
rem  ViceX installer
rem
rem  Extract the zip anywhere, then double-click this file. It asks which game build you want ViceX in
rem  (LarpCity, LarpMoreBetter, darner, Tequila, DarlingLucia, victory-bogdy, vodka-continued, Suspect,
rem  CoroQ, Kelvaroq or Mandy), finds that build on this PC and copies ViceX into the folder the build loads mods from. Nothing is
rem  changed until you say yes.
rem
rem  What it does, and nothing else:
rem   - checks every file of this zip against mods\vicex\SHA256SUMS.txt first, and stops if one differs;
rem   - copies mods\vicex.dll and the mods\vicex folder into the build's mods folder:
rem       LarpCity and LarpMoreBetter  the mods folder beside their bin folder
rem       darner   %LOCALAPPDATA%\darner\mods (darner's home), and turns darner's mods folder on
rem                (DARNER_MODS=1 in darner-settings.txt; the old file is saved first);
rem       Tequila  the mods folder beside tequila.exe (before 0.8, and in MERLIN, neon-agi's: beside its bin folder, runner\mods)
rem       DarlingLucia  %LOCALAPPDATA%\DarlingLucia\Mods (its launcher's), and lets its launcher load mods
rem                ("allowNativeMods" in launcher-settings.json; the old file is saved first);
rem       victory-bogdy  the mods folder beside victory-amd.exe, in the engine version you choose; its edition for
rem                NVIDIA cards: %LOCALAPPDATA%\Bogdy\mods, and it starts only the mods you switch on, as CoroQ
rem       Suspect          %LOCALAPPDATA%\Suspect\mods (its launcher's, for both engines; VIctorySuspect\mods up to 2.4)
rem       CoroQ    %LOCALAPPDATA%\Coroq\mods. CoroQ starts only the mods you switch on: this tells you where
rem       Kelvaroq %LOCALAPPDATA%\Kelvaroq\mods, and the same switch
rem       Mandy    the mods folder beside leonida.exe (or the one a folder above, if only that one is there);
rem   - keeps your options (vicex\settings.ini, the log: they aren't in the zip), and takes them from the old
rem     ViceX launcher's copy the first time;
rem   - saves what it replaces in a ViceX-backup folder beside the mods folder (the last 3 are kept), so
rem     "install.bat /restore" can put the previous version back;
rem   - notes each mods folder it installs into in %LOCALAPPDATA%\ViceX\installs.txt, for update.bat.
rem  No administrator rights, no changes to the registry, no internet: only update.bat downloads, and it asks.
rem  Rather do it by hand? INSTALL.txt has the steps.
rem
rem  Options (double-clicking needs none):
rem    install.bat larp             that build: finds its folder (also darner, tequila, darlinglucia,
rem                                 bogdy, vodka, suspect, coroq, kelvaroq or mandy)
rem    install.bat "D:\Games\larp"  that folder: the one you start the game from, its exe, or its mods folder
rem    /remove     takes ViceX out of a build (into ViceX-backup, so nothing is lost)
rem    /restore    puts back the version the last install replaced
rem    /list       prints every build found on this PC, one line each: build|mods folder|ViceX version there
rem                (empty when ViceX isn't there); changes nothing
rem    /y          doesn't ask (stops when it isn't clear where to install)
rem    /nopause    doesn't wait for a key at the end
rem
rem  The installer is the PowerShell below the marker line, run by Windows PowerShell 5.1, which every
rem  Windows 10 and 11 has; these lines only start it. It is read from this file and run as text, so no
rem  execution policy is changed.
rem =================================================================================================
setlocal EnableExtensions DisableDelayedExpansion
title ViceX installer
set "VICEX_BAT=%~f0"
set "VICEX_ARGS=%*"
rem PowerShell 7 hands its own modules down, which 5.1 can't load: without this, 5.1 looks in its own folders.
set "PSModulePath="
where powershell.exe >nul 2>&1 || (echo  The ViceX installer needs Windows PowerShell, which Windows 10 and 11 have. & pause & exit /b 1)
powershell.exe -NoProfile -Command "$t=[IO.File]::ReadAllText($env:VICEX_BAT); $i=$t.IndexOf('#'+'##VICEX-INSTALLER###'); if ($i -lt 0) { exit 9 }; . ([ScriptBlock]::Create($t.Substring($i)))"
exit /b %ERRORLEVEL%

###VICEX-INSTALLER###
# Test hooks, never set by players: VICEX_INSTALLER_HOME stands in for %LOCALAPPDATA%\ViceX,
# VICEX_TEST_LOCALAPPDATA for %LOCALAPPDATA% (darner's home, DarlingLucia's, victory-bogdy's, Suspect's, CoroQ's, Kelvaroq's), VICEX_TEST_SEARCH for the folders searched
# (separated by ;). With VICEX_INSTALLER_HOME set, nothing outside the test's folders is read or looked at:
# no running games, no old launcher, no VODKA settings, no registry.
$ErrorActionPreference = 'Stop'
$Src = Split-Path -Parent $env:VICEX_BAT
$Payload = Join-Path $Src 'mods'
$Testing = [bool]$env:VICEX_INSTALLER_HOME
$Local = if ($env:VICEX_TEST_LOCALAPPDATA) { $env:VICEX_TEST_LOCALAPPDATA } else { $env:LOCALAPPDATA }
$StateDir = if ($Testing) { $env:VICEX_INSTALLER_HOME } else { Join-Path $env:LOCALAPPDATA 'ViceX' }
$InstallsFile = Join-Path $StateDir 'installs.txt'
$Stamp = Get-Date -Format 'yyyy-MM-dd_HHmmss'
# VODKA has ended and vodka-continued carries it on: both are the 'vodka' build, and the menu names the second.
$Builds = [ordered]@{ vodka = 'vodka-continued or VODKA'; larp = 'LarpCity or LarpMoreBetter'; darner = 'darner'; tequila = 'Tequila or MERLIN'
                      darlinglucia = 'DarlingLucia'; bogdy = 'victory-bogdy'; suspect = 'Suspect'; coroq = 'CoroQ'
                      kelvaroq = 'Kelvaroq'; mandy = 'Mandy' }
# The menu's key for each build.
$Offered = @{ '1' = 'larp'; '2' = 'darner'; '3' = 'tequila'; '4' = 'darlinglucia'; '5' = 'bogdy'; '6' = 'vodka'; '7' = 'suspect'
              '8' = 'coroq'; '9' = 'kelvaroq'; 'M' = 'mandy' }
$AllBuilds = 'LarpCity, LarpMoreBetter, darner, Tequila, DarlingLucia, victory-bogdy, vodka-continued, Suspect, CoroQ, Kelvaroq and Mandy'
# The processes each build's game runs as (VODKA's first releases ran as larp.exe; larp has builds for one processor,
# larp-v3.exe or larp-zen4.exe, and its launcher isn't one of them; DarlingLucia's launcher starts the game as victory.exe, and would write its settings over ours).
$Processes = @{ vodka = @('vodka', 'vodka-continued', 'vodka-native', 'larp'); larp = @('larp', 'larp-*'); darner = @('darner')
                tequila = @('tequila', 'merlin'); darlinglucia = @('victory', 'DarlingLucia', 'DarlingLucia Launcher')
                bogdy = @('victory-amd', 'bogdy', 'bogdy-engine', 'bogdy-engine-*'); suspect = @('suspect-classic', 'suspect-classic-*', 'suspect-native', 'victory-suspect', 'victory-suspect-*')
                coroq = @('coroq-engine', 'coroq-engine-*'); kelvaroq = @('kelvaroq-engine', 'kelvaroq-engine-*')
                mandy = @('leonida') }  # its native engine's game runs below it, and ends with it
# The ones whose exe isn't in the folder their mods are in.
$HomeBuilds = @('darner', 'darlinglucia', 'suspect', 'coroq', 'kelvaroq')

# ---- Options -----------------------------------------------------------------------------------------------
$Yes = $false; $NoPause = $false; $Action = 'install'; $Want = $null
foreach ($m in [regex]::Matches([string]$env:VICEX_ARGS, '"([^"]*)"|(\S+)')) {
    $a = if ($m.Groups[1].Success) { $m.Groups[1].Value } else { $m.Groups[2].Value }
    if ($a -match '^[/-]y$') { $Yes = $true }
    elseif ($a -match '^[/-]nopause$') { $NoPause = $true }
    elseif ($a -match '^[/-](remove|uninstall)$') { $Action = 'remove' }
    elseif ($a -match '^[/-](restore|rollback)$') { $Action = 'restore' }
    elseif ($a -match '^[/-]list$') { $Action = 'list'; $NoPause = $true; $Yes = $true }
    elseif ($a) { $Want = $a }
}

# ---- The banner --------------------------------------------------------------------------------------------
# The ViceX logo in half blocks, two pixels to a character, with a light that passes over it. Only in a window
# someone is looking at: /y, /list and redirected output get plain text. A console without true colors, too
# narrow, or whose blocks are two columns wide (Chinese, Japanese, Korean) gets it in plain characters, still.
# The pixels: how much of each is logo, 1 to 8 for "Vice", a to h for the front of the X and s to z for its back.
$Logo = @'
6663..........4665.4882..........................vxxxt.....bfffd
7885.........18883.8882..........................tzzzx....ahhhha
5886.........5886..888............................yzzzt...ghhhb.
4888........28882..12.............................uzzzw..ehhhc..
28881.......6886..1111...1344443......1344442......zzzz.chhhe...
18882......28881..5884..5888888881...5888888871....wzzxbhhhg....
.8884......7885...6882.58888888886..68888888885....szyahhhha....
.7885.....38881...888.288732224887.288732224887.....wsghhhb.....
.5886.....7884...1887.5883....1887.5883....2886......ehhhc......
.4888....4887....3885.7882.....222.788433335885.....dhhhe.......
.28881..18883....5884.888.........1888888888884....bhhhfsv......
.18882..5887.....68822887.........2888888888882...ahhhgsyzs.....
..8884.18882.....88813885.........488511111111....ghhhaxzzv.....
..7885.6886.....1887.5884.....666.5883...........fhhhcszzzy.....
..588738882.....3886.5883....3885.6882....3774..dhhhe..xzzzt....
..48888885......4884.588866668882.588766668881.bhhhf...uzzzx....
..28888881......6883.28888888884..38888888884.ahhhga....yzzzs...
..1666664.......5661..378888863....378888862..efffa.....uxxxu...
'@ -split "`r?`n"
$E = [string][char]27
$LogoW = 76; $LogoRows = 11; $LogoH = $LogoRows * 2; $LogoLeft = 6; $LogoTop = 2
$Fancy = $false        # colors and the drawn logo
$LinesBelow = -1       # lines written since the logo, for the light to find it again; -1 = leave it alone

function Pixels {
    $n = $LogoW * $LogoH
    $script:PxR = New-Object 'int[]' $n; $script:PxG = New-Object 'int[]' $n; $script:PxB = New-Object 'int[]' $n
    $script:PxLight = New-Object 'double[]' $n   # how much of the passing light each one takes
    $script:Stars = @(@(2, 3), @(5, 18), @(16, 1), @(27, 19), @(33, 1), @(44, 19), @(51, 2), @(61, 19), @(71, 4), @(73, 15), @(3, 12), @(40, 0))
    $ink = @{ 1 = @(162, 116, 246, 68, 32, 158); 2 = @(176, 52, 236, 92, 20, 168); 3 = @(88, 42, 150, 52, 22, 100) }  # top, bottom
    for ($y = 0; $y -lt $LogoH; $y++) {
        $row = if ($y -ge $LogoTop -and $y - $LogoTop -lt $Logo.Count) { $Logo[$y - $LogoTop] } else { '' }
        $down = [Math]::Min(1.0, [Math]::Max(0.0, ($y - $LogoTop) / 17.0))
        for ($x = 0; $x -lt $LogoW; $x++) {
            $dx = ($x - 38) / 40.0; $dy = ($y - 11) / 12.0
            $glow = [Math]::Max(0.0, 1 - $dx * $dx - 0.6 * $dy * $dy)
            $r = 12 + 22 * $glow; $g = 9 + 6 * $glow; $b = 20 + 44 * $glow; $light = 0.10
            if ($y -eq $LogoH - 1) {   # the line under it, brightest in the middle
                $k = [Math]::Max(0.0, 1 - [Math]::Abs($dx))
                $r += (126 - $r) * $k; $g += (58 - $g) * $k; $b += (222 - $b) * $k; $light = 0.6
            }
            $c = if ($x -ge $LogoLeft -and $x - $LogoLeft -lt $row.Length) { [int]$row[$x - $LogoLeft] } else { 46 }
            if ($c -ne 46) {
                if ($c -lt 58) { $kind = 1; $part = ($c - 48) / 8.0 } elseif ($c -lt 105) { $kind = 2; $part = ($c - 96) / 8.0 } else { $kind = 3; $part = ($c - 114) / 8.0 }
                $i = $ink[$kind]
                $r += ($i[0] + ($i[3] - $i[0]) * $down - $r) * $part
                $g += ($i[1] + ($i[4] - $i[1]) * $down - $g) * $part
                $b += ($i[2] + ($i[5] - $i[2]) * $down - $b) * $part
                $light = 0.10 + 0.80 * $part
            }
            $at = $y * $LogoW + $x
            $PxR[$at] = $r; $PxG[$at] = $g; $PxB[$at] = $b; $PxLight[$at] = $light
        }
    }
    foreach ($s in $Stars) { $at = $s[1] * $LogoW + $s[0]; $PxR[$at] = 92; $PxG[$at] = 70; $PxB[$at] = 140; $PxLight[$at] = 1.0 }
}
# Draws the part of the logo between two slanted lines (they lean like its letters), with the light at `beam`
# and at least `least` of it everywhere, then comes back to where the cursor was. $false when it isn't on the screen.
function Paint([double]$beam, [double]$from, [double]$to, [double]$least = 0, [int]$firstRow = 0, [int]$lastRow = 10) {
    $up = $LinesBelow + $LogoRows
    if ([Console]::CursorTop - [Console]::WindowTop -lt $up) { return $false }
    $out = New-Object Text.StringBuilder 8192
    [void]$out.Append("$E`7$E[$($up - $firstRow)A")
    $half = [string][char]0x2580
    for ($row = $firstRow; $row -le $lastRow; $row++) {
        if ($row -gt $firstRow) { [void]$out.Append("$E[B") }
        $lean = 0.3 * (11 - 2 * $row)
        $x = [Math]::Max(0, [int][Math]::Ceiling($from + $lean)); $end = [Math]::Min($LogoW - 1, [int][Math]::Floor($to + $lean))
        if ($x -gt $end) { continue }
        [void]$out.Append("$E[$($x + 2)G")
        for (; $x -le $end; $x++) {
            $lit = 1 - [Math]::Abs($x - $lean - $beam) / 6.0
            if ($lit -lt $least) { $lit = $least }
            $a = 2 * $row * $LogoW + $x; $z = $a + $LogoW
            $k = $lit * $PxLight[$a]; $m = $lit * $PxLight[$z]
            [void]$out.Append("$E[38;2;").Append([int]($PxR[$a] + (238 - $PxR[$a]) * $k)).Append(';').Append([int]($PxG[$a] + (224 - $PxG[$a]) * $k)).Append(';').Append([int]($PxB[$a] + (255 - $PxB[$a]) * $k))
            [void]$out.Append(';48;2;').Append([int]($PxR[$z] + (238 - $PxR[$z]) * $m)).Append(';').Append([int]($PxG[$z] + (224 - $PxG[$z]) * $m)).Append(';').Append([int]($PxB[$z] + (255 - $PxB[$z]) * $m)).Append('m').Append($half)
        }
    }
    [void]$out.Append("$E[0m$E`8")
    $Host.UI.Write($out.ToString())
    return $true
}
function Show-Logo {
    if ($Yes -or [Console]::IsOutputRedirected -or [Console]::WindowWidth -lt $LogoW + 2) { return }
    $wide = @(932, 936, 949, 950) -contains [Console]::OutputEncoding.CodePage
    $script:Fancy = $Host.UI.SupportsVirtualTerminal -and [Environment]::OSVersion.Version.Build -ge 15063 -and -not $wide -and -not $env:NO_COLOR
    if (-not $Fancy) {
        for ($y = 0; $y -lt $Logo.Count; $y += 2) {
            $line = -join (0..($Logo[$y].Length - 1) | ForEach-Object {
                $top = $Logo[$y][$_] -match '[4-8d-hv-z]'; $low = $Logo[$y + 1][$_] -match '[4-8d-hv-z]'
                if ($top -and $low) { '#' } elseif ($top) { '"' } elseif ($low) { 'o' } else { ' ' }
            })
            Write-Host "       $line" -ForegroundColor DarkMagenta
        }
        Write-Host ''
        return
    }
    Pixels
    Write-Host ("`n" * $LogoRows) -NoNewline
    $script:LinesBelow = 0
    try {
        $Host.UI.Write("$E[?25l")
        # It appears from left to right behind the light. A key skips to the end, and still counts as the answer.
        for ($beam = -8.0; $beam -lt 86; $beam += 2.6) {
            if ([Console]::KeyAvailable -or -not (Paint $beam ($beam - 10) ($beam + 2))) { break }
            Start-Sleep -Milliseconds 12
        }
        [void](Paint -99 -9 90)
    } finally { $Host.UI.Write("$E[?25h") }
}
# Until a key is pressed, the light passes over the logo every few seconds and its stars twinkle.
function Wait-Key {
    $width = [Console]::WindowWidth; $height = [Console]::WindowHeight
    $beam = 999.0; $star = 0; $step = 0
    $rest = [Diagnostics.Stopwatch]::StartNew()
    try {
        $Host.UI.Write("$E[?25l")
        while (-not [Console]::KeyAvailable) {
            # A window that changed size may have moved the lines about: the logo is left as it is.
            if ([Console]::WindowWidth -ne $width -or [Console]::WindowHeight -ne $height) { break }
            if ($beam -lt 90) {
                if (-not (Paint $beam ($beam - 9) ($beam + 6))) { break }
                $beam += 2.2
                if ($beam -ge 90) { [void](Paint -99 70 90); $rest.Restart() }
                Start-Sleep -Milliseconds 20
            } elseif ($rest.ElapsedMilliseconds -gt 3500) {
                $beam = -8.0; $step = 0
                [void](Paint -99 -9 90)
            } else {
                $s = $Stars[$star]; $row = [int][Math]::Floor($s[1] / 2); $at = $s[0] - 0.3 * (11 - 2 * $row)
                if (-not (Paint -99 ($at - 0.01) ($at + 0.01) ([Math]::Max(0.0, [Math]::Sin($step * [Math]::PI / 8))) $row $row)) { break }
                if ($step++ -ge 8) { $step = 0; $star = ($star + 5) % $Stars.Count }
                Start-Sleep -Milliseconds 45
            }
        }
    } finally { $Host.UI.Write("$E[?25h") }
    $script:LinesBelow = -1
}
# A short bar that runs while the PC is searched, and one that fills as files are copied.
$Clock = [Diagnostics.Stopwatch]::StartNew(); $BarAt = 0
function Show-Busy {
    if (-not $Fancy -or $Clock.ElapsedMilliseconds -lt 60) { return }
    $Clock.Restart(); $script:BarAt = ($BarAt + 1) % 48
    $at = if ($BarAt -lt 24) { $BarAt } else { 48 - $BarAt }
    $Host.UI.Write("`r $E[48;2;26;15;48m$(' ' * $at)$E[48;2;132;66;226m      $E[48;2;26;15;48m$(' ' * (24 - $at))$E[0m")
}
function Show-Progress([double]$part) {
    if (-not $Fancy) { return }
    $full = [int][Math]::Round(30 * $part)
    $Host.UI.Write("`r    $E[48;2;132;66;226m$(' ' * $full)$E[48;2;26;15;48m$(' ' * (30 - $full))$E[0m $([int](100 * $part))%")
}
function Clear-Bar { if ($Fancy) { $Host.UI.Write("`r$E[2K") } }

# ---- Talking -----------------------------------------------------------------------------------------------
function Say([string]$text = '') {
    if ($LinesBelow -ge 0) {   # a long line takes more than one; one that just fits may or may not, so the logo is left as it is
        $long = $text.Length + 1; $wide = [Console]::WindowWidth
        if ($long % $wide -eq 0) { $script:LinesBelow = -1 } else { $script:LinesBelow += [int][Math]::Ceiling($long / $wide) }
    }
    if ($Fancy) { $text = $text -replace '\[([0-9A-Z])\]', "$E[38;2;176;124;255m[`$1]$E[0m" }
    Write-Host " $text"
}
function Say-Bright([string]$text) { if ($Fancy) { $text = "$E[38;2;176;124;255m$text$E[0m" }; Say $text }
function Finish([int]$code) {
    if (-not $NoPause) {
        Write-Host ''
        Write-Host ' Press any key to close this window.'
        try { if ([Console]::IsInputRedirected) { [void][Console]::In.ReadLine() } else { [void][Console]::ReadKey($true) } } catch {}
    }
    exit $code
}
# One key from `keys`, upper case. With input redirected (tests, a pipe), the first letter of a line.
function Ask([string]$prompt, [string]$keys) {
    while ($true) {
        Write-Host -NoNewline " $prompt"
        if ([Console]::IsInputRedirected) {
            $line = [Console]::In.ReadLine()
            if ($null -eq $line) { Write-Host ''; return 'Q' }
            $k = if ($line.Trim()) { $line.Trim().Substring(0, 1).ToUpperInvariant() } else { '' }
        } else {
            if ($LinesBelow -ge 0) { Wait-Key }
            $k = ([string][Console]::ReadKey($true).KeyChar).ToUpperInvariant()
        }
        if ($k -and $keys.Contains($k)) { Write-Host $k; return $k }
        Write-Host ''
    }
}
function AskLine([string]$prompt) {
    $script:LinesBelow = -1
    Write-Host -NoNewline " $prompt"
    $line = [Console]::In.ReadLine()
    if ($null -eq $line) { return '' }
    return $line.Trim().Trim('"').Trim()
}

# ---- This zip ----------------------------------------------------------------------------------------------
# SHA256SUMS.txt: "<sha-256>  <path under mods>", one file a line.
function Read-Sums([string]$file) {
    $list = [ordered]@{}
    if (-not (Test-Path -LiteralPath $file)) { return $list }
    foreach ($line in [IO.File]::ReadAllLines($file)) {
        if ($line -match '^([0-9a-fA-F]{64}) [ *](.+)$') { $list[$Matches[2].Trim().Replace('/', '\')] = $Matches[1].ToLowerInvariant() }
    }
    return $list
}
function Hash([string]$file) { return (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLowerInvariant() }
function Read-Version([string]$mods) {
    try { return [string]((Get-Content -LiteralPath (Join-Path $mods 'vicex\build.json') -Raw | ConvertFrom-Json).version) } catch { return '' }
}

# ---- The builds --------------------------------------------------------------------------------------------
# A folder's path without the \ at its end, as they're compared here. A drive keeps it: C: without it is another place
# (the folder that drive is in at the moment), and Split-Path stops at it with an error.
function Trim-Folder([string]$path) {
    $path = $path.Trim().Trim('"').TrimEnd('\')
    if ($path -match '^[A-Za-z]:$') { return "$path\" }
    return $path
}
# darner loads mods from its home: %LOCALAPPDATA%\darner, or the folder picked in its F1 menu (folders.txt).
function Darner-Home {
    $home_ = Join-Path $Local 'darner'
    $pick = Join-Path $home_ 'folders.txt'
    if (Test-Path -LiteralPath $pick) {
        foreach ($line in [IO.File]::ReadAllLines($pick)) { if ($line -match '^\s*DARNER_HOME\s*=\s*"?([^"]+?)"?\s*$') { $home_ = $Matches[1] } }
    }
    if (-not $Testing -and $env:DARNER_HOME) { $home_ = $env:DARNER_HOME }
    return (Trim-Folder $home_)
}
# DarlingLucia's launcher has the game load mods from its home: %LOCALAPPDATA%\DarlingLucia, or the data folder picked
# in its settings. '' when the launcher has never run here.
function Lucia-Settings { return (Join-Path $Local 'DarlingLucia\launcher-settings.json') }
function Lucia-Home {
    $file = Lucia-Settings
    if (-not (Test-Path -LiteralPath $file)) { return '' }
    try {
        $dir = [string]([IO.File]::ReadAllText($file) | ConvertFrom-Json).dataDir
        if ($dir.Trim()) { return (Trim-Folder $dir) }
    } catch {}
    return (Split-Path -Parent $file)
}
# Its portable copy has portable.txt beside the launcher and keeps everything, settings and mods too, in Data there.
function Lucia-Portable([string]$dir) {
    return [bool]$dir -and (Test-Path -LiteralPath (Join-Path $dir 'portable.txt')) -and (Test-Path -LiteralPath (Join-Path $dir 'DarlingLucia Launcher.exe'))
}
function Lucia-PortableTarget([string]$dir) {
    $home_ = Join-Path $dir 'Data'
    $file = Join-Path $home_ 'launcher-settings.json'
    try {
        $pick = ([string]([IO.File]::ReadAllText($file) | ConvertFrom-Json).dataDir).Trim()
        if ($pick.StartsWith('.\')) { $pick = Join-Path $dir $pick.Substring(2) }
        if ($pick) { $home_ = $pick }
    } catch {}
    $t = Target 'darlinglucia' $home_
    $t.Settings = $file
    return $t
}
# victory-bogdy's launcher keeps each engine version in a folder of its own, with its own mods folder. The newest first.
function Bogdy-Versions {
    $launcher = Join-Path $Local 'VIctoryBogdy\launcher'
    $roots = @(Join-Path $launcher 'versions')
    try {
        $dir = [string]([IO.File]::ReadAllText((Join-Path $launcher 'config.json')) | ConvertFrom-Json).install_dir
        if ($dir.Trim()) { $roots += Trim-Folder $dir }
    } catch {}
    return @($roots | Where-Object { Test-Path -LiteralPath $_ } | ForEach-Object { Get-ChildItem -LiteralPath $_ -Directory -ErrorAction SilentlyContinue } |
        Where-Object { Test-Path -LiteralPath (Join-Path $_.FullName 'victory-amd.exe') } | Sort-Object LastWriteTime -Descending | ForEach-Object { $_.FullName })
}
# Suspect's launcher has both its engines, Classic and Native, load the mods of its home, and so does Classic by itself.
# The home is the folder a variable names, or the one picked in the launcher (home.txt), or %LOCALAPPDATA%\Suspect. Up to
# 2.4 that one was VIctorySuspect: 3.0's launcher renames it the first time it can, with the mods in it, and until then
# both engines go on using it (the same rule as theirs, home/place.rs and config.rs).
function Suspect-Home {
    if (-not $Testing) {
        foreach ($dir in $env:SUSPECT_HOME, $env:VICTORY_SUSPECT_HOME) { if ($dir) { return (Trim-Folder $dir) } }
    }
    $new = Join-Path $Local 'Suspect'; $old = Join-Path $Local 'VIctorySuspect'
    $note = Join-Path $new 'home.txt'
    if (Test-Path -LiteralPath $note) {
        try {
            $dir = [IO.File]::ReadAllText($note).Trim()
            if ($dir -match '^([A-Za-z]:\\|\\\\)' -and (Test-Path -LiteralPath $dir -PathType Container)) { return (Trim-Folder $dir) }
        } catch {}
    }
    $played = { param($dir) foreach ($part in 'versions', 'data', 'native') { if (Test-Path -LiteralPath (Join-Path $dir $part)) { return $true } }; return $false }
    if (Test-Path -LiteralPath $old) {
        $taken = (Test-Path -LiteralPath (Join-Path $new 'launcher\home.lock')) -and (& $played $new)
        if (-not $taken -and (-not (Test-Path -LiteralPath $new) -or (& $played $old))) { return $old }
    }
    return $new
}
# Its edition for NVIDIA cards is made from CoroQ: one mods folder, for every version its launcher keeps elsewhere.
# The other edition may have a Bogdy folder too, without mods.
function Bogdy-Nvidia { return (Join-Path $Local 'Bogdy') }
function Bogdy-NvidiaHere { return (Test-Path -LiteralPath (Join-Path $Local 'VIctoryBogdy-NVIDIA')) -or (Test-Path -LiteralPath (Join-Path (Bogdy-Nvidia) 'mods')) }
# CoroQ and Kelvaroq, which it's made from, have one mods folder each, wherever their program is.
function Coroq-Home { return (Join-Path $Local 'Coroq') }
function Kelvaroq-Home { return (Join-Path $Local 'Kelvaroq') }
# Mandy loads the mods folder beside leonida.exe and the one a folder above. Its launcher's Mods page works in the first,
# unless only the second is there: the same choice here, so ViceX is where that page looks.
function Mandy-Root([string]$dir) {
    $above = Split-Path -Parent $dir
    if (-not (Test-Path -LiteralPath (Join-Path $dir 'mods')) -and $above -and (Test-Path -LiteralPath (Join-Path $above 'mods'))) { return $above }
    return $dir
}
# LarpMoreBetter from 0.9 on: its launcher's setup makes larp.exe beside itself, and mods go beside both. There's no bin folder,
# and before the setup only the launcher and its converter are there.
function Larp-Native([string]$dir) {
    foreach ($file in 'larp_runtime.dll', 'larp_hal.dll', 'larp-manifest.json', 'tools\larp-convert.exe') { if (Test-Path -LiteralPath (Join-Path $dir $file)) { return $true } }
    return $false
}
function Target([string]$build, [string]$root) {
    $root = Trim-Folder $root
    $name = $Builds[$build]
    if ($build -eq 'larp') { $name = if ((Test-Path -LiteralPath (Join-Path $root 'lmb.toml')) -or (Larp-Native $root)) { 'LarpMoreBetter' } else { 'LarpCity' } }
    if ($build -eq 'bogdy' -and $root -ieq (Bogdy-Nvidia)) { $name = 'victory-bogdy (NVIDIA)' }
    if ($build -eq 'vodka') { $name = if (Test-Path -LiteralPath (Join-Path $root 'vodka-continued.exe')) { 'vodka-continued' } else { 'VODKA' } }
    # The settings of DarlingLucia's launcher that go with that folder ('' for a folder no launcher has).
    $settings = ''
    if ($build -eq 'darlinglucia') {
        if (Lucia-Portable (Split-Path -Parent $root)) { $settings = Join-Path $root 'launcher-settings.json' }
        elseif ($root -ieq (Lucia-Home)) { $settings = Lucia-Settings }
    }
    return [pscustomobject]@{ Build = $build; Name = $name; Root = $root; Mods = (Join-Path $root 'mods'); Settings = $settings }
}
# What a folder or file is: a build's folder, its exe, its bin or mods folder. $null when it's none of them.
function Resolve-Build([string]$path) {
    if (-not $path) { return $null }
    $path = $path.Trim().Trim('"')
    if (-not $path -or -not (Test-Path -LiteralPath $path)) { return $null }
    $f = (Get-Item -LiteralPath $path -Force).FullName
    if (Test-Path -LiteralPath $f -PathType Leaf) { $f = Split-Path -Parent $f }
    $f = Trim-Folder $f
    $leaf = Split-Path -Leaf $f
    if ($leaf -ieq 'mods') {
        $root = Split-Path -Parent $f
        # A DarlingLucia folder ViceX was put in stays the one meant (update.bat names it), wherever its home is now; and
        # Mandy's may be a folder above its program, with nothing in it that tells.
        if (Test-Path -LiteralPath (Join-Path $f 'vicex.dll')) {
            $known = @(Read-Installs | Where-Object { $_.Build -in 'darlinglucia', 'mandy' -and $_.Mods -ieq $f })
            if ($known.Count -gt 0) { return Target $known[0].Build $root }
        }
        $up = Resolve-Build $root
        if ($up) { return $up }
    }
    # DarlingLucia first: a folder of its own may hold larp's files too, being made from it.
    foreach ($dir in $f, (Split-Path -Parent $f)) {
        if ((Lucia-Portable $dir) -and ($dir -ieq $f -or $leaf -in 'bin', 'Data')) { return Lucia-PortableTarget $dir }
    }
    $lucia = Lucia-Home
    if ($lucia -and $f -ieq $lucia) { return Target 'darlinglucia' $lucia }
    foreach ($exe in 'DarlingLucia.exe', 'bin\DarlingLucia.exe', 'DarlingLucia Launcher.exe') {
        if (-not (Test-Path -LiteralPath (Join-Path $f $exe))) { continue }
        if ($lucia) { return Target 'darlinglucia' $lucia }
        if ($leaf -ieq 'bin') { $f = Split-Path -Parent $f }
        return Target 'darlinglucia' $f  # without its launcher: the mods folder beside bin
    }
    # Suspect, CoroQ and Kelvaroq load mods from their homes, not from their program's folder.
    $suspect = Suspect-Home; $coroq = Coroq-Home; $kelvaroq = Kelvaroq-Home
    # Or where its engines are in it: Native, made from darner, may have a darner.exe beside it.
    if ($f -ieq $suspect) { return Target 'suspect' $suspect }
    foreach ($part in 'versions', 'native') { if ("$f\".StartsWith("$(Join-Path $suspect $part)\", [StringComparison]::OrdinalIgnoreCase)) { return Target 'suspect' $suspect } }
    if ($f -ieq $coroq) { return Target 'coroq' $coroq }
    if ($f -ieq $kelvaroq) { return Target 'kelvaroq' $kelvaroq }
    # And victory-bogdy for NVIDIA, by its home, its launcher's folder of versions or the program in one.
    foreach ($nvidia in (Bogdy-Nvidia), (Join-Path $Local 'VIctoryBogdy-NVIDIA')) { if ($f -ieq $nvidia) { return Target 'bogdy' (Bogdy-Nvidia) } }
    foreach ($exe in 'bogdy-engine.exe', 'native\bogdy-engine.exe') { if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'bogdy' (Bogdy-Nvidia) } }
    foreach ($exe in 'suspect-classic.exe', 'bin\suspect-classic.exe', 'suspect-native.exe', 'native\suspect-native.exe', 'Suspect-Launcher.exe',
        'victory-suspect.exe', 'bin\victory-suspect.exe', 'VIctory-Suspect-Launcher.exe') {
        if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'suspect' $suspect }
    }
    foreach ($exe in 'Coroq.exe', 'coroq-engine.exe', 'native\coroq-engine.exe') {
        if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'coroq' $coroq }
    }
    foreach ($exe in 'Kelvaroq.exe', 'kelvaroq-engine.exe', 'native\kelvaroq-engine.exe') {
        if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'kelvaroq' $kelvaroq }
    }
    foreach ($dir in $f, (Join-Path $f 'bin')) { if (Test-Path -LiteralPath (Join-Path $dir 'leonida.exe')) { return Target 'mandy' (Mandy-Root $dir) } }
    foreach ($exe in 'victory-amd.exe', 'bogdy.exe') { if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'bogdy' $f } }
    # Tequila from 0.8 on: tequila.exe in its folder, mods beside it, and its native renderer's game a folder below
    # (native\tequila.exe). Before: runner\bin\tequila.exe, and mods beside bin. So it is in MERLIN too (neon-agi's Tequila
    # until 2026-12-29), with merlin.exe; that goes first, for a Tequila folder MERLIN was put into.
    if ($leaf -ieq 'bin' -and (Test-Path -LiteralPath (Join-Path $f 'merlin.exe'))) { return Target 'tequila' (Split-Path -Parent $f) }
    foreach ($dir in $f, (Join-Path $f 'runner')) { if (Test-Path -LiteralPath (Join-Path $dir 'bin\merlin.exe')) { return Target 'tequila' $dir } }
    if ($leaf -in 'bin', 'native' -and (Test-Path -LiteralPath (Join-Path $f 'tequila.exe'))) { $f = Split-Path -Parent $f }
    if (Test-Path -LiteralPath (Join-Path $f 'tequila.exe')) { return Target 'tequila' $f }
    foreach ($dir in $f, (Join-Path $f 'runner')) { if (Test-Path -LiteralPath (Join-Path $dir 'bin\tequila.exe')) { return Target 'tequila' $dir } }
    if ($leaf -ieq 'bin' -and (Get-ChildItem -LiteralPath $f -Filter 'larp*.exe' -ErrorAction SilentlyContinue)) { $f = Split-Path -Parent $f }
    foreach ($exe in 'vodka.exe', 'vodka-continued.exe') { if (Test-Path -LiteralPath (Join-Path $f $exe)) { return Target 'vodka' $f } }
    if ((Test-Path -LiteralPath (Join-Path $f 'larp.exe')) -and (Test-Path -LiteralPath (Join-Path $f 'vodka-launcher.exe'))) { return Target 'vodka' $f }
    if (Get-ChildItem -LiteralPath (Join-Path $f 'bin') -Filter 'larp*.exe' -ErrorAction SilentlyContinue) { return Target 'larp' $f }
    if ((Get-ChildItem -LiteralPath $f -Filter 'larp*.exe' -ErrorAction SilentlyContinue) -and (Larp-Native $f)) { return Target 'larp' $f }
    $darner = Darner-Home
    if ($f -ieq $darner -or (Test-Path -LiteralPath (Join-Path $f 'darner-settings.txt'))) { return Target 'darner' $f }
    if ((Get-ChildItem -LiteralPath $f -Filter 'darner*.exe' -ErrorAction SilentlyContinue) -or (Test-Path -LiteralPath (Join-Path $f '.darner-root'))) {
        return Target 'darner' $darner  # darner.exe's folder: darner loads mods from its home, not from there
    }
    return $null
}
# installs.txt: "<build>|<mods folder>|<version>", a line for each mods folder ViceX was installed into.
function Read-Installs {
    if (-not (Test-Path -LiteralPath $InstallsFile)) { return }
    foreach ($line in [IO.File]::ReadAllLines($InstallsFile)) {
        $p = $line.Split('|')
        if ($p.Count -ge 2 -and $Builds.Contains($p[0])) {
            # Suspect 3.0's launcher gives the folder of the versions before a new name, with ViceX in it.
            if ($p[0] -eq 'suspect' -and -not (Test-Path -LiteralPath $p[1])) { $p[1] = $p[1] -replace '\\VIctorySuspect\\', '\Suspect\' }
            [pscustomobject]@{ Build = $p[0]; Mods = (Trim-Folder $p[1]); Version = $(if ($p.Count -ge 3) { $p[2] } else { '' }) }
        }
    }
}
# The programs Windows remembers starting here, for a game in a folder nobody looks in, or running as administrator
# (its folder can't be read from a normal window). Only the names of the builds' own programs are taken.
function Started-Programs {
    $all = @()
    if ($Testing) {
        if ($env:VICEX_TEST_STARTED) { $all = $env:VICEX_TEST_STARTED.Split(';') }
    } else {
        try { $all += (Get-Item 'HKCU:\Software\Classes\Local Settings\Software\Microsoft\Windows\Shell\MuiCache' -ErrorAction Stop).Property -replace '\.(FriendlyAppName|ApplicationCompany)$', '' } catch {}
        try { $all += Get-ChildItem 'HKCU:\System\GameConfigStore\Children' -ErrorAction Stop | ForEach-Object { $_.GetValue('MatchedExeFullPath') } } catch {}
        try { $all += (Get-Item 'HKCU:\Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Compatibility Assistant\Store' -ErrorAction Stop).Property } catch {}
    }
    $names = @($Processes.Values | ForEach-Object { $_ })
    foreach ($path in $all | Where-Object { $_ -match '^[A-Za-z]:\\.+\.exe$' } | Select-Object -Unique) {
        $name = [IO.Path]::GetFileNameWithoutExtension($path)
        if (@($names | Where-Object { $name -like $_ }).Count -gt 0 -and (Test-Path -LiteralPath $path)) { $path }
    }
}
# Every build of the kind asked for ('' for all) this PC has, each mods folder once.
function Find-Builds([string]$only) {
    $found = New-Object System.Collections.ArrayList
    $seen = @{}
    $add = {
        param($t)
        if ($null -eq $t -or ($only -and $t.Build -ne $only)) { return }
        $key = $t.Mods.ToLowerInvariant()
        if (-not $seen.ContainsKey($key)) { $seen[$key] = 1; [void]$found.Add($t) }
    }
    # A game that is running, then folders ViceX was installed into, then what the old launcher and VODKA know.
    if (-not $Testing) {
        foreach ($p in Get-Process -Name @($Processes.Values | ForEach-Object { $_ }) -ErrorAction SilentlyContinue) { try { & $add (Resolve-Build $p.Path) } catch {} }
    }
    foreach ($i in @(Read-Installs)) { & $add (Resolve-Build $i.Mods) }
    if (-not $Testing) {
        try {
            $state = Get-Content -LiteralPath (Join-Path $env:LOCALAPPDATA 'ViceX\launcher.json') -Raw -Encoding UTF8 | ConvertFrom-Json
            foreach ($prop in $state.hostFolders.PSObject.Properties) { & $add (Resolve-Build ([string]$prop.Value)) }
        } catch {}
        try {
            $config = Get-Content -LiteralPath (Join-Path $env:APPDATA 'app.skuza.vodka\launcher-config.json') -Raw -Encoding UTF8 | ConvertFrom-Json
            & $add (Resolve-Build ([string]$config.paths.larpExe))
        } catch {}
        foreach ($key in 'Vodka Continued', 'VODKA') {
            try { & $add (Resolve-Build ([string](Get-ItemProperty -Path "HKCU:\Software\$key" -Name InstallDir -ErrorAction Stop).InstallDir)) } catch {}
        }
        & $add (Resolve-Build (Join-Path $env:LOCALAPPDATA 'VODKA'))
        try {
            $config = Get-Content -LiteralPath (Join-Path $env:APPDATA 'app.tequila.launcher\launcher-config.json') -Raw -Encoding UTF8 | ConvertFrom-Json
            & $add (Resolve-Build ([string]$config.paths.larpExe))
        } catch {}
        foreach ($key in 'MERLIN', 'TEQUILA') {
            try { & $add (Resolve-Build ([string](Get-ItemProperty -Path "HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\$key" -Name InstallLocation -ErrorAction Stop).InstallLocation)) } catch {}
        }
    }
    & $add (Resolve-Build (Join-Path $Local 'Vodka Continued'))  # where its setup puts it
    $lucia = Lucia-Home
    if ($lucia) { & $add (Target 'darlinglucia' $lucia) }
    foreach ($dir in @(Bogdy-Versions)) { & $add (Target 'bogdy' $dir) }
    if (Bogdy-NvidiaHere) { & $add (Target 'bogdy' (Bogdy-Nvidia)) }
    $darner = Darner-Home
    if (Test-Path -LiteralPath $darner) { & $add (Target 'darner' $darner) }
    if (Test-Path -LiteralPath (Suspect-Home)) { & $add (Target 'suspect' (Suspect-Home)) }
    if (Test-Path -LiteralPath (Coroq-Home)) { & $add (Target 'coroq' (Coroq-Home)) }
    if (Test-Path -LiteralPath (Kelvaroq-Home)) { & $add (Target 'kelvaroq' (Kelvaroq-Home)) }
    # Then a look through the usual places, a few folders deep.
    $bases = @()
    if ($env:VICEX_TEST_SEARCH) {
        $bases = @($env:VICEX_TEST_SEARCH.Split(';') | Where-Object { $_ } | ForEach-Object { , @($_, 3) })
    } elseif (-not $Testing) {
        foreach ($k in 'Desktop', 'MyDocuments') { $bases += , @([Environment]::GetFolderPath($k), 3) }
        $bases += , @((Join-Path $env:USERPROFILE 'Downloads'), 3)
        foreach ($d in [IO.DriveInfo]::GetDrives() | Where-Object { $_.DriveType -eq 'Fixed' -and $_.IsReady }) {
            $bases += , @($d.RootDirectory.FullName, 1)
            foreach ($g in 'Games', 'Juegos', 'GTA', 'GTA6', 'GTA VI') { $bases += , @((Join-Path $d.RootDirectory.FullName $g), 2) }
        }
    }
    foreach ($b in $bases) {
        if (-not (Test-Path -LiteralPath $b[0])) { continue }
        & $add (Resolve-Build $b[0])
        foreach ($dir in Get-ChildItem -LiteralPath $b[0] -Directory -Recurse -Depth ($b[1] - 1) -Force -ErrorAction SilentlyContinue) {
            Show-Busy
            if ($dir.Name -in 'AppData', 'node_modules', '.git', 'Windows', '$Recycle.Bin', 'ProgramData') { continue }
            foreach ($exe in 'vodka.exe', 'vodka-continued.exe', 'bin\larp.exe', 'larp.exe', 'larp-launcher.exe', 'tequila.exe', 'bin\tequila.exe', 'bin\merlin.exe', 'victory-amd.exe', 'bin\DarlingLucia.exe', 'suspect-classic.exe', 'suspect-native.exe', 'Suspect-Launcher.exe', 'victory-suspect.exe', 'VIctory-Suspect-Launcher.exe',
                'native\coroq-engine.exe', 'native\kelvaroq-engine.exe', 'native\bogdy-engine.exe', 'leonida.exe') {
                if (Test-Path -LiteralPath (Join-Path $dir.FullName $exe)) { & $add (Resolve-Build $dir.FullName); break }
            }
            # A larp with only the program for one kind of processor (larp-v3.exe).
            $bin = Join-Path $dir.FullName 'bin'
            if ((Test-Path -LiteralPath $bin) -and (Get-ChildItem -LiteralPath $bin -Filter 'larp-*.exe' -ErrorAction SilentlyContinue | Where-Object { $_.Name -notlike '*launcher*' })) { & $add (Resolve-Build $dir.FullName) }
        }
    }
    if ($found.Count -eq 0) { foreach ($path in @(Started-Programs)) { & $add (Resolve-Build $path) } }
    Clear-Bar
    return $found
}
function Describe($t) {
    $v = if (Test-Path -LiteralPath (Join-Path $t.Mods 'vicex.dll')) { Read-Version $t.Mods } else { '' }
    $have = if ($v) { "   (ViceX $v there now)" } elseif (Test-Path -LiteralPath (Join-Path $t.Mods 'vicex.dll')) { '   (ViceX there now)' } else { '' }
    return "$($t.Name): `"$($t.Root)`"$have"
}

# ---- Before changing a build -------------------------------------------------------------------------------
# The game must be closed: it keeps vicex.dll open while it runs.
function Wait-Closed($t) {
    while ($true) {
        $running = @()
        if (-not $Testing) {
            foreach ($p in Get-Process -Name $Processes[$t.Build] -ErrorAction SilentlyContinue) {
                if ($p.Name -like 'larp-*launcher*' -or $p.Name -like 'victory-suspect-*launcher*') { continue }
                $where = try { $p.Path } catch { $null }
                if ($HomeBuilds -contains $t.Build -or ($t.Build -eq 'bogdy' -and $t.Root -ieq (Bogdy-Nvidia) -and $p.Name -like 'bogdy-engine*') -or -not $where -or $where.StartsWith($t.Root, [StringComparison]::OrdinalIgnoreCase)) { $running += $p }
            }
        }
        $locked = $false
        $dll = Join-Path $t.Mods 'vicex.dll'
        if (Test-Path -LiteralPath $dll) {
            try { $s = [IO.File]::Open($dll, 'Open', 'ReadWrite', 'None'); $s.Close() } catch { $locked = $true }
        }
        if ($running.Count -eq 0 -and -not $locked) { return $true }
        Say "$($t.Name) is running (or vicex.dll is in use): close the game first."
        if ($Yes) { return $false }
        if ((Ask 'Close it, then press C to go on, or Q to quit: ' 'CQ') -eq 'Q') { return $false }
    }
}
# A new folder for this run's backup in the build's ViceX-backup folder; never one that's there already, so two runs
# in the same second don't share one.
function Backup-Dir($t) {
    $base = Join-Path (Join-Path $t.Root 'ViceX-backup') $Stamp
    $dir = $base; $n = 1
    while (Test-Path -LiteralPath $dir) { $n++; $dir = "$base-$n" }
    return $dir
}
# Copies what's there of ViceX (vicex.dll and the vicex folder, options and log included) into the backup.
function Save-Current($t, [string]$dir) {
    $dll = Join-Path $t.Mods 'vicex.dll'
    $folder = Join-Path $t.Mods 'vicex'
    if (-not (Test-Path -LiteralPath $dll) -and -not (Test-Path -LiteralPath $folder)) { return $false }
    New-Item -ItemType Directory -Force -Path $dir | Out-Null
    if (Test-Path -LiteralPath $dll) { Copy-Item -LiteralPath $dll -Destination $dir -Force }
    if (Test-Path -LiteralPath $folder) { Copy-Item -LiteralPath $folder -Destination $dir -Recurse -Force }
    return $true
}
function Trim-Backups($t) {
    $all = Join-Path $t.Root 'ViceX-backup'
    Get-ChildItem -LiteralPath $all -Directory -ErrorAction SilentlyContinue | Sort-Object Name -Descending | Select-Object -Skip 3 |
        ForEach-Object { Remove-Item -LiteralPath $_.FullName -Recurse -Force -ErrorAction SilentlyContinue }
}
# Copies the ViceX files of `from` (a mods folder with its SHA256SUMS.txt) over the build's, leaving the player's
# own files, and takes out files an older ViceX had that this one hasn't. Then checks every file it copied.
function Copy-ViceX([string]$from, $t) {
    $sums = Read-Sums (Join-Path $from 'vicex\SHA256SUMS.txt')
    $old = Read-Sums (Join-Path $t.Mods 'vicex\SHA256SUMS.txt')
    New-Item -ItemType Directory -Force -Path (Join-Path $t.Mods 'vicex') | Out-Null
    $done = 0; $all = 2 * $sums.Count + 1   # each file is copied, then checked
    foreach ($rel in @($sums.Keys) + @('vicex\SHA256SUMS.txt')) {
        $to = Join-Path $t.Mods $rel
        New-Item -ItemType Directory -Force -Path (Split-Path -Parent $to) | Out-Null
        Copy-Item -LiteralPath (Join-Path $from $rel) -Destination $to -Force
        $done++; Show-Progress ($done / $all)
    }
    foreach ($rel in $old.Keys) {
        if (-not $sums.Contains($rel)) { Remove-Item -LiteralPath (Join-Path $t.Mods $rel) -Force -ErrorAction SilentlyContinue }
    }
    foreach ($rel in $sums.Keys) {
        if ((Hash (Join-Path $t.Mods $rel)) -ne $sums[$rel]) { Clear-Bar; throw "$rel didn't copy whole" }
        $done++; Show-Progress ($done / $all)
    }
    Clear-Bar
}
function Remember($t, [string]$version) {
    New-Item -ItemType Directory -Force -Path $StateDir | Out-Null
    $keep = @(Read-Installs | Where-Object { $_.Mods -ine $t.Mods } | ForEach-Object { "$($_.Build)|$($_.Mods)|$($_.Version)" })
    if ($version) { $keep += "$($t.Build)|$($t.Mods)|$version" }
    [IO.File]::WriteAllLines($InstallsFile, [string[]]$keep)
}
# darner loads its mods folder only with DARNER_MODS=1 in darner-settings.txt (darner v2026.12.08.01 and newer;
# a Windows variable doesn't do it, darner clears its own). Every other line is kept; the old file goes in the backup.
function Darner-ModsOn($t, [string]$backup) {
    $file = Join-Path $t.Root 'darner-settings.txt'
    try {
        $had = Test-Path -LiteralPath $file
        $text = if ($had) { [IO.File]::ReadAllText($file) } else { '' }
        $nl = if ($text.Length -gt 0 -and -not $text.Contains("`r`n")) { "`n" } else { "`r`n" }
        $lines = New-Object System.Collections.Generic.List[string]
        $on = 0; $other = 0
        foreach ($line in $text.Replace("`r`n", "`n").Split("`n")) {
            if ($line -match '^\s*DARNER_MODS\s*=\s*(.*?)\s*$') { if ($Matches[1] -eq '1') { $on++ } else { $other++ }; continue }
            if ($line -match '^\s*DARNER_NO_MODS\s*=') { $other++; continue }
            $lines.Add($line)
        }
        if ($on -eq 1 -and $other -eq 0) { Say "   darner's mods folder is on (DARNER_MODS=1 in darner-settings.txt)."; return }
        while ($lines.Count -gt 0 -and -not $lines[$lines.Count - 1].Trim()) { $lines.RemoveAt($lines.Count - 1) }
        # A new file says which settings version it is, so darner's one-time reset of older files keeps the line.
        if (-not $had) { $lines.Add('DARNER_MENU_SETTINGS_VERSION=3') }
        $lines.Add('DARNER_MODS=1')
        if ($had) { New-Item -ItemType Directory -Force -Path $backup | Out-Null; Copy-Item -LiteralPath $file -Destination $backup -Force }
        New-Item -ItemType Directory -Force -Path $t.Root | Out-Null
        [IO.File]::WriteAllText($file, (($lines -join $nl) + $nl), (New-Object Text.UTF8Encoding($false)))
        Say "   Turned darner's mods folder on: DARNER_MODS=1 in `"$file`"."
    } catch {
        Say "   Couldn't turn darner's mods folder on. With darner closed, add this line to `"$file`":"
        Say '     DARNER_MODS=1'
    }
}
# DarlingLucia's launcher keeps mods off ("allowNativeMods": false in its settings, and no button for it) until that
# says true. Only that word is changed; the old file goes in the backup.
function Lucia-ModsOn($t, [string]$backup) {
    $file = $t.Settings
    if (-not (Test-Path -LiteralPath $file)) {
        Say '   DarlingLucia''s launcher keeps mods off until its settings say otherwise, and this copy has none yet: open it'
        Say '   once, close it and run install.bat again.'
        return
    }
    try {
        $text = [IO.File]::ReadAllText($file)
        if ($text -match '"allowNativeMods"\s*:\s*true') { Say '   DarlingLucia''s launcher loads mods already.'; return }
        $new = [regex]::Replace($text, '("allowNativeMods"\s*:\s*)false', '${1}true')
        if ($new -ceq $text) { throw 'the setting isn''t in the file' }
        New-Item -ItemType Directory -Force -Path $backup | Out-Null
        Copy-Item -LiteralPath $file -Destination $backup -Force
        [IO.File]::WriteAllText($file, $new, (New-Object Text.UTF8Encoding($false)))
        Say '   DarlingLucia''s launcher had mods turned off. Turned on, for everything in that folder:'
        Say "   `"allowNativeMods`": true in `"$file`"."
    } catch {
        Say "   Couldn't let DarlingLucia's launcher load mods ($($_.Exception.Message)). With it closed, put this in"
        Say "   `"$file`":"
        Say '     "allowNativeMods": true'
    }
}
# Other places the same build may load a second ViceX from. Told, never touched.
function Warn-Others($t) {
    $others = @()
    if ($t.Build -eq 'larp') { $others += Join-Path $t.Root 'bin\mods' }
    if ($t.Build -in 'vodka', 'larp' -and -not $Testing -and $env:LARP_MODS_DIR) { $others += $env:LARP_MODS_DIR }
    foreach ($o in $others) {
        if (Test-Path -LiteralPath (Join-Path $o 'vicex.dll')) {
            Say "   Note: there's another ViceX in `"$o`", which $($t.Name) may load too. ViceX starts only once a game,"
            Say '   so take one of them out to be sure which one runs.'
        }
    }
}

# ---- Install, remove, restore ------------------------------------------------------------------------------
function Install-Into($t) {
    Write-Host ''
    Say "Installing ViceX $Version into $($t.Name):"
    Say "   `"$($t.Mods)`""
    if (-not (Wait-Closed $t)) { Say '   Not installed: the game is still running.'; return $false }
    $backup = Backup-Dir $t
    $saved = $false
    try {
        $saved = Save-Current $t $backup
        if ($t.Build -eq 'darner') { Darner-ModsOn $t $backup }
        if ($t.Settings) { Lucia-ModsOn $t $backup }
        Copy-ViceX $Payload $t
    } catch {
        Say "   Couldn't copy ViceX: $($_.Exception.Message)"
        if ($saved) {
            try { Copy-ViceX $backup $t; Say '   The version that was there is back in place.' } catch { Say "   Put it back by hand from `"$backup`"." }
        }
        return $false
    }
    # The first time: the options from the old ViceX launcher's copy of this build, if it had one.
    $settings = Join-Path $t.Mods 'vicex\settings.ini'
    if (-not $Testing -and -not (Test-Path -LiteralPath $settings)) {
        $old = Join-Path $env:USERPROFILE ("vicex-$($t.Build)\vicex\settings.ini")
        if (Test-Path -LiteralPath $old) { Copy-Item -LiteralPath $old -Destination $settings; Say '   Took your options from the old ViceX launcher''s copy.' }
    }
    Remember $t $Version
    Trim-Backups $t
    if ($saved) { Say "   Installed. What was there before is saved in `"$backup`"." } else { Say '   Installed.' }
    Warn-Others $t
    if ($t.Build -eq 'bogdy' -and $t.Root -ieq (Bogdy-Nvidia)) {
        Say '   One more step, the first time: this edition starts only the mods you switch on. Open Mods in victory-bogdy''s'
        Say '   launcher and switch vicex.dll on.'
    } elseif ($t.Build -eq 'bogdy') { Say '   victory-bogdy keeps each engine version in its own folder: after it updates, run install.bat again.' }
    if ($t.Build -eq 'coroq') {
        Say '   One more step, the first time: CoroQ starts only the mods you switch on. Open the game''s page in CoroQ,'
        Say '   then its Mods tab, and switch vicex.dll on.'
    }
    if ($t.Build -eq 'kelvaroq') {
        Say '   One more step, the first time: Kelvaroq starts only the mods you switch on. Open Mods in the left column'
        Say '   of Kelvaroq, click Refresh, and switch vicex.dll on.'
    }
    return $true
}
function Remove-From($t) {
    Write-Host ''
    Say "Removing ViceX from $($t.Name): `"$($t.Mods)`""
    if (-not (Wait-Closed $t)) { Say '   Nothing removed: the game is still running.'; return $false }
    $backup = Backup-Dir $t
    if (-not (Save-Current $t $backup)) { Say '   There is no ViceX there.'; Remember $t ''; return $true }
    Remove-Item -LiteralPath (Join-Path $t.Mods 'vicex.dll') -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath (Join-Path $t.Mods 'vicex') -Recurse -Force -ErrorAction SilentlyContinue
    Remember $t ''
    Say "   Removed. All of it, your options too, is saved in `"$backup`"."
    return $true
}
function Restore-Into($t) {
    Write-Host ''
    $all = Join-Path $t.Root 'ViceX-backup'
    $from = Get-ChildItem -LiteralPath $all -Directory -ErrorAction SilentlyContinue | Sort-Object Name -Descending |
        Where-Object { Test-Path -LiteralPath (Join-Path $_.FullName 'vicex\SHA256SUMS.txt') } | Select-Object -First 1
    if (-not $from) { Say "There's no earlier ViceX saved for $($t.Name) in `"$all`"."; return $false }
    $version = Read-Version $from.FullName
    Say "Putting back ViceX $version (saved $($from.Name)) into $($t.Name):"
    Say "   `"$($t.Mods)`""
    if (-not $Yes -and (Ask 'Go on? Y = yes, N = no: ' 'YN') -ne 'Y') { return $false }
    if (-not (Wait-Closed $t)) { Say '   Nothing changed: the game is still running.'; return $false }
    $backup = Backup-Dir $t
    [void](Save-Current $t $backup)
    try { Copy-ViceX $from.FullName $t } catch { Say "   Couldn't put it back: $($_.Exception.Message)"; return $false }
    Remember $t $version
    Say "   Done: ViceX $version is back. The version it replaced is saved in `"$backup`"."
    return $true
}

# ---- Choosing where ----------------------------------------------------------------------------------------
function Ask-Folder {
    while ($true) {
        Write-Host ''
        Say 'Drag the file you start the game with onto this window and press Enter'
        Say '(larp.exe or larp-launcher.exe, darner.exe, tequila.exe, merlin.exe, DarlingLucia''s launcher,'
        Say 'victory-amd.exe, vodka-continued.exe, Suspect''s launcher, Coroq.exe, Kelvaroq.exe, leonida.exe), or paste the folder it is in.'
        Say 'How: open the folder in File Explorer, click its address bar, press Ctrl+C, then right-click here.'
        Say 'An empty line quits.'
        $p = AskLine 'File or folder: '
        if (-not $p) { return $null }
        $t = Resolve-Build $p
        if ($t) { return $t }
        if (-not (Test-Path -LiteralPath $p)) { Say "`"$p`" doesn't exist. Check the path and try again." }
        else { Say "There's no game build ViceX knows (larp.exe, darner.exe, tequila.exe, merlin.exe, DarlingLucia.exe, victory-amd.exe, vodka-continued.exe, suspect-classic.exe, suspect-native.exe, Coroq.exe, Kelvaroq.exe or leonida.exe) in `"$p`". Try the folder you start the game from." }
    }
}
# Where to act among `list`: one, after asking. 'A' as the answer installs into all of them (install only).
function Pick($list, [string]$verb, [bool]$allowAll) {
    if ($list.Count -eq 1) {
        Say "Found $(Describe $list[0])"
        if ($Yes) { return $list[0] }
        $k = Ask "$verb there? Y = yes, N = another folder, Q = quit: " 'YNQ'
        if ($k -eq 'Y') { return $list[0] }
        if ($k -eq 'N') { return Ask-Folder }
        return
    }
    Say 'Found more than one:'
    $n = [Math]::Min($list.Count, 9)
    for ($i = 0; $i -lt $n; $i++) { Say "  [$($i + 1)] $(Describe $list[$i])" }
    if ($Yes) { Say 'Name the one to use:  install.bat /y "<folder>"'; return }
    $keys = '123456789'.Substring(0, $n) + 'OQ'
    $extra = '   [O] another folder   [Q] quit'
    if ($allowAll) { $keys += 'A'; $extra = '   [A] all of them' + $extra }
    Say $extra
    $k = Ask "$verb which? " $keys
    if ($k -eq 'Q') { return }
    if ($k -eq 'A') { return $list }
    if ($k -eq 'O') { return Ask-Folder }
    return $list[[int]([string]$k) - 1]
}

# ---- Start -------------------------------------------------------------------------------------------------
if ($Action -eq 'list') {
    foreach ($t in @(Find-Builds '')) {
        $v = if (Test-Path -LiteralPath (Join-Path $t.Mods 'vicex.dll')) { Read-Version $t.Mods } else { '' }
        Write-Output "$($t.Build)|$($t.Mods)|$v"
    }
    exit 0
}

$Version = ''
if ($Action -eq 'install') {
    $sumsFile = Join-Path $Payload 'vicex\SHA256SUMS.txt'
    if (-not (Test-Path -LiteralPath (Join-Path $Payload 'vicex.dll')) -or -not (Test-Path -LiteralPath $sumsFile)) {
        Say "The ViceX files aren't beside install.bat: there should be a mods folder with vicex.dll and a vicex folder in it."
        Say 'Extract the whole zip first (right-click it, Extract All), then run install.bat from the extracted folder.'
        Finish 1
    }
    $Sums = Read-Sums $sumsFile
    $bad = @($Sums.Keys | Where-Object { -not (Test-Path -LiteralPath (Join-Path $Payload $_)) -or (Hash (Join-Path $Payload $_)) -ne $Sums[$_] })
    if ($Sums.Count -eq 0 -or $bad.Count -gt 0) {
        Say 'This copy of ViceX is incomplete or damaged, so nothing was installed:'
        foreach ($b in $bad | Select-Object -First 5) { Say "   mods\$b" }
        Say 'Download the zip again from the ViceX release page and extract all of it.'
        Finish 1
    }
    $Version = Read-Version $Payload
}

Write-Host ''
$title = if ($Version) { "ViceX $Version installer" } else { 'ViceX installer' }
Show-Logo
if ($Fancy) { Say }
Say-Bright $title
if (-not $Fancy) { Say ('=' * $title.Length) }
Say 'Close the game first. Nothing is changed until you say yes.'

# What to act on: a build or folder given, or asked for.
$targets = @()
$only = ''
if ($Want) {
    if ($Builds.Contains($Want.ToLowerInvariant())) { $only = $Want.ToLowerInvariant() }
    else {
        $t = Resolve-Build $Want
        if (-not $t) { Say "`"$Want`" isn't a game build's folder (no larp.exe, darner.exe, tequila.exe, merlin.exe, DarlingLucia.exe, victory-amd.exe, vodka-continued.exe, suspect-classic.exe, suspect-native.exe, Coroq.exe, Kelvaroq.exe or leonida.exe there)."; Finish 1 }
        $targets = @($t)
    }
} elseif (-not $Yes) {
    $WhichBuild = 'Which build? 1 = LarpCity or LarpMoreBetter, 2 = darner, 3 = Tequila or MERLIN, 4 = DarlingLucia, 5 = victory-bogdy, 6 = vodka-continued, 7 = Suspect, 8 = CoroQ, 9 = Kelvaroq, M = Mandy, F = show the folder, Q = quit: '
    Say
    if ($Action -eq 'install') {
        Say 'Which game build do you want ViceX in?'
        Say
        Say '  [1] LarpCity or LarpMoreBetter'
        Say '  [2] darner'
        Say '  [3] Tequila or MERLIN'
        Say '  [4] DarlingLucia'
        Say '  [5] victory-bogdy'
        Say '  [6] vodka-continued'
        Say '  [7] Suspect'
        Say '  [8] CoroQ'
        Say '  [9] Kelvaroq'
        Say '  [M] Mandy'
        Say '  [F] I''ll show you the folder   (if the others can''t find your game, or find the wrong one)'
        Say
        Say '  [R] Remove ViceX from a build    [B] Put back the previous version    [Q] Quit'
        Say
        $k = Ask 'Press 1 to 9, M, F, R, B or Q: ' '123456789MFRBQ'
    } else {
        $k = Ask $WhichBuild '123456789MFQ'
    }
    switch ($k) {
        'Q' { Say 'Nothing was changed.'; Finish 0 }
        'R' { $Action = 'remove' }
        'B' { $Action = 'restore' }
        'F' { $t = Ask-Folder; if (-not $t) { Say 'Nothing was changed.'; Finish 0 }; $targets = @($t) }
        default { $only = $Offered[[string]$k] }
    }
    if (($Action -eq 'remove' -or $Action -eq 'restore') -and $targets.Count -eq 0 -and -not $only) {
        $k = Ask $WhichBuild '123456789MFQ'
        if ($k -eq 'Q') { Say 'Nothing was changed.'; Finish 0 }
        if ($k -eq 'F') { $t = Ask-Folder; if (-not $t) { Say 'Nothing was changed.'; Finish 0 }; $targets = @($t) }
        else { $only = $Offered[[string]$k] }
    }
}

if ($targets.Count -eq 0) {
    Say
    $label = if ($only) { $Builds[$only] } else { $AllBuilds }
    Say "Looking for $label on this PC..."
    $found = @(Find-Builds $only)
    if ($Action -ne 'install') {
        $found = @($found | Where-Object { (Test-Path -LiteralPath (Join-Path $_.Mods 'vicex.dll')) -or (Test-Path -LiteralPath (Join-Path $_.Root 'ViceX-backup')) })
    }
    if ($found.Count -eq 0) {
        Say "Couldn't find $label by itself."
        if ($Yes) { Finish 1 }
        Say 'Easiest: open the game''s launcher or start the game, then run this again. Or show me where it is:'
        $t = Ask-Folder
        if (-not $t) { Say 'Nothing was changed.'; Finish 0 }
        $targets = @($t)
    } else {
        $verb = switch ($Action) { 'remove' { 'Remove it from' } 'restore' { 'Put it back in' } default { 'Install' } }
        $targets = @(Pick $found $verb ($Action -eq 'install'))
        if ($targets.Count -eq 0) { Say 'Nothing was changed.'; Finish $(if ($Yes) { 1 } else { 0 }) }
    }
} elseif (-not $Yes -and $Action -eq 'install') {
    Say
    Say (Describe $targets[0])
    if ((Ask 'Install there? Y = yes, Q = quit: ' 'YQ') -ne 'Y') { Say 'Nothing was changed.'; Finish 0 }
}

$ok = 0; $failed = 0
foreach ($t in $targets) {
    $done = switch ($Action) { 'remove' { Remove-From $t } 'restore' { Restore-Into $t } default { Install-Into $t } }
    if ($done) { $ok++ } else { $failed++ }
}
Write-Host ''
if ($Action -eq 'install' -and $ok -gt 0) {
    # Mandy has F4 for itself, so ViceX starts with F9 there (HostDefaultKey in src/gta6/Host.h).
    $mandy = @($targets | Where-Object { $_.Build -eq 'mandy' }).Count
    $key = if ($mandy -eq 0) { 'F4' } elseif ($mandy -eq $targets.Count) { 'F9' } else { 'F4 (F9 in Mandy)' }
    Say-Bright "Done. Start the game as you always do and press $key to open the ViceX menu."
    Say 'ViceX writes what it found in vicex\vicex.log in the mods folder. Later: update.bat updates it,'
    Say '"install.bat /restore" puts back the previous version and "install.bat /remove" takes it out.'
    if (-not $Testing -and (Get-Process -Name ViceX -ErrorAction SilentlyContinue)) {
        Say 'The old ViceX launcher is open: it isn''t needed any more. Close it, so it doesn''t load ViceX a second time.'
    }
}
if ($failed -gt 0) { Say "$failed of $($targets.Count) didn't work out; see above." }
Finish $(if ($failed -gt 0) { 1 } else { 0 })
