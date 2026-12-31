# The self-test (src/core/AutoTest.h), started and kept going: every option of ViceX tried in the real game.
#
#   autotest.ps1 -Zip <ViceX zip> [-Only "Vehicles/"] [-Minutes 120] [-Continue] [-Prepare]
#
# It works in build\autotest, never in the player's own install or saves:
#   vodka\   a copy of VODKA without its mods, with only the ViceX of -Zip in it
#   data\    a copy of VODKA's data folder, saves included; the game reads and writes this one
#   run\     autotest.log of this run, ViceX's logs of each start, and report.md
# The game's own files are read where they are. When the game ends or stops, it's started again and the test goes
# on with the next option. Only the game this script started is ever closed. It needs the PC to itself: the game
# waits for a key at each start, and gets it only while its window is in front or nobody is using the PC.
#
#   -Lmb <folder>    LarpMoreBetter instead of VODKA: a copy in lmb\, data folder included, started by its launcher
#   -Native <folder> with -Lmb: the game as LarpMoreBetter 0.9's larp-convert.exe made it (--skip-textures will do),
#                    put in the copy and started without the launcher, which wants its 65 GB of texture packs first
#   -Vodka <folder>  VODKA (default Documents\JuegoVice\vodka)      -Game <exe>  the game
#   -Continue        goes on with the run in build\autotest instead of starting a new one
#   -Only            keys starting with this; several split by commas    -Saves  also what stays in the save
#   -Prepare         makes the copies and stops there
param(
    [string]$Zip,
    [string]$Lmb = "",
    [string]$Native = "",
    [string]$Vodka = (Join-Path $env:USERPROFILE "Documents\JuegoVice\vodka"),
    [string]$Game = (Join-Path $env:USERPROFILE "Documents\JuegoVice\gta\game_scarlett_master.exe"),
    [string]$HostData = (Join-Path $env:APPDATA "app.skuza.vodka"),
    [string]$Only = "",
    [int]$Minutes = 120,
    [switch]$Saves,
    [switch]$NoMenuCost,
    [switch]$MenuCostLong,  # many short rounds of the menu still, moving, and moving with half the drawing: about 5 minutes
    [switch]$Continue,
    [switch]$Prepare
)

$ErrorActionPreference = "Stop"
$Root = Split-Path (Split-Path $PSScriptRoot)
$Work = Join-Path $Root "build\autotest"
$Copy = Join-Path $Work $(if ($Lmb) { "lmb" } else { "vodka" })
$Data = if ($Lmb) { Join-Path $Copy "data" } else { Join-Path $Work "data" }
$Run = Join-Path $Work "run"
$ViceX = Join-Path $Copy "mods\vicex"
$Log = Join-Path $ViceX "autotest.log"

$QuietSeconds = 240      # no new line in the log for this long: the game is stuck
$LoadSeconds = 420       # and this long for the first one, while the game loads
$MostWithoutProgress = 3 # starts in a row with no option finished

function Get-Running { @(Get-Process -Name "vodka", "larp", "larp-znver5", "darner", "game_scarlett_master" -ErrorAction SilentlyContinue) }
# The game may be writing it at that very moment: read beside it, and tried again when Windows says no.
function Get-LogText {
    if (-not (Test-Path $Log)) { return "" }
    for ($i = 0; ; $i++) {
        try {
            $file = New-Object IO.FileStream($Log, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]"ReadWrite, Delete")
            try { return (New-Object IO.StreamReader($file)).ReadToEnd() } finally { $file.Dispose() }
        } catch [IO.IOException] {
            if ($i -ge 20) { throw }
            Start-Sleep -Milliseconds 100
        }
    }
}
function Get-Ended { ([regex]::Matches((Get-LogText), "\tend\t")).Count }

# robocopy says how it went with a number: 8 and more is an error.
function Copy-Folder([string]$from, [string]$to, [string[]]$more) {
    $null = & robocopy $from $to /MIR /NFL /NDL /NJH /NJS /NP /R:1 /W:1 @more
    if ($LASTEXITCODE -ge 8) { throw "Couldn't copy $from (robocopy $LASTEXITCODE)" }
}

