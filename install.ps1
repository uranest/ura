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

function Fetch-Editors {
  Write-Host "fetching editor files from $Site"
  $zip = Join-Path $env:TEMP "ura-editors.zip"
  Invoke-WebRequest -Uri "$Site/editors/ura-editors.zip" -OutFile $zip -UseBasicParsing
  if (Test-Path $EditorsHome) { Remove-Item $EditorsHome -Recurse -Force }
  New-Item -ItemType Directory -Force -Path $EditorsHome | Out-Null
  Expand-Archive -Path $zip -DestinationPath $EditorsHome -Force
  Remove-Item $zip -Force
}

function Editors-Script($Root) {
  $dev = Join-Path $Root "projects\apps\editors\install.ps1"
  if (Test-Path $dev) { return $dev }
  $bundle = Join-Path $Root "install.ps1"
  if ((Test-Path $bundle) -and (Test-Path (Join-Path $Root "vim\syntax\ura.vim"))) { return $bundle }
  return $null
}

function Run-Editors($Root, $Action) {
  $script = Editors-Script $Root
  if (-not $script) { return $false }
  & $script $Action
  return $true
}

function Install-Editors {
  if ($NoEditors) { return }
  $local = Find-LocalRepo
  if ($local -and (Run-Editors $local "install")) { return }
  Fetch-Editors
  if (-not (Run-Editors $EditorsHome "install")) {
    throw "editor install failed"
  }
}

function Uninstall-Editors {
  $local = Find-LocalRepo
  if ($local -and (Run-Editors $local "uninstall")) { return }
  if (Test-Path (Join-Path $EditorsHome "install.ps1")) {
    Run-Editors $EditorsHome "uninstall" | Out-Null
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
