# Language decisions

- Only lossless integer widening is implicit. Everything else is written with `as`.
  `as` is a compiler cast, not an overloadable operator. A struct converts with `operator =`.
- One `&` only. `&&T` and `& &T` are an error. No stack of pointers.
- No virtual methods, vtables or interfaces. Inheritance is compile time only.
- No `.len` on `T[]`, ever. Containers hold the length.
- No try/catch, no `null` for ura values. Errors and "no value" are plain `spec`s that
  each fn names for what it means (`spec Age: ok(value i32), too_old(value i32)`). No
  `Result`, `Option` or `?` for now; an error is passed up with a `match`. `null` stays
  only for raw C pointers. `enum` stays for C-like numbered constants.
- Every spec case is written like a fn: `none()`, built with `Age::none()`. A `match`
  on a spec may leave cases out; they do nothing.
- Memory builtins (`memory_alloc`, `memory_copy`, `memory_free`) wait for a redesign
  that returns a spec, after `spec`.
- Local functions and closures: redesign small. Do not port the old parent-variable code.
- Dependencies (M13): no `ura.conf`. `use "@/json"` declares the dependency, packages
  live in `~/.ura/deps/<name>@<version>`, `ura install` writes `ura.lock`.
- ucg text is a real syntax: one instruction per line, readable keyword first.

# Ura code style

- Use `String` and `Array<T>`, never raw buffers with `new` / `free`. For C calls pass
  `.data`.
- Use the container methods (`contains`, `find`, `trim`, ...) read into named bools.
- Blank line between groups of related statements.
- Global constants go in a `mod`, never bare.
- A struct with methods: `x.ura` holds attributes and `use "./x/operators"`,
  `use "./x/methods"`.
- Struct literals: `{ x: 1, y: 2 }` inline in argument lists, one field per line only in
  a small `return`.
- README files: no emojis.
