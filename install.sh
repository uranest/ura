#!/bin/sh
# Install or remove Ura on Linux and macOS.
# Default: install the tools ura needs, download the release binary, put it on PATH,
# install editor support. URA_YES=1 answers yes to every question.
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
  i386|i486|i586|i686) arch=i686 ;;
  armv6l|armv7l|armv8l|armhf) arch=arm ;;
  ppc64el) arch=ppc64le ;;
esac

asset="ura-${os}-${arch}"
url="${URA_RELEASE_URL:-https://github.com/uranest/ura/releases/latest/download/${asset}}"

need() {
  command -v "$1" >/dev/null 2>&1 || {
    echo "missing $1"
    exit 1
  }
}

# curl | sh keeps stdin busy, so questions read the terminal
ask() {
  [ "${URA_YES:-}" = 1 ] && return 0
  if ! (exec < /dev/tty) 2>/dev/null; then
    echo "$1: no terminal to ask, run again with URA_YES=1"
    return 1
  fi
  printf '%s [y/n] ' "$1" > /dev/tty
  read -r answer < /dev/tty || return 1
  case "$answer" in
    y|Y|yes) return 0 ;;
    *) return 1 ;;
  esac
}

has() {
  command -v "$1" >/dev/null 2>&1
}

package_manager() {
  for manager in apt-get dnf pacman zypper apk brew; do
    if has "$manager"; then
      echo "$manager"
      return
    fi
  done
}

ensure_brew() {
  [ "$os" = darwin ] || return 0
  for brew in /opt/homebrew/bin/brew /usr/local/bin/brew; do
    if ! has brew && [ -x "$brew" ]; then
      PATH="$(dirname "$brew"):$PATH"
    fi
  done
  has brew && return 0
  ask "Homebrew is missing. Install it?" || { echo "Homebrew is needed to install the tools ura uses"; exit 1; }
  NONINTERACTIVE=1 /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
  PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
}

install_packages() {
  manager=$(package_manager)
  root=""
  if [ "$(id -u)" -ne 0 ] && [ "$manager" != brew ]; then
    root=sudo
  fi
  case "$manager" in
    apt-get) $root apt-get update -q && $root apt-get install -y "$@" ;;
    dnf) $root dnf install -y "$@" ;;
    pacman) $root pacman -S --needed --noconfirm "$@" ;;
    zypper) $root zypper install -y "$@" ;;
    apk) $root apk add "$@" ;;
    brew) brew install "$@" ;;
  esac
}

has_lld() {
  if [ "$os" = darwin ]; then
    has ld64.lld && return 0
    has brew && [ -x "$(brew --prefix lld 2>/dev/null)/bin/ld64.lld" ] && return 0
    has brew && [ -x "$(brew --prefix llvm 2>/dev/null)/bin/ld64.lld" ] && return 0
    return 1
  fi
  has ld.lld && return 0
  for found in /usr/bin/ld.lld-* /usr/lib/llvm*/bin/ld.lld; do
    [ -x "$found" ] && return 0
  done
  return 1
}

has_runtime() {
  if [ "$os" = darwin ]; then
    xcrun --show-sdk-path >/dev/null 2>&1
    return
  fi
  for found in /usr/lib/crt1.o /usr/lib64/crt1.o /usr/lib/*/crt1.o /lib/crt1.o; do
    [ -f "$found" ] && return 0
  done
  return 1
}

has_lua() {
  has lua || has lua5.4 || has lua5.3 || has lua5.5
}

has_llvm() {
  has clang || return 1
  for config in "$(command -v llvm-config || true)" /usr/bin/llvm-config-* /usr/lib/llvm*/bin/llvm-config \
    /usr/local/opt/llvm*/bin/llvm-config /opt/homebrew/opt/llvm*/bin/llvm-config "$HOME"/.local/opt/llvm*/bin/llvm-config; do
    [ -x "$config" ] && return 0
  done
  return 1
}

# want <name> <check> <apt-get> <dnf> <pacman> <zypper> <apk> <brew>
want() {
  name=$1
  check=$2
  shift 2
  if $check; then
    return 0
  fi
  case "$MANAGER" in
    apt-get) packages=$1 ;;
    dnf) packages=$2 ;;
    pacman) packages=$3 ;;
    zypper) packages=$4 ;;
    apk) packages=$5 ;;
    brew) packages=$6 ;;
    *) echo "missing $name: install it, then run this again"; exit 1 ;;
  esac
  MISSING="$MISSING $name"
  PACKAGES="$PACKAGES $packages"
}

