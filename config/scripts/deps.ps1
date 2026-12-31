# make install: checks for LLVM (with clang), lld, and Lua, offers to install
# the missing ones, then builds bin/ura.exe.
# make check (deps.ps1 check): only reports what is found or missing.
param(
  [string]$Mode = "install"
)

$ErrorActionPreference = "Stop"
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
Set-Location $Root

$Arch = if ($env:PROCESSOR_ARCHITECTURE -eq "ARM64" -or $env:PROCESSOR_ARCHITEW6432 -eq "ARM64") { "aarch64" } else { "x86_64" }
$Msys = if ($env:URA_MSYS) { $env:URA_MSYS } else { "C:\msys64" }
$MsysSystem = if ($Arch -eq "aarch64") { "clangarm64" } else { "ucrt64" }
$MsysPrefix = if ($Arch -eq "aarch64") { "mingw-w64-clang-aarch64" } else { "mingw-w64-ucrt-x86_64" }
$MsysBin = Join-Path $Msys "$MsysSystem\bin"
$GitBin = Join-Path ${env:ProgramFiles} "Git\bin"
$Missing = 0

function Ask($Question) {
  if ($env:URA_YES -eq "1") { return $true }
  $answer = Read-Host "$Question [y/n]"
  return $answer -match '^(y|yes)$'
}

function Add-PathDir($Dir) {
  if (-not $Dir -or -not (Test-Path $Dir)) { return }
  if (($env:Path -split ";") -notcontains $Dir) { $env:Path = "$Dir;$env:Path" }
}

function Find-Tool($Name, $Candidates) {
  foreach ($path in $Candidates) {
    if ($path -and (Test-Path $path)) { return $path }
  }
  $cmd = Get-Command $Name -ErrorAction SilentlyContinue
  if ($cmd) { return $cmd.Source }
  return $null
}

function Install-Winget($Name, $Id) {
  if (-not (Get-Command winget -ErrorAction SilentlyContinue)) { return $false }
  winget install --id $Id -e --accept-source-agreements --accept-package-agreements
  return $LASTEXITCODE -eq 0
}

function Ensure-GitSh {
  $sh = Find-Tool "sh" @(
    (Join-Path $GitBin "sh.exe"),
    "C:\msys64\usr\bin\sh.exe"
  )
  if ($sh) { return $sh }
  if ($Mode -eq "check") { return $null }
  if (-not (Ask "Git for Windows is required so the build can run sh. Install it?")) {
    throw "install Git for Windows, then run make install again"
  }
  if (-not (Install-Winget "Git" "Git.Git")) {
    throw "could not install Git for Windows"
  }
  Add-PathDir (Join-Path ${env:ProgramFiles} "Git\cmd")
  Add-PathDir $GitBin
  $sh = Find-Tool "sh" @((Join-Path $GitBin "sh.exe"))
  if (-not $sh) { throw "Git for Windows was installed, but sh.exe is still missing" }
  return $sh
}

function Ensure-Msys {
  $bash = Join-Path $Msys "usr\bin\bash.exe"
  if (Test-Path $bash) { return }
  if (-not (Ask "ura needs MSYS2 to install LLVM, lld, and Lua. Install it?")) {
    throw "install MSYS2, then run make install again"
  }
  if (-not (Install-Winget "MSYS2" "MSYS2.MSYS2")) {
    $installer = Join-Path $env:TEMP "msys2-x86_64-latest.exe"
    Invoke-WebRequest -Uri "https://github.com/msys2/msys2-installer/releases/latest/download/msys2-x86_64-latest.exe" -OutFile $installer -UseBasicParsing
    Start-Process -FilePath $installer -ArgumentList "install --confirm-command --accept-messages --root $Msys" -Wait
  }
  if (-not (Test-Path $bash)) { throw "MSYS2 was not installed in $Msys" }
  & $bash -lc "true"
}

