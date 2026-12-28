# Installed ura and completion

Two different completions exist. They are easy to mix up.

| Kind | Where | What it is |
|---|---|---|
| Editor | VS Code, Cursor, Vim, … | Extension + `ura-lsp`. Completes Ura code in a file. |
| Shell | bash, zsh, PowerShell | Tab in the terminal: `ura in<Tab>` → `ura install` |

`config/completion/_ura` is the **shell** one. It is not the editor extension.

Neither one should work until `ura` is installed.

## What happens today

`lua config/main.lua build` does three things:

```text
1  compile bin/ura
2  ln -sf  bin/ura  ->  ~/.local/bin/ura
3  copy config/completion/_ura and ura.bash into ~/.local/share
```

The copied `_ura` script hard-codes commands and flags. A new `ura` command does not update that copy.

## Decision, 2026-12-28

Completion uses the installed `ura` binary. Do not copy `_ura` from the repo.

While developing, copy the built `bin/ura` onto the install path:

```text
build bin/ura
copy  bin/ura  ->  ~/.local/bin/ura
```

After install, or after a local build, `ura` on PATH is the binary that answers completion.

```text
no ura installed     no completion
ura installed        shell and editor completion work
dev build            copy bin/ura over ~/.local/bin/ura, same binary
```

Editor support stays the editors install. Shell Tab asks the installed `ura` for the current commands and flags.
