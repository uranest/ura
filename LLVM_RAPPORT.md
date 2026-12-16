# LLVM report for ura

C examples compile against LLVM 12, except those marked `13+`.

## Where each feature plugs in

```
ura source
   |  parse, analyze
   v
  ucg
   |  codegen            <- intrinsics, switch, debug info
   v
LLVM IR
   |  VERIFY             <- not done today
   |  PASSES             <- not done today (13+: one call)
   v
object file  ->  link  ->  ./program
                  ^
             C libraries   <- struct passing is OUR job
```

## Do now

| # | what | why |
|---|------|-----|
| 1 | verify the module | bad IR passes silently |
| 2 | keep element types in ucg | LLVM 15+ breaks today's code |
| 3 | own function for wide integers | i256 crashes LLVM 12 |

## 1. Verifier (12)

```c
char *msg = NULL;
if (LLVMVerifyModule(mod, LLVMReturnStatusAction, &msg))
    printf("compiler bug: %s\n", msg);
```

```
  %c = and double %a, %b     <- wrong IR
  verifier: rejects it and names the instruction
```

## 2. Opaque pointers (LLVM 15+)

```
LLVM 12:   i32* p      pointer KNOWS it holds i32
LLVM 15:   ptr  p      pointer knows NOTHING
```

```c
// today (3 places in main.c): ask the pointer      -> breaks on 15+
TypeRef type = LLVMGetElementType(LLVMTypeOf(p));

// fix, works on 12 too: ucg remembers the type
LLVMBuildLoad2(b, inst->type_of_item, p, "");
LLVMBuildInBoundsGEP2(b, inst->type_of_item, p, path, 2, "");
```

## 3. Wide integers

```
            i64      i128     i256
a / b       ok       ok       CRASH on 12, 13, 14, 15     (16+ ok)
printf      %lld     no       no
```

Fix: divide by 10 in 32-bit pieces. Any width, any LLVM version.

```
words = [ w3 | w2 | w1 | w0 ]        number cut in 32-bit pieces

one digit:
    rem = 0
    for i = last .. 0:
        cur      = rem * 2^32 + words[i]      // fits in 64 bits
        words[i] = cur / 10
        rem      = cur % 10
    digit = rem                               // digits come right to left

repeat until every word is 0
```

```
1234  ->  digit 4, left 123  ->  digit 3, left 12  ->  "1234"
```

f128: no printf format. Print as f80 (`%Lf`), lose digits.

## Optimizer

```c
// 13+   one line replaces every hand-written optimization
LLVMPassBuilderOptionsRef options = LLVMCreatePassBuilderOptions();
LLVMRunPasses(mod, "default<O2>", machine, options);
```

```
"default<O0>"  none      "default<O2>"  fast      "default<Os>"  small
```

## Intrinsics: ready-made functions (12)

```c
unsigned id = LLVMLookupIntrinsicID(name, strlen(name));
LLVMValueRef fn = LLVMGetIntrinsicDeclaration(mod, id, &i32, 1);
LLVMTypeRef ty  = LLVMIntrinsicGetType(ctx, id, &i32, 1);
LLVMValueRef pair = LLVMBuildCall2(b, ty, fn, args, 2, "");
```

| name | does | ura use |
|------|------|---------|
| `llvm.sadd.with.overflow` | sum + flag | error instead of wrap |
| `llvm.sadd.sat` | stops at max | safe counters |
| `llvm.smax` `llvm.umin` `llvm.abs` | max, min, abs | core math |
| `llvm.ctpop` `llvm.ctlz` `llvm.cttz` | count bits | bit sets |
| `llvm.bswap` `llvm.fshl` | byte swap, rotate | networking, hashing |
| `llvm.sqrt` `llvm.pow` `llvm.floor` `llvm.fma` | float math | math module |
| `llvm.fptosi.sat` | float to int, safe | `x as i32` |
| `llvm.memmove` | copy, may overlap | arrays |
| `llvm.stacksave` / `stackrestore` | give stack back | `$"..."` in a loop |
| `llvm.trap` | stop now | divide by zero, bounds |
| `llvm.expect` | likely branch | checks |

