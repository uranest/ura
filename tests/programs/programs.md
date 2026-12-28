# programs/programs

## index

- 001 — packages: core, json and http serve a booking request
- 002 — macros: os, arch, lib and bin checks
- 003 — specs: a stack machine with match and ?
- 004 — apps: a book shop through db and json

---

## 001 — packages: core, json and http serve a booking request

```ura
// stdout: 201 {"name":"ada","seats":2}
// stdout: 400 {"error":"need name and seats"}
// stdout: 200 {"id":"7","view":"full"}
// stdout: 404 {"error":"no route"}
// expect: 0
use "@/core"
use "@/json"
use "@/http"

fn problem(res Http::Response, why String) Http::Response:
    doc Json = Json::object()
    doc.put("error", Json::text(why))
    return res.json(doc)

fn book(req &Http::Request) Http::Response:
    doc Json = match req.doc():
               case fail(e):   return problem(Http::Response::badRequest(), e)
               case pending(): return problem(Http::Response::badRequest(), "pending")
               case ok(got):   got
    if doc.miss(["name", "seats"]).size > 0:
        return problem(Http::Response::badRequest(), "need name and seats")
    saved Json = Json::object()
    saved.put("name", Json::text(doc.textAt("name")))
    saved.put("seats", Json::num(doc.numAt("seats")))
    return Http::Response::created().json(saved)

fn show(req &Http::Request) Http::Response:
    doc Json = Json::object()
    doc.put("id", Json::text(req.param("id")))
    doc.put("view", Json::text(req.query("view")))
    return Http::Response::ok().json(doc)

fn send(app &Http, method String, path String, body String) Http::Response:
    sock Socket
    raw String = $"{method} {path} HTTP/1.1\r\nContent-Length: {body.size}\r\n\r\n{body}"
    req Http::Request = match Http::Request::parse(raw, sock):
                        case fail(e):   return problem(Http::Response::badRequest(), e)
                        case pending(): return problem(Http::Response::badRequest(), "pending")
                        case ok(got):   got
    at i32 = app.bind(req.method, req.path, &req)
    if at < 0:
        return problem(Http::Response::notFound(), "no route")
    handler Handler = app.routes[at].h
    return handler(&req)

fn report(res Http::Response):
    io::out($"{res.status} {res.data}\n")

fn main() i32:
    app Http
    app.post("/book", book)
    app.get("/book/:id", show)

    order Json = Json::object()
    order.put("name", Json::text("ada"))
    order.put("seats", Json::num(2))
    report(send(&app, "POST", "/book", order.encode()))
    report(send(&app, "POST", "/book", "{\"name\":\"ada\"}"))
    report(send(&app, "GET", "/book/7?view=full", "{}"))
    report(send(&app, "DELETE", "/book", "{}"))
    return 0
```

---

## 002 — macros: os, arch, lib and bin checks

```ura
// stdout: known os
// stdout: known arch
// stdout: pointer width matches
// stdout: lib and bin found
// stdout: missing lib and bin skipped
// stdout: 3
// expect: 0
use "@/core"

@if os("windows"):
    fn family() String:
        return "windows"
@elif os("macos"):
    fn family() String:
        return "macos"
@else:
    fn family() String:
        return "linux"
@end

struct Word:
    @if arch("i686") or arch("arm"):
        value u32
    @else:
        value u64
    @end

fn main() i32:
    if family() == "windows" or family() == "macos" or family() == "linux":
        io::out("known os\n")

    @if arch("x86_64") or arch("arm64") or arch("riscv64") or arch("i686") or arch("arm") or arch("ppc64le") or arch("s390x"):
        io::out("known arch\n")
    @else:
        return 1
    @end

    word Word = {value: 9}
    if sizeof(word.value) == sizeof(i8[]) and word.value == 9:
        io::out("pointer width matches\n")

    @if lib("LLVM") and bin("clang"):
        io::out("lib and bin found\n")
    @else:
        return 2
    @end

    @if lib("nothing_like_this") or bin("nothing_like_this"):
        return 3
    @elif not lib("nothing_like_this") and not bin("nothing_like_this"):
        io::out("missing lib and bin skipped\n")
    @end

    total i32 = 0
    @if (os("linux") or os("macos") or os("windows")) and bin("clang"):
        total += 1
        @if lib("LLVM"):
            total += 2
        @end
    @end
    io::out($"{total}\n")
    return 0
```

