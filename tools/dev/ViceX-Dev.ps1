# ViceX Dev: choose which ViceX build an edition loads, to try new and old ones.
#
# Each build lives in its own folder of the version store (by default
# %USERPROFILE%\vicex-<edition>-versions\<name>\): the mod as it goes in a
# mods folder (vicex.dll and vicex\...), plus about.txt, one line saying what
# it is. Loading one copies its files over the edition's install, checked
# against its SHA256SUMS.txt first; settings.ini, vicex.log and anything else
# of yours stays. Developer mode is vicex\vicex.dev: with it, a game started
# afterwards reloads ViceX by itself whenever another build is loaded, without
# a restart (the loader watches vicex_core.dll).
#
#   ViceX-Dev.ps1                      the window
#   ViceX-Dev.ps1 -List                the builds, the loaded one marked *
#   ViceX-Dev.ps1 -Use <name>          loads a build
#   ViceX-Dev.ps1 -Add <zip> -Name <name> -About <text>   adds a payload zip
#   ViceX-Dev.ps1 -Inject              loads the installed ViceX into the running game
#
# The edition's install is %USERPROFILE%\vicex-<edition>, a developer's copy outside the game's folders, which
# reaches the game by injecting: vicex-inject.exe (beside this script; built by build\build-dev-tools.bat
# from tools\dev\vicex-inject.cpp and tools\dev\GameProcess.cpp). Loading a build while the game runs
# without ViceX in it injects it too. Players install with installer\install.bat instead.
#   -Edition vodka|larp|darner         which edition (vodka by default)
param(
    [string]$Edition = "vodka",
    [switch]$List,
    [string]$Use,
    [string]$Add,
    [string]$Name,
    [string]$About,
    [switch]$Inject
)

$ErrorActionPreference = "Stop"
$Install = Join-Path $env:USERPROFILE "vicex-$Edition"
$Store = Join-Path $env:USERPROFILE "vicex-$Edition-versions"
$Data = Join-Path $Install "vicex"
$DevMarker = Join-Path $Data "vicex.dev"
$LoadedFile = Join-Path $Data "dev-version.txt"
$Log = Join-Path $Data "vicex.log"
$Injector = Join-Path $PSScriptRoot "vicex-inject.exe"

# Loads the installed ViceX into the running game. Returns the exit code and
# what happened, in words for the window.
function Invoke-Inject([int]$waitSeconds = 0) {
    if (-not (Test-Path $Injector)) { return @(9, "Falta vicex-inject.exe al lado de ViceX-Dev.ps1.") }
    $null = & $Injector $Edition --wait $waitSeconds
    $code = $LASTEXITCODE
    $text = switch ($code) {
        0 { "Inyectada: ViceX está en el juego. Ábrelo con F4." }
        3 { "ViceX ya estaba en el juego. Para cambiar de versión sin modo developer, cierra el juego y ábrelo." }
        4 { "No hay juego abierto (o aún no ha cargado). Abre $Edition y vuelve a pulsar Inyectar." }
        5 { "ViceX para $Edition no está instalado ($Install)." }
        6 { "Windows no dejó inyectar: ¿el juego se abrió como administrador?" }
        7 { "La inyección falló: mira vicex\vicex.log." }
        default { "vicex-inject terminó con el código $code." }
    }
    return @($code, $text)
}

function Get-Builds {
    if (-not (Test-Path $Store)) { return @() }
    Get-ChildItem -Path $Store -Directory | Where-Object { Test-Path (Join-Path $_.FullName "vicex\vicex_core.dll") } |
        Sort-Object Name | ForEach-Object {
            $aboutFile = Join-Path $_.FullName "about.txt"
            $text = if (Test-Path $aboutFile) { (Get-Content -Raw -Encoding UTF8 $aboutFile).Trim() } else { "" }
            [pscustomobject]@{ Name = $_.Name; About = $text; Path = $_.FullName }
        }
}

function Get-Loaded {
    if (Test-Path $LoadedFile) { return (Get-Content -Raw -Encoding UTF8 $LoadedFile).Trim() }
    return ""
}

# The files a build holds, relative to its folder (about.txt isn't one).
function Get-BuildFiles([string]$path) {
    Get-ChildItem -Path $path -Recurse -File | Where-Object { $_.Name -ne "about.txt" } |
        ForEach-Object { $_.FullName.Substring($path.Length + 1) }
}

# Every file SHA256SUMS.txt names has that hash: a build half-copied or changed isn't loaded.
function Test-Build([string]$path) {
    $sums = Join-Path $path "vicex\SHA256SUMS.txt"
    if (-not (Test-Path $sums)) { return "it has no vicex\SHA256SUMS.txt" }
    foreach ($line in Get-Content -Encoding UTF8 $sums) {
        if ($line -notmatch '^([0-9a-fA-F]{64})\s+\*?(.+)$') { continue }
        $file = Join-Path $path $Matches[2].Trim()
        if (-not (Test-Path $file)) { return "$($Matches[2].Trim()) is missing" }
        if ((Get-FileHash -Algorithm SHA256 $file).Hash -ne $Matches[1].ToUpper()) { return "$($Matches[2].Trim()) doesn't match its SHA-256" }
    }
    return ""
}

