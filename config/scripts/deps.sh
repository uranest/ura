#!/bin/sh
# make install: checks for LLVM (with clang) and Lua, offers to install the
# missing ones with the system's package manager, then builds bin/ura.
# make check (deps.sh check): only reports what is found or missing.
set -e
cd "$(dirname "$0")/../.."
MODE=${1:-install}
MISSING=0

ask() {
    printf '%s [y/n] ' "$1"
    read -r answer
    case "$answer" in
        y | Y | yes) return 0 ;;
        *) return 1 ;;
    esac
}

package_manager() {
    for manager in apt-get dnf pacman zypper apk brew; do
        if command -v "$manager" >/dev/null 2>&1; then
            echo "$manager"
            return
        fi
    done
}

install_packages() {
    case "$MANAGER" in
        apt-get) sudo apt-get install -y "$@" ;;
        dnf) sudo dnf install -y "$@" ;;
        pacman) sudo pacman -S --needed --noconfirm "$@" ;;
        zypper) sudo zypper install -y "$@" ;;
        apk) sudo apk add "$@" ;;
        brew) brew install "$@" ;;
    esac
}

llvm_major() {
    echo "$1" | cut -d. -f1
}

llvm_supported() {
    major=$(llvm_major "$1")
    [ "$major" -ge 12 ] && [ "$major" -le 23 ]
}

llvm_configs() {
    for config in $(command -v llvm-config 2>/dev/null) /usr/bin/llvm-config-* \
        /usr/lib/llvm-*/bin/llvm-config /usr/local/opt/llvm*/bin/llvm-config \
        /opt/homebrew/opt/llvm*/bin/llvm-config "$HOME"/.local/opt/llvm*/bin/llvm-config; do
        [ -x "$config" ] && echo "$config"
    done
}

has_llvm() {
    command -v clang >/dev/null 2>&1 || return 1
    for config in $(llvm_configs); do
        version=$("$config" --version 2>/dev/null) || continue
        llvm_supported "$version" && return 0
    done
    return 1
}

llvm_versions() {
    for config in $(llvm_configs); do
        version=$("$config" --version 2>/dev/null) || continue
        llvm_supported "$version" && echo "$version"
    done | sort -u | tr '\n' ' '
}

lua_name() {
    for name in lua lua5.4 lua5.3 lua5.5; do
        if command -v "$name" >/dev/null 2>&1; then
            echo "$name"
            return
        fi
    done
}

has_lua() {
    [ -n "$(lua_name)" ]
}

has_lld() {
    for found in $(command -v ld.lld ld64.lld 2>/dev/null) /usr/bin/ld.lld-* /usr/lib/llvm*/bin/ld.lld \
        /opt/homebrew/opt/lld/bin/ld64.lld /usr/local/opt/lld/bin/ld64.lld "$HOME"/.local/opt/*/bin/ld.lld; do
        [ -x "$found" ] && return 0
    done
    return 1
}

# require <name> <check> <apt-get> <dnf> <pacman> <zypper> <brew> <apk>
require() {
    name=$1
    check=$2
    if "$check"; then
        echo "$name: found"
        return
    fi
    if [ "$MODE" = check ]; then
        echo "$name: missing (make install offers to install it)"
        MISSING=1
        return
    fi
    if [ -z "$MANAGER" ]; then
        echo "$name is required and no package manager was found: install it, then run make install again"
        exit 1
    fi
    case "$MANAGER" in
        apt-get) packages=$3 ;;
        dnf) packages=$4 ;;
        pacman) packages=$5 ;;
        zypper) packages=$6 ;;
        brew) packages=$7 ;;
        apk) packages=$8 ;;
    esac
    if [ ! -t 0 ] && [ "${URA_YES:-}" != 1 ]; then
        echo "$name is required: install $packages with $MANAGER, then run make install again"
        exit 1
    fi
    if [ "${URA_YES:-}" != 1 ] && ! ask "$name is required but not installed. Install it with $MANAGER ($packages)?"; then
        echo "$name is required: install it, then run make install again"
        exit 1
    fi
    # shellcheck disable=SC2086
    install_packages $packages
}

MANAGER=$(package_manager)
echo "ura builds with LLVM 12 to 23; the recorded tests need LLVM 12 (make dev LLVM=12, or set-llvm 12 inside make dev)"
require "LLVM (with clang)" has_llvm "llvm-dev clang" "llvm-devel clang" "llvm clang" "llvm-devel clang" "llvm" "llvm-dev clang"
echo "  LLVM versions found: $(llvm_versions)"
require "lld" has_lld "lld" "lld" "lld" "lld" "lld" "lld"
require "Lua" has_lua "lua5.4" "lua" "lua" "lua54" "lua" "lua5.4"

if [ "$MODE" = check ]; then
    if [ -x bin/ura ]; then echo "bin/ura: built"; else echo "bin/ura: not built (make install)"; fi
    exit "$MISSING"
fi

"$(lua_name)" config/main.lua build
echo "ura is installed: ~/.local/bin/ura (keep that folder on PATH)"
echo "shell completion: answered by the installed ura (see build output)"
echo "dev shell: make dev"
