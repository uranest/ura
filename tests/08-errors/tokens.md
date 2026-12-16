# 08-errors

## index

- 004 — parser error: a function with no name
- 005 — parser error: nothing after =
- 006 — parser error: nothing after an operator
- 007 — if: basic if: first floor greeting
- 008 — if: if-else: alive or dead check
- 009 — if: if-elif-else: floor difficulty rating
- 010 — function: void fn: announce dungeon floor
- 011 — function: fn with return value + single-line fns
- 012 — function: multi-fn: clamp, damage, is_dead
- 013 — function: value parameters: take_damage
- 014 — function: a bare return in a void function
- 015 — lexer: an unknown escape sequence
- 016 — lexer: a function declaration missing its colon
- 017 — lexer: a function declaration missing its name
- 018 — function: a fn without a return type returns nothing
- 019 — literal: char literals: declare, print, escapes, in a function
- 020 — loop: basic while: count enemy kills

---

## 004 — parser error: a function with no name

```ura
// error: expected a name after 'fn'
// help: use fn name() i32:
use "@/core"
fn () i32:
    return 0
```

---

## 005 — parser error: nothing after =

```ura
// error: expected a value after '='
use "@/core"
fn main() i32:
    x i32 =
    return 0
```

---

## 006 — parser error: nothing after an operator

```ura
// error: expected a value after '+'
use "@/core"
fn main() i32:
    x i32 = 1 +
    return x
```

---

## 007 — if: basic if: first floor greeting

```ura
// stdout: Fresh start
// expect: 0
use "@/core"

fn main() i32:
    floor i32 = 1
    if floor == 1:
        io::out("Fresh start\n")
    return 0
```

---

## 008 — if: if-else: alive or dead check

```ura
// stdout: Hero has fallen
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 0
    if hp > 0:
        io::out("Hero is alive\n")
    else:
        io::out("Hero has fallen\n")
    return 0
```

---

## 009 — if: if-elif-else: floor difficulty rating

```ura
// stdout: Normal
// expect: 0
use "@/core"

fn main() i32:
    floor i32 = 6
    if floor < 3:
        io::out("Easy\n")
    elif floor < 7:
        io::out("Normal\n")
    else:
        io::out("Hard\n")
    return 0
```

---

## 010 — function: void fn: announce dungeon floor

```ura
// stdout: === Entering floor 1 ===
// stdout: === Entering floor 5 ===
// stdout: BOSS: The Lich King appears!
// expect: 0
use "@/core"

fn announce_floor(floor i32):
    io::out($"=== Entering floor {floor} ===\n")

fn announce_boss(name char[]):
    io::out($"BOSS: {name} appears!\n")

fn main() i32:
    announce_floor(1)
    announce_floor(5)
    announce_boss("The Lich King")
    return 0
```

---

## 011 — function: fn with return value + single-line fns

```ura
// stdout: Floor 3 bonus: 150
// stdout: Hero alive:    True
// stdout: Boss floor:    True
// expect: 0
use "@/core"

fn victory_bonus(floor i32) i32:
    return floor * 50

fn is_alive(hp i32) bool: return hp > 0
fn is_boss_floor(floor i32) bool: return floor == 10

fn main() i32:
    bonus i32 = victory_bonus(3)
    io::out($"Floor 3 bonus: {bonus}\n")
    io::out($"Hero alive:    {is_alive(80)}\n")
    io::out($"Boss floor:    {is_boss_floor(10)}\n")
    return 0
```

---

## 012 — function: multi-fn: clamp, damage, is_dead

```ura
// stdout: Orc takes 17 damage
// stdout: Orc dead: True
// expect: 0
use "@/core"

fn clamp(val i32, lo i32, hi i32) i32:
    if val < lo:
        return lo
    if val > hi:
        return hi
    return val

fn damage(atk i32, def i32) i32:
    return clamp(atk - def, 0, 999)

fn is_dead(hp i32) bool:
    return hp <= 0

fn main() i32:
    d i32 = damage(25, 8)
    io::out($"Orc takes {d} damage\n")
    io::out($"Orc dead: {is_dead(d - 60)}\n")
    return 0
```

---

## 013 — function: value parameters: take_damage

```ura
// stdout: <82>
// expect: 0
use "@/core"

fn take_damage(hp i32, atk i32) i32:
    return hp - atk

fn main() i32:
    result i32 = take_damage(100, 18)
    io::out($"<{result}>\n")
    return 0
```

---

## 014 — function: a bare return in a void function

```ura
// stdout: floor cleared
// stdout: down
// stdout: still up
// expect: 0
use "@/core"

fn announce():
    io::out("floor cleared\n")
    return

fn guard(hp i32):
    if hp <= 0:
        io::out("down\n")
        return
    io::out("still up\n")

fn main() i32:
    announce()
    guard(0)
    guard(5)
    return 0
```

---

## 015 — lexer: an unknown escape sequence

```ura
// error: unknown escape '\q'
use "@/core"

fn main() i32:
    c char = '\q'
    io::out($"{c}\n")
    return 0
```

---

## 016 — lexer: a function declaration missing its colon

```ura
// error: expected ':' after the function header
use "@/core"

fn answer() i32
    return 42

fn main() i32:
    io::out($"{answer()}\n")
    return 0
```

---

## 017 — lexer: a function declaration missing its name

```ura
// error: expected a name after 'fn'
use "@/core"

fn () i32:
    return 0

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 018 — function: a fn without a return type returns nothing

```ura
// stdout: hi
// expect: 0
use "@/core"

fn greet():
    io::out("hi\n")

fn main() i32:
    greet()
    return 0
```

---

## 019 — literal: char literals: declare, print, escapes, in a function

```ura
// stdout: z
// stdout: !
// stdout: A
// expect: 0
use "@/core"

fn grade() char:
    return 'A'

fn main() i32:
    c char = 'z'
    io::out($"{c}\n")
    io::out("!\n")
    io::out($"{grade()}\n")
    io::out("\n")
    return 0
```

---

## 020 — loop: basic while: count enemy kills

```ura
// stdout: <5>
// expect: 0
use "@/core"

fn main() i32:
    kills i32 = 0
    while kills < 5:
        kills = kills + 1
    io::out($"<{kills}>\n")
    return 0
```

