---
name: spec-instead-of-try-catch
description: "2026-12-16 decision: no try/catch; errors and null are plain `spec`s (tagged unions) each fn declares; no Result/Option/`?`; cases take ()"
metadata:
  node_type: memory
  type: project
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-16T09:11:21.579Z
---

On 2026-12-16 the user dropped try/catch (and `null` for ura values) in favour of errors as values,
Rust style rather than Go style (Go's `v, err` does not force a check).

- New keyword `spec` (the user's choice, after rejecting `oneof`, `union`, `variant` and
  others): a type that holds one of several cases, each with its own data.
  `spec Result<T>: ok(value T), error(e Error)`. `enum` stays for C-like numbered constants.
- Plan order: 1. `spec` (parse, layout, build a value with `Result::ok(x)`), 2. `match` with
  `case ok(v):` naming the data + clean only the stored case, 3. `Option<T>` / `Result<T>` in
  core, 4. `?` to pass an error up, 5. memory builtins return `Result`.
- `null` stays only for raw C pointers (`T[]` from C).
- The user also wants `spec` to serve async later (a future = pending / ready / failed).

**Why:** ura's style is "nothing hidden"; try/catch needs hidden jumps, a global thrown
flag and checks after every call. Errors as values are normal returns, so the CLEAN pass
already works for them.

**How to apply:** do not port try/catch from old.c. Pending try tests (m12/try.md) get
rewritten or deleted once `spec` + `?` exist. Related: [[memory-builtins-parked]],
[[nested-fns-keep-simple]].

Update 2026-12-16 (later): the user rejected Result/Option/`?` in core ("over complicated").
`spec` alone is the tool: each fn declares its own spec. Every case is written with `()`
(`none()`), a match may leave cases out. Result/Option work was reverted; try/catch was
removed from the compiler (commit 85632b90).

Update 2026-12-17: later, every std lib function that can fail returns a spec the function names (open -> spec Opened: ok(file File), not_found()...). Done lib by lib after the core port; noted as Phase 8 in the plan.
