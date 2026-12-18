# tokens ucg

## 004 — parser error: a function with no name

```ucg
```

## 005 — parser error: nothing after =

```ucg
```

## 006 — parser error: nothing after an operator

```ucg
```

## 007 — if: basic if: first floor greeting

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare floor i32
    floor = 1 i32
    if:
        t0 = load floor
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "Fresh start\n"
        call io.out(t2)
    end
    return 0 i32
end
```

## 008 — if: if-else: alive or dead check

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare hp i32
    hp = 0 i32
    if:
        t0 = load hp
        t1 = gt t0, 0 i32
    then t1:
        t2 = array "Hero is alive\n"
        call io.out(t2)
    else:
        t3 = array "Hero has fallen\n"
        call io.out(t3)
    end
    return 0 i32
end
```

## 009 — if: if-elif-else: floor difficulty rating

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare floor i32
    floor = 6 i32
    if:
        t0 = load floor
        t1 = lt t0, 3 i32
    then t1:
        t2 = array "Easy\n"
        call io.out(t2)
    elif:
        t3 = load floor
        t4 = lt t3, 7 i32
    then t4:
        t5 = array "Normal\n"
        call io.out(t5)
    else:
        t6 = array "Hard\n"
        call io.out(t6)
    end
    return 0 i32
end
```

## 010 — function: void fn: announce dungeon floor

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn announce_floor(floor i32) void:
    t0 = array "=== Entering floor "
    t1 = load floor
    t2 = array " ===\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    return
end
fn announce_boss(name i8[]) void:
    t0 = array "BOSS: "
    t1 = load name
    t2 = array " appears!\n"
    t3 = format "%s%s%s", t0, t1, t2
    call io.out(t3)
    free t3
    return
end
fn main() i32:
    call announce_floor(1 i32)
    call announce_floor(5 i32)
    t0 = array "The Lich King"
    call announce_boss(t0)
    return 0 i32
end
```

## 011 — function: fn with return value + single-line fns

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn victory_bonus(floor i32) i32:
    t0 = load floor
    t1 = mul t0, 50 i32
    return t1
end
fn is_alive(hp i32) u1:
    t0 = load hp
    t1 = gt t0, 0 i32
    return t1
end
fn is_boss_floor(floor i32) u1:
    t0 = load floor
    t1 = eq t0, 10 i32
    return t1
end
fn main() i32:
    declare bonus i32
    t0 = call victory_bonus(3 i32)
    bonus = t0
    t1 = array "Floor 3 bonus: "
    t2 = load bonus
    t3 = array "\n"
    t4 = format "%s%d%s", t1, t2, t3
    call io.out(t4)
    free t4
    t5 = array "Hero alive:    "
    t6 = call is_alive(80 i32)
    t7 = array "\n"
    t8 = format "%s%s%s", t5, t6, t7
    call io.out(t8)
    free t8
    t9 = array "Boss floor:    "
    t10 = call is_boss_floor(10 i32)
    t11 = array "\n"
    t12 = format "%s%s%s", t9, t10, t11
    call io.out(t12)
    free t12
    return 0 i32
end
```

## 012 — function: multi-fn: clamp, damage, is_dead

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn clamp(val i32, lo i32, hi i32) i32:
    if:
        t0 = load val
        t1 = load lo
        t2 = lt t0, t1
    then t2:
        t3 = load lo
        return t3
    end
    if:
        t4 = load val
        t5 = load hi
        t6 = gt t4, t5
    then t6:
        t7 = load hi
        return t7
    end
    t8 = load val
    return t8
end
fn damage(atk i32, def i32) i32:
    t0 = load atk
    t1 = load def
    t2 = sub t0, t1
    t3 = call clamp(t2, 0 i32, 999 i32)
    return t3
end
fn is_dead(hp i32) u1:
    t0 = load hp
    t1 = le t0, 0 i32
    return t1
end
fn main() i32:
    declare d i32
    t0 = call damage(25 i32, 8 i32)
    d = t0
    t1 = array "Orc takes "
    t2 = load d
    t3 = array " damage\n"
    t4 = format "%s%d%s", t1, t2, t3
    call io.out(t4)
    free t4
    t5 = array "Orc dead: "
    t6 = load d
    t7 = sub t6, 60 i32
    t8 = call is_dead(t7)
    t9 = array "\n"
    t10 = format "%s%s%s", t5, t8, t9
    call io.out(t10)
    free t10
    return 0 i32
end
```

## 013 — function: value parameters: take_damage

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn take_damage(hp i32, atk i32) i32:
    t0 = load hp
    t1 = load atk
    t2 = sub t0, t1
    return t2
end
fn main() i32:
    declare result i32
    t0 = call take_damage(100 i32, 18 i32)
    result = t0
    t1 = array "<"
    t2 = load result
    t3 = array ">\n"
    t4 = format "%s%d%s", t1, t2, t3
    call io.out(t4)
    free t4
    return 0 i32
end
```

## 014 — function: a bare return in a void function

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn announce() void:
    t0 = array "floor cleared\n"
    call io.out(t0)
    return
end
fn guard(hp i32) void:
    if:
        t0 = load hp
        t1 = le t0, 0 i32
    then t1:
        t2 = array "down\n"
        call io.out(t2)
        return
    end
    t3 = array "still up\n"
    call io.out(t3)
    return
end
fn main() i32:
    call announce()
    call guard(0 i32)
    call guard(5 i32)
    return 0 i32
end
```