---

## 003 — specs: a stack machine with match and ?

```ura
// stdout: push 5
// stdout: push 7
// stdout: add
// stdout: 12
// stdout: 0
// stdout: fail: stack is empty
// expect: 0
use "@/core"

spec Op:
    push(value i32)
    add()
    mul()
    stop()

struct Machine:
    stack Array<i32>

    fn pop() Maybe<i32>:
        if self.stack.size == 0:
            return Maybe<i32>::none()
        value i32 = self.stack[self.stack.size - 1]
        self.stack.pop()
        return Maybe<i32>::some(value)

    fn step(op Op) Promise<i32>:
        match op:
            case push(value):
                self.stack.push(value)
                return Promise<i32>::ok(value)
            case stop():
                return Promise<i32>::ok(self.pop() ? 0)
            case add():
                return self.combine(False)
            case mul():
                return self.combine(True)

    fn combine(times bool) Promise<i32>:
        right i32 = match self.pop():
                    case none():    return Promise<i32>::fail("stack is empty")
                    case some(got): got
        left i32 = match self.pop():
                   case none():    return Promise<i32>::fail("stack is empty")
                   case some(got): got
        value i32 = left + right
        if times:
            value = left * right
        self.stack.push(value)
        return Promise<i32>::ok(value)

fn label(op Op) String:
    match op:
        case push(value): return $"push {value}"
        case add():       return "add"
        case mul():       return "mul"
        case stop():      return "stop"

fn main() i32:
    machine Machine
    program Array<Op> = [Op::push(5), Op::push(7), Op::add()]
    for i in Range::new(0, program.size):
        io::out($"{label(program[i])}\n")
        machine.step(program[i])

    result i32 = match machine.step(Op::stop()):
                 case ok(got):   got
                 case fail(e):   return 3
                 case pending(): 0
    io::out($"{result}\n")
    io::out($"{machine.pop() ? 0}\n")

    match machine.step(Op::mul()):
        case fail(e):   io::out($"fail: {e}\n")
        case ok(_):     return 1
        case pending(): return 2
    return 0
```

---

## 004 — apps: a book shop through db and json

```ura
// stdout: 3 books
// stdout: dune 12
// stdout: emma 8
// stdout: {"left":2,"total":20}
// expect: 0
// leaks: ok
use "@/core"
use "@/json"
use "@/db"

fn query(db &Db, q Db::Query) Rows:
    match db.execute(q):
        case fail(e):   io::fatal(e)
        case pending(): io::fatal("pending")
        case ok(rows):  return rows
    empty Rows
    return empty

fn number(text String) i32:
    value i32 = 0
    for i in Range::new(0, text.size):
        value = value * 10 + (text.data[i] as i32) - ('0' as i32)
    return value

fn main() i32:
    db Db = Db::new(Db::Driver::SQLITE)
    match db.open("shop.db"):
        case fail(e):   io::fatal(e)
        case pending(): return 1

    query(&db, {cmd: "create", table: "books", body: "title text, price integer"})
    stock Map<String, i32> = Map::new()
    stock.put("dune", 12)
    stock.put("emma", 8)
    stock.put("ulysses", 30)
    titles Array<String> = ["dune", "emma", "ulysses"]
    for i in Range::new(0, titles.size):
        title String = titles[i]
        price i32 = stock.get(title) ? 0
        query(&db, {cmd: "insert", table: "books", cols: ["title", "price"], values: $"('{title}', {price})"})

    all Rows = query(&db, {cmd: "select", table: "books"})
    io::out($"{all.size} books\n")

    query(&db, {cmd: "delete", table: "books", where: "price > 20"})
    left Rows = query(&db, {cmd: "select", table: "books", cols: ["title", "price"], order: "title"})
    total i32 = 0
    for i in Range::new(0, left.size):
        io::out($"{left[i][0]} {left[i][1]}\n")
        total += number(left[i][1])

    summary Json = Json::object()
    summary.put("left", Json::num(left.size))
    summary.put("total", Json::num(total))
    io::out($"{summary.encode()}\n")
    db.close()
    fs::remove("shop.db")
    return 0
```