# Installs what ura needs to compile and fetch packages; source adds the build tools.
ensure_tools() {
  ensure_brew
  MANAGER=$(package_manager)
  MISSING=""
  PACKAGES=""
  if [ "$os" = darwin ] && ! has_runtime; then
    ask "The macOS SDK is missing. Install the Xcode command line tools?" || exit 1
    xcode-select --install || true
    echo "run this again once the Xcode command line tools are installed"
    exit 1
  fi
  want curl "has curl" curl curl curl curl curl curl
  want git "has git" git git git git git git
  want lld has_lld lld lld lld lld lld lld
  want "C runtime" has_runtime libc6-dev glibc-devel glibc glibc-devel musl-dev ""
  if [ "${1:-}" = source ]; then
    want make "has make" make make make make make make
    want LLVM has_llvm "llvm-dev clang" "llvm-devel clang" "llvm clang" "llvm-devel clang" "llvm-dev clang" llvm
    want Lua has_lua lua5.4 lua lua lua54 lua5.4 lua
  fi
  [ -n "$PACKAGES" ] || return 0
  ask "ura needs:$MISSING. Install them with $MANAGER?" || { echo "install$MISSING, then run this again"; exit 1; }
  # shellcheck disable=SC2086
  install_packages $PACKAGES
}

completion_dir() {
  echo "${XDG_DATA_HOME:-$HOME/.local/share}"
}

install_completion() {
  data=$(completion_dir)
  "$BIN" -complete bash >/dev/null 2>&1 || return 0
  mkdir -p "$data/bash-completion/completions" "$data/zsh/site-functions"
  "$BIN" -complete bash > "$data/bash-completion/completions/ura"
  "$BIN" -complete zsh > "$data/zsh/site-functions/_ura"
  echo "installed shell completion in $data"
}

here_repo() {
  self=$0
  case "$self" in
    /*) dir=$(dirname "$self") ;;
    *) dir=$(pwd) ;;
  esac
  if [ -f "$dir/Makefile" ] && [ -f "$dir/config/scripts/deps.sh" ]; then
    echo "$dir"
    return
  fi
  if [ -f ./Makefile ] && [ -f ./config/scripts/deps.sh ]; then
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
  rm -f "$BIN"
  cp "$1" "$BIN"
  chmod +x "$BIN"
  echo "installed $BIN"
  add_path
  install_completion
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
  ask "Download the ura sources from $REPO?" || exit 1
  if [ -d "$SRC/.git" ]; then
    git -C "$SRC" fetch --depth 1 origin main
    git -C "$SRC" checkout -q FETCH_HEAD
  else
    mkdir -p "$(dirname "$SRC")"
    git clone --depth 1 -b main "$REPO" "$SRC"
  fi
}

editors_script() {
  root=$1
  if [ -f "$root/projects/apps/editors/install.sh" ]; then
    echo "$root/projects/apps/editors/install.sh"
    return
  fi
  if [ -f "$root/install.sh" ] && [ -d "$root/vim" ]; then
    echo "$root/install.sh"
  fi
}

run_editors() {
  script=$(editors_script "$1")
  [ -n "$script" ] || return 1
  shift
  URA_PREFIX="$PREFIX" sh "$script" "$@"
}

fetch_editors() {
  dest=$1
  need curl
  need tar
  ask "Download editor support from $SITE?" || { echo "skipped editor support"; exit 0; }
  echo "fetching editor files from $SITE"
  tmp=$(mktemp)
  curl -fsSL -o "$tmp" "$SITE/editors/ura-editors.tar.gz"
  rm -rf "$dest"
  mkdir -p "$dest"
  tar -xzf "$tmp" -C "$dest"
  rm -f "$tmp"
}

install_editors() {
  [ "$EDITORS" -eq 1 ] || return
  local_repo=$(here_repo || true)
  if [ -n "$local_repo" ] && run_editors "$local_repo"; then
    return
  fi
  fetch_editors "$EDITORS_HOME"
  run_editors "$EDITORS_HOME"
}

source_build() {
  ensure_tools source
  ensure_src
  if [ -n "$LLVM_WANT" ]; then
    LLVM_VERSION="$LLVM_WANT" URA_PREFIX="$PREFIX" URA_YES=1 make -C "$SRC" install
  else
    URA_PREFIX="$PREFIX" URA_YES=1 make -C "$SRC" install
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
  data=$(completion_dir)
  rm -f "$data/bash-completion/completions/ura" "$data/zsh/site-functions/_ura"
  local_repo=$(here_repo || true)
  if [ -n "$local_repo" ] && run_editors "$local_repo" uninstall; then
    :
  elif [ -f "$EDITORS_HOME/install.sh" ]; then
    run_editors "$EDITORS_HOME" uninstall
  elif [ -f "$SRC/config/editors.sh" ]; then
    URA_PREFIX="$PREFIX" sh "$SRC/config/editors.sh" uninstall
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

case "$os" in
  linux|darwin) ;;
  *) echo "install.sh supports Linux and macOS; on Windows use install.ps1"; exit 1 ;;
esac
echo "installing ura for $os $arch. Source builds use LLVM 12 to 23."

if [ "$FROM_SOURCE" -eq 1 ]; then
  source_build
  install_editors
  exit 0
fi

ensure_tools
need curl
ask "Download ura from $url?" || exit 1
tmp=$(mktemp)
if curl -fsSL -o "$tmp" "$url"; then
  chmod +x "$tmp"
  if binary_ok "$tmp"; then
    install_bin "$tmp"
    rm -f "$tmp"
    install_editors
    exit 0
  fi
fi
rm -f "$tmp"
echo "no working release binary at $url"
echo "falling back to a source build (LLVM 12 to 23)"
source_build
install_editors
