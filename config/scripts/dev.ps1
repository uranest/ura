# make dev: clone packages, put bin on PATH, and open a PowerShell with the
# ura-lang commands. The same commands work when this file is dotted:
#   . .\config\scripts\dev.ps1

$ErrorActionPreference = "Continue"
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$RepoParent = Split-Path $Root -Parent
$Deps = Join-Path $HOME ".ura\deps"
$Libs = Join-Path $Root "projects\libs"
$Apps = Join-Path $Root "projects\apps"
$BinDir = Join-Path $Root "bin"

function Get-RemoteVersion($Url) {
  $tags = git ls-remote --tags --refs $Url 2>$null
  $versions = @()
  foreach ($line in $tags) {
    if ($line -match 'refs/tags/([0-9]+(\.[0-9]+)*)$') { $versions += $Matches[1] }
  }
  if ($versions.Count -gt 0) {
    return ($versions | Sort-Object { [version]($_ + ".0") } | Select-Object -Last 1)
  }
  $head = git ls-remote --symref $Url HEAD 2>$null
  foreach ($line in $head) {
    if ($line -match '^ref:\s+refs/heads/(\S+)\s+HEAD$') { return $Matches[1] }
  }
  return $null
}

function Link-Dir($Target, $Link) {
  if ((Test-Path $Link) -and -not ((Get-Item $Link).Attributes -band [IO.FileAttributes]::ReparsePoint)) { return }
  if (Test-Path $Link) { Remove-Item $Link -Force -Recurse -ErrorAction SilentlyContinue }
  try {
    New-Item -ItemType SymbolicLink -Path $Link -Target $Target | Out-Null
  } catch {
    try {
      New-Item -ItemType Junction -Path $Link -Target $Target | Out-Null
    } catch {
      Copy-Item -Path $Target -Destination $Link -Recurse -Force
    }
  }
}

function Install-DevLinks {
  New-Item -ItemType Directory -Force -Path $Deps, $Libs, $Apps | Out-Null
  $packages = @("core", "cstd", "graphics", "http", "json", "docker", "db", "orm", "sqlite", "postgres", "cuda", "gpu", "opencl", "vulkan", "llvm", "ai", "llama", "mongo", "test")
  foreach ($name in $packages) {
    $url = "git@github.com:uranest/${name}.git"
    $ver = Get-RemoteVersion $url
    if (-not $ver) { continue }
    $src = Join-Path $Deps "${name}@${ver}"
    $link = Join-Path $Deps $name
    $dest = Join-Path $Libs $name
    if (-not (Test-Path $src)) {
      Write-Host "clone $name"
      git clone -q $url $src
      if ($LASTEXITCODE -eq 0) {
        git -C $src rev-parse -q --verify "refs/tags/$ver" 2>$null | Out-Null
        if ($LASTEXITCODE -eq 0) { git -C $src checkout -q $ver }
        Write-Host "cloned $name"
      } else {
        Write-Host "clone failed: $name"
      }
    } else {
      Write-Host "skip $name"
    }
    if (-not (Test-Path $src)) { continue }
    Link-Dir $src $link
    Link-Dir $link $dest
  }

  $apps = @{
    agent = "git@github.com:uranest/agent.git"
    editors = "git@github.com:uranest/editors.git"
    booking = "git@github.com:mohammedhrima/ura-booking.git"
    calc = "git@github.com:mohammedhrima/ura-calc.git"
    chatroom = "git@github.com:mohammedhrima/ura-chatroom.git"
    donut = "git@github.com:mohammedhrima/ura-donut.git"
    Raytracer = "git@github.com:mohammedhrima/ura-raytracer.git"
    pacman = "git@github.com:mohammedhrima/ura-pacman.git"
    snake = "git@github.com:mohammedhrima/ura-snake.git"
    tetris = "git@github.com:mohammedhrima/ura-tetris.git"
    raycaster = "git@github.com:mohammedhrima/ura-raycaster.git"
    website = "git@github.com:uranest/website.git"
    lantern = "git@github.com:mohammedhrima/ura-lantern.git"
    study = "git@github.com:mohammedhrima/ura-study.git"
    speed = "git@github.com:mohammedhrima/ura-speed.git"
  }
  foreach ($name in $apps.Keys) {
    $dest = Join-Path $Apps $name
    if (Test-Path $dest) {
      Write-Host "skip $name"
      continue
    }
    Write-Host "clone $name"
    git clone -q $apps[$name] $dest
    if ($LASTEXITCODE -eq 0) { Write-Host "cloned $name" } else { Write-Host "clone failed: $name" }
  }
}

function Find-Lua {
  foreach ($name in @("lua", "lua5.4", "lua5.3")) {
    $cmd = Get-Command $name -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
  }
  $msys = if ($env:URA_MSYS) { $env:URA_MSYS } else { "C:\msys64" }
  $lua = Join-Path $msys "ucrt64\bin\lua.exe"
  if (Test-Path $lua) { return $lua }
  throw "Lua is required: run make install"
}

function Invoke-UraLua {
  param([string]$Command, [string[]]$Rest)
  $lua = Find-Lua
  & $lua (Join-Path $Root "config\main.lua") $Command @Rest
}

function global:build { Invoke-UraLua "build" $args }
function global:tests { Invoke-UraLua "tests" $args }
function global:tests2 { Invoke-UraLua "tests2" $args }
function global:platforms { Invoke-UraLua "platforms" $args }
function global:record { Invoke-UraLua "record" $args }
function global:copy { Invoke-UraLua "copy" $args }
function global:run { Invoke-UraLua "run" $args }
function global:extension { Invoke-UraLua "extension" $args }
function global:set-llvm {
  if (-not $args[0]) { Invoke-UraLua "set-llvm" @(); return }
  Invoke-UraLua "set-llvm" $args
  if ($LASTEXITCODE -eq 0) { $env:LLVM_VERSION = [string]$args[0] }
}

Install-DevLinks

if (($env:Path -split ";") -notcontains $BinDir) { $env:Path = "$BinDir;$env:Path" }
$msysBin = "C:\msys64\ucrt64\bin"
if (Test-Path $msysBin) { $env:Path = "$msysBin;$env:Path" }
$gitBin = Join-Path ${env:ProgramFiles} "Git\bin"
if (Test-Path $gitBin) { $env:Path = "$gitBin;$env:Path" }

Write-Host "(ura-lang) ready - commands: build, tests, tests2, platforms, record, copy, run, extension, set-llvm"

if ($MyInvocation.InvocationName -eq ".") {
  function global:prompt {
    $cwd = (Get-Location).Path
    if ($cwd.StartsWith($Root)) {
      $rel = $cwd.Substring($RepoParent.Length).TrimStart("\")
    } else {
      $rel = Split-Path $cwd -Leaf
    }
    Write-Host "(ura-lang) " -NoNewline -ForegroundColor Green
    return "$rel PS> "
  }
} else {
  $env:URA_LANG_DEV = "1"
  powershell -NoProfile -NoExit -Command "Set-Location '$Root'; . '$PSCommandPath'"
}
