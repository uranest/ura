---
name: ura-struct-literal-style
description: How the user wants struct value literals laid out in .ura code (inline with inner spaces in long call lists)
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-19T21:18:09.920Z
---

In .ura code, struct value literals use one of two layouts:
- inside a long argument list (like scene setup), one line with spaces inside the braces: `{ x: -2.4, y: 0.0, z: -2.6 },`
- a returned value in a small method (Vec3 operators), one field per line:
  ```
  return {
      x: -self.x,
      y: -self.y,
      z: -self.z
  }
  ```
Never use a `Vec3::create(x, y, z)` helper for this; the user removed it and wants the literal.

**Why:** On 2026-11-19 the user first asked for multi-line literals, then saw a big file (the raytracer's scene.ura) where each vector took 5 lines and asked to turn those into `{ x: .., y: .., z: .. }` on one line.

**How to apply:** Pick the inline form when a literal is an argument or there are many of them; keep the multi-line form for a single `return { ... }`. The ura formatter in ura-vscode-extension must keep `{ x: 1 }` spacing (a space after `{` and before `}`).
