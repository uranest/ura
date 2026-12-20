# ura bash completion — installed under
#   ~/.local/share/bash-completion/completions/ura
# (bash-completion v2 loads that path automatically)

_ura() {
    local cur prev
    COMPREPLY=()
    cur="${COMP_WORDS[COMP_CWORD]}"
    prev="${COMP_WORDS[COMP_CWORD-1]}"

    local cmds="init install update remove list run -help -version -h -v"
    local flags="-tokens -ast -oast -ucg -oucg -ll -oll -san -O -O0 -O1 -O2 -O3 -Os -Oz -live -help -version -h -v"

    if [[ ${COMP_CWORD} -eq 1 ]]; then
        if [[ ${cur} == -* ]]; then
            COMPREPLY=( $(compgen -W "${flags}" -- "${cur}") )
        else
            COMPREPLY=( $(compgen -W "${cmds}" -- "${cur}") )
            COMPREPLY+=( $(compgen -f -X '!*.ura' -- "${cur}") )
            COMPREPLY+=( $(compgen -d -- "${cur}") )
        fi
        return 0
    fi

    case "${COMP_WORDS[1]}" in
    install|update|remove)
        if [[ ${COMP_CWORD} -eq 2 ]]; then
            local names=""
            if [[ -f ura.lock ]]; then
                names=$(awk '/^dep / { print $2 }' ura.lock 2>/dev/null)
            fi
            COMPREPLY=( $(compgen -W "${names}" -- "${cur}") )
        fi
        ;;
    init)
        COMPREPLY=( $(compgen -W "--dep" -- "${cur}") )
        COMPREPLY+=( $(compgen -d -- "${cur}") )
        ;;
    list|-help|-version|-h|-v)
        ;;
    *)
        if [[ ${cur} == -* ]]; then
            COMPREPLY=( $(compgen -W "${flags}" -- "${cur}") )
        else
            COMPREPLY=( $(compgen -f -X '!*.ura' -- "${cur}") )
            COMPREPLY+=( $(compgen -d -- "${cur}") )
        fi
        ;;
    esac
    return 0
}

complete -F _ura ura
