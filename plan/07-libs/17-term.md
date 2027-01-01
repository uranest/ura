# Term

Local `~/.ura/deps/term@0.0.1` uses `hit({code, method, url, ms})`.

## Decision, 2026-12-28

Keep the banner and the status lines. `hit` takes an unnamed struct and uses `url`, same as HTTP.

```ura
use "@/core"
use "@/term"

fn main() i32:
    term::banner("backend", "HTTP API")
    term::ok("listen  http://127.0.0.1:8080")
    term::kv("store", "127.0.0.1:5432")
    term::info("watching .ura files")
    term::hit({code: 200, method: "GET", url: "/health", ms: 0})
    return 0
```

```text
term::banner(title, sub)
term::ok / info / warn / fail
term::kv(key, value)
term::hit({code, method, url, ms})
```

`ms` is how long the request took. Colour turns on when stdout is a terminal.

HTTP calls `term::ok` on listen and `term::hit` after each request. Those calls use this shape.
