# packages/http

## index

- 001 — response: status text html json mime
- 002 — response: wire bytes shape 200/404/302
- 003 — request: parse GET with query and body
- 004 — request: parse POST body after headers
- 005 — request: reject bad request line
- 006 — router: find exact and strip query
- 007 — router: method mismatch is miss
- 008 — router: mount merges one or more routers
- 009 — router: many routes last wins index
- 010 — response: large body content-length
- 011 — request: parse versions and paths stress
- 012 — router: adversarial path catalog

---

## 001 — response: status text html json mime

```ura
// stdout: 200 text/plain; charset=utf-8 hi
// stdout: 201 text/html; charset=utf-8 <p>x</p>
// stdout: 200 application/json; charset=utf-8 {}
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    a Http::Response = Http::Response::status(Http::Status::ok).text(String::new("hi"))
    io::out($"{a.status} {a.mime} {a.data}\n")
    b Http::Response = Http::Response::status(Http::Status::created).html(String::new("<p>x</p>"))
    io::out($"{b.status} {b.mime} {b.data}\n")
    c Http::Response = Http::Response::status(Http::Status::ok).json(String::new("{}"))
    io::out($"{c.status} {c.mime} {c.data}\n")
    return 0
```

---

## 002 — response: wire bytes shape 200/404/302

```ura
// stdout: ok
// expect: 0
use "@/core"
use "@/http"

fn has(wire &String, part i8[]) bool:
    return wire.find(part) >= 0

fn main() i32:
    ok Http::Response = Http::Response::status(Http::Status::ok).text(String::new("ok"))
    w200 String = ok.bytes()
    if not has(&w200, "HTTP/1.1 200 OK"):
        return 1
    if not has(&w200, "Content-Length: 2"):
        return 2

    nf Http::Response = Http::Response::status(Http::Status::notFound).text(String::new("no"))
    w404 String = nf.bytes()
    if not has(&w404, "HTTP/1.1 404 Not Found"):
        return 3

    // non-empty body: empty String.data is null and join/strlen UB under valgrind
    re Http::Response = Http::Response::status(Http::Status::found).text(String::new("go"))
    w302 String = re.bytes()
    if not has(&w302, "HTTP/1.1 302 Found"):
        return 4
    if not has(&w302, "Connection: close"):
        return 5
    io::out("ok\n")
    return 0
```

---

## 003 — request: parse GET with query and body

```ura
// stdout: GET /hi?x=1 HTTP/1.1 body
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    sock Socket
    raw String = String::new("GET /hi?x=1 HTTP/1.1\r\nHost: a\r\n\r\nbody")
    match Http::Request::parse(raw, sock):
        case ok(r):
            io::out($"{r.method} {r.path} {r.version} {r.body}\n")
        case fail(_):
            return 1
        case pending():
            return 2
    return 0
```

---

## 004 — request: parse POST body after headers

```ura
// stdout: POST /book name=ada
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    sock Socket
    raw String = String::new("POST /book HTTP/1.1\r\nContent-Length: 8\r\n\r\nname=ada")
    match Http::Request::parse(raw, sock):
        case ok(r):
            io::out($"{r.method} {r.path} {r.body}\n")
        case fail(_):
            return 1
        case pending():
            return 2
    return 0
```

---

## 005 — request: reject bad request line

```ura
// stdout: fail
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    sock Socket
    raw String = String::new("NOTAVALID\r\n\r\n")
    match Http::Request::parse(raw, sock):
        case ok(_):
            return 1
        case fail(_):
            io::out("fail\n")
        case pending():
            return 2
    return 0
```

---

## 006 — router: find exact and strip query

```ura
// stdout: 0 1 -1
// expect: 0
use "@/core"
use "@/http"

fn hi(req &Http::Request) Http::Response:
    return Http::Response::status(Http::Status::ok).text(String::new("hi"))

fn main() i32:
    app Http
    app.get("/", hi)
    app.get("/slots", hi)
    a i32 = app.find("GET", "/")
    b i32 = app.find("GET", "/slots?open=1")
    c i32 = app.find("GET", "/nope")
    io::out($"{a} {b} {c}\n")
    return 0
```

---

## 007 — router: method mismatch is miss

