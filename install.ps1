# Install or remove Ura on Windows.
# Default: install the tools ura needs, download the release binary, put it on the user PATH,
# install editor support. URA_YES=1 answers yes to every question.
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
$Arch = if ($env:PROCESSOR_ARCHITECTURE -eq "ARM64" -or $env:PROCESSOR_ARCHITEW6432 -eq "ARM64") { "aarch64" } else { "x86_64" }
$Asset = "ura-windows-$Arch.exe"
$Url = if ($env:URA_RELEASE_URL) { $env:URA_RELEASE_URL } else { "https://github.com/uranest/ura/releases/latest/download/$Asset" }
$Tmp = Join-Path $env:TEMP "ura-release-bin.exe"

$Msys = if ($env:URA_MSYS) { $env:URA_MSYS } else { "C:\msys64" }
$MsysSystem = if ($Arch -eq "aarch64") { "clangarm64" } else { "ucrt64" }
$MsysPrefix = if ($Arch -eq "aarch64") { "mingw-w64-clang-aarch64" } else { "mingw-w64-ucrt-x86_64" }
$MsysBin = Join-Path $Msys "$MsysSystem\bin"
$Completion = Join-Path $HOME ".ura\completion.ps1"

function Ask($Question) {
  if ($env:URA_YES -eq "1") { return $true }
  $answer = Read-Host "$Question [y/n]"
  return $answer -match '^(y|yes)$'
}

function Add-PathDir($Dir) {
  $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
  if (-not $userPath) { $userPath = "" }
  if (($userPath -split ";") -notcontains $Dir) {
    $next = if ($userPath) { "$userPath;$Dir" } else { $Dir }
    [Environment]::SetEnvironmentVariable("Path", $next, "User")
    Write-Host "added $Dir to the user PATH"
  }
  if (($env:Path -split ";") -notcontains $Dir) { $env:Path = "$env:Path;$Dir" }
}

# winget first, else the official installer
function Install-Tool($Name, $Id, [scriptblock]$Official) {
  if (-not (Ask "ura needs $Name. Install it?")) { throw "install $Name, then run this again" }
  if (Get-Command winget -ErrorAction SilentlyContinue) {
    winget install --id $Id -e --accept-source-agreements --accept-package-agreements
    if ($LASTEXITCODE -eq 0) { return }
  }
  & $Official
}

function Run-Installer($Url, $Arguments) {
  $file = Join-Path $env:TEMP (Split-Path $Url -Leaf)
  Invoke-WebRequest -Uri $Url -OutFile $file -UseBasicParsing
  Start-Process -FilePath $file -ArgumentList $Arguments -Wait
  Remove-Item $file -Force -ErrorAction SilentlyContinue
}

function Install-MsysPackages($Packages) {
  $bash = Join-Path $Msys "usr\bin\bash.exe"
  if (-not (Test-Path $bash)) {
    Install-Tool "MSYS2" "MSYS2.MSYS2" {
      Run-Installer "https://github.com/msys2/msys2-installer/releases/latest/download/msys2-x86_64-latest.exe" "install --confirm-command --accept-messages --root $Msys"
    }
    if (-not (Test-Path $bash)) { throw "MSYS2 was not installed in $Msys" }
    & $bash -lc "true"
  }
  & $bash -lc "pacman -S --needed --noconfirm $($Packages -join ' ')"
  if ($LASTEXITCODE -ne 0) { throw "could not install $($Packages -join ', ')" }
}

