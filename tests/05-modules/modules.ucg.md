# modules ucg

## 001 — macro: @if/@elif/@else selects the matching platform branch

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "unix\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 002 — macro: or joins two platform checks

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "posix\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 003 — macro: a non-matching branch is cleaned before parsing

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "kept\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 004 — macro: a platform-gated top-level declaration

```ucg
global n i32
proto printf(fmt i8[], ...) i32
fn main() i32:
    n = 7 i32
    t0 = array "%d\n"
    t1 = load n
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 005 — macro: @if selects a return inside a function

```ucg
proto printf(fmt i8[], ...) i32
fn tag() i32:
    return 1 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call tag()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 006 — macro: @if inside a struct picks an attribute

```ucg
struct Box(w i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare b Box
    t0 = attr b, 0 i32
    t0 = 4 i32
    t1 = array "%d\n"
    t2 = attr b, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

## 007 — lexer: use missing opening quote

```ucg
```

## 008 — lexer: use with unclosed quote

```ucg
```

## 009 — lexer: link missing opening quote

```ucg
```

## 010 — lexer: link with unclosed quote

```ucg
```

## 011 — mod: a module function is called with ::

```ucg
proto printf(fmt i8[], ...) i32
fn lib.foo() i32:
    return 1 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call lib.foo()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 012 — mod: nested modules: a::b::f()

```ucg
proto printf(fmt i8[], ...) i32
fn a.b.f() i32:
    return 42 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call a.b.f()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 014 — mod: a module may be referenced before it is declared

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d\n"
    t1 = call later.hi()
    t2 = call printf(t0, t1)
    return 0 i32
end
fn later.hi() i32:
    return 7 i32
end
```

## 015 — mod: a module function calls a sibling unqualified

```ucg
proto printf(fmt i8[], ...) i32
fn m.helper() i32:
    return 5 i32
end
fn m.use_it() i32:
    t0 = call m.helper()
    t1 = add t0, 1 i32
    return t1
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call m.use_it()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 016 — mod: a struct declared in a module, used as mod::Type

```ucg
struct Point(x i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare p Point
    t0 = attr p, 0 i32
    t0 = 9 i32
    t1 = array "%d\n"
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

## 018 — mod: calling a module member with . is an error

```ucg
```

## 019 — mod: an unknown member of a known module is an error

```ucg
```

## 020 — mod: a global inside a module, read and written with ::

```ucg
global lib.x i32
proto printf(fmt i8[], ...) i32
fn lib.bump() void:
    t0 = load lib.x
    t1 = add t0, 1 i32
    lib.x = t1
    return
end
fn main() i32:
    lib.x = 5 i32
    t0 = array "%d "
    t1 = load lib.x
    t2 = call printf(t0, t1)
    call lib.bump()
    t3 = array "%d\n"
    t4 = load lib.x
    t5 = call printf(t3, t4)
    return 0 i32
end
```

## 021 — mod: a module call is arity-checked

```ucg
```

## 023 — mod: a struct attribute with the name of a module global

```ucg
struct Point(x i32)
global geo.x i32
proto printf(fmt i8[], ...) i32
fn Point.show(self &Point) void:
    t0 = array "%d %d\n"
    t1 = load geo.x
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = call printf(t0, t1, t4)
    return
end
fn main() i32:
    geo.x = 1 i32
    declare p Point
    t0 = attr p, 0 i32
    t0 = 2 i32
    t1 = ref p
    call Point.show(t1)
    return 0 i32
end
```

## 024 — ura::line, ura::filename, ura::function

```ucg
struct Point(x i32)
proto printf(fmt i8[], ...) i32
fn where() void:
    t0 = array "%s:%d in %s\n"
    t1 = array "test.ura"
    t2 = array "where"
    t3 = call printf(t0, t1, 8 i32, t2)
    return
end
fn Point.show(self &Point) void:
    t0 = array "%s %d\n"
    t1 = array "show"
    t2 = call printf(t0, t1, 13 i32)
    return
end
fn main() i32:
    call where()
    declare p Point
    t0 = ref p
    call Point.show(t0)
    declare n i32
    t1 = add 19 i32, 1 i32
    n = t1
    t2 = array "%d\n"
    t3 = load n
    t4 = call printf(t2, t3)
    return 0 i32
end
```

## 030 — macro: has() is false for a library that is not there

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "no nothing\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 031 — macro: @error stops the build with a message

```ucg
```

## 032 — macro: @if on something it can't check

```ucg
```

## 033 — macros: @if / @elif / @else on os and has()

```ucg
global name i8[]
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    t0 = array "unix"
    name = t0
    t1 = array "other\n"
    call io.out(t1)
    return 0 i32
end
```

