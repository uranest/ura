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

# http and db pull the rest through ura.lock. posix is listed because http uses it.
for name in cstd core json posix sqlite postgres http db; do
    clone_pkg "$name"
done

lua config/main.lua build
ln -sfn "$ROOT/bin/ura" "$HOME/.local/bin/ura"

for name in cstd core json posix sqlite postgres http db; do
    (cd "$HOME/.ura/deps/${name}@0.0.1" && "$ROOT/bin/ura" install)
done

lua config/main.lua tests