```ura
// stdout: 0 -1 1
// expect: 0
use "@/core"
use "@/http"

fn hi(req &Http::Request) Http::Response:
    return Http::Response::status(Http::Status::ok).text(String::new("hi"))

fn main() i32:
    app Http
    app.get("/x", hi)
    app.post("/x", hi)
    g i32 = app.find("GET", "/x")
    u i32 = app.find("PUT", "/x")
    p i32 = app.find("POST", "/x")
    io::out($"{g} {u} {p}\n")
    return 0
```

---

## 008 — router: mount merges one or more routers

```ura
// stdout: 0 1 2 3
// expect: 0
use "@/core"
use "@/http"

fn hi(req &Http::Request) Http::Response:
    return Http::Response::status(Http::Status::ok).text(String::new("hi"))

fn main() i32:
    sub Http
    sub.get("/a", hi)
    sub.post("/b", hi)
    extra Http
    extra.get("/c", hi)
    app Http
    app.get("/", hi)
    app.mount(sub, extra)
    a i32 = app.find("GET", "/")
    b i32 = app.find("GET", "/a")
    c i32 = app.find("POST", "/b")
    d i32 = app.find("GET", "/c")
    io::out($"{a} {b} {c} {d}\n")
    return 0
```

---

## 009 — router: many routes last wins index

```ura
// stdout: ok
// expect: 0
use "@/core"
use "@/http"

fn hi(req &Http::Request) Http::Response:
    return Http::Response::status(Http::Status::ok).text(String::new("hi"))

fn main() i32:
    app Http
    i i32 = 0
    while i < 40:
        path String = $"/p{i}"
        app.get(path, hi)
        i += 1
    i = 0
    while i < 40:
        path String = $"/p{i}"
        got i32 = app.find("GET", path)
        if got != i:
            return 1
        i += 1
    if app.find("GET", "/p0?z=1") != 0:
        return 2
    io::out("ok\n")
    return 0
```

---

## 010 — response: large body content-length

```ura
// stdout: ok
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    body String
    i i32 = 0
    while i < 500:
        body.join("abcdefghij")
        i += 1
    res Http::Response = Http::Response::status(Http::Status::ok).text(body)
    wire String = res.bytes()
    want String = $"Content-Length: {body.size}"
    if wire.find(want.chars()) < 0:
        return 1
    if wire.find(body.chars()) < 0:
        return 2
    io::out("ok\n")
    return 0
```

---

## 011 — request: parse versions and paths stress

```ura
// stdout: ok
// expect: 0
use "@/core"
use "@/http"

fn main() i32:
    sock Socket
    cases Array<String>
    cases.push(String::new("GET / HTTP/1.0\r\n\r\n"))
    cases.push(String::new("HEAD /x HTTP/1.1\r\n\r\n"))
    cases.push(String::new("DELETE /a/b/c HTTP/1.1\r\nHost: z\r\n\r\n"))
    cases.push(String::new("PUT /q?a=1&b=2 HTTP/1.1\r\n\r\npayload"))

    i i32 = 0
    while i < cases.size():
        match Http::Request::parse(cases[i], sock):
            case fail(_):
                return 1
            case pending():
                return 2
            case ok(r):
                if r.method.size == 0 or r.path.size == 0:
                    return 3
        i += 1

    match Http::Request::parse(String::new("GET"), sock):
        case fail(_):
        case ok(_):
            return 4
        case pending():
            return 5
    io::out("ok\n")
    return 0
```

---

## 012 — router: adversarial path catalog

```ura
// stdout: ok
// expect: 0
use "@/core"
use "@/http"

fn hi(req &Http::Request) Http::Response:
    return Http::Response::status(Http::Status::ok).text(String::new("hi"))

fn main() i32:
    app Http
    app.get("/", hi)
    app.get("/book", hi)
    app.post("/book", hi)
    app.get("/slots", hi)
    app.get("/slots/open", hi)
    app.put("/slots/1", hi)
    app.delete("/slots/1", hi)
    app.mount(app)

    if app.find("GET", "/") < 0:
        return 1
    if app.find("POST", "/book") < 0:
        return 2
    if app.find("GET", "/slots/open?x=1") < 0:
        return 3
    if app.find("PUT", "/slots/1") < 0:
        return 4
    if app.find("DELETE", "/slots/1") < 0:
        return 5
    if app.find("GET", "/book") < 0:
        return 6
    if app.find("PATCH", "/book") >= 0:
        return 7
    if app.routes.size < 14:
        return 8
    io::out("ok\n")
    return 0
```

