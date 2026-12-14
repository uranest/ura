# m07

## index

- 001 — enum: auto values start at 0 and count up
- 002 — enum: variants on one line, comma-separated
- 003 — enum: an explicit value resets the running counter
- 004 — enum: an enum-typed variable compared to a variant
- 005 — enum: an enum used as a struct field type
- 006 — enum: a variant used before the enum is declared
- 007 — enum: an enum must declare at least one variant
- 008 — enum: a variant name cannot be declared twice
- 009 — enum: an explicit variant value must be an integer
- 010 — enum: an unknown variant
- 011 — enum: a variant of another enum is a different type
- 012 — enum: a variant is not an i32 without a cast

---

## 001 — enum: auto values start at 0 and count up

```ura
proto printf(fmt i8[], ...) i32
enum Color:
    RED,
    GREEN,
    BLUE,

fn main() i32:
    printf("%d %d %d\n", Color::RED, Color::GREEN, Color::BLUE)
    return 0
```

---

## 002 — enum: variants on one line, comma-separated

```ura
proto printf(fmt i8[], ...) i32
enum Color: RED, GREEN, BLUE

fn main() i32:
    printf("%d%d%d\n", Color::RED, Color::GREEN, Color::BLUE)
    return 0
```

---

## 003 — enum: an explicit value resets the running counter

```ura
proto printf(fmt i8[], ...) i32
enum Dir:
    NORTH = 1,
    EAST,
    SOUTH,
    WEST,

fn main() i32:
    printf("%d%d%d%d\n", Dir::NORTH, Dir::EAST, Dir::SOUTH, Dir::WEST)
    return 0
```

---

## 004 — enum: an enum-typed variable compared to a variant

```ura
proto printf(fmt i8[], ...) i32
enum Color: RED, GREEN, BLUE

fn main() i32:
    c Color = Color::GREEN
    if c == Color::GREEN:
        printf("green\n")
    else:
        printf("other\n")
    return 0
```

---

## 005 — enum: an enum used as a struct field type

```ura
proto printf(fmt i8[], ...) i32
enum Kind: WARRIOR, MAGE, ROGUE

struct Hero:
    kind Kind
    hp i32

fn main() i32:
    h Hero
    h.kind = Kind::MAGE
    h.hp = 30
    printf("%d %d\n", h.kind, h.hp)
    return 0
```

---

## 006 — enum: a variant used before the enum is declared

```ura
proto printf(fmt i8[], ...) i32
fn first() Color:
    return Color::RED

enum Color: RED, GREEN, BLUE

fn main() i32:
    printf("%d\n", first())
    return 0
```

---

## 007 — enum: an enum must declare at least one variant

```ura
proto printf(fmt i8[], ...) i32
enum Nothing:

fn main() i32:
    return 0
```

---

## 008 — enum: a variant name cannot be declared twice

```ura
proto printf(fmt i8[], ...) i32
enum C:
    RED, GREEN, RED

fn main() i32:
    return 0
```

---

## 009 — enum: an explicit variant value must be an integer

```ura
proto printf(fmt i8[], ...) i32
enum C:
    A = hello

fn main() i32:
    return 0
```

---

## 010 — enum: an unknown variant

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B

fn main() i32:
    c C = C::Z
    return 0
```

---

## 011 — enum: a variant of another enum is a different type

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B
enum D: X, Y

fn main() i32:
    d D = C::A
    return 0
```

---

## 012 — enum: a variant is not an i32 without a cast

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B

fn main() i32:
    n i32 = C::B
    return 0
```