# Whether the game running now watches vicex_core.dll: its last loader start in vicex.log said vicex.dev.
function Test-LiveReload {
    if (-not (Get-Process -Name "vodka", "larp", "darner", "game_scarlett_master" -ErrorAction SilentlyContinue)) { return $false }
    if (-not (Test-Path $Log)) { return $false }
    $lines = Get-Content -Encoding UTF8 -Tail 4000 $Log
    $start = -1
    for ($i = $lines.Count - 1; $i -ge 0; $i--) { if ($lines[$i] -match 'loader: ViceX .* loader in ') { $start = $i; break } }
    if ($start -lt 0) { return $false }
    for ($i = $start; $i -lt $lines.Count; $i++) { if ($lines[$i] -match 'vicex\.dev: watching') { return $true } }
    return $false
}

function Set-DevMode([bool]$on) {
    if ($on) { if (-not (Test-Path $DevMarker)) { New-Item -ItemType File -Path $DevMarker | Out-Null } }
    elseif (Test-Path $DevMarker) { Remove-Item -LiteralPath $DevMarker }
}

# Loads a build: checked, copied over the install, and noted. Returns what happened, for the window.
function Use-Build([string]$name) {
    $build = Get-Builds | Where-Object { $_.Name -eq $name }
    if (-not $build) { throw "There's no build '$name' in $Store" }
    if (-not (Test-Path $Install)) { throw "ViceX for $Edition isn't installed ($Install)" }
    $why = Test-Build $build.Path
    if ($why) { throw "Build '$name' wasn't loaded: $why" }
    $live = Test-LiveReload
    $loaderKept = $false
    $files = @(Get-BuildFiles $build.Path)
    # The core last: a game that watches it reloads once everything else is in place.
    $core = "vicex\vicex_core.dll"
    foreach ($file in @($files | Where-Object { $_ -ne $core }) + @($core)) {
        $target = Join-Path $Install $file
        New-Item -ItemType Directory -Force -Path (Split-Path $target) | Out-Null
        try {
            Copy-Item -LiteralPath (Join-Path $build.Path $file) -Destination $target -Force
        } catch [System.IO.IOException] {
            # The loader is in use while the game runs. It's the same code in
            # every build (the version in it aside), so the one in place stays.
            if ($file -ne "vicex.dll") { throw }
            $loaderKept = $true
        }
    }
    # The record the old ViceX launcher (2.x, no longer built) keeps beside the install, when there is one, so
    # a copy of it still in use loads this build instead of putting its own back.
    $manifestPath = Join-Path $Install "vicex-install.json"
    $buildJson = Join-Path $build.Path "vicex\build.json"
    if ((Test-Path $manifestPath) -and (Test-Path $buildJson)) {
        $manifest = Get-Content -Raw -Encoding UTF8 $manifestPath | ConvertFrom-Json
        $version = (Get-Content -Raw -Encoding UTF8 $buildJson | ConvertFrom-Json).version
        $manifest.version = $version
        $manifest.tag = "v$version"
        $manifest.files = @($files | ForEach-Object { $_ -replace '\\', '/' })
        [IO.File]::WriteAllText($manifestPath, ($manifest | ConvertTo-Json -Compress -Depth 4), (New-Object Text.UTF8Encoding $false))
    }
    [IO.File]::WriteAllText($LoadedFile, $name, (New-Object Text.UTF8Encoding $false))
    if ($loaderKept) { $name = "$name (el loader, igual en todas, sigue el que había: está en uso)" }
    if ($live) { return "Cargada '$name'. El juego la recarga solo en unos segundos (modo developer)." }
    if (Get-Process -Name "vodka", "larp", "darner" -ErrorAction SilentlyContinue) {
        $code, $text = Invoke-Inject
        if ($code -eq 0) { return "Cargada '$name' e inyectada en el juego. Ábrela con F4." }
        if ($code -eq 3) { return "Cargada '$name'. El juego ya tenía ViceX sin modo developer: ciérralo y ábrelo para usarla." }
        return "Cargada '$name'. $text"
    }
    return "Cargada '$name'. Se usará la próxima vez que abras el juego."
}

function Add-Build([string]$zip, [string]$name, [string]$about) {
    if (-not $name) { throw "-Add needs -Name" }
    $target = Join-Path $Store $name
    if (Test-Path $target) { throw "There's already a build '$name'" }
    New-Item -ItemType Directory -Force -Path $target | Out-Null
    Expand-Archive -LiteralPath $zip -DestinationPath $target
    $why = Test-Build $target
    if ($why) { Remove-Item -LiteralPath $target -Recurse; throw "Not added: $why" }
    [IO.File]::WriteAllText((Join-Path $target "about.txt"), $about, (New-Object Text.UTF8Encoding $false))
    "Added '$name'"
}

