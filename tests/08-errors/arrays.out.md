# arrays out

## 001 — lexer: an index with nothing in it

```stdout
```
```stderr
error: unexpected ']'
at test.ura:5:17
  |
5 |     x i32 = arr[]
  |                 ^
error: expected ']' after the index
at test.ura:5:17
  |
5 |     x i32 = arr[]
  |                 ^
help: use x i32 = arr[]]
aborting due to 2 errors
```
```status
1
```

## 002 — struct: destructor must return void

```stdout
```
```stderr
error: 'operator clean' takes one &Struct and returns nothing
at test.ura:7:1
  |
7 | operator clean(value &Box) i32:
  | ^^^^^^^^
help: write it like: operator clean (value &Vec):
aborting due to 1 error
```
```status
1
```

## 003 — call: a & param needs &x

```stdout
```
```stderr
error: expected '&i32', found 'i32'
at test.ura:6:9
  |
6 |     foo(a)
  |         ^
help: pass its address: &a
aborting due to 1 error
```
```status
1
```

## 004 — array: array size is not an integer

```stdout
```
```stderr
error: can't index 'i32'
at test.ura:4:18
  |
4 |     a i32[] = i32[1.5]
  |                  ^
aborting due to 1 error
```
```status
1
```

