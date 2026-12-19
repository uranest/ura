#!/bin/sh
# Install or remove Ura.
# Default: download the release binary and put it on PATH.
#   curl -fsSL https://raw.githubusercontent.com/uranest/ura/main/install.sh | sh
# Source build:
#   curl -fsSL https://raw.githubusercontent.com/uranest/ura/main/install.sh | sh -s -- --source
# Remove:
#   curl -fsSL https://raw.githubusercontent.com/uranest/ura/main/install.sh | sh -s -- --uninstall
set -e

REPO="https://github.com/uranest/ura.git"
PREFIX="${URA_PREFIX:-$HOME/.local}"
SRC="${URA_SRC:-$HOME/.ura/src}"
BIN="$PREFIX/bin/ura"
MARK="# ura path"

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

uninstall() {
  if [ -e "$BIN" ] || [ -L "$BIN" ]; then
    rm -f "$BIN"
    echo "removed $BIN"
  else
    echo "no $BIN"
  fi
  drop_path
  if [ -d "$SRC" ]; then
    rm -rf "$SRC"
    echo "removed $SRC"
  fi
}

if [ "${1:-}" = "--uninstall" ]; then
  uninstall
  exit 0
fi

if [ "${1:-}" = "--source" ]; then
  need git
  need make
  need clang
  need lua
  if [ -d "$SRC/.git" ]; then
    git -C "$SRC" fetch --depth 1 origin main
    git -C "$SRC" checkout -q FETCH_HEAD
  else
    mkdir -p "$(dirname "$SRC")"
    git clone --depth 1 -b main "$REPO" "$SRC"
  fi
  ( cd "$SRC" && make install )
  add_path
  if [ -x "$HOME/.local/bin/ura" ]; then
    "$HOME/.local/bin/ura" -version
  elif [ -x "$BIN" ]; then
    "$BIN" -version
  else
    echo "ura built; keep $PREFIX/bin on PATH"
  fi
  exit 0
fi

need curl
tmp=$(mktemp)
if ! curl -fsSL -o "$tmp" "$url"; then
  rm -f "$tmp"
  echo "no release binary at $url"
  echo "build from source with: sh install.sh --source"
  exit 1
fi
install_bin "$tmp"
rm -f "$tmp"
