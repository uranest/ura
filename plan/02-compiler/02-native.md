# Native libraries

Implemented on 2026-12-28 in the compiler. App Makefiles that still set `URA_LIBC` are listed in [00-index.md](../00-index.md).

Ura must find C libraries on its own. The user should not set `URA_LIBC`.

Support every LLVM version the machine has, on linux, macOS, and Windows.

This machine is weak. Prefer small checks. Use a container or VM only when an OS cannot be tested here, and keep that light.

## What `has()` does

```ura
@if has("LLVM"):
    use "./bindings"
@else:
    use "./missing"
@end
```

`has("lib")` looks for a shared library: `.so`, `.dylib`, or `.dll`.

## Decision, 2026-12-28

| Want | Meaning |
|---|---|
| All LLVM versions | `has("LLVM")` and `has("LLVM-N")` for each installed LLVM |
| All operating systems | same hunt on linux, macOS, Windows |
| No `URA_LIBC` | compiler, rewrite, and `tests2` find LLVM without that env var |
| Weak machine | no heavy parallel builds, no big VM farm |

## This machine, 2026-12-28

| Check | Result |
|---|---|
| `has("LLVM")` | true, system LLVM 18 / 21 / 22 |
| `has("LLVM-18")` `LLVM-21` `LLVM-22` | true |
| `has("LLVM-12")` | false today |
| local LLVM 12 | `~/.local/opt/llvm-12`, static `.a` only |
| sqlite postgres graphics vulkan opencl | found |
| cuda | missing |
| mongo | looks for `mongoc-1.0`; this Ubuntu ships mongoc2 |
| llama | missing until `make native` builds it |
| `@/llvm` sample | compiled, ran, linked `libLLVM.so.22.1` |

Today `has("LLVM-12")` fails because the local LLVM 12 is static, and because search dirs skip `~/.local/opt/llvm-*`. The rewrite build currently papers over that with `URA_LIBC=bin/llvm-12`. That workaround goes away.

## Hunt to build

1. Ask `llvm-config`, `llvm-config-N`, and common prefixes for each LLVM.
2. Search user-local folders such as `~/.local/opt/llvm-N/lib`.
3. If LLVM is static, treat it as found and link the `.a` files. Do not require a fake `libLLVM-N.so`.
4. Same hunt on macOS and Windows.
5. Other packages keep `make` / `native.sh`, but the compiler should find the library without `URA_LIBC`.

## Package `native/` folders

Decision, 2026-12-28. The compiler searches each package's `native/` folder itself. The built program also finds those libraries when it runs.

`URA_LIBC` leaves these files:

```text
README.md    http, postgres, sqlite, mongo, llama
native.sh    those five, plus llvm, graphics, vulkan, opencl, cuda
```

New wording:

```text
README       make puts the C library in ./native, and ura finds it there.
native.sh    C library ready in <package>/native
```

## mongo

Decision, 2026-12-28. Support both `mongoc-1.0` with `bson-1.0` and `mongoc2` with `bson2`. Use whichever pair is installed, and prefer `mongoc2` when both are there. The bindings handle any API differences between them.

cuda and llama are missing on this machine because the driver or build is absent.
