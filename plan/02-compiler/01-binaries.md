# Binaries

Only `bin/ura` is the product. The rewrite is still in progress.

| File | Role | Source |
|---|---|---|
| `bin/ura` | The compiler on `PATH` | C in `src/c/` |
| `bin/ura-rewrite` | In-progress rewrite | Ura in `src/ura/`, built by `bin/ura` |

`~/.local/bin/ura` points at `bin/ura`.

`tests` runs `bin/ura`. `tests2` builds `bin/ura-rewrite` and runs the same suite with it.

## Decision, 2026-12-28

Delete `urac2`.

## Now, 2026-12-31

`src/ura/urac2` is gone. `src/ura/c/` is still in the tree. The live rewrite is `src/ura/compiler`, not the C-shaped split in [04-rewrite.md](04-rewrite.md).
