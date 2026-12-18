# Concept: `@thread` (thread pool, same shape as `@heap`)

Status: **v1 done** — compiler `@thread` + `thread.current` stack; core `ThreadPool::new`.
Spawn / real workers wait on fn values (handler / FN_TYPE).
Mirror `@heap` / `alloc.current`: a scoped attribute that pushes a pool onto a
global stack for the duration of the block.

## Goal syntax

```ura
pool ThreadPool = ThreadPool::new(8)

@thread pool
fn work() i32:
    // jobs here use `thread.current` (this pool)
    return 0

fn main() i32:
    @thread pool
        // nested push/pop same as @heap
        spawn(fn ():
            io::out("hi\n")
        )
    return 0
```

## Parallel with `@heap`

| `@heap a` | `@thread p` |
|---|---|
| `ALLOCATOR` token | new `THREAD_POOL` (or reuse ATTR table) |
| `alloc.current` global `&Heap` | `thread.current` global `&ThreadPool` |
| push on enter / pop on exit | same save-prev local stack |
| Array/String borrow allocator | `spawn` / `join` / `parallel` borrow pool |
| soft free on Arena | soft shutdown? or join-all on pop |

## Implementation sketch (same as alloc)

1. Lexer table: `{ "@thread", { .type = THREAD_POOL } }` next to `@heap`
2. Analyze: mark `ura.needs_thread`, resolve binding type `ThreadPool`
3. Codegen: `codegen_thread_push` / `pop` / `unwind` (copy of alloc stack helpers)
4. Lib: `uranest/core` or `uranest/thread` — `ThreadPool` + `spawn` using `cstd::` pthread/Win32

## Out of scope v1

- Work-stealing / affinity
- Async / green threads
- `@thread` without an explicit pool (global default later)

## Acceptance smoke

```ura
use "@/core"

fn main() i32:
    pool ThreadPool = ThreadPool::new(4)
    @thread pool
        // N jobs; wait until block ends
    return 0
```
