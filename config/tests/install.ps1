# Installer tests for Windows. Run: powershell -File config/tests/install.ps1
$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
if (-not $Root) { $Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path }
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$Pass = 0
$Fail = 0
$Tmp = Join-Path $env:TEMP ("ura-install-" + [guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Force -Path $Tmp | Out-Null

function Ok($Name) { $script:Pass++; Write-Host "ok  $Name" }
function Bad($Name) { $script:Fail++; Write-Host "FAIL  $Name" }

Write-Host "installer tests in $Tmp"
Write-Host "ura runs on Windows. Source builds use LLVM 12 to 23."

$llvm = $null
$llvmBin = Join-Path ${env:ProgramFiles} "LLVM\bin\llvm-config.exe"
if (Test-Path $llvmBin) { $llvm = $llvmBin }
if (-not $llvm) {
  $cmd = Get-Command llvm-config -ErrorAction SilentlyContinue
  if ($cmd) { $llvm = $cmd.Source }
}
if ($llvm) {
  $ver = & $llvm --version
  $major = [int]($ver.Split(".")[0])
  if ($major -ge 12 -and $major -le 23) { Ok "found LLVM $ver" } else { Bad "LLVM $ver outside 12 to 23" }
} else {
  Bad "llvm-config present"
}

$homeFake = Join-Path $Tmp "home"
$prefix = Join-Path $Tmp "prefix"
New-Item -ItemType Directory -Force -Path $homeFake, (Join-Path $prefix "bin") | Out-Null
$env:USERPROFILE = $homeFake
$env:HOME = $homeFake
$env:URA_PREFIX = $prefix

# Editor copy without invoking the real VS Code install.
$editorsSrc = Join-Path $Root "projects\apps\editors"
if (-not (Test-Path (Join-Path $editorsSrc "install.ps1"))) {
  $editorsSrc = Join-Path $Tmp "editors"
  New-Item -ItemType Directory -Force -Path $editorsSrc | Out-Null
  $zip = Join-Path $Tmp "ura-editors.zip"
  Invoke-WebRequest -Uri "https://uranest.github.io/website/editors/ura-editors.zip" -OutFile $zip -UseBasicParsing
  Expand-Archive -Path $zip -DestinationPath $editorsSrc -Force
}
$vsix = Get-ChildItem $editorsSrc -Filter "*.vsix" -Recurse | Select-Object -First 1
if ($vsix) { Ok "vsix packaged" } else { Bad "vsix packaged" }
Copy-Item (Join-Path $editorsSrc "emacs\ura-mode.el") (Join-Path $Tmp "ura-mode.el")
if (Test-Path (Join-Path $editorsSrc "vim\syntax\ura.vim")) { Ok "vim syntax packaged" } else { Bad "vim syntax packaged" }
if (Test-Path (Join-Path $editorsSrc "nvim\ftplugin\ura.lua")) { Ok "nvim plugin packaged" } else { Bad "nvim plugin packaged" }
if (Test-Path (Join-Path $Root "install.ps1")) { Ok "install.ps1 present" } else { Bad "install.ps1 present" }

$hello = Join-Path $Tmp "hello.ura"
Set-Content -Path $hello -Value "fn main() i32:`r`n    return 0`r`n"
$ura = Join-Path $Root "bin\ura.exe"
if (-not (Test-Path $ura)) { $ura = Join-Path $Root "bin\ura" }
if (Test-Path $ura) {
  $out = Join-Path $Tmp "hello.exe"
  & $ura $hello -o $out
  if ($LASTEXITCODE -eq 0) { Ok "hello compiles" } else { Bad "hello compiles" }
} else {
  Write-Host "skip compile: compiler not built yet"
}

Remove-Item $Tmp -Recurse -Force
Write-Host "$Pass passed, $Fail failed"
if ($Fail -ne 0) { exit 1 }
