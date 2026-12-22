# Editor support

The installer sets up every supported editor on Linux, macOS, and Windows. It finds VS Code and Cursor from PATH, snap, Homebrew, Flatpak, Scoop, or the app bundle, then installs the VSIX. Vim, Neovim, and Emacs get syntax files, and Neovim / Emacs start `ura-lsp` from PATH or `~/.local/bin`.

| Editor | What you get |
|---|---|
| VS Code / Cursor | `vscode/ura-lang-0.5.0.vsix` installed with the editor CLI |
| Vim | syntax, filetype, indent |
| Neovim | filetype, indent, `ura-lsp` |
| Emacs | `ura-mode`, optional `ura-lsp` |

`ura-lsp` runs the same language server as the VS Code extension. It needs Node.
