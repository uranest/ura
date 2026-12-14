# m07 output

## 001 — enum: auto values start at 0 and count up

```stdout
0 1 2
```
```stderr
```
```status
0
```

## 002 — enum: variants on one line, comma-separated

```stdout
012
```
```stderr
```
```status
0
```

## 003 — enum: an explicit value resets the running counter

```stdout
1234
```
```stderr
```
```status
0
```

## 004 — enum: an enum-typed variable compared to a variant

```stdout
green
```
```stderr
```
```status
0
```

## 005 — enum: an enum used as a struct field type

```stdout
1 30
```
```stderr
```
```status
0
```

## 006 — enum: a variant used before the enum is declared

```stdout
0
```
```stderr
```
```status
0
```

## 007 — enum: an enum must declare at least one variant

```stdout
```
```stderr
error: enum 'Nothing' has no variants
at test.ura:2:1
  |
2 | enum Nothing:
  | ^^^^
help: add some: enum Nothing: A, B
aborting due to 1 error
```
```status
1
```

## 008 — enum: a variant name cannot be declared twice

```stdout
```
```stderr
error: 'RED' is already declared
at test.ura:3:17
  |
3 |     RED, GREEN, RED
  |                 ^^^
aborting due to 1 error
```
```status
1
```

## 009 — enum: an explicit variant value must be an integer

```stdout
```
```stderr
error: the value of 'A' must be an integer
at test.ura:3:9
  |
3 |     A = hello
  |         ^^^^^
aborting due to 1 error
```
```status
1
```

## 010 — enum: an unknown variant

```stdout
```
```stderr
error: enum 'C' has no variant 'Z'
at test.ura:5:14
  |
5 |     c C = C::Z
  |              ^
help: declare it first, like: enum C: Z
aborting due to 1 error
```
```status
1
```

## 011 — enum: a variant of another enum is a different type

```stdout
```
```stderr
error: expected 'D', found 'C'
at test.ura:6:14
  |
6 |     d D = C::A
  |              ^
aborting due to 1 error
```
```status
1
```

## 012 — enum: a variant is not an i32 without a cast

```stdout
```
```stderr
error: expected 'i32', found 'C'
at test.ura:5:16
  |
5 |     n i32 = C::B
  |                ^
aborting due to 1 error
```
```status
1
```

## 013 — match: over an enum inside a function

```stdout
1 -1
```
```stderr
```
```status
0
```

## 014 — match: a single-value case matches

```stdout
one
```
```stderr
```
```status
0
```

## 015 — match: a case with several values

```stdout
small
```
```stderr
```
```status
0
```

## 016 — match: default runs when nothing matches

```stdout
fallback
```
```stderr
```
```status
0
```

## 017 — match: break leaves the match early

```stdout
before
after
```
```stderr
```
```status
0
```

## 018 — match: break exits the match, not the enclosing loop

```stdout
1
2
3
```
```stderr
```
```status
0
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```stdout
1
3
```
```stderr
```
```status
0
```

## 020 — match: a case needs at least one value

```stdout
```
```stderr
error: expected a value after 'case'
at test.ura:5:9
  |
5 |         case:
  |         ^^^^
help: write the value, like: case 1:
aborting due to 1 error
```
```status
1
```

## 021 — match: case value type must match the subject

```stdout
```
```stderr
error: expected 'i32', found 'i8[]'
at test.ura:5:14
  |
5 |         case "x":
  |              ^^^
aborting due to 1 error
```
```status
1
```

## 022 — match: a case with no enclosing match

```stdout
```
```stderr
error: 'case' without a matching 'match'
at test.ura:3:5
  |
3 |     case 1:
  |     ^^^^
help: put it inside a match, like: match a:
aborting due to 1 error
```
```status
1
```

## 023 — match: a default with no enclosing match

```stdout
```
```stderr
error: 'default' without a matching 'match'
at test.ura:3:5
  |
3 |     default:
  |     ^^^^^^^
help: put it inside a match, like: match a:
aborting due to 1 error
```
```status
1
```

## 024 — match: default must be the last branch

```stdout
```
```stderr
error: 'default' must be the last branch
at test.ura:5:9
  |
5 |         default:
  |         ^^^^^^^
help: move it below the cases
aborting due to 1 error
```
```status
1
```

## 025 — match: the subject must be an integer or an enum

```stdout
```
```stderr
error: can't match on 'f64'
at test.ura:5:11
  |
5 |     match a:
  |           ^
help: match works on integers and enums
aborting due to 1 error
```
```status
1
```

## 026 — match: the subject is evaluated once

```stdout
next
two
```
```stderr
```
```status
0
```

