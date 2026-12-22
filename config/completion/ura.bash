# ura bash completion — installed under
#   ~/.local/share/bash-completion/completions/ura
# (bash-completion v2 loads that path automatically)

_ura() {
    local cur prev
    COMPREPLY=()
    cur="${COMP_WORDS[COMP_CWORD]}"
    prev="${COMP_WORDS[COMP_CWORD-1]}"

    local cmds="init install update upgrade remove list run -help --help -version --version -h --h -v --v"
    local flags="-tokens --tokens -ast --ast -oast --oast -ucg --ucg -oucg --oucg -ll --ll -oll --oll -san --san -O --O -O0 --O0 -O1 --O1 -O2 --O2 -O3 --O3 -Os --Os -Oz --Oz -live --live -o --o -help --help -version --version -h --h -v --v"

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
        COMPREPLY=( $(compgen -W "--dep --agent -dep -agent" -- "${cur}") )
        COMPREPLY+=( $(compgen -d -- "${cur}") )
        ;;
    upgrade|list|-help|--help|-version|--version|-h|--h|-v|--v)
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
