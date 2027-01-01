# HTTP

Local `http@0.0.2` uses Client `new` then `connect()`, and `send({...})`. Server TLS is still later.

## Decision, 2026-12-28

The server listen API is already fine. The client needs a fix. Server TLS is still missing; see the 2026-12-31 note below.

```ura
use "@/core"
use "@/http"

app Http = Http::new()
app.get("/", req &Req) Res:
    return Res::ok().text("hi")
match app.listen(8080):
    case fail(why): io::fatal(why)
    case ok():

client Client = Client::new("127.0.0.1", 8080)
match client.connect():
    case fail(why): io::fatal(why)
    case ok():
match client.get("/health"):
    case fail(why): io::err(why.chars())
    case ok(reply): io::out(reply.body.chars())
```

```text
Http::new()                 make the app
app.listen(port)            serve

Client::new(host, port)     make the client, keep the target
client.connect()            dial
client.tls()                HTTPS
client.unix(path)           unix socket
```

The client and the app shut in the destructor. See [15-clean.md](15-clean.md).

`Req`, `Res`, and `Client` come from the library. See [04-names.md](04-names.md).

`app.listen` stays. It matches Server. `Client::tcp` / `unix` / `tls` go away. TLS and unix stay as methods.

## Decision, 2026-12-28: `client.send`

A request is an unnamed struct. This lives in the HTTP library. `test` does not build HTTP.

Ura names cannot contain `-`. Header fields use camelCase. The library writes the dashed name on the wire: `contentType` becomes `Content-Type`.

```ura
use "@/core"
use "@/http"
use "@/test"

fn runServer():
    app Http = Http::new()

    app.get("/", req &Req) Res:
        return Res::ok().text("hi")

    app.post("/echo", req &Req) Res:
        return Res::ok().text(req.body)

    match app.listen(8080):
        case fail(why): io::fatal(why)
        case ok():

fn main() i32:
    kids Pool = match Pool::process(1):
                case fail(why): return test::bail("pool", why)
                case ok(got): got
    @run kids:
        runServer()
    @end

    if not test::waitPort(8080, 5000):
        return test::bail("listen", "port 8080 did not open")

    client Client = Client::new("127.0.0.1", 8080)
    match client.connect():
        case fail(why): return test::bail("connect", why)
        case ok():

    home Reply = match client.send({
        method: "GET",
        url: "/",
        version: "1.1",
        host: "127.0.0.1",
        headers: {accept: "text/plain"}
    }):
        case fail(why): return test::bail("home", why)
        case ok(got): got

    test::same("home status", home.status as i32, 200)
    test::holds("home body", home.body, "hi")

    echo Reply = match client.send({
        method: "POST",
        url: "/echo",
        version: "1.1",
        host: "127.0.0.1",
        headers: {contentType: "text/plain"},
        body: {text: "abc"}
    }):
        case fail(why): return test::bail("echo", why)
        case ok(got): got

    test::same("echo status", echo.status as i32, 200)
    test::same("echo body", echo.body, "abc")

    return test::finish()    // the kids destructor stops the server
```

```text
client.send({method, url, version, host, headers, body})
headers.contentType     Content-Type on the wire
headers.accept          Accept on the wire
body.text               request body
```

`url` is the request target, such as `/` or `/echo`. `client.get` stays for a short GET.

Raw request text stays only for protocol tests that send broken HTTP on purpose.

Listen and each request print through term. See [17-term.md](17-term.md).

## Decision, 2026-12-31: server TLS and Windows

The client already speaks HTTPS with OpenSSL: `Http::Client::tls` or, after the API change, `client.tls()`. The server still listens on plain TCP. The README tells the app to put a proxy in front.

Want: the HTTP server can terminate TLS with the same OpenSSL libraries the client already links. The app gives a certificate and a key. A reverse proxy stays allowed.

```text
app.tls(cert, key)     optional; listen then speaks HTTPS
listen                 plain HTTP when tls was not set
```

Windows HTTP waits on the runtime in [03-runtime/01-platforms.md](../03-runtime/01-platforms.md): threads, mutex, cond, sockets, `fcntl`, and `poll`. Do that after the library API pass, and after `@if os("windows")` is in the libraries.

Cookies stay HttpOnly. `req.session` reads the cookie or Bearer. Sample frontends that read `document.cookie` are UraJS work. See [04-projects/01-open-bugs.md](../04-projects/01-open-bugs.md).
