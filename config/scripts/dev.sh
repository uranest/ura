# dev.sh - source it to get the ura-lang commands in your shell:
#
#   source config/scripts/dev.sh
#
# Every command below just runs main.lua, which does the real work.
#
#   build [-D DEBUG=true]       rebuild bin/ura
#   tests [target] [number]     compile and check the tests
#   tests2 [target] [number]    build the rewrite compiler, then run the tests with it
#   platforms [arch|all] [target|libs|all] [number]
#                               build and test on another Linux architecture in Docker
#   record [target] [number]    (re)write ucg.md, llvm.md and output.md of the tests
#   copy <ura_file> <file> <description>
#   run <target> <number>       compile one test and run it
#   extension                   install editors from projects/apps/editors
#   set-llvm [version]          list the LLVMs, or use one in this shell (LLVM_VERSION)
#   update                      re-source this file
#
# Works when sourced from either bash or zsh. make dev starts bash with this
# file as its rcfile.

# started by make dev: load the user's bashrc first, and forget make's variables
if [ -n "$MAKELEVEL" ]; then
    [ -f "$HOME/.bashrc" ] && . "$HOME/.bashrc"
    URA_LANG_DEV=1
    unset MAKELEVEL MAKEFLAGS MFLAGS
fi

# where this file lives: bash and zsh report it differently when sourced
if [ -n "$ZSH_VERSION" ]; then
    _ura_self=$0
else
    _ura_self=${BASH_SOURCE[0]}
fi
URA_ROOT="$(cd "$(dirname "$_ura_self")/.." && pwd)"
URA_REPO="$(cd "$URA_ROOT/.." && pwd)"
URA_REPO_PARENT="$(dirname "$URA_REPO")"
unset _ura_self

# prompt path: relative to the repo's parent, so "ura-lang" then "ura-lang/src/c"
_ura_prompt_path() {
    case "$PWD" in
        "$URA_REPO"|"$URA_REPO"/*) printf '%s' "${PWD#"$URA_REPO_PARENT"/}" ;;
        *) printf '%s' "$PWD" ;;
    esac
}

# make dev: clone packages into ~/.ura/deps, symlink them into projects/libs/,
# clone editors, agent, and website from uranest, and the projects from
# mohammedhrima/ura-*, into projects/apps/. Existing folders stay.
# Clone failure does not stop make dev.
# local dep links (core/@/cstd -> ../../cstd) are created by `ura install`
#     newest version tag on the remote, else the default branch
_ura_remote_version() {
    local url=$1 ver
    ver=$(git ls-remote --tags --refs "$url" 2>/dev/null | awk '{print $2}' | sed 's|^refs/tags/||' | grep -E '^[0-9]+(\.[0-9]+)*$' | sort -V | tail -n 1)
    if [ -z "$ver" ]; then
        ver=$(git ls-remote --symref "$url" HEAD 2>/dev/null | awk '/^ref:/ { sub("refs/heads/", "", $2); print $2; exit }')
    fi
    printf '%s' "$ver"
}

_ura_link_libs() {
    local name ver src link dest url
    mkdir -p "$HOME/.ura/deps" "$URA_REPO/projects/libs" "$URA_REPO/projects/apps"
    for name in core cstd graphics http json docker db orm sqlite postgres cuda gpu opencl vulkan llvm ai llama mongo test; do
        link="$HOME/.ura/deps/$name"
        dest="$URA_REPO/projects/libs/$name"
        url="git@github.com:uranest/${name}.git"
        ver=$(_ura_remote_version "$url")
        [ -n "$ver" ] || continue
        src="$HOME/.ura/deps/${name}@${ver}"
        if [ ! -d "$src" ]; then
            printf 'clone %s\n' "$name"
            if git clone -q "$url" "$src"; then
                git -C "$src" rev-parse -q --verify "refs/tags/$ver" >/dev/null && git -C "$src" checkout -q "$ver"
                printf 'cloned %s\n' "$name"
            else
                printf 'clone failed: %s\n' "$name"
            fi
        else
            printf 'skip %s\n' "$name"
        fi
        [ -d "$src" ] || continue
        if [ -d "$link" ] && [ ! -L "$link" ]; then
            :
        else
            ln -sfn "$src" "$link"
        fi
        if [ -d "$dest" ] && [ ! -L "$dest" ]; then
            continue
        fi
        ln -sfn "$link" "$dest"
    done
    for name in agent editors booking calc chatroom donut Raytracer pacman snake tetris raycaster website lantern study speed; do
        dest="$URA_REPO/projects/apps/$name"
        url="git@github.com:uranest/${name}.git"
        case "$name" in
            booking|calc|chatroom|donut|pacman|snake|tetris|raycaster|lantern|study)
                url="git@github.com:mohammedhrima/ura-${name}.git"
                ;;
            Raytracer)
                url="git@github.com:mohammedhrima/ura-raytracer.git"
                ;;
            speed)
                url="git@github.com:mohammedhrima/ura-speed.git"
                ;;
        esac
        if [ -e "$dest" ]; then
            printf 'skip %s\n' "$name"
            continue
        fi
        printf 'clone %s\n' "$name"
        if git clone -q "$url" "$dest"; then
            printf 'cloned %s\n' "$name"
        else
            printf 'clone failed: %s\n' "$name"
        fi
    done
}
[ -n "$URA_LANG_DEV" ] && _ura_link_libs

# bin/ on PATH, so `ura` is callable by name (once, even when re-sourced)
URA_BIN_DIR="$(cd "$URA_ROOT/.." && pwd)/bin"
case ":$PATH:" in
    *":$URA_BIN_DIR:"*) ;;
    *) PATH="$URA_BIN_DIR:$PATH" ;;
esac
export PATH

# prompt: "(ura-lang) " in green, once; the make dev shell gets a short prompt
if [ -z "$URA_LANG_PS1_SET" ]; then
    URA_LANG_PS1_SET=1
    if [ -n "$URA_LANG_DEV" ]; then
        if [ -n "$ZSH_VERSION" ]; then
            PS1="%F{green}(ura-lang)%f %1~ %# "
        else
            PS1='\[\033[0;32m\](ura-lang)\[\033[0m\] $(_ura_prompt_path) \$ '
        fi
    elif [ -n "$ZSH_VERSION" ]; then
        PS1="%F{green}(ura-lang)%f $PS1"
    else
        PS1="\[\033[0;32m\](ura-lang) \[\033[0m\]$PS1"
    fi
fi

# the commands
build()     { lua "$URA_ROOT/main.lua" build "$@"; }
tests()     { lua "$URA_ROOT/main.lua" tests "$@"; }
tests2()    { lua "$URA_ROOT/main.lua" tests2 "$@"; }
platforms() { lua "$URA_ROOT/main.lua" platforms "$@"; }
record()    { lua "$URA_ROOT/main.lua" record "$@"; }
copy()      { lua "$URA_ROOT/main.lua" copy "$@"; }
run()       { lua "$URA_ROOT/main.lua" run "$@"; }
extension() { lua "$URA_ROOT/main.lua" extension "$@"; }

# no version: list the LLVMs; with one: check it, then use it in this shell
set-llvm() {
    if [ -z "$1" ]; then
        lua "$URA_ROOT/main.lua" set-llvm
        return
    fi
    lua "$URA_ROOT/main.lua" set-llvm "$1" || return 1
    export LLVM_VERSION="$1"
}

update() { source "$URA_ROOT/scripts/dev.sh"; }

printf '\033[0;32m(ura-lang)\033[0m ready — commands: build, tests, tests2, platforms, record, copy, run, extension, set-llvm, update\n'