# The game's process. LarpMoreBetter's launcher sets everything up and starts it: only the one from the copy counts.
function Start-Game([string]$keep) {
    if (-not $Lmb) {
        $arguments = "run `"$Game`" --console series-x --execute -- -skipToIIS"
        return Start-Process (Join-Path $Copy "vodka.exe") -ArgumentList $arguments -WorkingDirectory $Copy -PassThru `
            -RedirectStandardOutput (Join-Path $keep "host.out") -RedirectStandardError (Join-Path $keep "host.err")
    }
    if (Test-Path (Join-Path $Copy "larp-manifest.json")) {
        return Start-Process (Join-Path $Copy "larp.exe") -WorkingDirectory $Copy -PassThru `
            -RedirectStandardOutput (Join-Path $keep "host.out") -RedirectStandardError (Join-Path $keep "host.err")
    }
    $script:launcher = Start-Process (Join-Path $Copy "larp-launcher.exe") -ArgumentList "--play" -WorkingDirectory $Copy -PassThru
    foreach ($i in 1..90) {
        $found = Get-Process -Name "larp", "larp-znver5" -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -like "$Copy\*" } | Select-Object -First 1
        if ($found) { $null = $found.Handle; return $found }
        Start-Sleep -Seconds 1
    }
    if (-not $launcher.HasExited) { [void]$launcher.CloseMainWindow() }
    throw "LarpMoreBetter's launcher didn't start the game: see $Copy\logs"
}

# The game waits on its first screen for a button (Shift in LarpMoreBetter, Enter in others), and then
# in its opening shot of you until you move (W): only while the window in front is the one this script opened.
Add-Type -Namespace AutoTest -Name Keys -MemberDefinition @"
[DllImport("user32.dll")] static extern System.IntPtr GetForegroundWindow();
[DllImport("user32.dll")] static extern bool SetForegroundWindow(System.IntPtr window);
[DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(System.IntPtr window, out uint process);
[DllImport("user32.dll")] static extern void keybd_event(byte key, byte scan, uint flags, System.UIntPtr extra);
struct LastInput { public uint Size, Time; }
[DllImport("user32.dll")] static extern bool GetLastInputInfo(ref LastInput input);
// Somebody at the PC keeps their window: the game only comes to the front after 30 s with no key or mouse.
static bool Away() {
    LastInput input = new LastInput(); input.Size = 8;
    return GetLastInputInfo(ref input) && unchecked((uint)System.Environment.TickCount - input.Time) > 30000;
}
static bool InFront(uint wanted) { uint process; GetWindowThreadProcessId(GetForegroundWindow(), out process); return process == wanted; }
static void Press(byte key, byte scan) {
    keybd_event(key, scan, 0, System.UIntPtr.Zero);
    System.Threading.Thread.Sleep(150);
    keybd_event(key, scan, 2, System.UIntPtr.Zero);
    System.Threading.Thread.Sleep(150);
}
public static bool Front(uint process, System.IntPtr window) {
    if (!InFront(process)) { if (!Away()) return false; SetForegroundWindow(window); System.Threading.Thread.Sleep(300); }
    return InFront(process);
}
public static bool Go(uint process, System.IntPtr window, bool loaded) {
    if (!Front(process, window)) return false;
    if (loaded) { Press(0x57, 0x11); return true; }
    Press(0xA0, 0x2A);
    if (InFront(process)) Press(0x0D, 0x1C);
    return true;
}
"@
function Get-ViceXLog {
    try { return [string](Get-Content -LiteralPath (Join-Path $ViceX "vicex.log") -Raw -ErrorAction Stop) } catch { return "" }
}

function Close-Game($process) {
    if ($process.HasExited) { return }
    [void]$process.CloseMainWindow()
    if (-not $process.WaitForExit(8000)) { $process.Kill(); [void]$process.WaitForExit(8000) }
}

if (Get-Running) { throw "A game is open: close it first. Nothing was started." }
if ($Lmb) {
    if (-not (Test-Path (Join-Path $Lmb "larp-launcher.exe"))) { throw "LarpMoreBetter isn't in $Lmb" }
} elseif (-not (Test-Path (Join-Path $Vodka "vodka.exe"))) { throw "VODKA isn't in $Vodka" }
if (-not (Test-Path $Game)) { throw "The game isn't at $Game" }

if (-not $Continue) {
    if (-not $Zip -or -not (Test-Path $Zip)) { throw "Give -Zip, the ViceX zip to try" }
    # /MIR empties what the copies had from the last run; they're this script's own folders.
    if ($Lmb) {
        Copy-Folder $Lmb $Copy @("/XD", "mods", "logs", "settings-backup", "ViceX-backup", "save-backups")
        # Its launcher looks for the game near its own folder: the copy is told where it is.
        $toml = Join-Path $Copy "lmb.toml"
        $folder = (Split-Path $Game) -replace '\\', '/'
        $text = [IO.File]::ReadAllText($toml)
        if ($text -notmatch '(?m)^game_dir') { $text = $text -replace '(?m)^\[meta\]\r?$', "[meta]`ngame_dir = `"$folder`"" }
        [IO.File]::WriteAllText($toml, $text)
        if ($Native) {
            if (-not (Test-Path (Join-Path $Native "larp-manifest.json"))) { throw "There's no converted game in $Native" }
            Get-ChildItem -LiteralPath $Native -File | Copy-Item -Destination $Copy -Force
        }
    } else {
        Copy-Folder $Vodka $Copy @("/XD", "mods", "logs", "mfg", "ViceX-backup", "Kerosene-backup", "/XF", "xinput1_4.dll", "RTX*")
        Copy-Folder (Join-Path $HostData "data") $Data @("/XD", "saves-backup*")
    }
    if (Test-Path $Run) { Remove-Item -LiteralPath $Run -Recurse }
    $unpacked = Join-Path $Work "zip"
    if (Test-Path $unpacked) { Remove-Item -LiteralPath $unpacked -Recurse }
    Expand-Archive -LiteralPath $Zip -DestinationPath $unpacked
    # robocopy leaves alone what /XD names: the mods folder of the last run, its log included, goes here.
    $old = Join-Path $Copy "mods"
    if (Test-Path $old) { Remove-Item -LiteralPath $old -Recurse }
    New-Item -ItemType Directory -Force -Path (Join-Path $Copy "mods") | Out-Null
    Copy-Item -Path (Join-Path $unpacked "mods\*") -Destination (Join-Path $Copy "mods") -Recurse -Force
    Remove-Item -LiteralPath $unpacked -Recurse
    $orders = @("# Written by tools/dev/autotest.ps1")
    foreach ($head in ($Only -split ",")) { if ($head.Trim()) { $orders += "only = $($head.Trim())" } }
    if ($Saves) { $orders += "saves = yes" }
    if ($NoMenuCost) { $orders += "menu = no" }
    if ($MenuCostLong) { $orders += "menu = long" }
    [IO.File]::WriteAllText((Join-Path $ViceX "autotest.txt"), ($orders -join "`n") + "`n")
}
New-Item -ItemType Directory -Force -Path $Run | Out-Null
if (-not (Test-Path (Join-Path $ViceX "autotest.txt"))) { throw "There's no run to go on with in $Work" }
"Ready in $Work"
if ($Prepare) { return }

