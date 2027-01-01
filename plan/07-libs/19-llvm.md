# llvm

`LLVM::new` returns `{ctx, module, builder}`. `func<T>` waits on method templates in the compiler.

## Decision, 2026-12-28

The llvm wrapper follows UCG, written as normal Ura method calls. The library hides `LLVMType`, `LLVMBlock`, and `at(entry)`.

```ura
use "@/core"
use "@/llvm"

fn main() i32:
    llvm LLVM = LLVM::new("hello")

    llvm.func<i32>("main")
    a Value = llvm.declare<i32>("a")
    llvm.assign(a, 1)

    n Value = llvm.load(a)
    llvm.when(llvm.eq(n, 0))
        llvm.assign(a, 1)
    llvm.also(llvm.eq(n, 1))
        llvm.assign(a, 2)
    llvm.otherwise()
        llvm.assign(a, 3)
    llvm.end()

    llvm.loop()
        i Value = llvm.load(a)
        llvm.then(llvm.lt(i, 10))
        llvm.assign(a, llvm.add(i, 1))
        llvm.when(llvm.eq(i, 3))
            llvm.skip()
        llvm.end()
        llvm.when(llvm.eq(i, 8))
            llvm.leave()
        llvm.end()
    llvm.end()

    out Value = llvm.load(a)
    llvm.ret(llvm.add(out, llvm.value<i32>(1)))
    llvm.end()

    match llvm.write("hello.ll"):
        case fail(why): io::fatal(why)
        case ok():
    return 0
```

The indent inside each block is only for reading. `end()` closes the block.

## Calls

```text
func<T>(name)        start a function that returns T
declare<T>(name)     local slot of type T
assign(slot, x)      store into the slot
load(slot)           read the slot
value<T>(x)          constant of type T
add sub mul div      math, one method per op
eq nq gt lt ge le    comparisons
ret(x)               return
end()                close the current block or function
```

Types go in `<T>`, because a type is not a call argument. `...args` only packs values. Each op has its own method name, so a typo fails at compile time.

## Constants

A plain number is wrapped under the hood. `llvm.add(n, 1)` makes a constant of `n`'s type, and `llvm.assign(a, 2)` uses `a`'s type.

`llvm.value<T>(x)` builds the constant by hand. Use it when no operand carries a type, as in `llvm.add(llvm.value<i32>(1), 2)`.

## Branches and loops

Ura keywords cannot be method names, so `llvm.if` does not parse.

```text
UCG         llvm
if          when(cond)
elif        also(cond)
else        otherwise()
while       loop()
then        then(cond)
break       leave()
continue    skip()
end         end()
```

`when` takes its condition once. `loop` opens the loop first, the condition is built inside it, and `then(cond)` starts the body, so the condition runs again each turn.

## Module

```text
LLVM::new(name)      keep; starts the native target for this arch
Value                LLVM::Value, replaces LLVMValue; lives in mod LLVM
write emit verify    return Status
machine              raw pointer stays inside the library
operator clean       already frees the module
optimize             LLVMRunPasses on LLVM 13+, PassManagerBuilder on LLVM 12
```

The bindings follow the same LLVM version split as the compiler.

## During the refactor

Cover the rest when the llvm refactor starts: structs, methods, function params, calls, protos, arrays, refs, globals, and casts. `mod`, `and`, `or`, `not`, `struct`, `proto`, `sizeof`, and `assert` are Ura keywords, so those need other names too.

`also(cond)` builds `cond` before the call. The library has to decide whether that condition moves onto the false path.
