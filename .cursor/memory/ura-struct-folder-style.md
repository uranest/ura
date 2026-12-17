---
name: ura-struct-folder-style
description: "Standard layout for ura structs: x.ura holds attributes + indented uses of x/operators.ura, x/methods.ura (like Vec3 in Ura-Raytracer)"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-21T01:43:22.575Z
---

Every ura struct with methods follows the Vec3 layout (Ura-Raytracer `src/math/vec3`):

```
vec3.ura            struct Vec3: attributes, then `use "./vec3/operators"`, `use "./vec3/methods"` inside the body
vec3/operators.ura  operator bodies at column 0
vec3/methods.ura    fn bodies at column 0
```

Not forced by the compiler, but the visual standard for all future ura code (std repos, projects, examples). Same idea as ura-core's `string/{create, search, transform, operators}`.

Statics (`pub fn create(...)`) go in methods.ura with the instance fns, no separate create.ura (user's choice, 2026-11-20). Free functions and enums next to the struct stay in x.ura, outside the struct.

2026-11-21 additions: `vec3/utils.ura` holds only the helper (free) functions that belong to that type; methods.ura only methods, operators.ura only operators. A singleton with no instances (io, os, a logger) is a `mod`, not a struct. Applies to every .ura file in ura-lang's `projects/` clones when they get ported.

**Why:** the user loved how Vec3 reads: the struct file shows the data at a glance, behaviour is split by kind.
**How to apply:** when writing or refactoring a ura struct that has methods, split it this way. Structs with only attributes (like Hit) stay one file. Related: [[ura-struct-literal-style]], [[no-virtual-methods]].
