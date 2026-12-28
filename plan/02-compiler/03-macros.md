# Macros

Keep the current block form. The worry is the `@if` checks: os, library, binary, installed tool.

## Now

```ura
@if os == "linux":
@end

@if arch == "x86_64":
@end

@if has("SDL2"):
@end

@if has("LLVM-12"):
@end
```

`os` and `arch` are names. Libraries use `has("lib")`. There is no check for a binary on `PATH`. LLVM version is stuffed into the library name.

## Decision, 2026-12-28

Keep the current block form. Use one call shape for every `@if` check:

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

Same idea for every machine question:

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
