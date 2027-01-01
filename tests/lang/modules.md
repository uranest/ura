# lang/modules

## index

- 001 — macro: @if/@elif/@else selects the matching platform branch
- 002 — macro: or joins two platform checks
- 003 — macro: a non-matching branch is cleaned before parsing
- 004 — macro: a platform-gated top-level declaration
- 005 — macro: @if selects a return inside a function
- 006 — macro: @if inside a struct picks an attribute
- 007 — lexer: use missing opening quote
- 008 — lexer: use with unclosed quote
- 009 — lexer: link missing opening quote
- 010 — lexer: link with unclosed quote
- 011 — mod: a module function is called with ::
- 012 — mod: nested modules: a::b::f()
- 014 — mod: a module may be referenced before it is declared
- 015 — mod: a module function calls a sibling unqualified
- 016 — mod: a struct declared in a module, used as mod::Type
- 017 — mod: an enum declared in a module, used as mod::Enum
- 018 — mod: calling a module member with . is an error
- 019 — mod: an unknown member of a known module is an error
- 020 — mod: a global inside a module, read and written with ::
- 021 — mod: a module call is arity-checked
- 023 — mod: a struct attribute with the name of a module global
- 024 — ura::line, ura::filename, ura::function
- 030 — macro: lib() is false for a library that is not there
- 031 — macro: a missing library reports at run time with io::err
- 032 — macro: @if on something it can't check
- 033 — macros: @if / @elif / @else on os and lib()
- 034 — os: argc and argv from mod os
- 035 — mod: two modules may share a global name

---

## 001 — macro: @if/@elif/@else selects the matching platform branch

```ura
// stdout: unix
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os("macos"):
        printf("unix\n")
    @elif os("linux"):
        printf("unix\n")
    @else:
        printf("other\n")
    @end
    return 0
```

---

## 002 — macro: or joins two platform checks

```ura
// stdout: posix
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os("macos") or os("linux"):
        printf("posix\n")
    @else:
        printf("windows\n")
    @end
    return 0
```

---

## 003 — macro: a non-matching branch is cleaned before parsing

```ura
// stdout: kept
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os("plan9"):
        undefined_that_would_error()
    @else:
        printf("kept\n")
    @end
    return 0
```

---

## 004 — macro: a platform-gated top-level declaration

```ura
// stdout: 7
// expect: 0
proto printf(fmt i8[], ...) i32
@if os("macos") or os("linux"):
    n i32 = 7
@else:
    n i32 = 8
@end

fn main() i32:
    printf("%d\n", n)
    return 0
```

---

## 005 — macro: @if selects a return inside a function

```ura
// stdout: 1
// expect: 0
proto printf(fmt i8[], ...) i32
fn tag() i32:
    @if os("macos"):
        return 1
    @elif os("linux"):
        return 1
    @else:
        return 0
    @end

fn main() i32:
    printf("%d\n", tag())
    return 0
```

---

## 006 — macro: @if inside a struct picks an attribute

```ura
// stdout: 4
// expect: 0
proto printf(fmt i8[], ...) i32
struct Box:
    @if os("linux"):
        w i32
    @else:
        w i64
    @end

fn main() i32:
    b Box
    b.w = 4
    printf("%d\n", b.w)
    return 0
```

---

## 007 — lexer: use missing opening quote

```ura
// error: expected '"' after 'use'
use @/header

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 008 — lexer: use with unclosed quote

```ura
// error: unterminated 'use' path, expected closing '"'
use "@/header

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 009 — lexer: link missing opening quote

```ura
// error: expected '"' after 'link'
// errors/lexer/008 — `link` missing opening quote
link header.h

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 010 — lexer: link with unclosed quote

```ura
// error: unterminated 'link' path, expected closing '"'
// errors/lexer/009 — `link` with unclosed quote
link "header.h

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 011 — mod: a module function is called with ::

```ura
// stdout: 1
// expect: 0
proto printf(fmt i8[], ...) i32
mod lib:
    fn foo() i32:
        return 1

fn main() i32:
    printf("%d\n", lib::foo())
    return 0
```

---

## 012 — mod: nested modules: a::b::f()

```ura
// stdout: 42
// expect: 0
proto printf(fmt i8[], ...) i32
mod a:
    mod b:
        fn f() i32:
            return 42

fn main() i32:
    printf("%d\n", a::b::f())
    return 0
```

---

## 014 — mod: a module may be referenced before it is declared

```ura
// stdout: 7
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    printf("%d\n", later::hi())
    return 0

mod later:
    fn hi() i32:
        return 7
```

---

## 015 — mod: a module function calls a sibling unqualified

```ura
// stdout: 6
// expect: 0
proto printf(fmt i8[], ...) i32
mod m:
    fn helper() i32:
        return 5
    fn use_it() i32:
        return helper() + 1

fn main() i32:
    printf("%d\n", m::use_it())
    return 0
```

