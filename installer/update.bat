@echo off
rem =================================================================================================
rem  ViceX updater
rem
rem  Double-click it to see if there's a newer ViceX than the one install.bat put in your game builds.
rem  If there is, it says which, and only downloads it when you say yes. Then it:
rem   - downloads the release zip from ViceX's release page on GTA Hub (git.gtahub.st, https only), with the
rem     curl.exe Windows has;
rem   - checks the zip against the SHA256SUMS.txt published with it, and stops if it differs or isn't listed;
rem   - extracts it to a temporary folder and runs that version's install.bat for every build ViceX is in
rem     (as %LOCALAPPDATA%\ViceX\installs.txt lists them), which checks every file again, keeps your options
rem     and saves the version it replaces (install.bat /restore puts it back);
rem   - deletes the temporary folder.
rem  It never runs by itself and sends nothing about you or your PC: it only reads the public release list.
rem
rem  Options:
rem    /check      only says whether there's a newer version; downloads nothing
rem    /beta       counts test (pre-release) versions too
rem    /y          doesn't ask before downloading and installing
rem    /nopause    doesn't wait for a key at the end
rem
rem  Like install.bat, the updater is the PowerShell below the marker line, run by Windows PowerShell 5.1.
rem =================================================================================================
setlocal EnableExtensions DisableDelayedExpansion
title ViceX updater
set "VICEX_BAT=%~f0"
set "VICEX_ARGS=%*"
rem PowerShell 7 hands its own modules down, which 5.1 can't load: without this, 5.1 looks in its own folders.
set "PSModulePath="
where powershell.exe >nul 2>&1 || (echo  The ViceX updater needs Windows PowerShell, which Windows 10 and 11 have. & pause & exit /b 1)
powershell.exe -NoProfile -Command "$t=[IO.File]::ReadAllText($env:VICEX_BAT); $i=$t.IndexOf('#'+'##VICEX-UPDATER###'); if ($i -lt 0) { exit 9 }; . ([ScriptBlock]::Create($t.Substring($i)))"
exit /b %ERRORLEVEL%

###VICEX-UPDATER###
# Test hooks, never set by players: VICEX_INSTALLER_HOME stands in for %LOCALAPPDATA%\ViceX, and
# VICEX_UPDATE_FEED for the release list's address; in a test it may be a local JSON file, whose download
# addresses may be local files too. Install.bat gets the same environment, so it stays in the test's folders.
$ErrorActionPreference = 'Stop'
$Testing = [bool]$env:VICEX_INSTALLER_HOME
$StateDir = if ($Testing) { $env:VICEX_INSTALLER_HOME } else { Join-Path $env:LOCALAPPDATA 'ViceX' }
$InstallsFile = Join-Path $StateDir 'installs.txt'
$Feed = if ($env:VICEX_UPDATE_FEED) { $env:VICEX_UPDATE_FEED } else { 'https://git.gtahub.st/api/v1/repos/Draco/ViceX/releases?limit=20' }
$Page = 'https://git.gtahub.st/Draco/ViceX/releases'

$Yes = $false; $NoPause = $false; $CheckOnly = $false; $Beta = $false
foreach ($a in ([string]$env:VICEX_ARGS).Split(' ', [StringSplitOptions]::RemoveEmptyEntries)) {
    if ($a -match '^[/-]y$') { $Yes = $true }
    elseif ($a -match '^[/-]nopause$') { $NoPause = $true }
    elseif ($a -match '^[/-]check$') { $CheckOnly = $true }
    elseif ($a -match '^[/-]beta$') { $Beta = $true }
}