function Ensure-Tools([switch]$Build) {
  if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    Install-Tool "git" "Git.Git" {
      $release = Invoke-RestMethod "https://api.github.com/repos/git-for-windows/git/releases/latest" -UseBasicParsing
      $pattern = if ($Arch -eq "aarch64") { "Git-*-arm64.exe" } else { "Git-*-64-bit.exe" }
      $asset = $release.assets | Where-Object { $_.name -like $pattern } | Select-Object -First 1
      Run-Installer $asset.browser_download_url "/VERYSILENT /NORESTART"
    }
    Add-PathDir (Join-Path ${env:ProgramFiles} "Git\cmd")
  }
  if (-not (Get-Command curl.exe -ErrorAction SilentlyContinue)) {
    Install-Tool "curl" "cURL.cURL" {
      $zip = Join-Path $env:TEMP "curl.zip"
      $dest = Join-Path $HOME ".ura\curl"
      Invoke-WebRequest -Uri "https://curl.se/windows/latest.cgi?p=win64-mingw.zip" -OutFile $zip -UseBasicParsing
      Expand-Archive -Path $zip -DestinationPath $dest -Force
      Remove-Item $zip -Force
      Add-PathDir (Split-Path (Get-ChildItem $dest -Recurse -Filter curl.exe | Select-Object -First 1).FullName)
    }
  }

  $wanted = @()
  if (-not (Test-Path (Join-Path $MsysBin "ld.lld.exe"))) { $wanted += "$MsysPrefix-lld" }
  if (-not (Test-Path (Join-Path $Msys "$MsysSystem\lib\crt2.o"))) { $wanted += "$MsysPrefix-crt-git" }
  if (-not (Test-Path (Join-Path $Msys "$MsysSystem\lib\clang"))) { $wanted += "$MsysPrefix-compiler-rt" }
  if ($Build) {
    if (-not (Test-Path (Join-Path $MsysBin "llvm-config.exe"))) { $wanted += "$MsysPrefix-llvm" }
    if (-not (Test-Path (Join-Path $MsysBin "clang.exe"))) { $wanted += "$MsysPrefix-clang" }
    if (-not (Test-Path (Join-Path $MsysBin "lua.exe"))) { $wanted += "$MsysPrefix-lua" }
  }
  if ($wanted.Count -gt 0) {
    if (-not (Ask "ura needs $($wanted -join ', '). Install them with MSYS2?")) { throw "install $($wanted -join ', '), then run this again" }
    $before = $env:URA_YES
    $env:URA_YES = "1"
    Install-MsysPackages $wanted
    $env:URA_YES = $before
  }
  Add-PathDir $MsysBin
}

function Install-Completion {
  $ErrorActionPreference = "Continue"
  $hook = & $Bin -complete powershell 2>$null
  if ($LASTEXITCODE -ne 0 -or -not $hook) { return }
  New-Item -ItemType Directory -Force -Path (Split-Path $Completion) | Out-Null
  Set-Content -Path $Completion -Value $hook
  $line = ". `"$Completion`""
  if (-not (Test-Path $PROFILE)) { New-Item -ItemType File -Force -Path $PROFILE | Out-Null }
  if (-not (Select-String -Path $PROFILE -SimpleMatch $line -Quiet)) { Add-Content -Path $PROFILE -Value $line }
  Write-Host "installed shell completion in $PROFILE"
}

function Remove-Completion {
  if (Test-Path $Completion) { Remove-Item $Completion -Force }
  if (Test-Path $PROFILE) {
    $line = ". `"$Completion`""
    $kept = @(Get-Content $PROFILE | Where-Object { $_ -ne $line })
    Set-Content -Path $PROFILE -Value $kept
  }
}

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
  if (-not $here) { return $null }
  if ((Test-Path (Join-Path $here "Makefile")) -and (Test-Path (Join-Path $here "config\scripts\deps.sh"))) {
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
    throw "git is required to fetch the Ura sources"
  }
  if (-not (Ask "Download the ura sources from $Repo?")) { exit 1 }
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
  if (-not (Ask "Download editor support from $Site?")) {
    Write-Host "skipped editor support"
    return
  }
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
  $candidates = @((Join-Path $MsysBin "llvm-config.exe"))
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
  Ensure-Tools -Build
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
  $env:LLVM_CONFIG = $config
  $env:URA_PREFIX = $Prefix
  Push-Location $Src
  lua config/main.lua build
  $code = $LASTEXITCODE
  Pop-Location
  if ($code -ne 0) { throw "source build failed" }
  Add-UraPath
  Install-Completion
}

if ($Uninstall) {
  if (Test-Path $Bin) {
    Remove-Item $Bin -Force
    Write-Host "removed $Bin"
  } else {
    Write-Host "no $Bin"
  }
  Remove-UraPath
  Remove-Completion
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

Ensure-Tools
if (-not (Ask "Download ura from $Url?")) { exit 1 }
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
Install-Completion
& $Bin -version
Install-Editors
