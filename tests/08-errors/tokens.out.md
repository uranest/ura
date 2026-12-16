# tokens out

## 004 — parser error: a function with no name

```stdout
```
```stderr
error: expected a name after 'fn'
at test.ura:4:1
  |
4 | fn () i32:
  | ^^
help: use fn name() i32:
aborting due to 1 error
```
```status
1
```

## 005 — parser error: nothing after =

```stdout
```
```stderr
error: expected a value after '='
at test.ura:4:11
  |
4 |     x i32 =
  |           ^
aborting due to 1 error
```
```status
1
```

## 006 — parser error: nothing after an operator

```stdout
```
```stderr
error: expected a value after '+'
at test.ura:4:15
  |
4 |     x i32 = 1 +
  |               ^
aborting due to 1 error
```
```status
1
```

## 007 — if: basic if: first floor greeting

```stdout
Fresh start
```
```stderr
```
```status
0
```

## 008 — if: if-else: alive or dead check

```stdout
Hero has fallen
```
```stderr
```
```status
0
```

## 009 — if: if-elif-else: floor difficulty rating

```stdout
Normal
```
```stderr
```
```status
0
```

## 010 — function: void fn: announce dungeon floor

```stdout
=== Entering floor 1 ===
=== Entering floor 5 ===
BOSS: The Lich King appears!
```
```stderr
```
```status
0
```

## 011 — function: fn with return value + single-line fns

```stdout
Floor 3 bonus: 150
Hero alive:    True
Boss floor:    True
```
```stderr
```
```status
0
```

## 012 — function: multi-fn: clamp, damage, is_dead

```stdout
Orc takes 17 damage
Orc dead: True
```
```stderr
```
```status
0
```

## 013 — function: value parameters: take_damage

```stdout
<82>
```
```stderr
```
```status
0
```

## 014 — function: a bare return in a void function

```stdout
floor cleared
down
still up
```
```stderr
```
```status
0
```

## 015 — lexer: an unknown escape sequence

```stdout
```
```stderr
error: unknown escape '\q'
at test.ura:5:15
  |
5 |     c char = '\q'
  |               ^^
aborting due to 1 error
```
```status
1
```

## 016 — lexer: a function declaration missing its colon

```stdout
```
```stderr
error: expected ':' after the function header
at test.ura:4:13
  |
4 | fn answer() i32
  |             ^^^
help: use fn answer() i32:
aborting due to 1 error
```
```status
1
```

## 017 — lexer: a function declaration missing its name

```stdout
```
```stderr
error: expected a name after 'fn'
at test.ura:4:1
  |
4 | fn () i32:
  | ^^
help: use fn name() i32:
aborting due to 1 error
```
```status
1
```

## 018 — function: a fn without a return type returns nothing

```stdout
hi
```
```stderr
```
```status
0
```

## 019 — literal: char literals: declare, print, escapes, in a function

```stdout
z
!
A

```
```stderr
```
```status
0
```

## 020 — loop: basic while: count enemy kills

```stdout
<5>
```
```stderr
```
```status
0
```