if ($Add) { Add-Build $Add $Name $About; return }
if ($List) {
    $loaded = Get-Loaded
    foreach ($b in Get-Builds) { "{0} {1}  {2}" -f ($(if ($b.Name -eq $loaded) { "*" } else { " " })), $b.Name, $b.About }
    "developer mode: " + $(if (Test-Path $DevMarker) { "on" } else { "off" })
    return
}
if ($Use) { Use-Build $Use; return }
if ($Inject) { $code, $text = Invoke-Inject 120; $text; exit $code }

# ---------- The window ----------
Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
[System.Windows.Forms.Application]::EnableVisualStyles()

$form = New-Object System.Windows.Forms.Form
$form.Text = "ViceX Dev ($Edition)"
$form.Size = New-Object System.Drawing.Size(620, 440)
$form.StartPosition = "CenterScreen"
$form.Font = New-Object System.Drawing.Font("Segoe UI", 10)

$title = New-Object System.Windows.Forms.Label
$title.Text = "Elige la versión de ViceX que carga $Edition"
$title.Location = New-Object System.Drawing.Point(16, 12)
$title.AutoSize = $true
$form.Controls.Add($title)

$listView = New-Object System.Windows.Forms.ListView
$listView.View = "Details"
$listView.FullRowSelect = $true
$listView.MultiSelect = $false
$listView.HideSelection = $false
$listView.Location = New-Object System.Drawing.Point(16, 40)
$listView.Size = New-Object System.Drawing.Size(572, 210)
[void]$listView.Columns.Add("", 28)
[void]$listView.Columns.Add("Versión", 170)
[void]$listView.Columns.Add("Qué es", 370)
$form.Controls.Add($listView)

$dev = New-Object System.Windows.Forms.CheckBox
$dev.Text = "Modo developer: el juego recarga ViceX solo al cambiar de versión"
$dev.Location = New-Object System.Drawing.Point(16, 260)
$dev.AutoSize = $true
$dev.Checked = Test-Path $DevMarker
$form.Controls.Add($dev)

$status = New-Object System.Windows.Forms.Label
$status.Location = New-Object System.Drawing.Point(16, 292)
$status.Size = New-Object System.Drawing.Size(572, 48)
$form.Controls.Add($status)

$load = New-Object System.Windows.Forms.Button
$load.Text = "Cargar esta versión"
$load.Location = New-Object System.Drawing.Point(16, 345)
$load.Size = New-Object System.Drawing.Size(180, 34)
$form.Controls.Add($load)

$open = New-Object System.Windows.Forms.Button
$open.Text = "Abrir carpeta de versiones"
$open.Location = New-Object System.Drawing.Point(206, 345)
$open.Size = New-Object System.Drawing.Size(200, 34)
$form.Controls.Add($open)

$injectButton = New-Object System.Windows.Forms.Button
$injectButton.Text = "Inyectar en el juego"
$injectButton.Location = New-Object System.Drawing.Point(416, 345)
$injectButton.Size = New-Object System.Drawing.Size(172, 34)
$form.Controls.Add($injectButton)

function Show-Builds {
    $listView.Items.Clear()
    $loaded = Get-Loaded
    foreach ($b in Get-Builds) {
        $item = New-Object System.Windows.Forms.ListViewItem($(if ($b.Name -eq $loaded) { [string][char]0x25CF } else { "" }))
        [void]$item.SubItems.Add($b.Name)
        [void]$item.SubItems.Add($b.About)
        $item.Tag = $b.Name
        [void]$listView.Items.Add($item)
        if ($b.Name -eq $loaded) { $item.Selected = $true }
    }
    $live = if (Test-LiveReload) { "El juego abierto recarga ViceX al cambiar de versión." }
            elseif (Get-Process -Name "vodka", "larp", "darner" -ErrorAction SilentlyContinue) { "El juego está abierto. Si ViceX no está dentro, pulsa Inyectar." }
            else { "El juego no está abierto." }
    $status.Text = "Cargada: " + $(if ($loaded) { $loaded } else { "(sin nombre)" }) + "`n" + $live
}

$dev.Add_CheckedChanged({
    Set-DevMode $dev.Checked
    $status.Text = if ($dev.Checked) { "Modo developer activado: vale para el juego que abras a partir de ahora." }
                   else { "Modo developer desactivado." }
})
$load.Add_Click({
    if ($listView.SelectedItems.Count -eq 0) { $status.Text = "Elige una versión de la lista."; return }
    try {
        $status.Text = Use-Build ([string]$listView.SelectedItems[0].Tag)
        $message = $status.Text
        Show-Builds
        $status.Text = $message
    } catch {
        $status.Text = $_.Exception.Message
    }
})
$injectButton.Add_Click({
    $status.Text = "Inyectando..."
    $form.Refresh()
    $code, $text = Invoke-Inject
    $status.Text = $text
})
$open.Add_Click({
    New-Item -ItemType Directory -Force -Path $Store | Out-Null
    Start-Process explorer.exe $Store
})

Show-Builds
[void]$form.ShowDialog()
