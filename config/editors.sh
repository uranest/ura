#!/bin/sh
# Install or remove Ura editor support for VS Code, Cursor, Vim, Neovim, Emacs.
#   sh config/editors.sh
#   sh config/editors.sh uninstall
set -e

ROOT=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
PREFIX="${URA_PREFIX:-$HOME/.local}"
SHARE="$HOME/.local/share/ura"
LSP="$SHARE/lsp"
MARK="# ura editors"
SITE="${URA_SITE:-https://uranest.github.io/website}"
VSIX_NAME="ura-lang-0.5.0.vsix"
ACTION=${1:-install}

copy_tree() {
  src=$1
  dst=$2
  mkdir -p "$dst"
  cp -R "$src/." "$dst/"
}

find_vsix() {
  for vsix in "$ROOT"/editors/vscode/*.vsix \
    "$ROOT"/projects/apps/ura-extension/*.vsix; do
    [ -f "$vsix" ] && echo "$vsix" && return
  done
  dest="$ROOT/editors/vscode/$VSIX_NAME"
  if command -v curl >/dev/null 2>&1; then
    mkdir -p "$ROOT/editors/vscode"
    if curl -fsSL -o "$dest" "$SITE/editors/vscode/$VSIX_NAME"; then
      echo "$dest"
      return
    fi
    rm -f "$dest"
  fi
}

install_lsp() {
  vsix=$(find_vsix || true)
  if [ -z "$vsix" ]; then
    echo "editors: no VSIX found, skipping ura-lsp"
    return
  fi
  if ! command -v unzip >/dev/null 2>&1; then
    echo "editors: unzip is required for ura-lsp"
    return
  fi
  rm -rf "$LSP"
  mkdir -p "$LSP" "$PREFIX/bin"
  unzip -qo "$vsix" -d "$LSP"
  cp "$ROOT/editors/lsp/ura-lsp" "$PREFIX/bin/ura-lsp"
  chmod +x "$PREFIX/bin/ura-lsp"
  echo "installed $PREFIX/bin/ura-lsp"
}

install_vscode() {
  [ "${URA_SKIP_VSCODE:-}" = 1 ] && return
  vsix=$(find_vsix || true)
  [ -n "$vsix" ] || return
  for cli in code cursor; do
    if command -v "$cli" >/dev/null 2>&1; then
      "$cli" --install-extension "$vsix" --force >/dev/null
      echo "installed VS Code extension with $cli"
    fi
  done
}

install_vim() {
  if command -v vim >/dev/null 2>&1 || [ -d "$HOME/.vim" ]; then
    copy_tree "$ROOT/editors/vim" "$HOME/.vim"
    echo "installed Vim support in $HOME/.vim"
  fi
}

install_nvim() {
  if command -v nvim >/dev/null 2>&1 || [ -d "$HOME/.config/nvim" ]; then
    copy_tree "$ROOT/editors/nvim" "$HOME/.config/nvim"
    echo "installed Neovim support in $HOME/.config/nvim"
  fi
}

install_emacs() {
  dest="$HOME/.emacs.d/ura"
  mkdir -p "$dest"
  cp "$ROOT/editors/emacs/ura-mode.el" "$dest/ura-mode.el"
  init="$HOME/.emacs.d/init.el"
  mkdir -p "$HOME/.emacs.d"
  if [ ! -f "$init" ] || ! grep -q "$MARK" "$init" 2>/dev/null; then
    printf '\n%s\n(add-to-list '"'"'load-path "%s")\n(require '"'"'ura-mode)\n' \
      "$MARK" "$dest" >> "$init"
  fi
  echo "installed Emacs support in $dest"
}

uninstall_editors() {
  rm -f "$PREFIX/bin/ura-lsp"
  rm -rf "$LSP" "$HOME/.emacs.d/ura"
  rm -f "$HOME/.vim/syntax/ura.vim" "$HOME/.vim/ftdetect/ura.vim" "$HOME/.vim/ftplugin/ura.vim"
  rm -f "$HOME/.config/nvim/ftdetect/ura.lua" "$HOME/.config/nvim/ftplugin/ura.lua"
  init="$HOME/.emacs.d/init.el"
  if [ -f "$init" ] && grep -q "$MARK" "$init" 2>/dev/null; then
    tmp="${init}.ura-tmp"
    awk -v mark="$MARK" '
      $0 == mark { skip=3; next }
      skip > 0 { skip--; next }
      { print }
    ' "$init" > "$tmp"
    mv "$tmp" "$init"
  fi
  if [ "${URA_SKIP_VSCODE:-}" != 1 ]; then
    for cli in code cursor; do
      if command -v "$cli" >/dev/null 2>&1; then
        "$cli" --uninstall-extension mohamedhrima.ura-lang >/dev/null 2>&1 || true
      fi
    done
  fi
  echo "removed editor support"
}

if [ "$ACTION" = uninstall ]; then
  uninstall_editors
  exit 0
fi

install_lsp
install_vscode
install_vim
install_nvim
install_emacs
echo "editors: VS Code, Cursor, Vim, Neovim, Emacs"
