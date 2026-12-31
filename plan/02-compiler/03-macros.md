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

## Left, 2026-12-31

Installed libraries still write `@if os == "windows"` and `@if os == "macos"`. That includes `cstd`, `core`, and others under `~/.ura/deps` and `projects/libs`. The current compiler rejects that form.

Move those files to `os("windows")` before more library or Windows work. `cstd` is first, because the other packages load it.