---

## 016 — mod: a struct declared in a module, used as mod::Type

```ura
// stdout: 9
// expect: 0
proto printf(fmt i8[], ...) i32
mod g:
    struct Point:
        x i32

fn main() i32:
    p g::Point
    p.x = 9
    printf("%d\n", p.x)
    return 0
```

---

## 017 — mod: an enum declared in a module, used as mod::Enum

```ura
// stdout: 2
// expect: 0
proto printf(fmt i8[], ...) i32
mod col:
    enum Color:
        RED = 0,
        BLUE = 2,

fn main() i32:
    c col::Color = col::Color::BLUE
    printf("%d\n", c as i32)
    return 0
```

---

## 018 — mod: calling a module member with . is an error

```ura
// error: 'lib' is a mod, not a value
proto printf(fmt i8[], ...) i32
mod lib:
    fn foo() i32:
        return 1

fn main() i32:
    printf("%d\n", lib.foo())
    return 0
```

---

## 019 — mod: an unknown member of a known module is an error

```ura
// error: 'lib' has no function 'bar'
proto printf(fmt i8[], ...) i32
mod lib:
    fn foo() i32:
        return 1

fn main() i32:
    printf("%d\n", lib::bar())
    return 0
```

---

## 020 — mod: a global inside a module, read and written with ::

```ura
// stdout: 5 6
// expect: 0
proto printf(fmt i8[], ...) i32
mod lib:
    x i32 = 5
    fn bump():
        x = x + 1

fn main() i32:
    printf("%d ", lib::x)
    lib::bump()
    printf("%d\n", lib::x)
    return 0
```

---

## 021 — mod: a module call is arity-checked

```ura
// error: 'foo' expects 1 arguments, found 2
proto printf(fmt i8[], ...) i32
mod lib:
    fn foo(a i32) i32:
        return a

fn main() i32:
    printf("%d\n", lib::foo(1, 2))
    return 0
```

---

## 023 — mod: a struct attribute with the name of a module global

```ura
// stdout: 1 2
// expect: 0
proto printf(fmt i8[], ...) i32
mod geo:
    x i32 = 1
    struct Point:
        x i32
        fn show():
            printf("%d %d\n", x, self.x)

fn main() i32:
    p geo::Point
    p.x = 2
    p.show()
    return 0
```

---

## 024 — ura::line, ura::filename, ura::function

```ura
// stdout: test.ura:8 in where
// stdout: show 13
// stdout: 20
// expect: 0
proto printf(fmt i8[], ...) i32

fn where():
    printf("%s:%d in %s\n", ura::filename, ura::line, ura::function)

struct Point:
    x i32
    fn show():
        printf("%s %d\n", ura::function, ura::line)

fn main() i32:
    where()
    p Point
    p.show()
    n i32 = ura::line + 1
    printf("%d\n", n)
    return 0
```

---

## 030 — macro: lib() is false for a library that is not there

```ura
// stdout: no nothing
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if lib("nothing_like_this"):
        printf("has nothing\n")
    @else:
        printf("no nothing\n")
    @end
    return 0
```

---

## 031 — macro: a missing library reports at run time with io::err

```ura
// stderr: nothing_like_this is not installed
// expect: 1
use "@/core"

@if not lib("nothing_like_this"):
    io::err("nothing_like_this is not installed\n")
@end

fn main() i32:
    return 1
```

---

## 032 — macro: @if on something it can't check

```ura
// error: @if checks os("name"), arch("name"), lib("name") and bin("name")
@if version == 2:
    x i32 = 1
@end

fn main() i32:
    return 0
```

---

## 033 — macros: @if / @elif / @else on os and lib()

```ura
// stdout: other
// expect: 0
use "@/core"
@if os("linux") or os("macos"):
    name i8[] = "unix"
@elif os("windows"):
    name i8[] = "windows"
@else:
    io::err("unsupported platform\n")
@end

fn main() i32:
    @if lib("nothing_like_this"):
        io::out($"{name} weird\n")
    @else:
        io::out("other\n")
    @end
    return 0
```

---

## 034 — os: argc and argv from mod os

```ura
// stdout: argc: 1
// stdout: argv: 1
// expect: 0
use "@/core"

fn main() i32:
    io::out($"argc: {os::argc}\n")
    io::out($"argv: {os::argv.size()}\n")
    return 0
```

---

## 035 — mod: two modules may share a global name

```ura
// stdout: 2147483647 -2147483648
// expect: 0
use "@/core"

mod high:
    i32Type i32 = 7

mod low:
    i32Type i32 = 3

fn main() i32:
    io::out($"{max::i32Type} {min::i32Type}\n")
    high::i32Type = high::i32Type + low::i32Type
    return 0
```

