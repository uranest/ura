# Config layout

`config/` is mixed today: Lua, shell, CI, and completion at one level.

```text
config/
  main.lua
  ci.sh
  config.sh
  install.sh
  completion/
  tools/          base.lua  build.lua  tests.lua
```

Two different installers already exist.

| File | Role |
|---|---|
| `install.sh` | Public Linux/mac installer |
| `install.ps1` | Public Windows installer |
| `config/install.sh` | `make install`: LLVM/Lua check, then build |
| `config/config.sh` | Dev shell |
| `config/ci.sh` | GitHub Actions |
| `config/completion/install.sh` | Copies `_ura` and `ura.bash` |
| `tests/install/run.sh` | Installer tests |
| `tests/install/run.ps1` | Installer tests on Windows |

## Decision, 2026-12-28: new tree

```text
config/
  main.lua                 lua config/main.lua <command>
  lua/
    base.lua
    build.lua
    tests.lua
  scripts/
    dev.sh                 was config.sh
    ci.sh
    deps.sh                was config/install.sh
  tests/
    install.sh             was tests/install/run.sh
    install.ps1            was tests/install/run.ps1
```

The folder is `scripts`, not `sh` or `bash`. These files are POSIX `sh`, and `dev.sh` is also sourced from zsh. Windows installer tests are `.ps1`.

`config/completion/` goes away. The installed `ura` provides completion itself. See [02-install.md](02-install.md).

`Makefile` then calls the new paths:

```text
make install     sh config/scripts/deps.sh
make check       sh config/scripts/deps.sh check
make dev         bash --rcfile config/scripts/dev.sh
CI               sh config/scripts/ci.sh
```

## Keep at the repo root

| File | Why |
|---|---|
| `install.sh` | Public `curl …/install.sh \| sh` |
| `install.ps1` | Public Windows one-liner |
| `Makefile` | `make install` / `make dev` |

The installer tests look for those root files. The website copies them too.

If the real installer body later lives in `config/`, the root files stay as tiny wrappers.

## After the move

Opening the repo root:

```text
install.sh
install.ps1
Makefile
config/
tests/         language tests only
```

`tests/install` leaves `tests/`. That also cuts one folder from the top of `tests/`.
