# Ura libraries

Same layout in every library. `config` becomes `.config`.

## Pattern

```text
http/
  _.ura
  request/
    _.ura
    parse/
    send/
  response/
    _.ura
    status/
    mime/
    body/
    wire/
  conn/
    _.ura
    io/
    tcp/
    unix/
  client/
    _.ura
    call/
    parse/
      _.ura
      chunk.ura
  server/
    _.ura
    route/
    listen/
```

```ura
// http/_.ura
use "./response"
use "./request"
use "./conn"
use "./client"
use "./server"
```

```ura
use "@/http"

fn main() i32:
    client Client = Client::unix("/var/run/docker.sock")
    match client.get("/_ping"):
        case ok(reply):
            io::out(reply.body.chars())
        case fail(why):
            io::err(why.chars())
        case pending():
    return 0
```

Rules:

- Root `_.ura` is the package entry.
- Every other `.ura` lives in a folder.
- One folder per module, with `_.ura` inside it.
- Helpers stay next to that `_.ura`.
- Apps use `@/core`. Libraries may call `@/cstd`.
- Delete the old `<name>.ura` after the move. A local `use "./array"` prefers `array.ura` over `array/_.ura`.
- A helper that needs a sibling module uses `../name`.

## Libraries

```text
core/          _.ura  types/ memory/ container/ sys/
cstd/          _.ura  iso/ unix/ windows/
               iso: base.ura errno.ura text/ lib/
                    text: char.ura string.ura wchar.ura
                    lib: stdio.ura stdlib.ura math.ura time.ura
               unix: fs/ sys/ net/
                    fs: io.ura stat.ura dir.ura mem.ura
                    sys: proc.ura thread.ura load.ura
                    net: socket.ura dns.ura
               windows: crt.ura load.ura net/
json/          _.ura  node/
http/          _.ura  request/ response/ conn/ client/ server/
docker/        _.ura  engine/ container/
               engine: sock/ http/ stream/ image/ container/
                    http: reply.ura
                    stream: bytes.ura
                    image: pull.ura
                    container: body.ura create.ura life.ura exec.ura
               container: run.ura port.ura wait.ura
db/            _.ura  query/ driver/
orm/           _.ura  col/ query/ store/ table/ schema/ join/
               query: ident.ura quote.ura mark.ura pack.ura sql/ json/
               store: open.ura add.ura migrate.ura
               table: col.ura copy.ura out.ura read/ write/
               schema: new.ura copy.ura type.ura read.ura
               join: new.ura sql.ura read.ura out.ura
sqlite/        _.ura  bindings/ conn/
postgres/      _.ura  bindings/ conn/
graphics/      _.ura  common/ sdl2/ raylib/ opengl/
llvm/          _.ura  bindings/ ref/ module/
               module: type.ura func.ura data.ura mem.ura
                       flow.ura math.ura cast.ura life.ura
cuda/          _.ura  bindings/ device/
opencl/        _.ura  bindings/ device/
vulkan/        _.ura  bindings/ adapter/ device/ session/
               adapter: list.ura read.ura rank.ura
gpu/           _.ura  device/
               device: open.ura life.ura
```

## Core

```text
core/
  _.ura
  types/                 Maybe, Promise, Status, Mem, errnoText
  memory/
    raw/
    heap/
  container/
    array/               _.ura view.ura edit.ura mem.ura
    string/              _.ura view.ura edit.ura ops.ura fmt.ura
    range/
    map/                 _.ura view.ura edit.ura mem.ura tree/
    set/                 _.ura view.ura edit.ura
  sys/
    io/
    os/
    pool/
    fs/                  File, Stat, open.ura io.ura, mod fs
    net/                 Address, Socket, Server
                         socket: bind.ura io.ura
                         server: setup.ura
    time/                Clock, sleep, now
    process/             Process, life.ura run.ura env/
```

`use "@/core"` imports the whole package.

## File

Python-style methods on `File`. Lives in `core/sys/fs`, so apps never call `cstd`.

Open in one step. The name says what happens to the path.

```ura
use "@/core"

fn main() i32:
    file File = match File::open("notes.txt"):
                case ok(got):
                    got
                case fail(why):
                    io::err(why.chars())
                    return 1
                case pending():
                    return 1

    match file.readfull():
        case ok(text):
            io::out(text.chars())
        case fail(why):
            io::err(why.chars())
        case pending():
    file.close()
    return 0
```

| Call | Does |
|---|---|
| `File::open(path)` | open an existing file for read |
| `File::new(path)` | create or replace, then write |
| `File::append(path)` | open for write at the end |
| `file.read(size)` | read up to `size` bytes |
| `file.readline()` | read one line |
| `file.readfull()` | read the whole file |
| `file.write(text)` | write, or add at the end if opened with `append` |
| `file.close()` | close the file |

Directory work stays off `File`: `fs::exists`, `fs::mkdir`, `fs::remove`, `fs::rename` live in `mod fs`.

## After

When this work is finished, return to the Ura rewrite in `src/ura`.
