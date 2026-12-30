#!/bin/sh
# Installer tests for Linux. Windows and macOS use the same checks through
# config/tests/install.ps1 and this script on Darwin.
set -e

ROOT=$(CDPATH= cd -- "$(dirname "$0")/../.." && pwd)
REAL_HOME=$(getent passwd "$(id -un)" | cut -d: -f6)
PASS=0
FAIL=0
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

ok() {
  PASS=$((PASS + 1))
  echo "ok  $1"
}

bad() {
  FAIL=$((FAIL + 1))
  echo "FAIL  $1"
}

expect() {
  name=$1
  shift
  if "$@"; then ok "$name"; else bad "$name"; fi
}

echo "installer tests in $TMP"
echo "os $(uname -s) $(uname -m)"

expect "site install.sh hosted copy" test -f "$ROOT/install.sh"
expect "site install.ps1 hosted copy" test -f "$ROOT/install.ps1"
EDITORS_SRC="$ROOT/projects/apps/editors"
if [ ! -f "$EDITORS_SRC/install.sh" ]; then
  EDITORS_SRC="$TMP/editors"
  mkdir -p "$EDITORS_SRC"
  curl -fsSL -o "$TMP/ura-editors.tar.gz" "https://uranest.github.io/website/editors/ura-editors.tar.gz"
  tar -xzf "$TMP/ura-editors.tar.gz" -C "$EDITORS_SRC"
fi
expect "vsix packaged for the installer" test -f "$EDITORS_SRC/ura-lang-0.5.0.vsix" -o -f "$EDITORS_SRC/vscode/ura-lang-0.5.0.vsix"

# LLVM 12 to 23 is the supported source-build range.
if sh "$ROOT/config/scripts/deps.sh" check | grep -q "LLVM 12 to 23"; then
  ok "source install names LLVM 12 to 23"
else
  bad "source install names LLVM 12 to 23"
fi

found=0
for config in "$HOME/.local/opt/llvm-12/bin/llvm-config" \
  /usr/lib/llvm-18/bin/llvm-config /usr/lib/llvm-21/bin/llvm-config \
  /usr/bin/llvm-config; do
  [ -x "$config" ] || continue
  ver=$("$config" --version)
  major=$(echo "$ver" | cut -d. -f1)
  if [ "$major" -ge 12 ] && [ "$major" -le 23 ]; then
    found=$((found + 1))
    echo "llvm $ver at $config"
  fi
done
if [ "$found" -gt 0 ]; then ok "found a supported LLVM"; else bad "found a supported LLVM"; fi

# Isolated HOME: editor files, lsp wrapper, uninstall.
export HOME="$TMP/home"
export URA_PREFIX="$TMP/prefix"
export URA_SKIP_VSCODE=1
mkdir -p "$HOME" "$URA_PREFIX/bin"
PATH="$URA_PREFIX/bin:$PATH"
export PATH

sh "$EDITORS_SRC/install.sh"
expect "vim syntax" test -f "$HOME/.vim/syntax/ura.vim"
expect "nvim ftplugin" test -f "$HOME/.config/nvim/ftplugin/ura.lua"
expect "emacs mode" test -f "$HOME/.emacs.d/ura/ura-mode.el"
expect "ura-lsp wrapper" test -x "$URA_PREFIX/bin/ura-lsp"
expect "lsp server extracted" test -f "$HOME/.local/share/ura/lsp/extension/out/server/src/server.js"

printf 'fn main() i32:\n    return 0\n' > "$TMP/hello.ura"

if command -v vim >/dev/null 2>&1; then
  vim -N -u NONE -i NONE -n \
    --cmd "set runtimepath^=$HOME/.vim" \
    --cmd "filetype on" \
    --cmd "syntax on" \
    -c "edit $TMP/hello.ura" \
    -c "redir! > $TMP/vim-ft.txt" \
    -c "echo &filetype" \
    -c "redir END" \
    -c "qa!" >/dev/null 2>&1
  ft=$(tr -d '\r\n' < "$TMP/vim-ft.txt")
  if [ "$ft" = ura ]; then ok "vim filetype ura"; else bad "vim filetype ura (got '$ft')"; fi
else
  echo "skip vim (not installed)"
fi

if command -v nvim >/dev/null 2>&1; then
  ft=$(nvim --headless -u NONE -i NONE \
    --cmd "set runtimepath^=$HOME/.config/nvim" \
    -c "filetype on" \
    -c "edit $TMP/hello.ura" \
    -c "lua io.write(vim.bo.filetype)" \
    -c "qa!" 2>/dev/null | tr -d '\r')
  if [ "$ft" = ura ]; then ok "nvim filetype ura"; else bad "nvim filetype ura (got '$ft')"; fi
else
  echo "skip nvim (not installed)"
