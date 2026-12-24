<p align="center">
  <img src="assets/logo.png" width="112" alt="Ura">
</p>

<h1 align="center">Ura</h1>

<p align="center">
  A compiled, statically typed language.<br>
  Indentation instead of braces. Native code through LLVM.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/version-0.5.0-2F74E8" alt="version 0.5.0">
  <img src="https://img.shields.io/badge/llvm-12-555" alt="llvm 12">
  <img src="https://img.shields.io/badge/os-linux%20%7C%20macOS%20%7C%20windows-555" alt="os">
  <img src="https://img.shields.io/badge/license-MIT-2F74E8" alt="MIT">
</p>

```
ura init hello && cd hello
ura install
ura run
```

That is one project. `ura init` also writes `tests/_.ura`. `ura tests` sees the folder and compiles that file. `ura init --backend hello` writes `hello/app.ura`, `settings`, `shared`, and `modules/health`. Compile with `ura app.ura -o app`. Flags take `-` or `--`: `ura main.ura --O2`, `ura main.ura -o hello`.

An AI agent needs the current language guides. Inside the project:

```
ura init --agent
ura install
```

`ura init --agent` locks [agent](https://github.com/uranest/agent) and copies `AGENTS.md`, `LANGUAGE.md`, `PACKAGES.md`, `CLI.md`, and `STYLE.md`. `ura install` copies those files again. `LANGUAGE.md` lists every language feature.

Each program below is complete. Later sections reuse earlier ideas and add one more feature.

---

## Contents

| # | Topic | Features |
|--:|---|---|
| 01 | [Hello](#01--hello) | `fn` · `io::out` |
| 02 | [Integers](#02--integers) | arithmetic · `+=` |
| 03 | [Branches](#03--branches) | `bool` · `if` / `else` |
| 04 | [Strings](#04--strings) | `String` · `+` · `size` |
| 05 | [Loops](#05--loops) | `while` |
| 06 | [Ranges](#06--ranges) | `for` · `Range` |
| 07 | [Arrays](#07--arrays) | `Array` · `resize` · index |
| 08 | [Iteration](#08--iteration) | `for in` · `upper` |
| 09 | [Structs](#09--structs) | fields |
| 10 | [Methods](#10--methods) | `self` |
| 11 | [Copy](#11--copy) | `operator =` |
| 12 | [Nesting](#12--nesting) | struct in struct |
| 13 | [Results](#13--results) | `spec` · `match` |
| 14 | [Maps](#14--maps) | `Map` · `put` · `get` |
| 15 | [Sets](#15--sets) | `Set` |
| 16 | [Inheritance](#16--inheritance) | `from` |
| 17 | [References](#17--references) | `&T` |
| 18 | [Platforms](#18--platforms) | `@if os` |
| 19 | [HTTP](#19--http) | routes · trailing handlers |
| 20 | [Board](#20--board) | structs · array · spec · match |

---

## 01 — Hello

```ura
use "@/core"

fn main() i32:
    io::out("hello, ura\n")
    return 0
```

```
hello, ura
```

---

## 02 — Integers

```ura
use "@/core"

fn main() i32:
    workers i32 = 10
    wage i32 = 100
    total i32 = workers * wage
    total += 50
    io::out($"payroll: {total}\n")
    return 0
```

```
payroll: 1050
```

`_` or a thousands space may sit between digits: `1_000` and `1 000` are the same as `1000`.

---

## 03 — Branches

```ura
use "@/core"

fn main() i32:
    ready bool = True
    if ready:
        io::out("open\n")
    else:
        io::out("closed\n")
    return 0
```

```
open
```

---

## 04 — Strings

```ura
use "@/core"

fn main() i32:
    city String = "Osaka"
    line String = String::new("next: ") + city
    io::out($"{line}\n")
    io::out($"chars: {line.size}\n")
    return 0
```

```
next: Osaka
chars: 11
```

---

## 05 — Loops

```ura
use "@/core"

fn main() i32:
    day i32 = 0
    while day < 3:
        io::out($"day {day}\n")
        day += 1
    io::out("done\n")
    return 0
```

```
day 0
day 1
day 2
done
```

---

## 06 — Ranges

```ura
use "@/core"

fn main() i32:
    for i in Range::new(1, 5):
        io::out($"slot {i}\n")
    return 0
```

```
slot 1
slot 2
slot 3
slot 4
```

---

## 07 — Arrays

```ura
use "@/core"

fn main() i32:
    scores Array<i32> = [10, 20, 30]
    io::out($"first: {scores[0]}\n")
    io::out($"last:  {scores[2]}\n")
    io::out($"count: {scores.size()}\n")

    slots Array<i32>  // resize, then write a slot
    slots.resize(4)
    slots[1] = 20
    slots[3] = 40
    io::out($"slot:  {slots[1]} hole: {slots[2]} size: {slots.size()}\n")
    return 0
```

```
first: 10
last:  30
count: 3
slot:  20 hole: 0 size: 4
```

---

## 08 — Iteration

```ura
use "@/core"

fn main() i32:
    names Array<String>
    names.push(String::new("ada"))
    names.push(String::new("grace"))
    names.push(String::new("linus"))
    for name in names:
        io::out($"{name.upper()}\n")
    return 0
```

```
ADA
GRACE
LINUS
```

---

## 09 — Structs

A struct needs at least one attribute. An empty struct is an error.

```ura
use "@/core"

struct User:
    name  String
    score i32

fn main() i32:
    u User
    u.name = "ada"
    u.score = 42
    io::out($"{u.name}: {u.score}\n")
    return 0
```

```
ada: 42
```

---

## 10 — Methods

```ura
use "@/core"

struct User:
    name  String
    score i32

    fn line():
        io::out($"{self.name}: {self.score}\n")

fn main() i32:
    u User
    u.name = "grace"
    u.score = 99
    u.line()
    return 0
```

```
grace: 99
```

---

## 11 — Copy

```ura
use "@/core"

struct Point:
    x i32
    y i32
    tag i32

operator =(dst &Point, src &Point):
    dst.x = src.x
    dst.y = src.y
    dst.tag = 99

fn main() i32:
    a Point
    a.x = 3
    a.y = 4
    a.tag = 1

    b Point = a
    io::out($"{b.x} {b.y} {b.tag}\n")
    return 0
```

```
3 4 99
```

---

## 12 — Nesting

```ura
use "@/core"

struct Pulse:
    bpm i32

struct Patient:
    name String
    hand Pulse

fn main() i32:
    p Patient
    p.name = "ken"
    p.hand.bpm = 72
    io::out($"{p.name}: {p.hand.bpm} bpm\n")
    return 0
```

```
ken: 72 bpm
```

---

## 13 — Results

```ura
use "@/core"

spec Age:
    ok(years i32)
    too_old()
    none()

fn report(a Age):
    match a:
        case ok(years):
            io::out($"age {years}\n")
        case too_old():
            io::out("rejected\n")
        case none():
            io::out("missing\n")

fn main() i32:
    report(Age::ok(21))
    report(Age::too_old())
    report(Age::none())
    return 0
```

```
age 21
rejected
missing
```

---

## 14 — Maps

```ura
use "@/core"

fn main() i32:
    ports Map<String, i32>
    ports.put("http", 80)
    ports.put("https", 443)

    match ports.get("https"):
        case some(n):
            io::out($"https {n}\n")
        case none():
            io::out("unknown\n")

    io::out($"entries: {ports.size()}\n")
    return 0
```

```
https 443
entries: 2
```

---

## 15 — Sets

```ura
use "@/core"

fn main() i32:
    seen Set<String> = Set::new()
    seen.add("core")
    seen.add("http")
    seen.add("core")

    io::out($"unique: {seen.size()}\n")
    has_http bool = seen.contains("http")
    io::out($"http? {has_http}\n")
    return 0
```

```
unique: 2
http? True
```

---

## 16 — Inheritance

```ura
use "@/core"

struct Box:
    w i32
    h i32

    fn area() i32:
        return self.w * self.h

struct Label from Box:
    title String

    fn show():
        io::out($"{self.title}: {self.area()}\n")

fn main() i32:
    b Label
    b.w = 4
    b.h = 5
    b.title = "panel"
    b.show()
    return 0
```

```
panel: 20
```

---

## 17 — References

```ura
use "@/core"

struct User:
    name  String
    score i32

fn bump(u &User, add i32):
    u.score += add

fn main() i32:
    u User
    u.name = "ada"
    u.score = 40
    bump(&u, 2)
    io::out($"{u.name}: {u.score}\n")
    return 0
```

```
ada: 42
```

---

## 18 — Platforms

```ura
use "@/core"

fn main() i32:
    @if os == "linux":
        io::out("linux\n")
    @elif os == "macos":
        io::out("macos\n")
    @elif os == "windows":
        io::out("windows\n")
    @else:
        io::out("other\n")
    @end
    return 0
```

```
linux
```

---

## 19 — HTTP

```ura
use "@/core"
use "@/http"

fn main() i32:
    app Http = Http::new()
    app.get("/", req &Http::Request) Http::Response:
        return Http::Response::status(Http::Status::ok).html("<h1>ura</h1>")
    app.get("/health", req &Http::Request) Http::Response:
        return Http::Response::status(Http::Status::ok).text("ok")
    match app.listen(8080):
        case fail(e):
            io::err(e.chars())
            return 1
        case pending():
            return 1
        case ok():
            return 0
    return 0
```

```
GET /        -> <h1>ura</h1>
GET /health  -> ok
```

`ura main.ura --live` rebuilds when a `.ura` file changes. The listening server keeps the last binary until you start `./main` again. Same idea as nodemon in Node.

---

## 20 — Board

```ura
use "@/core"

spec Grade:
    low()
    mid(n i32)
    high()

struct Item:
    name  String
    score i32

    fn line():
        io::out($"  {self.name}  {self.score}\n")

operator =(dst &Item, src &Item):
    dst.name = src.name
    dst.score = src.score

fn grade(item &Item) Grade:
    if item.score >= 90:
        return Grade::high()
    if item.score >= 60:
        return Grade::mid(item.score)
    return Grade::low()

fn stamp(g Grade):
    match g:
        case high():
            io::out("    -> high\n")
        case mid(n):
            io::out($"    -> mid {n}\n")
        case low():
            io::out("    -> low\n")

fn main() i32:
    board Array<Item>

    a Item
    a.name = "ada"
    a.score = 94
    board.push(a)

    b Item
    b.name = "ken"
    b.score = 71
    board.push(b)

    c Item
    c.name = "linus"
    c.score = 40
    board.push(c)

    io::out("board\n")
    for item in board:
        item.line()
        stamp(grade(&item))
    return 0
```

```
board
  ada  94
    -> high
  ken  71
    -> mid 71
  linus  40
    -> low
```

---

## Ecosystem

Reusable libraries stay in [uranest](https://github.com/uranest). Apps, games, demos, and other projects live on [mohammedhrima](https://github.com/mohammedhrima).

### Libraries

| Package | Role |
|---|---|
| [core](https://github.com/uranest/core) | growable arrays, strings, maps, files, promises and the command line |
| [cstd](https://github.com/uranest/cstd) | C library protos: ISO C, POSIX, Windows, and `libm` |
| [graphics](https://github.com/uranest/graphics) | SDL2, raylib and OpenGL bindings |
| [http](https://github.com/uranest/http) | HTTP/1.1 client and server |
| [json](https://github.com/uranest/json) | JSON values |
| [db](https://github.com/uranest/db) | SQLite and Postgres facade |
| [sqlite](https://github.com/uranest/sqlite) | libsqlite3 driver |
| [postgres](https://github.com/uranest/postgres) | libpq driver |
| [orm](https://github.com/uranest/orm) | table models: schema, migrate, CRUD, joins, JSON |
| [mongo](https://github.com/uranest/mongo) | libmongoc |
| [docker](https://github.com/uranest/docker) | Docker model |
| [vulkan](https://github.com/uranest/vulkan) | Vulkan |
| [opencl](https://github.com/uranest/opencl) | OpenCL |
| [cuda](https://github.com/uranest/cuda) | CUDA |
| [gpu](https://github.com/uranest/gpu) | pick a compute GPU |
| [llvm](https://github.com/uranest/llvm) | LLVM bindings: build IR, write a `.ll` file, emit a native object |
| [test](https://github.com/uranest/test) | unit and end-to-end tests |
| [ai](https://github.com/uranest/ai) | one chat API over Ollama and llama.cpp |
| [llama](https://github.com/uranest/llama) | llama.cpp |

### Tools

| Tool | Role |
|---|---|
| [ura](https://github.com/uranest/ura) | compiler and package manager |
| [editors](https://github.com/uranest/editors) | editor support and `ura-lsp` |
| [agent](https://github.com/uranest/agent) | guides and examples for writing current Ura |
| [website](https://github.com/uranest/website) | official site, built with UraJS |
| [ura-js](https://github.com/uranest/ura-js) | JSX, a small runtime, and routes from folders |
| [build-your-own-frontend-framework](https://github.com/uranest/build-your-own-frontend-framework) | build a React-like framework in the browser |

Projects live on [mohammedhrima](https://github.com/mohammedhrima): [ura-booking](https://github.com/mohammedhrima/ura-booking), [ura-calc](https://github.com/mohammedhrima/ura-calc), [ura-chatroom](https://github.com/mohammedhrima/ura-chatroom), [ura-donut](https://github.com/mohammedhrima/ura-donut), [ura-snake](https://github.com/mohammedhrima/ura-snake), [ura-tetris](https://github.com/mohammedhrima/ura-tetris), [ura-pacman](https://github.com/mohammedhrima/ura-pacman), [ura-raytracer](https://github.com/mohammedhrima/ura-raytracer), [ura-raycaster](https://github.com/mohammedhrima/ura-raycaster), [ura-lantern](https://github.com/mohammedhrima/ura-lantern), [ura-study](https://github.com/mohammedhrima/ura-study), [ura-speed](https://github.com/mohammedhrima/ura-speed).

<p align="center">
  <img src="https://raw.githubusercontent.com/mohammedhrima/ura-donut/main/assets/ura-donut.gif" width="320" alt="donut demo">
</p>

<p align="center">
  <img src="https://raw.githubusercontent.com/mohammedhrima/ura-raytracer/main/assets/demo.gif" width="440" alt="raytracer demo">
</p>

```
ura install http
```

`ura install` installs Ura packages. A package that needs a C library ships a `Makefile`. If that C library is missing, the package prints the full folder path and the command to copy: `make -C` followed by that path.

---

## Build

Linux / macOS:

```
curl -fsSL https://uranest.github.io/website/install.sh | sh
```

Windows:

```
irm https://uranest.github.io/website/install.ps1 | iex
```

A later release replaces the installed compiler with `ura upgrade`.

Docs and the installer live at [uranest.github.io/website](https://uranest.github.io/website). The compiler repo is [uranest/ura](https://github.com/uranest/ura).

Linux, macOS, or Windows. Source builds use clang and LLVM 12 to 23. Recorded tests need `set-llvm 12`.

```
make dev
lua config/main.lua build
lua config/main.lua tests
```

GitHub runs that suite on every pull request into `main`. `main` accepts the merge only when the `tests` check passes.

`make dev` clones uranest packages into `~/.ura/deps`, links those packages in `projects/libs/`, and clones editors, agent, and website from uranest, plus the projects from `mohammedhrima/ura-*`, into `projects/apps/`.

`bin/ura` is the C compiler in `src/c/`. The Ura rewrite lives in `src/ura/` and uses packages with `use "@/..."`, including `@/llvm`. Intermediate IR is Ura's own text form, then LLVM.
