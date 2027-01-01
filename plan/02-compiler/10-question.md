# Postfix `?`

Still planning. The C compiler does not accept this yet.

## Decision, 2026-12-31

`match` stays when each case needs its own body.

Infix `?` stays the fallback that already exists:

```ura
https i32 = ports.get("https") ? 0
```

Want a short unwrap for specs. The app writes only postfix `?`. The spec names the keep case. Every other case returns from the function.

```ura
fn load(path String) Promise<String>:
    file File = File::open(path, "r")?
    text String = file.readfull()?
    return Promise::ok(text)
```

That is the same as:

```ura
fn load(path String) Promise<String>:
    file File = match File::open(path, "r"):
                case fail(why):     return Promise::fail(why)
                case pending():     return Promise::pending()
                case ok(got):       got
    text String = match file.readfull():
                  case fail(why):     return Promise::fail(why)
                  case pending():     return Promise::pending()
                  case ok(got):       got
    return Promise::ok(text)
```

```text
File::open ok(file)     file continues
File::open fail(why)    load returns fail(why)
File::open pending()    load returns pending()
```

The call site does not write `ok`, `fail`, or `pending`. Those names are not hardcoded in `?`. A spec with five cases uses the same rule: one keep case, every other case returns.

```ura
spec Job:
    wait()
    ready(n i32)
    named(text String)
    fail(why String)
    stop()

fn count() Job:
    n i32 = next()?
    return Job::ready(n + 1)
```

If `ready` is the keep case, `ready(4)` gives `4`. `wait`, `named`, `fail`, and `stop` return from `count`.

`Status` as a statement uses the same mark:

```ura
fn dial(sock &Socket) Status:
    sock.connect()?
    return Status::ok()
```

`ok` continues. `fail` and `pending` return.

The enclosing function must return the same spec. `main` returns `i32`, so `main` still uses `match`.

Core keep cases:

```text
Maybe     some
Promise   ok
Status    ok
Mem       ok
```

Today infix `?` treats the first case as the miss. That stays for the fallback form. Postfix `?` uses the keep case on the spec, not the first case. `Mem` starts with `ok`, so first-case order would be wrong there.

`? ok` on the call site was rejected. The keep case belongs on the spec.

The plan still needs the spelling of that mark on the spec. Until that spelling is written, the compiler keeps today's `match` and infix `?`.

## Stopped, 2027-01-01

Discussion after this plan: `?` must not hardcode `fail`. A 3-state or 4-state spec still uses `match`. Ordinary spec operator overloading is now in the C compiler. Postfix `?` is still unimplemented. `operator ?` stays rejected, because unwrap must return from the caller.