# The copy of the data folder, whatever else is set in this console.
Get-ChildItem Env: | Where-Object Name -match '^(VIMP_|LARP_|DARNER_)' | ForEach-Object { Remove-Item "Env:$($_.Name)" }
# The copies of the saves too: a run makes dozens, and ViceX keeps only the newest.
$env:VICEX_INSTALLER_HOME = Join-Path $Work "vicex-home"
if (-not $Lmb) {
    $env:LARP_DATA_DIR = $Data
    $env:LARP_CACHE_DIR = Join-Path $HostData "cache"
    $env:LARP_DLSS_PATH = Join-Path $Copy "dlss"
    $env:LARP_STREAMLINE_DIR = Join-Path $Copy "streamline"
}
if ($Lmb -and (Test-Path (Join-Path $Copy "larp-manifest.json"))) {
    # What its launcher sets for the converted game (launch.rs), with the textures read as they are.
    $env:LARP_DATA_DIR = $Data
    $env:LARP_GAME_DIR = Split-Path $Game
    $env:LARP_CONFIG = Join-Path $Copy "lmb.toml"
    $env:LARP_CACHE_DIR = Join-Path $Copy "cache"
    $env:LARP_PREWARM_TIER = "smart"
    $env:LARP_SHADER_PACK_ONLY = "0"
}
$env:NO_COLOR = "1"

