# Link without clang

Still planning.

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
