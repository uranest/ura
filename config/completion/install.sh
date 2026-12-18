#!/bin/sh
# Install ura shell completions for the current user (prod path, no sudo).
# Called from `lua config/main.lua build` after linking ~/.local/bin/ura.
set -e
ROOT=$(CDPATH= cd -- "$(dirname "$0")/../.." && pwd)
BASH_SRC="$ROOT/config/completion/ura.bash"
ZSH_SRC="$ROOT/config/completion/_ura"

DATA="${XDG_DATA_HOME:-$HOME/.local/share}"
BASH_DIR="$DATA/bash-completion/completions"
ZSH_DIR="$DATA/zsh/site-functions"

mkdir -p "$BASH_DIR" "$ZSH_DIR"
cp "$BASH_SRC" "$BASH_DIR/ura"
cp "$ZSH_SRC" "$ZSH_DIR/_ura"

echo "completion: bash -> $BASH_DIR/ura"
echo "completion: zsh  -> $ZSH_DIR/_ura"
echo "completion: zsh needs once in ~/.zshrc:"
echo "  fpath=(\"$ZSH_DIR\" \$fpath)"
echo "  autoload -Uz compinit && compinit"
