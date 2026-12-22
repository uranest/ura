# Install or remove Ura on Windows.
# Default: download the release binary, put it on the user PATH, install editor support.
#   irm https://uranest.github.io/website/install.ps1 | iex
# Source: powershell -File install.ps1 -Source
# LLVM:   powershell -File install.ps1 -Source -Llvm 18
# Remove: powershell -File install.ps1 -Uninstall
param(
  [switch]$Uninstall,
  [switch]$Source,
  [switch]$NoEditors,
  [string]$Llvm = ""
)

$ErrorActionPreference = "Stop"
$Repo = "https://github.com/uranest/ura.git"
$Site = if ($env:URA_SITE) { $env:URA_SITE } else { "https://uranest.github.io/website" }
$Prefix = if ($env:URA_PREFIX) { $env:URA_PREFIX } else { Join-Path $HOME ".local" }
$Src = if ($env:URA_SRC) { $env:URA_SRC } else { Join-Path $HOME ".ura\src" }
$EditorsHome = if ($env:URA_EDITORS) { $env:URA_EDITORS } else { Join-Path $HOME ".ura\editors" }
$BinDir = Join-Path $Prefix "bin"
$Bin = Join-Path $BinDir "ura.exe"
$Asset = "ura-windows-x86_64.exe"
$Url = if ($env:URA_RELEASE_URL) { $env:URA_RELEASE_URL } else { "https://github.com/uranest/ura/releases/latest/download/$Asset" }
$Tmp = Join-Path $env:TEMP "ura-release-bin.exe"
$Mark = "# ura editors"
$Share = Join-Path $HOME ".local\share\ura"
$Lsp = Join-Path $Share "lsp"

function Add-UraPath {
  $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
  if (-not $userPath) { $userPath = "" }
  $parts = $userPath -split ";" | Where-Object { $_ -ne "" }
  if ($parts -notcontains $BinDir) {
    $next = if ($userPath) { "$BinDir;$userPath" } else { $BinDir }
    [Environment]::SetEnvironmentVariable("Path", $next, "User")
    Write-Host "added $BinDir to the user PATH"
  }
  if (($env:Path -split ";") -notcontains $BinDir) {
    $env:Path = "$BinDir;$env:Path"
  }
}

function Remove-UraPath {
  $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
  if (-not $userPath) { return }
  $next = ($userPath -split ";" | Where-Object { $_ -ne "" -and $_ -ne $BinDir }) -join ";"
  [Environment]::SetEnvironmentVariable("Path", $next, "User")
  Write-Host "removed $BinDir from the user PATH"
}

function Find-LocalRepo {
  $here = $PSScriptRoot
  if ((Test-Path (Join-Path $here "Makefile")) -and (Test-Path (Join-Path $here "config\install.sh"))) {
    return $here
  }
  return $null
}

function Ensure-Src {
  $local = Find-LocalRepo
  if ($local) {
    $script:Src = $local
    return
  }
  if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    throw "git is required to fetch Ura editor files"
  }
  if (Test-Path (Join-Path $Src ".git")) {
    git -C $Src fetch --depth 1 origin main
    git -C $Src checkout -q FETCH_HEAD
  } else {
    New-Item -ItemType Directory -Force -Path (Split-Path $Src) | Out-Null
    git clone --depth 1 -b main $Repo $Src
  }
}

function Find-Vsix {
  $roots = @(
    (Join-Path $Src "editors\vscode"),
    (Join-Path $EditorsHome "editors\vscode"),
    (Join-Path $Src "projects\apps\ura-extension")
  )
  foreach ($root in $roots) {
    if (-not (Test-Path $root)) { continue }
    $hit = Get-ChildItem $root -Filter "*.vsix" -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($hit) { return $hit.FullName }
  }
  $destDir = Join-Path $EditorsHome "editors\vscode"
  $dest = Join-Path $destDir "ura-lang-0.5.0.vsix"
  try {
    New-Item -ItemType Directory -Force -Path $destDir | Out-Null
    Invoke-WebRequest -Uri "$Site/editors/vscode/ura-lang-0.5.0.vsix" -OutFile $dest -UseBasicParsing
    if (Test-Path $dest) { return $dest }
  } catch {
    return $null
  }
  return $null
}

