#!/bin/sh
# GitHub Actions entry: clone the packages the recorded tests import,
# build the compiler with LLVM 12, then run the suite.
# Recorded LLVM IR matches LLVM 12. A newer LLVM fails the suite.
set -eu

ROOT=$(CDPATH= cd -- "$(dirname "$0")/../.." && pwd)
cd "$ROOT"

export LLVM_VERSION=12

mkdir -p "$HOME/.ura/deps" "$HOME/.local/bin"

#     newest version tag, else the default branch
pkg_version() {
    name=$1
    url="https://github.com/uranest/${name}.git"
    ver=$(git ls-remote --tags --refs "$url" | awk '{print $2}' | sed 's|^refs/tags/||' | grep -E '^[0-9]+(\.[0-9]+)*$' | sort -V | tail -n 1)
    if [ -z "$ver" ]; then
        ver=$(git ls-remote --symref "$url" HEAD | awk '/^ref:/ { sub("refs/heads/", "", $2); print $2; exit }')
    fi
    printf '%s' "$ver"
}

clone_pkg() {
    name=$1
    ver=$(pkg_version "$name")
    dest="$HOME/.ura/deps/${name}@${ver}"
    if [ ! -d "$dest/.git" ]; then
        git clone --depth 1 "https://github.com/uranest/${name}.git" "$dest"
        if git -C "$dest" rev-parse -q --verify "refs/tags/$ver" >/dev/null; then
            git -C "$dest" checkout -q "$ver"
        elif git -C "$dest" fetch --depth 1 origin "refs/tags/$ver:refs/tags/$ver"; then
            git -C "$dest" checkout -q "$ver"
        fi
    fi
    ln -sfn "$dest" "$HOME/.ura/deps/$name"
}

#     core/@/cstd -> ../../cstd@<tag>
#     cstd has no ura.lock, so link from the lock when the package has one
link_pkg() {
    name=$1
    ver=$(pkg_version "$name")
    dest="$HOME/.ura/deps/${name}@${ver}"
    lock="$dest/ura.lock"
    [ -f "$lock" ] || return 0
    mkdir -p "$dest/@"
    while read -r kind dep dep_ver rest; do
        [ "$kind" = dep ] || continue
        ln -sfn "../../${dep}@${dep_ver}" "$dest/@/$dep"
    done < "$lock"
}

# Current http uses core, cstd, and json. db uses sqlite and postgres.
for name in cstd core json sqlite postgres http db; do
    clone_pkg "$name"
done

for name in cstd core json sqlite postgres http db; do
    link_pkg "$name"
done

lua config/main.lua build
ln -sfn "$ROOT/bin/ura" "$HOME/.local/bin/ura"

lua config/main.lua tests
