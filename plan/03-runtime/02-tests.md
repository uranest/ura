# Tests

Implemented on 2026-12-28. The complex tests live in `programs/programs.md`.

## Now, 2027-01-01

Language tests `197`–`206` cover spec operators and passed on this machine. Pack tests `builtins` 056, 057, and 061 passed after packs became `T[]`, and those three recordings still match. Pack `args.size` and passing a pack to a list param work. Many older recordings fail here because core dumps now mention extra types such as `Promise<Mutex>`, and because pack dumps now show `args T[]` with a hidden `args.n`. Re-record on LLVM 12 before treating the full suite as green.

## Now, 2026-12-31

`tests/` has `lang/`, `errors/`, `packages/`, and `programs/`. Empty numbered folders still sit beside them, plus leftover `tests/install`. Drop those empty folders. Duplicate basics are still listed below. Suites on macOS, Windows, and other arches are still not recorded as run.

Opening `tests/` on 2026-12-28 showed 14 folders. Each topic was a folder that held one `.md` file plus its recordings.

```text
01-basics  02-arrays  03-structs  04-templates
05-modules 06-builtins 07-language 08-errors
11-literals 13-libc 14-containers 15-http
16-db  install
```

The suite has **976** entries. `01-basics` alone has 222.

## Better tree

Keep four folders. Put the test files inside them. Do not keep a folder per topic.

```text
tests/
  lang/
    basics.md  arrays.md  structs.md  templates.md
    modules.md  builtins.md  language.md  literals.md
    libc.md  containers.md
  errors/
    parser.md  tokens.md  names.md  arrays.md
  packages/
    http.md  db.md
  programs/
    (new complex tests)
```

Opening `tests/` then shows:

```text
lang  errors  packages  programs
```

Opening `lang/` shows files, not another row of folders.

`install/` moves to `config/tests/`. See [../06-config/01-layout.md](../06-config/01-layout.md).

The runner already accepts a folder or a file name:

```text
lua config/main.lua tests lang
lua config/main.lua tests lang/basics
lua config/main.lua tests basics
lua config/main.lua tests errors/parser 1
lua config/main.lua tests programs
```

A test number still needs one file, because numbers restart in each file.

## Small tests and complex tests

Keep one small test per feature, so a failure still names the broken check. Drop duplicate basics. Add complex programs in `programs/`.

```text
packages     core + json + http in one program
macros       os / lib / bin checks
specs        match and ?
apps         a short path through a real package
```

A complex test that fails does not say which feature broke. The small tests stay for that.

## Duplicates to drop later

```text
024  if: if / elif / else chain
033  if: basic if/elif/else chain

037  while: count to 10
046  while: basic while loop

038  while: break
047  while: break
```

## Suite on each OS and arch

```text
linux     this machine     suite runs here
macOS     not tested
Windows   install.ps1 exists; suite not run
x86_64    this machine
arm64     not tested
```

The compiler suite and every library test run on each OS and each claimed arch.

Decision, 2026-12-28. The exact `.ucg.md` and `.llvm.md` recordings stay on one reference setup. Every other setup checks that each program builds and gives the recorded output and status.

```text
LLVM 12, linux, x86_64     ucg, llvm, output, status
any other setup            output, status
```

```text
LLVM_VERSION=12 lua config/main.lua build
LLVM_VERSION=12 lua config/main.lua tests
LLVM_VERSION=12 lua config/main.lua tests2
```

## Order, when we implement

1. Move installer tests into `config/tests/`.
2. Flatten into `lang/`, `errors/`, `packages/`, `programs/`.
3. Drop duplicate basics.
4. Add the complex tests in `programs/`.
5. Re-run `tests` and `tests2`.
6. Then run the compiler suite and every library test on each OS and each arch.

## VMs for other platforms

Decision, 2026-12-28.

Test Windows, macOS, `riscv64`, and the other architectures in VMs or emulators such as QEMU. The Windows compiler code has only been syntax-checked so far.

The Linux architectures run locally in Docker with QEMU, one at a time and on at most 2 cores:

```text
lua config/main.lua platforms riscv64
lua config/main.lua platforms all
lua config/main.lua platforms s390x libs
lua config/main.lua platforms s390x all
```

`libs` runs each library's `tests/_.ura`, and `all` runs the whole suite and `libs`.

Windows and macOS still need a machine or VM.
