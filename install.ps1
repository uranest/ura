# Install or remove Ura on Windows.
# Default: download the release binary and put it on the user PATH.
# Remove: powershell -File install.ps1 -Uninstall
param([switch]$Uninstall, [switch]$Source)

$ErrorActionPreference = "Stop"
$Repo = "https://github.com/uranest/ura.git"
$Prefix = if ($env:URA_PREFIX) { $env:URA_PREFIX } else { Join-Path $HOME ".local" }
$Src = if ($env:URA_SRC) { $env:URA_SRC } else { Join-Path $HOME ".ura\src" }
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

if ($Uninstall) {
  if (Test-Path $Bin) {
    Remove-Item $Bin -Force
    Write-Host "removed $Bin"
  } else {
    Write-Host "no $Bin"
  }
  Remove-UraPath
  if (Test-Path $Src) {
    Remove-Item $Src -Recurse -Force
    Write-Host "removed $Src"
  }
  exit 0
}

if ($Source) {
  if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    throw "git is required to build Ura from source"
  }
  if (Test-Path (Join-Path $Src ".git")) {
    git -C $Src fetch --depth 1 origin main
    git -C $Src checkout -q FETCH_HEAD
  } else {
    New-Item -ItemType Directory -Force -Path (Split-Path $Src) | Out-Null
    git clone --depth 1 -b main $Repo $Src
  }
  if (-not (Get-Command make -ErrorAction SilentlyContinue)) {
    throw "make not found; install build tools or use WSL"
  }
  Push-Location $Src
  make install
  Pop-Location
  Add-UraPath
  exit 0
}

try {
  Invoke-WebRequest -Uri $Url -OutFile $Tmp -UseBasicParsing
} catch {
  throw "no release binary at $Url. Build from source with install.ps1 -Source"
}

New-Item -ItemType Directory -Force -Path $BinDir | Out-Null
Copy-Item $Tmp $Bin -Force
Remove-Item $Tmp -Force
Write-Host "installed $Bin"
Add-UraPath
& $Bin -version
