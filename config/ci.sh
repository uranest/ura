#!/bin/sh
# GitHub Actions entry: clone the packages the recorded tests import,
# build the compiler with LLVM 12, then run the suite.
# Recorded LLVM IR matches LLVM 12. A newer LLVM fails the suite.
set -eu

ROOT=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
cd "$ROOT"

export LLVM_VERSION=12

mkdir -p "$HOME/.ura/deps" "$HOME/.local/bin"

clone_pkg() {
    name=$1
    dest="$HOME/.ura/deps/${name}@0.0.1"
    if [ ! -d "$dest/.git" ]; then
        git clone --depth 1 "https://github.com/uranest/${name}.git" "$dest"
    fi
    ln -sfn "$dest" "$HOME/.ura/deps/$name"
}

#     core/@/cstd -> ../../cstd@0.0.1
#     cstd has no ura.lock, so link from the lock when the package has one
link_pkg() {
    name=$1
    dest="$HOME/.ura/deps/${name}@0.0.1"
    lock="$dest/ura.lock"
    [ -f "$lock" ] || return 0
    mkdir -p "$dest/@"
    while read -r kind dep ver rest; do
        [ "$kind" = dep ] || continue
        ln -sfn "../../${dep}@${ver}" "$dest/@/$dep"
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
