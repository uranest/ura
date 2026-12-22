#!/bin/sh
# Install or remove Ura on Linux and macOS.
# Default: download the release binary, put it on PATH, install editor support.
#   curl -fsSL https://uranest.github.io/website/install.sh | sh
# Source build (LLVM 12 to 23):
#   curl -fsSL https://uranest.github.io/website/install.sh | sh -s -- --source
# Pick an LLVM for the source build:
#   sh install.sh --source --llvm 18
# Remove:
#   curl -fsSL https://uranest.github.io/website/install.sh | sh -s -- --uninstall
set -e

REPO="https://github.com/uranest/ura.git"
SITE="${URA_SITE:-https://uranest.github.io/website}"
PREFIX="${URA_PREFIX:-$HOME/.local}"
SRC="${URA_SRC:-$HOME/.ura/src}"
EDITORS_HOME="${URA_EDITORS:-$HOME/.ura/editors}"
BIN="$PREFIX/bin/ura"
MARK="# ura path"
FROM_SOURCE=0
EDITORS=1
LLVM_WANT="${LLVM_VERSION:-}"

os=$(uname -s | tr '[:upper:]' '[:lower:]')
arch=$(uname -m)
case "$arch" in
  x86_64|amd64) arch=x86_64 ;;
  aarch64|arm64) arch=aarch64 ;;
esac

asset="ura-${os}-${arch}"
url="${URA_RELEASE_URL:-https://github.com/uranest/ura/releases/latest/download/${asset}}"

need() {
  command -v "$1" >/dev/null 2>&1 || {
    echo "missing $1"
    exit 1
  }
}