## 015 — lexer: an unknown escape sequence

```ucg
```

## 016 — lexer: a function declaration missing its colon

```ucg
```

## 017 — lexer: a function declaration missing its name

```ucg
```

## 018 — function: a fn without a return type returns nothing

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn greet() void:
    t0 = array "hi\n"
    call io.out(t0)
    return
end
fn main() i32:
    call greet()
    return 0 i32
end
```

## 019 — literal: char literals: declare, print, escapes, in a function

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn grade() i8:
    return 65 i8
end
fn main() i32:
    declare c i8
    c = 122 i8
    t0 = array ""
    t1 = load c
    t2 = cast t1 to i32
    t3 = array "\n"
    t4 = format "%s%c%s", t0, t2, t3
    call io.out(t4)
    free t4
    t5 = array "!\n"
    call io.out(t5)
    t6 = array ""
    t7 = call grade()
    t8 = cast t7 to i32
    t9 = array "\n"
    t10 = format "%s%c%s", t6, t8, t9
    call io.out(t10)
    free t10
    t11 = array "\n"
    call io.out(t11)
    return 0 i32
end
```

## 020 — loop: basic while: count enemy kills

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare kills i32
    kills = 0 i32
    while:
        t0 = load kills
        t1 = lt t0, 5 i32
    then t1:
        t2 = load kills
        t3 = add t2, 1 i32
        kills = t3
    end
    t4 = array "<"
    t5 = load kills
    t6 = array ">\n"
    t7 = format "%s%d%s", t4, t5, t6
    call io.out(t7)
    free t7
    return 0 i32
end
```

## 069 — tokenizer error: character with two letters

```ucg
```

## 070 — name error: a variable used before its declaration

```ucg
```

## 071 — name error: a variable declared twice

```ucg
```

## 072 — name error: a function declared twice

```ucg
```

## 073 — function: redeclaring a function

```ucg
```

## 074 — function: too many arguments

```ucg
```

## 075 — function: an argument of the wrong type

```ucg
```

## 076 — function: two parameters with the same name

```ucg
```

## 077 — lexer: unterminated block comment

```ucg
```

## 078 — lexer: a parameter missing its type

```ucg
```

## 079 — lexer: if and while missing their colon

```ucg
```

## 080 — lexer: a struct declaration missing its name

```ucg
```

## 092 — tokenizer: character with two letters

```ucg
```

## 093 — functions: missing name

```ucg
```

## 094 — functions: defined twice

```ucg
```

## 095 — functions: overloaded on return type only

```ucg
```

## 096 — expressions: missing operand

```ucg
```

## 097 — expressions: assign to a literal

```ucg
```

## 098 — expressions: assign to a call

```ucg
```

## 099 — expressions: compare a number and a string

```ucg
```

## 100 — calls: trailing comma

```ucg
```

## 101 — calls: use a void result

```ucg
```

## 102 — types: bool into i32

```ucg
```

## 103 — types: number into bool

```ucg
```

## 112 — functions: parameter declared twice

```ucg
```

## 113 — variables: declared twice

```ucg
```

## 114 — variables: used before its declaration

```ucg
```

## 116 — type: compound assignment/unary operator

```ucg
fn main() i32:
    declare a i32
    a = -10 i32
    t0 = load a
    t1 = add t0, 2 i32
    a = t1
    t2 = load a
    t3 = mul t2, 4 i32
    a = t3
    t4 = load a
    t5 = div t4, 2 i32
    a = t5
    t6 = load a
    t7 = sub t6, 2 i32
    a = t7
    t8 = load a
    t9 = mod t8, 3 i32
    a = t9
    return 0 i32
end
```

## 118 — lexer: member access with no member name after .

```ucg
```

## 119 — name error: unknown type

```ucg
```

## 120 — functions: variadic not last

```ucg
```

## 121 — functions: unknown return type

```ucg
```

## 122 — functions: unknown parameter type

```ucg
```

## 123 — variables: unknown type

```ucg
```

## 124 — control flow: if without a condition

```ucg
```

## 125 — lexer: proto not followed by fn

```ucg
```

## 126 — builtin: custom putchar via write: print dungeon tiles

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn putchar(c i8) i32:
    declare buf i8[]
    t0 = load c
    t1 = array [t0, 0 i8]
    buf = t1
    t2 = load buf
    call io.write(1 i32, t2, 1 i32)
    return 0 i32
end
fn main() i32:
    t0 = call putchar(68 i8)
    t1 = call putchar(85 i8)
    t2 = call putchar(78 i8)
    t3 = call putchar(71 i8)
    t4 = call putchar(69 i8)
    t5 = call putchar(79 i8)
    t6 = call putchar(78 i8)
    t7 = call putchar(10 i8)
    return 0 i32
end
```

## 127 — lexer: a newline inside a string is an error, join two strings instead

```ucg
```

## 128 — operator: calling .clean() yourself is rejected

```ucg
```

## 129 — structs: method called on the type

```ucg
```

## 130 — struct: from a struct that doesn't exist

```ucg
```

## 131 — ref: a reference function must return a reference, not a bare value

```ucg
```

## 132 — struct: an unknown type as a parameter

```ucg
```

