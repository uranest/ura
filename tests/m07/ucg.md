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

