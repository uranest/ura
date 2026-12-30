# Public install of Ura and its tools

Implemented on 2026-12-28. The public installer should put `ura` on the machine and also install what `ura` needs to compile, on linux, macOS, and Windows.

## What exists today

| File | What it does |
|---|---|
| `install.sh` | Linux: download `ura`, or source-build. Says “ura runs on Linux”. |
| `install.ps1` | Windows: download `ura.exe`, or source-build. LLVM must already be installed. |
| `config/install.sh` | `make install` only. Offers LLVM + clang and Lua through apt, dnf, pacman, zypper, brew. |

A normal user who runs `curl …/install.sh | sh` gets `ura`. The script does not install LLVM.

Today `ura main.ura` still calls `clang` to link. That call should go away. See [../02-compiler/06-link.md](../02-compiler/06-link.md).

Lua is needed to **build** `ura` from this repo. A user who only runs the release binary does not need Lua.

## What the installer should install

| Tool | Release `ura` user | Source build of `ura` |
|---|---|---|
| `ura` | yes | yes |
| `lld` | yes, links user programs | yes |
| C runtime files | yes, linked into user programs | yes |
| git | yes, `ura install` clones packages | yes |
| curl | yes, downloads and `ura upgrade` | yes |
| full LLVM 12 to 23 | no, already built into `ura` | yes |
| clang | no | yes, to build `src/c` |
| Lua | no | yes |

## Decision, 2026-12-28

The installer sets up everything `ura` needs to run. After it finishes, `ura main.ura` and `ura install` work with no extra steps.

## Cross platform

| OS | Package tool | Linker and runtime |
|---|---|---|
| linux | apt, dnf, pacman, zypper | distro `lld` and libc development files |
| macOS | brew | `lld` and the macOS SDK |
| Windows | winget, then the official installers | `lld-link` and the Windows C runtime |

```text
1  find the OS
2  install every missing tool from the list above
3  install ura to ~/.local/bin  (ura.exe on Windows)
4  put that folder on PATH
5  install editor support
```

Ask before a download or a package install. `URA_YES=1` skips the question for CI.

On macOS, if Homebrew is missing, the installer offers to install it and asks first.

On Windows, the installer uses winget. When winget is missing, it falls back to the official installers.
