# Concept: `type` alias

Status: **done** — soft keyword `type Name = T` (transparent).

## Goal syntax

```ura
type Opt = Maybe<i32>
type Strings = Array<String>
type Status = Promise<i32>

a Opt = Opt::none()
b Opt = Opt::some(5)
s Strings
```

`Opt` ≡ `Maybe<i32>` for `same_type`, `::` cases, sizeof, match.

## Soft keyword

`type` is **not** a hard keyword — cstd uses param name `type` (`socket(..., type i32, ...)`).

Only `type Name =` (ID + `=`) becomes `TYPE_ALIAS`. Bare `type` stays a normal name.

## Where they live (next to the type / API)

| alias | means | file |
|---|---|---|
| `Status` | `Promise<i32>` | `core/spec.ura` (by Promise) |
| `Strings` | `Array<String>` | `core/os.ura` |
| `OptString` | `Maybe<String>` | `posix/process.ura` |
| `OptWait` | `Maybe<&JobWait>` | `core/pool.ura` |
| `Pixels` | `Array<Color>` | graphics `common/color.ura` |

## Compiler

| piece | job |
|---|---|
| soft parse in `parse_prime` | `type Name = T` → `TYPE_ALIAS` |
| `find_types` | mark alias names `is_type` |
| `ura_parse` `is_def` | keep aliases at top level (not script-main) |
| `analyze_type` | unwrap alias → target |
| `DOUBLE_DOTS` | `Opt::none()` via aliased spec/struct |