function Fetch-SiteFile($Rel, $DestRoot) {
  $dest = Join-Path $DestRoot ($Rel -replace "/", "\")
  New-Item -ItemType Directory -Force -Path (Split-Path $dest) | Out-Null
  Invoke-WebRequest -Uri "$Site/$Rel" -OutFile $dest -UseBasicParsing
}

function Fetch-Editors {
  Write-Host "fetching editor files from $Site"
  foreach ($rel in @(
    "config/editors.sh",
    "editors/README.md",
    "editors/lsp/ura-lsp",
    "editors/vim/syntax/ura.vim",
    "editors/vim/ftdetect/ura.vim",
    "editors/vim/ftplugin/ura.vim",
    "editors/nvim/ftdetect/ura.lua",
    "editors/nvim/ftplugin/ura.lua",
    "editors/emacs/ura-mode.el",
    "editors/vscode/ura-lang-0.5.0.vsix"
  )) {
    Fetch-SiteFile $rel $EditorsHome
  }
}

function Have-Editors($Root) {
  return (Test-Path (Join-Path $Root "editors\vim\syntax\ura.vim"))
}

function Copy-Tree($From, $To) {
  New-Item -ItemType Directory -Force -Path $To | Out-Null
  Copy-Item -Path (Join-Path $From "*") -Destination $To -Recurse -Force
}

function Install-Editors {
  if ($NoEditors) { return }
  $local = Find-LocalRepo
  if ($local -and (Have-Editors $local)) {
    $script:Src = $local
  } else {
    try { Ensure-Src } catch { }
    if (-not (Have-Editors $Src)) {
      Fetch-Editors
      $script:Src = $EditorsHome
    }
  }
  $vsix = Find-Vsix
  if ($vsix) {
    if (Test-Path $Lsp) { Remove-Item $Lsp -Recurse -Force }
    New-Item -ItemType Directory -Force -Path $Lsp, $BinDir | Out-Null
    $zip = Join-Path $env:TEMP "ura-lang.zip"
    Copy-Item $vsix $zip -Force
    Expand-Archive -Path $zip -DestinationPath $Lsp -Force
    Remove-Item $zip -Force
    $wrapper = Join-Path $BinDir "ura-lsp.cmd"
    @"
@echo off
set ROOT=%USERPROFILE%\.local\share\ura\lsp
set NODE_PATH=%ROOT%\extension\node_modules
node "%ROOT%\extension\out\server\src\server.js" --stdio
"@ | Set-Content -Path $wrapper -Encoding ASCII
    Write-Host "installed $wrapper"
    $shareVsix = Join-Path $Share (Split-Path $vsix -Leaf)
    Copy-Item $vsix $shareVsix -Force
    $found = $false
    $seen = @{}
    foreach ($cli in @(
      (Get-Command code -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source),
      (Get-Command cursor -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source),
      (Join-Path $env:LOCALAPPDATA "Programs\Microsoft VS Code\bin\code.cmd"),
      (Join-Path $env:LOCALAPPDATA "Programs\cursor\resources\app\bin\cursor.cmd"),
      (Join-Path ${env:ProgramFiles} "Microsoft VS Code\bin\code.cmd"),
      (Join-Path $HOME "scoop\apps\vscode\current\bin\code.cmd"),
      (Join-Path $HOME "scoop\apps\cursor\current\cursor.cmd")
    )) {
      if (-not $cli -or -not (Test-Path $cli) -or $seen.ContainsKey($cli)) { continue }
      $seen[$cli] = $true
      $found = $true
      & $cli --install-extension $shareVsix --force | Out-Null
      Write-Host "installed VS Code extension with $cli"
    }
    if (-not $found) {
      Write-Host "editors: VS Code / Cursor CLI not found; VSIX is $shareVsix"
    }
  }
  $vim = Join-Path $HOME ".vim"
  if ((Get-Command vim -ErrorAction SilentlyContinue) -or (Get-Command vim.bat -ErrorAction SilentlyContinue) -or (Test-Path $vim)) {
    Copy-Tree (Join-Path $Src "editors\vim") $vim
    Write-Host "installed Vim support in $vim"
  }
  $nvim = Join-Path $env:LOCALAPPDATA "nvim"
  if (-not $nvim) { $nvim = Join-Path $HOME "AppData\Local\nvim" }
  if ((Get-Command nvim -ErrorAction SilentlyContinue) -or (Test-Path $nvim) -or (Test-Path (Join-Path $HOME "scoop\apps\neovim\current\bin\nvim.exe"))) {
    Copy-Tree (Join-Path $Src "editors\nvim") $nvim
    Write-Host "installed Neovim support in $nvim"
  }
  $emacsDir = Join-Path $HOME ".emacs.d\ura"
  New-Item -ItemType Directory -Force -Path $emacsDir | Out-Null
  Copy-Item (Join-Path $Src "editors\emacs\ura-mode.el") (Join-Path $emacsDir "ura-mode.el") -Force
  $init = Join-Path $HOME ".emacs.d\init.el"
  New-Item -ItemType Directory -Force -Path (Split-Path $init) | Out-Null
  $already = (Test-Path $init) -and (Select-String -Path $init -Pattern $Mark -Quiet)
  if (-not $already) {
    Add-Content $init "`r`n$Mark`r`n(add-to-list 'load-path `"$emacsDir`")`r`n(require 'ura-mode)`r`n"
  }
  Write-Host "installed Emacs support in $emacsDir"
  Write-Host "editors: VS Code, Cursor, Vim, Neovim, Emacs"
}

function Uninstall-Editors {
  $lspCmd = Join-Path $BinDir "ura-lsp.cmd"
  if (Test-Path $lspCmd) { Remove-Item $lspCmd -Force }
  if (Test-Path $Lsp) { Remove-Item $Lsp -Recurse -Force }
  Get-ChildItem $Share -Filter "ura-lang-*.vsix" -ErrorAction SilentlyContinue | Remove-Item -Force
  $emacsDir = Join-Path $HOME ".emacs.d\ura"
  if (Test-Path $emacsDir) { Remove-Item $emacsDir -Recurse -Force }
  $seen = @{}
  foreach ($cli in @(
    (Get-Command code -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source),
    (Get-Command cursor -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source),
    (Join-Path $env:LOCALAPPDATA "Programs\Microsoft VS Code\bin\code.cmd"),
    (Join-Path $env:LOCALAPPDATA "Programs\cursor\resources\app\bin\cursor.cmd"),
    (Join-Path ${env:ProgramFiles} "Microsoft VS Code\bin\code.cmd"),
    (Join-Path $HOME "scoop\apps\vscode\current\bin\code.cmd"),
    (Join-Path $HOME "scoop\apps\cursor\current\cursor.cmd")
  )) {
    if (-not $cli -or -not (Test-Path $cli) -or $seen.ContainsKey($cli)) { continue }
    $seen[$cli] = $true
    & $cli --uninstall-extension mohamedhrima.ura-lang 2>$null | Out-Null
  }
}

function Test-UraBinary($Path) {
  try {
    & $Path -version | Out-Null
    return $true
  } catch {
    return $false
  }
}

function Find-LlvmConfig {
  $candidates = @()
  if ($env:LLVM_CONFIG) { $candidates += $env:LLVM_CONFIG }
  $llvmBin = Join-Path ${env:ProgramFiles} "LLVM\bin\llvm-config.exe"
  $candidates += $llvmBin
  foreach ($c in $candidates) {
    if ($c -and (Test-Path $c)) { return $c }
  }
  $cmd = Get-Command llvm-config -ErrorAction SilentlyContinue
  if ($cmd) { return $cmd.Source }
  return $null
}

function Source-Build {
  Ensure-Src
  $want = if ($Llvm) { $Llvm } else { $env:LLVM_VERSION }
  $config = Find-LlvmConfig
  if (-not $config) {
    throw "source build needs LLVM 12 to 23 (llvm-config). Install LLVM, then run install.ps1 -Source"
  }
  $ver = & $config --version
  $major = [int]($ver.Split(".")[0])
  if ($major -lt 12 -or $major -gt 23) {
    throw "LLVM $ver is outside the supported range 12 to 23"
  }
  if ($want) {
    $env:LLVM_VERSION = $want
  }
  Write-Host "source build with LLVM $ver"
  Push-Location $Src
  if (Get-Command make -ErrorAction SilentlyContinue) {
    make install
  } elseif (Get-Command lua -ErrorAction SilentlyContinue) {
    lua config/main.lua build
  } else {
    Pop-Location
    throw "need make or lua to build from source"
  }
  Pop-Location
  Add-UraPath
}

if ($Uninstall) {
  if (Test-Path $Bin) {
    Remove-Item $Bin -Force
    Write-Host "removed $Bin"
  } else {
    Write-Host "no $Bin"
  }
  Remove-UraPath
  Uninstall-Editors
  $local = Find-LocalRepo
  if ((Test-Path $Src) -and -not $local) {
    Remove-Item $Src -Recurse -Force
    Write-Host "removed $Src"
  }
  if (Test-Path $EditorsHome) {
    Remove-Item $EditorsHome -Recurse -Force
    Write-Host "removed $EditorsHome"
  }
  exit 0
}

Write-Host "ura runs on Windows. Source builds use LLVM 12 to 23."

if ($Source -or $Llvm) {
  Source-Build
  Install-Editors
  exit 0
}

try {
  Invoke-WebRequest -Uri $Url -OutFile $Tmp -UseBasicParsing
} catch {
  Write-Host "no release binary at $Url"
  Write-Host "falling back to a source build (LLVM 12 to 23)"
  Source-Build
  Install-Editors
  exit 0
}

if (-not (Test-UraBinary $Tmp)) {
  Remove-Item $Tmp -Force -ErrorAction SilentlyContinue
  Write-Host "release binary did not run"
  Write-Host "falling back to a source build (LLVM 12 to 23)"
  Source-Build
  Install-Editors
  exit 0
}

New-Item -ItemType Directory -Force -Path $BinDir | Out-Null
Copy-Item $Tmp $Bin -Force
Remove-Item $Tmp -Force
Write-Host "installed $Bin"
Add-UraPath
& $Bin -version
Install-Editors
