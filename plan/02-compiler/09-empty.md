# Empty array `[]`

Still planning. The C-shaped rewrite in `src/ura/c/` still uses the address cast.

## Decision, 2026-12-31

`[]` is the null pointer for a `T[]`. A C call that can fail returns that.

```ura
real char[] = cstd::realpath(path.chars() as char[], [] as char[])
if real == []:
    return path
```

`real == []` compares the pointer. A live `realpath` keeps the string. A missing path takes the `[]` branch.

Same check:

```ura
empty char[]
if real == empty:
    return path

if real == ([] as char[]):
    return path
```

`src/ura/c/files.ura` already writes `fp == empty` after `fopen`. The older rewrite writes `wantText == []`.

The rewrite must use that form. This form compares two locals and never sees the C pointer:

```ura
if ((&real) as i8[]) == ((&empty) as i8[]):
```

`&real` is the address of the local. `&empty` is the address of the other local. Those two slots stay different even when `real` is `[]`.

Places that still use the address cast for a `T[]`:

```text
src/ura/c/files.ura     realpath2, home2
src/ura/c/libs.ura      getenv PATH, LLVM_VERSION
```

`null` is not a name in this compiler. Write `[]`.

## Later

`&T == []` is a different check. Today that comparison crashes the compiler. Ref identity in `src/ura/c/mem.ura` stays until that spelling is written.