function Install-MsysPackages($Packages) {
  Ensure-Msys
  $bash = Join-Path $Msys "usr\bin\bash.exe"
  & $bash -lc "pacman -S --needed --noconfirm $($Packages -join ' ')"
  if ($LASTEXITCODE -ne 0) { throw "could not install $($Packages -join ', ')" }
}

function Llvm-Config {
  return Find-Tool "llvm-config" @(
    $env:LLVM_CONFIG,
    (Join-Path $MsysBin "llvm-config.exe"),
    (Join-Path ${env:ProgramFiles} "LLVM\bin\llvm-config.exe")
  )
}

function Has-Llvm {
  $clang = Find-Tool "clang" @(
    (Join-Path $MsysBin "clang.exe"),
    (Join-Path ${env:ProgramFiles} "LLVM\bin\clang.exe")
  )
  $config = Llvm-Config
  if (-not $clang -or -not $config) { return $false }
  $ver = & $config --version
  $major = [int]($ver.Split(".")[0])
  return ($major -ge 12 -and $major -le 23)
}

function Has-Lld {
  return [bool](Find-Tool "ld.lld" @(
    (Join-Path $MsysBin "ld.lld.exe"),
    (Join-Path ${env:ProgramFiles} "LLVM\bin\ld.lld.exe")
  ))
}

function Lua-Name {
  foreach ($name in @("lua", "lua5.4", "lua5.3", "lua5.5")) {
    $cmd = Get-Command $name -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
  }
  $msysLua = Join-Path $MsysBin "lua.exe"
  if (Test-Path $msysLua) { return $msysLua }
  return $null
}

function Require-Tool($Name, $Present, $Packages) {
  if ($Present) {
    Write-Host "${Name}: found"
    return
  }
  if ($Mode -eq "check") {
    Write-Host "${Name}: missing (make install offers to install it)"
    $script:Missing = 1
    return
  }
  if (-not (Ask "$Name is required but not installed. Install it with MSYS2 ($($Packages -join ', '))?")) {
    throw "$Name is required: install it, then run make install again"
  }
  Install-MsysPackages $Packages
  Add-PathDir $MsysBin
  $ok = switch ($Name) {
    "LLVM (with clang)" { Has-Llvm }
    "lld" { Has-Lld }
    "Lua" { [bool](Lua-Name) }
    default { $false }
  }
  if (-not $ok) { throw "$Name is still missing after the install" }
}

Add-PathDir $GitBin
Add-PathDir (Join-Path ${env:ProgramFiles} "Git\cmd")
Add-PathDir $MsysBin
Add-PathDir (Join-Path ${env:ProgramFiles} "LLVM\bin")

Write-Host "ura builds with LLVM 12 to 23 on Windows, Linux, and macOS"

$sh = Ensure-GitSh
if ($sh) { Write-Host "sh: found" } elseif ($Mode -eq "check") { Write-Host "sh: missing (make install offers to install Git for Windows)"; $Missing = 1 }

Require-Tool "LLVM (with clang)" (Has-Llvm) @("$MsysPrefix-llvm", "$MsysPrefix-clang")
$config = Llvm-Config
if ($config) {
  $ver = & $config --version
  Write-Host "  LLVM versions found: $ver"
  $env:LLVM_CONFIG = $config
}
Require-Tool "lld" (Has-Lld) @("$MsysPrefix-lld")
Require-Tool "Lua" ([bool](Lua-Name)) @("$MsysPrefix-lua")

if ($Mode -eq "check") {
  if (Test-Path (Join-Path $Root "bin\ura.exe")) { Write-Host "bin/ura.exe: built" }
  else { Write-Host "bin/ura.exe: not built (make install)" }
  exit $Missing
}

$lua = Lua-Name
if (-not $lua) { throw "Lua is required: install it, then run make install again" }
& $lua config/main.lua build
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "ura is installed: $HOME\.local\bin\ura.exe (keep that folder on PATH)"
Write-Host "dev shell: make dev"
