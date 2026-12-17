---
name: ura-string-array-not-raw
description: "In ura code use String and Array<T> (pass .data to C), never raw char[]/i8[]/T[] buffers with new/free"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T02:49:20.902Z
---

Write ura with `String` and `Array<T>`, not raw `char[]` / `i8[]` / `T[]` buffers. For a C call that needs a pointer, size the container (`buffer.resize(512)`) and pass `buffer.data`, then `resize(n)` to what C wrote. No `new<T>` / `free<T>` in program code: the containers drop themselves. The user has said this many times and was angry on 2026-11-21 when the chat server used `buffer i8[] = new<i8>(513)` ("I told you a million times to use Array instead of [], and String instead of char[]").

Exceptions: code that must match C prototypes on purpose (ura-libft's `char[]` signatures), and the C protos themselves.

**Why:** ura's String/Array are the language's own types; raw buffers bring back manual memory management and C style the language is meant to hide.
**How to apply:** every .ura file in projects/, ura-core and tests; read buffers, sockaddr bytes, poll fd lists, strftime output. Related: [[ura-struct-folder-style]], [[ura-blank-lines]], [[ura-constants-in-mod]].
