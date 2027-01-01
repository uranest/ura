# Compiler

| # | File | What |
|--:|---|---|
| 01 | [01-binaries.md](01-binaries.md) | `ura`, `ura-rewrite`; `urac2` is gone |
| 02 | [02-native.md](02-native.md) | `lib()`, LLVM, package `native/` hunt |
| 03 | [03-macros.md](03-macros.md) | `@if os("linux")` is in the compiler and in the local libraries |
| 04 | [04-rewrite.md](04-rewrite.md) | `src/ura`, `src/ura/c/`, `tests2` |
| 05 | [05-branch.md](05-branch.md) | Checkout is `dev`; `fallback-operator` is gone |
| 06 | [06-link.md](06-link.md) | User compile links with `lld` |
| 07 | [07-clean.md](07-clean.md) | `operator clean` may return nothing or `Status`; C compiler does this |
| 08 | [08-structs.md](08-structs.md) | Overloads on different unnamed structs; C compiler does this |
| 09 | [09-empty.md](09-empty.md) | `T[]` null check is `x == []`; rewrite still uses the address cast |
| 10 | [10-question.md](10-question.md) | Postfix `?` unwraps the spec keep case; other cases return |
| 11 | [11-now.md](11-now.md) | Packs, spec operators, open `io::fatal` match, stopped 2027-01-01 |
