# m07 ucg

## 001 — enum: auto values start at 0 and count up

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d %d %d\n"
    t1 = call printf(t0, 0 i32, 1 i32, 2 i32)
    return 0 i32
end
```

## 002 — enum: variants on one line, comma-separated

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d%d%d\n"
    t1 = call printf(t0, 0 i32, 1 i32, 2 i32)
    return 0 i32
end
```

## 003 — enum: an explicit value resets the running counter

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d%d%d%d\n"
    t1 = call printf(t0, 1 i32, 2 i32, 3 i32, 4 i32)
    return 0 i32
end
```

## 004 — enum: an enum-typed variable compared to a variant

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare c i32
    c = 1 i32
    if:
        t0 = load c
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "green\n"
        t3 = call printf(t2)
    else:
        t4 = array "other\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 005 — enum: an enum used as a struct field type

```ucg
struct Hero(kind i32, hp i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare h Hero
    t0 = attr h, 0 i32
    t0 = 1 i32
    t1 = attr h, 1 i32
    t1 = 30 i32
    t2 = array "%d %d\n"
    t3 = attr h, 0 i32
    t4 = load t3
    t5 = attr h, 1 i32
    t6 = load t5
    t7 = call printf(t2, t4, t6)
    return 0 i32
end
```

## 006 — enum: a variant used before the enum is declared

```ucg
proto printf(fmt i8[], ...) i32
fn first() i32:
    return 0 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call first()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 007 — enum: an enum must declare at least one variant

```ucg
```

## 008 — enum: a variant name cannot be declared twice

```ucg
```

## 009 — enum: an explicit variant value must be an integer

```ucg
```

## 010 — enum: an unknown variant

```ucg
```

## 011 — enum: a variant of another enum is a different type

```ucg
```

## 012 — enum: a variant is not an i32 without a cast

```ucg
```

## 013 — match: over an enum inside a function

```ucg
proto printf(fmt i8[], ...) i32
fn describe(s i32) i32:
    t0 = load s
    if:
        t1 = eq t0, 0 i32
    then t1:
        return 0 i32
    elif:
        t2 = eq t0, 1 i32
    then t2:
        return 1 i32
    else:
        return -1 i32
    end
    return -2 i32
end
fn main() i32:
    t0 = array "%d %d\n"
    t1 = call describe(1 i32)
    t2 = call describe(2 i32)
    t3 = call printf(t0, t1, t2)
    return 0 i32
end
```

## 014 — match: a single-value case matches

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    else:
        t4 = array "other\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 015 — match: a case with several values

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 3 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
        t2 = eq t0, 2 i32
        t3 = or t1, t2
        t4 = eq t0, 3 i32
        t5 = or t3, t4
    then t5:
        t6 = array "small\n"
        t7 = call printf(t6)
    else:
        t8 = array "big\n"
        t9 = call printf(t8)
    end
    return 0 i32
end
```

## 016 — match: default runs when nothing matches

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 99 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    else:
        t4 = array "fallback\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 017 — match: break leaves the match early

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "before\n"
        t3 = call printf(t2)
        break
        t4 = array "after\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 018 — match: break exits the match, not the enclosing loop

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        t4 = load i
        if:
            t5 = eq t4, 2 i32
        then t5:
            break
        end
        t6 = array "%d\n"
        t7 = load i
        t8 = call printf(t6, t7)
    end
    return 0 i32
end
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        t4 = load i
        if:
            t5 = eq t4, 2 i32
        then t5:
            continue
        end
        t6 = array "%d\n"
        t7 = load i
        t8 = call printf(t6, t7)
    end
    return 0 i32
end
```

## 020 — match: a case needs at least one value

```ucg
```

## 021 — match: case value type must match the subject

```ucg
```

## 022 — match: a case with no enclosing match

```ucg
```

## 023 — match: a default with no enclosing match

```ucg
```

## 024 — match: default must be the last branch

```ucg
```

## 025 — match: the subject must be an integer or an enum

```ucg
```

## 026 — match: the subject is evaluated once

```ucg
proto printf(fmt i8[], ...) i32
fn next() i32:
    t0 = array "next\n"
    t1 = call printf(t0)
    return 2 i32
end
fn main() i32:
    t0 = call next()
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    elif:
        t4 = eq t0, 2 i32
    then t4:
        t5 = array "two\n"
        t6 = call printf(t5)
    else:
        t7 = array "other\n"
        t8 = call printf(t7)
    end
    return 0 i32
end
```

