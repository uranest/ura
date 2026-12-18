# Concept: `@run` (Pool — same shape as `@heap`)

Status: **Pool + `@run`** — `Pool::async` / `Pool::sync`; body→job; `ura_pool_*` workers.
`pool.wait()` drains. Captures → same-thread call. `@fork` queued.

## Goal syntax

```ura
a Pool = Pool::async(8)
s Pool = Pool::sync(8)

@run a:
work()
@end
a.wait()

@run s:
work()
@end
```

## Parallel with `@heap` / `@if`

| `@heap a:` … `@end` | `@run p:` … `@end` | `@if cond:` … `@end` |
|---|---|---|
| `ALLOCATOR` | `RUN` | `MACRO_IF` (+ elif/else) |
| `alloc.current` | `pool.current` | erase at token pass |
| push / body / pop | submit job (+ sync block) | keep one branch |

## Later: `@fork` (same shape)

```ura
@fork procs:
work()
@end
```

Same wrap-body→job; process workers instead of pthread.

## Out of scope v1

- Work-stealing / affinity
- Async / green threads
- Decorator-on-`fn` form
- `@fork` (queued above)

## Acceptance smoke

```ura
use "@/core"

fn main() i32:
    pool Pool = Pool::async(4)
    @run pool:
    io::out($"w={pool.size()}\n")
    @end
    pool.wait()
    return 0
```