fi

if command -v emacs >/dev/null 2>&1; then
  if emacs --batch -l "$HOME/.emacs.d/ura/ura-mode.el" \
    --eval "(progn (find-file \"$TMP/hello.ura\") (unless (eq major-mode 'ura-mode) (kill-emacs 1)))"; then
    ok "emacs ura-mode"
  else
    bad "emacs ura-mode"
  fi
else
  echo "skip emacs (not installed); mode file is in place"
  expect "emacs file present without emacs" test -f "$HOME/.emacs.d/ura/ura-mode.el"
fi

if command -v node >/dev/null 2>&1; then
  set +e
  timeout 2 sh -c "sleep 5 | \"$URA_PREFIX/bin/ura-lsp\"" >/dev/null 2>"$TMP/lsp.err"
  lsp_status=$?
  set -e
  if grep -qi "cannot find module\|missing\|required" "$TMP/lsp.err"; then
    bad "ura-lsp starts"
    cat "$TMP/lsp.err"
  elif [ "$lsp_status" -eq 0 ] || [ "$lsp_status" -eq 124 ]; then
    ok "ura-lsp starts"
  else
    bad "ura-lsp starts (exit $lsp_status)"
    cat "$TMP/lsp.err"
  fi
else
  bad "node is required for ura-lsp"
fi

# Fake VS Code and Cursor CLIs: the installer must call --install-extension
# even when those names are the only editors on PATH.
mkdir -p "$TMP/fakebin"
for name in code cursor; do
  cat > "$TMP/fakebin/$name" <<EOF
#!/bin/sh
printf '%s\n' "\$*" >> "$TMP/$name.log"
EOF
  chmod +x "$TMP/fakebin/$name"
done
PATH="$TMP/fakebin:$URA_PREFIX/bin:$PATH"
export PATH
unset URA_SKIP_VSCODE
sh "$EDITORS_SRC/install.sh" > "$TMP/editors-vsix.log"
expect "code install-extension" grep -q -- "--install-extension" "$TMP/code.log"
expect "cursor install-extension" grep -q -- "--install-extension" "$TMP/cursor.log"
expect "vsix copied for editors" test -f "$HOME/.local/share/ura/ura-lang-0.5.0.vsix"
export URA_SKIP_VSCODE=1

sh "$EDITORS_SRC/install.sh" uninstall
expect "uninstall removes vim syntax" test ! -f "$HOME/.vim/syntax/ura.vim"
expect "uninstall removes ura-lsp" test ! -x "$URA_PREFIX/bin/ura-lsp"

# Source compiler: hello with each LLVM present in 12..23.
# Restore the real HOME so the local Lua 5.4 wrapper and toolchains resolve.
HOME=$REAL_HOME
export HOME
hello_src="$TMP/hello-build.ura"
printf 'fn main() i32:\n    return 0\n' > "$hello_src"
built=0
for major in 12 13 14 15 16 17 18 19 20 21 22 23; do
  config=""
  for cand in "$REAL_HOME/.local/opt/llvm-$major/bin/llvm-config" \
    "/usr/lib/llvm-$major/bin/llvm-config" \
    "/usr/bin/llvm-config-$major" \
    "/usr/local/opt/llvm@$major/bin/llvm-config" \
    "/opt/homebrew/opt/llvm@$major/bin/llvm-config"; do
    [ -x "$cand" ] && config=$cand && break
  done
  [ -n "$config" ] || continue
  echo "building compiler with LLVM $major ($config)"
  if LLVM_CONFIG="$config" lua "$ROOT/config/main.lua" build >"$TMP/build-$major.log" 2>&1; then
    out="$TMP/hello-$major"
    if "$ROOT/bin/ura" "$hello_src" -o "$out" >"$TMP/hello-$major.log" 2>&1 && "$out"; then
      ok "LLVM $major compiles hello"
      built=$((built + 1))
    else
      bad "LLVM $major compiles hello"
      tail -20 "$TMP/hello-$major.log"
    fi
  else
    bad "LLVM $major builds the compiler"
    tail -20 "$TMP/build-$major.log"
  fi
done

if [ "$built" -eq 0 ]; then
  bad "at least one LLVM 12-23 build"
else
  ok "tested $built LLVM version(s)"
fi

# Put the recorded-test compiler back on LLVM 12 when that toolchain exists.
if [ -x "$REAL_HOME/.local/opt/llvm-12/bin/llvm-config" ]; then
  HOME=$REAL_HOME LLVM_CONFIG="$REAL_HOME/.local/opt/llvm-12/bin/llvm-config" lua "$ROOT/config/main.lua" build >/dev/null
  echo "restored compiler to LLVM 12"
fi

echo "$PASS passed, $FAIL failed"
[ "$FAIL" -eq 0 ]
