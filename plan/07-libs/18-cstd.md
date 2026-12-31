# cstd

Still planning. No library code changes until this is implemented.

## Decision, 2026-12-28

`cstd` stays the C names. Apps use `File`, `Socket`, and `io`. Libraries sit in between and turn a C number or pointer into `Status` or `Promise`.

Library code talks to C:

```ura
use "@/cstd"

fd i32 = cstd::open(path.chars(), flags)
if fd < 0:
    return Promise::fail("open failed")
```

App code talks to Ura:

```ura
use "@/core"

file File = match File::open("notes.txt", "r"):
            case fail(why): io::fatal(why)
            case ok(got): got
```

```ura
use "@/core"

sock Socket = match Socket::new("127.0.0.1", 6667):
              case fail(why): io::fatal(why)
              case ok(got): got
match sock.connect():
    case fail(why): io::fatal(why)
    case ok():
```

Math can stay on `cstd`:

```ura
use "@/cstd"

x f64 = cstd::sin(cstd::PI / 2.0)
```

```text
cstd     protos only: malloc, close, socket, sin
core     File, Socket, io
app      File::open, Socket::new, io::out
```

No File, Socket, or Status wrappers inside cstd. ISO C works on linux, macOS, and Windows. Unix calls stay in `unix/`. Windows calls stay in `windows/`.

## Left, 2026-12-31

`cstd` still writes `@if os == "windows"`. The compiler now wants `os("windows")`. Change that form first. See [02-compiler/03-macros.md](../02-compiler/03-macros.md).

Windows socket and thread protos stay C names. Core wraps them. Do not add a POSIX shim in `cstd` until the Windows runtime is planned against this file and [03-runtime/01-platforms.md](../03-runtime/01-platforms.md).