## match -> switch (12)

```ura
match n:                    switch n  ──┬── 1 ──> block A
    case 1: ...     ->                  ├── 2 ──> block B
    case 2: ...                         └── else ─> default
```

```c
LLVMValueRef sw = LLVMBuildSwitch(b, n, otherwise, 2);
LLVMAddCase(sw, one, block_a);
```

## Inline if -> select (12)

```ura
x i32 = if ok: 1 else: 2
```

```c
LLVMBuildSelect(b, ok, one, two, "");     // no blocks, no variable
```

## Memory (12)

```c
LLVMBuildMemCpy(b, to, 4, from, 4, size);    // copy a struct or an array
LLVMBuildMemSet(b, to, zero, size, 4);       // clear it
```

## try / catch: two ways

```
A. LLVM unwinding                 B. error value
   invoke f() ok / bad               r = f()
   bad: landingpad                   if r.failed: drop, go to catch
   needs: personality + C++ lib      needs: nothing
```

```c
LLVMBuildInvoke2(b, fn_type, fn, args, 2, ok_block, bad_block, "");   // way A
```

I recommend B.

## Debug info (12)

```
today:    Segmentation fault
with it:  crash at main.ura:12   (gdb shows ura lines and variables)
```

`LLVMCreateDIBuilder`, one source location per instruction.

## Threads (12)

```c
LLVMBuildAtomicRMW(b, LLVMAtomicRMWBinOpAdd, counter, one, order, 0);  // counter += 1
LLVMSetThreadLocal(global, 1);                                         // one per thread
```

Threads themselves come from `pthread`.

## Calling C (LLVM does NOT do this for you)

```
C:  void draw(struct Color c);       Color = 4 bytes

you might emit:  call @draw(%Color %c)     WRONG
x86-64 wants:    call @draw(i32 %c)        packed in a register

big struct:      pass a pointer (byval)
big return:      hidden first argument (sret)
```

Needed for raylib and similar. Passing `&struct` already works.

## Other (12)

| API | use |
|-----|-----|
| `LLVMVectorType`, `llvm.vector.reduce.add` | SIMD: 4 sums in 1 instruction |
| `LLVMBuildExtractValue` | `make().x` without a variable |
| `LLVMGetInlineAsm` | assembly inside ura |
| `LLVMOrcCreateLLJIT` | run without writing a file, REPL |
| `LLVMLinkModules2` | merge a runtime module |
| `llvm.coro.id` | async, generators (big work) |
| `LLVMSetTailCall` | deep recursion without stack growth |

Targets here: X86, AArch64, ARM, RISCV, WebAssembly, ...

## LLVM does not give

types, overloads, `clean`, standard library, garbage collector, printing text,
C struct rules.

## Versions

```
        12        13        14        15          16          17
        |---------|---------|---------|-----------|-----------|
here    ^         LLVMRunPasses        opaque      wide /      typed pointers
                                       default     works       gone
```

## Sources

- [ExpandLargeDivRem](https://reviews.llvm.org/D126644)
- [TargetPassConfig.cpp, release 16](https://raw.githubusercontent.com/llvm/llvm-project/release/16.x/llvm/lib/CodeGen/TargetPassConfig.cpp)
- [PassBuilder.h, release 13](https://raw.githubusercontent.com/llvm/llvm-project/release/13.x/llvm/include/llvm-c/Transforms/PassBuilder.h)
- [Core.h, release 15](https://raw.githubusercontent.com/llvm/llvm-project/release/15.x/llvm/include/llvm-c/Core.h)
- [Core.h, release 16](https://raw.githubusercontent.com/llvm/llvm-project/release/16.x/llvm/include/llvm-c/Core.h)
- [Opaque pointers](https://llvm.org/docs/_sources/OpaquePointers.md.txt)
- [Passing structs to C](https://discourse.llvm.org/t/passing-structs-to-c-functions/83938/8)