here_repo() {
  self=$0
  case "$self" in
    /*) dir=$(dirname "$self") ;;
    *) dir=$(pwd) ;;
  esac
  if [ -f "$dir/Makefile" ] && [ -f "$dir/config/install.sh" ]; then
    echo "$dir"
    return
  fi
  if [ -f ./Makefile ] && [ -f ./config/install.sh ]; then
    pwd
  fi
}

rc_files() {
  echo "$HOME/.zshrc"
  echo "$HOME/.bashrc"
  echo "$HOME/.profile"
}

add_path() {
  case ":$PATH:" in
    *":$PREFIX/bin:"*) return ;;
  esac
  wrote=0
  for rc in $(rc_files); do
    [ -e "$rc" ] || continue
    if ! grep -q "$MARK" "$rc" 2>/dev/null; then
      printf '\n%s\nexport PATH="%s/bin:$PATH"\n' "$MARK" "$PREFIX" >> "$rc"
    fi
    echo "added $PREFIX/bin to PATH in $rc"
    wrote=1
  done
  if [ "$wrote" -eq 0 ]; then
    printf '%s\nexport PATH="%s/bin:$PATH"\n' "$MARK" "$PREFIX" >> "$HOME/.profile"
    echo "added $PREFIX/bin to PATH in $HOME/.profile"
  fi
  echo "open a new shell, or run: export PATH=\"$PREFIX/bin:\$PATH\""
}

drop_path() {
  for rc in $(rc_files); do
    [ -f "$rc" ] || continue
    grep -q "$MARK" "$rc" 2>/dev/null || continue
    tmp="${rc}.ura-tmp"
    awk -v mark="$MARK" '
      $0 == mark { skip=1; next }
      skip && $0 ~ /^export PATH=/ { skip=0; next }
      { skip=0; print }
    ' "$rc" > "$tmp"
    mv "$tmp" "$rc"
    echo "removed PATH entry from $rc"
  done
}

install_bin() {
  mkdir -p "$PREFIX/bin"
  cp "$1" "$BIN"
  chmod +x "$BIN"
  echo "installed $BIN"
  add_path
  "$BIN" -version
}

binary_ok() {
  "$1" -version >/dev/null 2>&1
}

ensure_src() {
  local_repo=$(here_repo || true)
  if [ -n "$local_repo" ]; then
    SRC=$local_repo
    return
  fi
  need git
  if [ -d "$SRC/.git" ]; then
    git -C "$SRC" fetch --depth 1 origin main
    git -C "$SRC" checkout -q FETCH_HEAD
  else
    mkdir -p "$(dirname "$SRC")"
    git clone --depth 1 -b main "$REPO" "$SRC"
  fi
}

have_editors() {
  [ -f "$1/config/editors.sh" ] && [ -f "$1/editors/vim/syntax/ura.vim" ]
}

fetch_file() {
  dest=$1
  url=$2
  mkdir -p "$(dirname "$dest")"
  curl -fsSL -o "$dest" "$url"
}

fetch_editors() {
  dest=$1
  need curl
  echo "fetching editor files from $SITE"
  for rel in \
    config/editors.sh \
    editors/README.md \
    editors/lsp/ura-lsp \
    editors/vim/syntax/ura.vim \
    editors/vim/ftdetect/ura.vim \
    editors/vim/ftplugin/ura.vim \
    editors/nvim/ftdetect/ura.lua \
    editors/nvim/ftplugin/ura.lua \
    editors/emacs/ura-mode.el \
    editors/vscode/ura-lang-0.0.1.vsix
  do
    fetch_file "$dest/$rel" "$SITE/$rel"
  done
  chmod +x "$dest/config/editors.sh" "$dest/editors/lsp/ura-lsp"
}

install_editors() {
  [ "$EDITORS" -eq 1 ] || return
  local_repo=$(here_repo || true)
  if [ -n "$local_repo" ] && have_editors "$local_repo"; then
    URA_PREFIX="$PREFIX" sh "$local_repo/config/editors.sh"
    return
  fi
  ensure_src || true
  if have_editors "$SRC"; then
    URA_PREFIX="$PREFIX" sh "$SRC/config/editors.sh"
    return
  fi
  fetch_editors "$EDITORS_HOME"
  URA_PREFIX="$PREFIX" sh "$EDITORS_HOME/config/editors.sh"
}

source_build() {
  ensure_src
  if [ -n "$LLVM_WANT" ]; then
    LLVM_VERSION="$LLVM_WANT" make -C "$SRC" install
  else
    make -C "$SRC" install
  fi
  add_path
  if [ -x "$PREFIX/bin/ura" ]; then
    "$PREFIX/bin/ura" -version
  elif [ -x "$BIN" ]; then
    "$BIN" -version
  elif [ -x "$SRC/bin/ura" ]; then
    "$SRC/bin/ura" -version
  else
    echo "ura built; keep $PREFIX/bin on PATH"
  fi
}

uninstall() {
  if [ -e "$BIN" ] || [ -L "$BIN" ]; then
    rm -f "$BIN"
    echo "removed $BIN"
  else
    echo "no $BIN"
  fi
  drop_path
  local_repo=$(here_repo || true)
  if [ -n "$local_repo" ] && [ -f "$local_repo/config/editors.sh" ]; then
    URA_PREFIX="$PREFIX" sh "$local_repo/config/editors.sh" uninstall
  elif [ -f "$SRC/config/editors.sh" ]; then
    URA_PREFIX="$PREFIX" sh "$SRC/config/editors.sh" uninstall
  elif [ -f "$EDITORS_HOME/config/editors.sh" ]; then
    URA_PREFIX="$PREFIX" sh "$EDITORS_HOME/config/editors.sh" uninstall
  fi
  if [ -d "$EDITORS_HOME" ]; then
    rm -rf "$EDITORS_HOME"
  fi
  if [ -d "$SRC" ] && [ -z "$local_repo" ]; then
    rm -rf "$SRC"
    echo "removed $SRC"
  fi
}

while [ $# -gt 0 ]; do
  case "$1" in
    --uninstall) uninstall; exit 0 ;;
    --source) FROM_SOURCE=1 ;;
    --no-editors) EDITORS=0 ;;
    --llvm)
      shift
      LLVM_WANT=${1:-}
      [ -n "$LLVM_WANT" ] || { echo "missing --llvm version"; exit 1; }
      FROM_SOURCE=1
      ;;
    *)
      echo "unknown flag $1"
      exit 1
      ;;
  esac
  shift
done

echo "ura runs on Linux and macOS. Source builds use LLVM 12 to 23."

if [ "$FROM_SOURCE" -eq 1 ]; then
  source_build
  install_editors
  exit 0
fi

need curl
tmp=$(mktemp)
if curl -fsSL -o "$tmp" "$url" && binary_ok "$tmp"; then
  install_bin "$tmp"
  rm -f "$tmp"
  install_editors
  exit 0
fi
rm -f "$tmp"
echo "no working release binary at $url"
echo "falling back to a source build (LLVM 12 to 23)"
source_build
install_editors
