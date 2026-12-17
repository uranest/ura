---
name: backend-op-tables
description: LLVM backend ops go through one table-driven function like old.c llvm_op; type facts come from ura's own flags, never LLVMGetTypeKind/LLVMTypeKind
metadata:
  type: feedback
---

Binary ops in the backend: one function with tables indexed by ura `Type` (int opcodes, int predicates, float opcodes, float predicates; `is_uint` swaps the signed entries), like `llvm_op` in src/old-code/old.c. Use the LLVM typedefs from header.h (OpCode, IntPredicate, TypeKind), not raw LLVM names; llvm_is_float / llvm_cast / llvm_neg follow old.c.

**Why:** user rejected my separate `llvm_float_binop` + `llvm_is_float` with LLVMTypeKind ("i knew it you were about to screw my code").
**How to apply:** before porting a feature, read how old.c does it, show that design in a few lines, wait for "go".
