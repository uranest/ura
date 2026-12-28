# Binaries

Three compiler executables exist. Only one is the product.

| File | Role | Source |
|---|---|---|
| `bin/ura` | The compiler on `PATH` | C in `src/c/` |
| `bin/ura-rewrite` | In-progress rewrite | Ura in `src/ura/`, built by `bin/ura` |
| `src/ura/urac2` | Leftover snapshot from 2026-12-22 | Old rewrite build, needs `libLLVM-15.so.1` |

`~/.local/bin/ura` points at `bin/ura`.

`tests` runs `bin/ura`. `tests2` builds `bin/ura-rewrite` and runs the same suite with it.

`urac2` is unused. Git ignores `src/ura/urac`, not `urac2`, so an autosync commit saved it.

## Decision, 2026-12-28

Delete `urac2`.
