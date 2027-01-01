# Errors from C

Still planning. This rule sits with the library start pattern.

## Decision, 2026-12-28

When a Ura call talks to C, the C number or pointer is a machine result. The app sees a checked Ura result.

```text
C gives only success or fail     Ura returns Status
C also gives a value             Ura returns Promise of that value
```

The C number or pointer stays inside the library.

## Status

Use `Status` when C only reports success or fail.

```ura
// C: close(fd) -> -1 or 0
// lives in operator clean; the app does not match it
// see 15-clean.md

// C: connect(...) -> -1 or 0
match sock.connect():
    case fail(why): ...
    case ok():

// C: pthread_mutex_lock(...) -> 0 or an error number
match gate.lock():
    case fail(why): ...
    case ok():
```

## Promise

Use `Promise` when C also returns something useful.

```ura
// C: open(path) -> fd, or -1
file File = match File::open("notes.txt", "rw"):
            case fail(why): ...
            case ok(got): got

// C: read(fd, buf, n) -> count, or -1
text String = match file.readfull():
              case fail(why): ...
              case ok(got): got

// C: calloc(...) -> pointer, or null
held Maybe<&T> = Raw<T>::one()
```

`File::open` already checks the fd. `file.read` already checks the count. `Raw::alloc` already checks the pointer. The missing work is the calls that ignore the C result.

## Still unchecked today

```ura
cstd::close(self.fd)                 // File and Socket destructor ignore the result
cstd::pthread_mutex_lock(...)        // Mutex.lock returns nothing
cstd::pthread_mutex_unlock(...)      // Mutex.unlock returns nothing
cstd::pthread_join(...)              // Thread.join returns nothing
pq::PQfinish(...)                    // Postgres.close always Status::ok()
```

Those become `Status` after this rule.

## App shape

The app matches. It does not read errno, a C fd, or a raw pointer from these calls.

```ura
match sock.connect():
    case fail(why):
        io::fatal(why)
        return 1
    case ok():
```

`Promise` keeps `pending` where the call can wait. `Status` is for a call that either finished or failed. A destructor `Status` is dropped. See [15-clean.md](15-clean.md).

## Stopped, 2027-01-01

Core still returns `Promise` and `Status` with `pending`. A `Result` split was discussed and not started. Specs can overload ordinary operators. `match` stays the handler for every spec.
