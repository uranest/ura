# Language decisions

- Only lossless integer widening is implicit. Everything else is written with `as`.
- No virtual methods, vtables or interfaces. Inheritance is compile time only.
- No `.len` on `T[]`, ever. Containers hold the length.
- Memory builtins (`memory_alloc`, `memory_copy`, `memory_free`) wait for a redesign
  with thrown errors, after try/catch.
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
