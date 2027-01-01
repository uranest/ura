# Macros

Keep the current block form. Every `@if` check is a call: os, arch, library, binary.

## Decision, 2026-12-28

```ura
@if os("linux"):
@end

@if arch("x86_64"):
@end

@if lib("SDL2"):
@end

@if lib("LLVM-12"):
@end

@if bin("clang"):
@end

@if bin("llvm-config"):
@end
```

```text
os("linux" | "macos" | "windows")
arch("x86_64" | "arm64" | ...)
lib("SDL2")          shared C library, any LLVM version
bin("clang")         executable on PATH
```

`and` / `or` / `not` stay:

```ura
@if os("linux") and lib("SDL2"):
@end

@if not bin("docker"):
@end
```

No `URA_LIBC`. `lib("LLVM-12")` finds that LLVM itself.

The old forms go away:

```text
@if os == "linux"
@if arch == "x86_64"
@if has("SDL2")
```

## Implemented, 2026-12-28

The C compiler accepts only the call form. Tests and the ura README use it.

## Done locally, 2026-12-31

Local libraries under `~/.ura/deps` now write `os("linux")`, `os("macos")`, and `os("windows")`. That includes `cstd`, `core`, and the other packages that used the old form. The same conversion is on `ansible`, the website samples, and `projects/apps/agent/LANGUAGE.md`.

Those library edits sit on uncommitted `macros` branches. `cstd` was first, because the other packages load it.
