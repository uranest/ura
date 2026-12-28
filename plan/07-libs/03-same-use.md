# Same use for every library

Every library should start and run the same way.

## Decision, 2026-12-28: databases

The app does not build `Login` by hand. The live step is `connect`.

```ura
db Type = Type::new(...)
db.user(...)          // only when that database needs an account
match db.connect():
    case fail(why): ...
    case ok():
```

The db destructor runs when `db` leaves the scope. See [15-clean.md](15-clean.md).

```ura
db Sqlite = Sqlite::new("app.db")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

db Postgres = Postgres::new("app", "127.0.0.1", 5432)
db.user("ura", "secret")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

db Clickhouse = Clickhouse::new("default", "127.0.0.1", 8123)
db.user("default", "")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

db Mongo = Mongo::new("app", "mongodb://127.0.0.1:27017")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():
```

`Mongo::Db` becomes `Mongo`, named like `Postgres` and `Sqlite`.

`Db` and `Orm` follow the same calls.

```ura
db Db = Db::new(Db::Driver::SQLITE, "app.db")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

db Db = Db::new(Db::Driver::POSTGRES, "app", "127.0.0.1", 5432)
db.user("ura", "secret")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():
```

`Login` stays inside the library.

## Same shape for the other libraries

`new` makes the value. Methods fill it. `connect` goes live when the value talks to something outside. The destructor ends it.

### docker

Decision, 2026-12-28. Details in [07-docker.md](07-docker.md).

`Image::new(name)`, `Container::new(name, image)` or `Container::new(name, image, opts)`. Extras sit in an unnamed struct: `bind`, `ports` with `host` / `guest`, `volumes` with `name` / `path`, `env` with `key` / `value`, `cmd`, and `temp`. `start` becomes `connect`. `temp: True` lets the destructor stop and remove it.

### http

Decision, 2026-12-28. Details in [06-http.md](06-http.md).

The server is already fine: `Http::new()` then `app.listen(port)`. The client becomes `Client::new(host, port)` then `client.connect()`. A full request is `client.send({method, url, version, host, headers, body})`. Header names are camelCase, such as `contentType`. `Req`, `Res`, and `Client` come from the library.

### graphics

Decision, 2026-12-28. Details in [10-graphics.md](10-graphics.md).

`Window::open` stays. Event and pixels live on `Window`. The app writes `win.pixel({x, y}, color)`.

### llama

Decision, 2026-12-28. Details in [11-llama.md](11-llama.md).

`Llama::open` stays. One `ask` is one reply. Conversation lives in `Ai`.

### ai

Decision, 2026-12-28. Details in [12-ai.md](12-ai.md).

`Ai::new(backend)` then `open` with an unnamed struct. Conversation uses `send({mode, text})`, plus `system`, `user`, and `agent`.

### gpu

Decision, 2026-12-28. Details in [14-gpu.md](14-gpu.md).

`Gpu::open` stays. One call goes live. The destructor ends it. Vulkan, OpenCL, and CUDA follow `Gpu`.

### json, llvm, csv, core values

These stay local values. `new` is enough. No `connect`. JSON details are in [09-json.md](09-json.md). CSV `parse` takes text or a `File`; see [13-csv.md](13-csv.md). llvm details are in [19-llvm.md](19-llvm.md).

```ura
body Json = Json::new({
    Image: "postgres:16",
    AttachStdout: True
})
llvm LLVM = LLVM::new("hello")
name String = String::new("ura")
color Color = Color::new(255, 0, 0, 255)
```

### core resources

File, Socket, Server, Process, Thread, Array, Address, Mutex, Cond, and destructor decisions are in [01-core.md](01-core.md).

```ura
file File = match File::open("notes.txt", "rw"):
            case ok(got): got

sock Socket = match Socket::new("127.0.0.1", 6667):
              case ok(got): got
sock.connect()

server Server = match Server::open(6667):
                case ok(got): got

server Server = match Server::new(6667):
                case ok(got): got
server.listen()

kids Pool = match Pool::process(1):
            case fail(why): io::fatal(why)
            case ok(got): got
@run kids:
    runServer()
@end
kids.wait()

workers Pool = match Pool::thread(2):
               case fail(why): io::fatal(why)
               case ok(got): got
@run workers:
    io::out("job\n")
@end
workers.wait()

io::out($"{names.size()}\n")
```

## Today

sqlite, postgres, and mongo start with `Type::open`. db starts with `new`, then `open`. The decisions above replace those. Each library's own file is listed in [00-index.md](00-index.md).
