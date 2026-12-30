# Link without clang

Implemented on 2026-12-28 in `link_command` in `src/c/platform.c`.

## Now

When you compile a `.ura` file, `ura` already uses LLVM to write the object. Then it calls a hard-coded `clang` to link:

```c
argv[argc++] = "clang";
execvp("clang", argv);
```

`-san` writes a `.ll` file and still hands that file to `clang`.

Dev is different. Building `ura` itself from `src/c/` still uses `clang`. That stays.

## Decision, 2026-12-28

A user compile should not call `clang`. The LLVM built into `ura` writes the object, and `lld` links it with the C runtime files.

```text
dev, build ura from C     clang stays
user, ura main.ura        built-in LLVM, then lld
linux                     ld.lld, crt1.o, crti.o, crtn.o, libc
macOS                     ld64.lld, libSystem
Windows                   lld-link, C runtime and Windows import libs
```

The installer provides `lld` and those runtime files. `-san` needs the sanitizer runtime, so that path is settled during this work.

`llvm_link` also uses `fork` / `execvp`, which is unix-only. The same link path must work on Windows.

## Implemented

```text
linux        ld.lld, Scrt1.o, crti.o, crtn.o, libc, libgcc or compiler-rt when present
macOS        ld64.lld, the macOS SDK, libSystem
Windows      ld.lld in MinGW mode, MSYS2 crt2.o, compiler-rt or libgcc
-san         the built-in LLVM writes the object, lld links the address sanitizer runtime
s390x        needs lld 18 or newer
```

Windows uses `ld.lld` because `lld-link` can't link a `.dll` directly.
`-san` keeps its earlier behavior: the runtime is linked, and the functions are not instrumented.
