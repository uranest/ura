# `operator clean` return

Still planning. No compiler code changes until this is implemented.

## Decision, 2026-12-28

Today `operator clean` must take one `&Struct` and return nothing.

Want: the return may be nothing, or `Status`. The library writes either form.

When the destructor runs by itself and returns `Status`, the compiler drops that result. A failed close does not stop the program.

Details and the app shape are in [07-libs/15-clean.md](../07-libs/15-clean.md).
