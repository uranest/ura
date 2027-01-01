# Test

Local `~/.ura/deps/test@0.0.1` uses `serve({cmd, port, ms})`, `run({cmd})`, and `Kid`.

## Decision, 2026-12-28

Keep the check calls. `serve` takes an unnamed struct. `cmd` is the program to start. `port` is where it should listen. `ms` is how many milliseconds to wait for that port.

```ura
use "@/core"
use "@/http"
use "@/test"

kid Kid = match test::serve({cmd: "./app", port: 8080, ms: 5000}):
          case fail(why): return test::bail("start", why)
          case ok(got): got

client Client = Client::new("127.0.0.1", 8080)
match client.connect():
    case fail(why): return test::bail("connect", why)
    case ok():

home Reply = match client.send({
    method: "GET",
    url: "/",
    version: "1.1",
    host: "127.0.0.1"
}):
    case fail(why): return test::bail("home", why)
    case ok(got): got

test::same("home status", home.status as i32, 200)
test::holds("home body", home.body, "hi")
return test::finish()
```

```text
test::group / same / holds / lacks / check / status / skip / finish
test::serve({cmd, port, ms})     Promise<Kid>, start cmd, wait for port up to ms
test::run({cmd})                 Promise<Kid>, start cmd
test::talk                      raw bytes, for broken HTTP only
```

`5000` ms is 5 seconds. If `./app` does not listen on `8080` in that time, `serve` fails.

`Process` stays inside test. The app holds a `Kid`, and the `Kid` destructor stops the child. `Process`, `isChild`, and `test::stop` stay out of app code. See [15-clean.md](15-clean.md).

HTTP tests use `client.send({...})`. See [06-http.md](06-http.md). `test::talk` stays for protocol tests that send broken HTTP on purpose.

`same` also takes `i32`. `home.status` is an enum, so it is passed as `home.status as i32`.

`test::run` starts the command on linux, macOS, and Windows.

## Decision, 2026-12-28: tests for every library

Every library gets a `tests/` folder that uses `test`. These have none today:

```text
core  cstd  cuda  db  docker  gpu  graphics  json
llvm  opencl  orm  postgres  sqlite  term  vulkan
```

`test` depends on `core`, so `core` and `cstd` keep `test` out of their own `ura.lock`. Their tests load it from `tests/`.
