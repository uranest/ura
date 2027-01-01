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

## 002 — struct: destructor must return nothing or Status

```stdout
```
```stderr
error: 'operator clean' takes one &Struct and returns nothing or Status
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

## 005 — array: indexed and plain items can't mix in one literal

```stdout
```
```stderr
error: indexed and plain items can't mix in one literal
at test.ura:5:23
  |
5 |     nums Array<i32> = [
  |                       ^
help: [ [1] = 10 ]
aborting due to 1 error
```
```status
1
```

## 006 — array: indexed literal index type has no operator []=

```stdout
```
```stderr
error: 'Array<i32>' has no operator '[]=' for this index and value
at test.ura:6:15
  |
6 |         ["x"] = 1
  |               ^
help: operator []= (list &T, index i32, value V):
aborting due to 1 error
```
```status
1
```

## 007 — array: indexed literal value type has no operator []=

```stdout
```
```stderr
error: 'Array<i32>' has no operator '[]=' for this index and value
at test.ura:6:13
  |
6 |         [0] = "no"
  |             ^
help: operator []= (list &T, index i32, value V):
aborting due to 1 error
```
```status
1
```

## 008 — array: indexed literal on a raw array

```stdout
```
```stderr
error: indexed items need a type with operator '[]='
at test.ura:3:18
  |
3 |     nums i32[] = [
  |                  ^
help: [ [1] = 10 ]
aborting due to 1 error
```
```status
1
```

## 009 — map: indexed literal key type has no operator []=

```stdout
```
```stderr
error: 'Map<String,i32>' has no operator '[]=' for this index and value
at test.ura:6:13
  |
6 |         [1] = 80
  |             ^
help: operator []= (list &T, index i32, value V):
aborting due to 1 error
```
```status
1
```

## 010 — set: indexed literal needs operator []=

```stdout
```
```stderr
error: 'Set<i32>' has no operator '[]=' for this index and value
at test.ura:6:13
  |
6 |         [0] = 1
  |             ^
help: operator []= (list &T, index i32, value V):
aborting due to 1 error
```
```status
1
```

