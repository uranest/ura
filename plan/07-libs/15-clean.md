# Destructor: `operator clean`

Local libraries now shut in `operator clean`. Postgres, Clickhouse, Http, Client, Gpu, and Kid have destructors.

## Decision, 2026-12-28

App code does not call `close()`. `operator clean` is the destructor. It runs when the value leaves the scope. The library writes the shut there.

`operator clean` can return nothing, or return `Status`. The library picks the form.

```ura
operator clean (list &Array<T>):
    list.clear()

operator clean (file &File) Status:
    if file.live == False:
        return Status::ok()
    if cstd::close(file.fd) < 0:
        return Status::fail(errnoText($"close {file.path}"))
    file.fd = -1
    file.live = False
    return Status::ok()
```

```ura
use "@/core"

fn main() i32:
    file File = match File::open("notes.txt", "r"):
                case fail(why): io::fatal(why)
                case ok(got): got

    text String = match file.readfull():
                  case fail(why): io::fatal(why)
                  case ok(got): got
    io::out(text.chars())
    return 0
```

When `main` ends, the file destructor runs. If close failed, the compiler drops that `Status`. The program still ends. For this path the app does not care if close failed.

An early shut is a smaller block. The value dies at the end of that block.

The C compiler now allows `operator clean` to return nothing or `Status`. See [02-compiler/07-clean.md](../02-compiler/07-clean.md).

Every resource that had `close()` follows this rule: File, Socket, Server, Pool, Window, Sqlite, Postgres, Clickhouse, Mongo, Db, Orm, Http, Docker, Llama, Ai, Gpu, Vulkan, OpenCL, Cuda, Kid.

## Missing destructors

Decision, 2026-12-28. These have no `operator clean` today:

```text
Socket  Server  Postgres  Clickhouse  Db  Orm  Http  Container
```

Each one gets `operator clean` and an `operator =` that moves ownership, so only one value closes the resource.

```ura
operator = (left &Socket, right &Socket):
    left.close()
    left.fd = right.fd
    right.fd = -1

operator clean (sock &Socket):
    sock.close()
```

An empty `Socket` starts at `fd = -1`, because `0` is a real fd.

`Container` only cleans up when `temp: True` is set. See [07-docker.md](07-docker.md).
