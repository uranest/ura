# Concept: trailing handler (FastAPI-shaped)

Status: **done** — trailing handler sugar → `fn(Req) Res` value (test 181).
Not raw `FN_TYPE` / `f fn(i32) i32 = name`. Same spirit as `spec`: one clear language form.

## Goal syntax

```ura
app.get("/hello", req Req) Res:
    return {data: "hello", status: 200}
```

Meaning:

```
app.get( "/hello" ,  <trailing handler> )
                      params: req Req
                      return: Res
                      body:   indented block
```

## Working name

**`handler`** (or **`route`**) — a trailing function body attached to a call.

Alternate spellings rejected for now:
- bare `fn` after comma — looks like C
- block-only `app.get("/x"):` — loses typed params/return

## Shape (AST sketch)

```
FN_CALL  get
├── recv   app
├── arg0   "/hello"          (normal args before the handler)
└── handler                  (new node)
    ├── params  [req Req]
    ├── ret     Res
    └── body    ...
```

Parse rule (rough):

1. Parse a normal call `recv.name(args…`
2. If after `)` we see a **type** then `:`, the last “arg” was actually
   the start of a param list — or: args end, then `(params) Ret:` as a unit.
3. Prefer the user’s exact form: comma, then `name Type` params, close `)`,
   then `Ret:`, then body.

Ambiguity to solve when implementing:

```ura
app.get("/hello", req Req) Res:
```

Is `req Req` a value argument or a parameter declaration?
→ In this concept it is **always** a parameter of the trailing handler
  when a `Ret:` body follows. If no body, it stays a normal arg (rare).

## Type

Under the hood the handler is still a function value (`FN_TYPE`), but users
never write `fn(...)`. The framework API looks like:

```ura
fn get(self, path String, h fn(Req) Res):
    // store h
```

Compiler sugar turns the trailing form into that `h` argument.

## Closures

Handlers may read outer locals (path constants, config). Reuse the existing
**capture** pass (local fns) — do not revive old.c closure machinery.

## Out of scope for v1

- Multi-param handlers: `app.get("/x", req Req, user User) Res:`
- Async / async-like
- Macro `@route`

## When to implement

After CLI (`run`, `-live`, completion). Before or with a real `uranest/http`
(or similar) package. M14 done (`old-code` removed); do not revive old closure
machinery — reuse the capture pass.

## Acceptance smoke

```ura
use "@/core"

struct Req:
    path String

struct Res:
    data String
    status i32

struct App:
    fn get(path String, h fn(&Req) Res):
        r Req = {path: path}
        out Res = h(&r)
        io::out($"{out.status} {out.data}\n")

fn main() i32:
    app App
    app.get("/hello", req &Req) Res:
        return {data: "hello", status: 200}
    return 0
```

Req with String needs `&Req` (no copy without `operator =`).
