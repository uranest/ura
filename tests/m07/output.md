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

