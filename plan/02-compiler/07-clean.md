# `operator clean` return

The C compiler accepts this. Library `close()` still waits on the library pass.

## Decision, 2026-12-28

Today `operator clean` must take one `&Struct` and return nothing.

Want: the return may be nothing, or `Status`. The library writes either form.

When the destructor runs by itself and returns `Status`, the compiler drops that result. A failed close does not stop the program.

Details and the app shape are in [07-libs/15-clean.md](../07-libs/15-clean.md).

## Implemented, 2026-12-31

`operator clean` takes one `&Struct` and returns nothing or `Status`. The destructor result is dropped, then cleaned, so a `fail` string does not leak. Lang test 142 covers this.
