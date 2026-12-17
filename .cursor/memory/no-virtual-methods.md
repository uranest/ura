---
name: no-virtual-methods
description: "ura-lang design: user rejects virtual methods / interfaces / runtime polymorphism; inheritance stays compile time only"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-19T21:07:10.257Z
---

Never propose virtual methods, vtables, interfaces or any runtime polymorphism for ura-lang.

**Why:** On 2026-11-19 I added "runtime polymorphism (virtual methods / interfaces)" to TODO.md so one Array<Shape> could hold a Sphere and a Plane. The user answered: "nooo virtual methods i don't want this werid shit". Inheritance (`struct A from B`) must stay compile time only.

**How to apply:** For different kinds in one place, use compile-time tools: one Array per kind plus a `template<T>` function (that is what the raytracer's scene.ura does), or an enum + match. Related: [[one-step-at-a-time]].