# The same banner as install.bat's, word for word (installer_integration.mjs checks it): change it there first.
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
        Say
        Say 'Press any key to close this window.'
        try {
            if ([Console]::IsInputRedirected) { [void][Console]::In.ReadLine() } else {
                while ([Console]::KeyAvailable) { [void][Console]::ReadKey($true) }   # one pressed during the intro doesn't close it
                if ($LinesBelow -ge 0) { Wait-Key }
                [void][Console]::ReadKey($true)
            }
        } catch {}
    }
    exit $code
}
function Ask([string]$prompt, [string]$keys) {
    while ($true) {
        Write-Host -NoNewline " $prompt"
        if ([Console]::IsInputRedirected) {
            $line = [Console]::In.ReadLine()
            if ($null -eq $line) { Write-Host ''; return 'N' }
            $k = if ($line.Trim()) { $line.Trim().Substring(0, 1).ToUpperInvariant() } else { '' }
        } else {
            if ($LinesBelow -ge 0) { Wait-Key }
            $k = ([string][Console]::ReadKey($true).KeyChar).ToUpperInvariant()
        }
        if ($k -and $keys.Contains($k)) { Write-Host $k; return $k }
        Write-Host ''
    }
}
# "1.2.10-beta.1" -> a number list to compare: 1.2.10 first, then a release beats a pre-release of it.
function Version-Key([string]$v) {
    $v = $v.Trim().TrimStart('v', 'V')
    $main, $pre = $v.Split('-', 2)
    $nums = @($main.Split('.') | ForEach-Object { $n = 0; [void][int]::TryParse($_, [ref]$n); $n })
    while ($nums.Count -lt 4) { $nums += 0 }
    $tail = if ($pre) { ".0-$pre" } else { '.1' }
    return (($nums | ForEach-Object { '{0:D6}' -f $_ }) -join '.') + $tail
}
function Newer([string]$a, [string]$b) { return [string]::CompareOrdinal((Version-Key $a), (Version-Key $b)) -gt 0 }
# An https download, or in a test a local file.
function Fetch([string]$url, [string]$to) {
    if ($Testing -and (Test-Path -LiteralPath $url)) { Copy-Item -LiteralPath $url -Destination $to; return }
    if ($url -notmatch '^https://') { throw "not an https address: $url" }
    $curl = Join-Path $env:SystemRoot 'System32\curl.exe'
    if (Test-Path -LiteralPath $curl) {
        & $curl -fsSL --proto '=https' --proto-redir '=https' --tlsv1.2 --retry 2 --connect-timeout 20 -o $to $url
        if ($LASTEXITCODE -ne 0) { throw "the download failed (curl $LASTEXITCODE)" }
    } else {
        [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
        Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile $to
    }
}

Write-Host ''
Show-Logo
if ($Fancy) { Say }
Say-Bright 'ViceX updater'
if (-not $Fancy) { Say '=============' }

# Where ViceX is, from install.bat's list; builds whose ViceX has gone since are left out.
$installs = @()
if (Test-Path -LiteralPath $InstallsFile) {
    foreach ($line in [IO.File]::ReadAllLines($InstallsFile)) {
        $p = $line.Split('|')
        # Suspect 3.0's launcher gives the folder of the versions before a new name, with ViceX in it.
        if ($p.Count -ge 3 -and $p[0] -eq 'suspect' -and -not (Test-Path -LiteralPath $p[1])) { $p[1] = $p[1] -replace '\\VIctorySuspect\\', '\Suspect\' }
        if (@($installs | Where-Object { $_.Mods -ieq $p[1] }).Count -gt 0) { continue }
        if ($p.Count -ge 3 -and (Test-Path -LiteralPath (Join-Path $p[1] 'vicex.dll'))) {
            $installs += [pscustomobject]@{ Build = $p[0]; Mods = $p[1]; Version = $p[2] }
        }
    }
}
$names = @{ vodka = 'vodka-continued or VODKA'; larp = 'LarpCity or LarpMoreBetter'; darner = 'darner'; tequila = 'Tequila or MERLIN'; darlinglucia = 'DarlingLucia'; bogdy = 'victory-bogdy'; suspect = 'Suspect'; coroq = 'CoroQ'; kelvaroq = 'Kelvaroq'; mandy = 'Mandy' }

# The newest release with a ViceX-<version>.zip (releases before install.bat had none).
Say 'Looking at the ViceX release list on GTA Hub...'
$tmp = Join-Path $env:TEMP ("ViceX-update-" + (Get-Date -Format 'yyyyMMdd-HHmmss') + "-$PID")
try {
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    Fetch $Feed (Join-Path $tmp 'releases.json')
    # Windows PowerShell 5.1 hands a JSON list on as one object: ForEach-Object takes it apart.
    $releases = @(Get-Content -LiteralPath (Join-Path $tmp 'releases.json') -Raw -Encoding UTF8 | ConvertFrom-Json | ForEach-Object { $_ })
} catch {
    $script:LinesBelow = -1   # curl may have written lines of its own
    Say "Couldn't read the release list: $($_.Exception.Message)"
    Say "Check your connection, or look for yourself: $Page"
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 1
}
$best = $null
foreach ($r in $releases) {
    if ($r.draft -or ($r.prerelease -and -not $Beta) -or [string]$r.tag_name -notmatch '^v\d') { continue }
    $version = ([string]$r.tag_name).Substring(1)
    $zip = @($r.assets | Where-Object { $_.name -eq "ViceX-$version.zip" }) | Select-Object -First 1
    $sums = @($r.assets | Where-Object { $_.name -eq 'SHA256SUMS.txt' }) | Select-Object -First 1
    if (-not $zip -or -not $sums) { continue }
    if (-not $best -or (Newer $version $best.Version)) { $best = [pscustomobject]@{ Version = $version; Zip = $zip; Sums = $sums; Name = $r.name } }
}
if (-not $best) {
    Say "There's no ViceX release with an install.bat zip yet. See: $Page"
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 0
}

Say
Say-Bright "Latest ViceX: $($best.Version)"
$behind = @($installs | Where-Object { Newer $best.Version $_.Version })
if ($installs.Count -eq 0) {
    Say 'install.bat hasn''t put ViceX in any game build on this PC yet (or it has been taken out).'
} else {
    foreach ($i in $installs) {
        $state = if (Newer $best.Version $i.Version) { 'can be updated' } else { 'up to date' }
        Say "   $($names[$i.Build]) has ViceX $($i.Version): $state   `"$($i.Mods)`""
    }
}
if ($installs.Count -gt 0 -and $behind.Count -eq 0) {
    Say 'Nothing to do.'
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 0
}
if ($CheckOnly) {
    Say 'Run update.bat without /check to download and install it.'
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 0
}

Say
$mb = [Math]::Round([double]$best.Zip.size / 1MB, 1)
Say "This downloads ViceX-$($best.Version).zip ($mb MB) from git.gtahub.st"
if ($behind.Count -gt 0) { Say "and installs it into: $(($behind | ForEach-Object { $names[$_.Build] }) -join ', ')." }
else { Say 'and opens its install.bat, which asks which game build to put it in.' }
Say 'Close the game first.'
if (-not $Yes -and (Ask 'Go on? Y = yes, N = no: ' 'YN') -ne 'Y') {
    Say 'Nothing was downloaded or changed.'
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 0
}

$zipFile = Join-Path $tmp $best.Zip.name
try {
    Say 'Downloading...'
    Fetch ([string]$best.Sums.browser_download_url) (Join-Path $tmp 'SHA256SUMS.txt')
    Fetch ([string]$best.Zip.browser_download_url) $zipFile
    $want = $null
    foreach ($line in [IO.File]::ReadAllLines((Join-Path $tmp 'SHA256SUMS.txt'))) {
        if ($line -match '^([0-9a-fA-F]{64}) [ *]?(.+)$' -and $Matches[2].Trim() -eq $best.Zip.name) { $want = $Matches[1].ToLowerInvariant() }
    }
    if (-not $want) { throw "$($best.Zip.name) isn't in the release's SHA256SUMS.txt" }
    $have = (Get-FileHash -LiteralPath $zipFile -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($have -ne $want) { throw "the download doesn't match the release's SHA256SUMS.txt" }
    Say 'Download checked.'
    $files = Join-Path $tmp 'files'
    Expand-Archive -LiteralPath $zipFile -DestinationPath $files -Force
    $installer = Join-Path $files 'install.bat'
    if (-not (Test-Path -LiteralPath $installer)) { throw "the zip has no install.bat" }
} catch {
    Say "Not updated: $($_.Exception.Message)."
    Say "Nothing was changed. You can download it yourself from $Page"
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
    Finish 1
}

$failed = 0
if ($behind.Count -eq 0) {
    & cmd.exe /d /s /c "`"`"$installer`" /nopause`""
    if ($LASTEXITCODE -ne 0) { $failed++ }
} else {
    foreach ($i in $behind) {
        & cmd.exe /d /s /c "`"`"$installer`" `"$($i.Mods)`" /y /nopause`""
        if ($LASTEXITCODE -ne 0) { $failed++ }
    }
}
Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
Say
if ($failed -gt 0) { Say 'Not every build was updated; see above. Close the game and run update.bat again.'; Finish 1 }
Say-Bright "ViceX $($best.Version) is in place."
Finish 0