$until = (Get-Date).AddMinutes($Minutes)
$stuck = 0
$start = @(Get-ChildItem $Run -Directory -Filter "start-*").Count
while ((Get-Date) -lt $until) {
    $start++
    $keep = New-Item -ItemType Directory -Force -Path (Join-Path $Run ("start-{0:d3}" -f $start))
    # What an early end leaves would hide options as unsafe: here each one is to be tried.
    foreach ($name in "running", "session.txt", "vicex.log") {
        $file = Join-Path $ViceX $name
        if (Test-Path $file) { Remove-Item -LiteralPath $file }
    }
    $before = Get-Ended
    $size = (Get-LogText).Length
    $process = Start-Game $keep
    "{0:HH:mm:ss}  start {1}: process {2}, {3} options done" -f (Get-Date), $start, $process.Id, $before
    $newAt = Get-Date
    $tried = $false
    $inPlay = $false
    $pressedAt = Get-Date
    $why = "the game ended"
    while (-not $process.HasExited) {
        Start-Sleep -Seconds 2
        if (-not $tried) {
            $said = Get-ViceXLog
            $inPlay = $said -match "In play:"
            if ($said -match "Found the game's window" -and ((Get-Date) - $pressedAt).TotalSeconds -ge 6) {
                $process.Refresh()
                [void][AutoTest.Keys]::Go([uint32]$process.Id, $process.MainWindowHandle, $inPlay)
                $pressedAt = Get-Date
            }
        } elseif (((Get-Date) - $pressedAt).TotalSeconds -ge 6) {
            # Behind another window the game slows itself down (30 FPS in LarpMoreBetter): no figure of it counts there.
            $process.Refresh()
            [void][AutoTest.Keys]::Front([uint32]$process.Id, $process.MainWindowHandle)
            $pressedAt = Get-Date
        }
        $text = Get-LogText
        if ($text.Length -ne $size) {
            $new = $text.Substring([Math]::Min($size, $text.Length))
            $size = $text.Length
            $newAt = Get-Date
            if ($new -match "\t(try|menu)\t") { $tried = $true }
            if ($new -match "\tfrozen") { $why = "the game stopped"; break }
            if ($new -match "\tdone") { $why = "done"; break }
        }
        $most = if ($tried) { $QuietSeconds } else { $LoadSeconds }
        if (((Get-Date) - $newAt).TotalSeconds -gt $most) { $why = "nothing new for $most s"; break }
        if ((Get-Date) -ge $until) { $why = "out of time"; break }
    }
    if ($why -eq "out of time" -and (Get-LogText) -match "\ttry\t[^\n]*\n$") {
        # The option being tried isn't to blame for this end.
        [IO.File]::AppendAllText($Log, "$([DateTimeOffset]::UtcNow.ToUnixTimeSeconds())`tstopped`n")
    }
    Close-Game $process
    foreach ($name in "vicex.log", "session.txt") {
        $file = Join-Path $ViceX $name
        if (Test-Path $file) { Copy-Item -LiteralPath $file -Destination $keep }
    }
    if ($Lmb) {
        if (Test-Path (Join-Path $Copy "larp-startup.log")) { Copy-Item -LiteralPath (Join-Path $Copy "larp-startup.log") -Destination $keep }
        Get-ChildItem (Join-Path $Copy "logs") -Filter "play.log*" -ErrorAction SilentlyContinue |
            Where-Object { $_.Extension -ne ".prev" } | Copy-Item -Destination $keep
        if ($launcher -and -not $launcher.HasExited) {
            [void]$launcher.CloseMainWindow()
            if (-not $launcher.WaitForExit(5000)) { $launcher.Kill() }
        }
    }
    if (Test-Path $Log) { Copy-Item -LiteralPath $Log -Destination $Run -Force }
    "{0:HH:mm:ss}  {1}; {2} options done" -f (Get-Date), $why, (Get-Ended)
    if ($why -in "done", "out of time") { break }
    if ((Get-Ended) -gt $before) { $stuck = 0 } else { $stuck++ }
    if ($stuck -ge $MostWithoutProgress) { "Stopped: $stuck starts in a row without finishing one option. Look at $keep"; break }
    Start-Sleep -Seconds 5
}
$crashes = Get-ChildItem $Data -Recurse -Filter "crashes.log" -ErrorAction SilentlyContinue | Select-Object -First 1
if ($crashes) { Copy-Item -LiteralPath $crashes.FullName -Destination $Run -Force }
if (Test-Path (Join-Path $Run "autotest.log")) {
    & node (Join-Path $Root "tools\autotest-report.mjs") (Join-Path $Run "autotest.log") (Join-Path $Run "report.md")
}
