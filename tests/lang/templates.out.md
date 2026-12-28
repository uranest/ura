# templates out

## 001 — template: struct with a type parameter

```stdout
```
```stderr
```
```status
7
```

## 002 — template: method that takes the type parameter

```stdout
```
```stderr
```
```status
20
```

## 003 — template: two type parameters

```stdout
```
```stderr
```
```status
5
```

## 004 — template: two instances of the same template

```stdout
```
```stderr
```
```status
3
```

## 005 — template: a template inside itself

```stdout
```
```stderr
```
```status
9
```

## 006 — template: proto inside a template keeps its symbol

```stdout
```
```stderr
```
```status
0
```

## 007 — template: function called with type arguments

```stdout
```
```stderr
```
```status
11
```

## 009 — templates: too many type arguments

```stdout
```
```stderr
error: 'Box' takes 1 type argument, got 2
at test.ura:6:6
  |
6 |    b Box<i32, i8>
  |      ^^^
help: it is declared 'template<T>'
aborting due to 1 error
```
```status
1
```

## 010 — templates: used without type arguments

```stdout
```
```stderr
error: expected '<' after 'Box'
at test.ura:6:6
  |
6 |    b Box
  |      ^^^
help: use Box<T>, with the types it needs
aborting due to 1 error
```
```status
1
```

## 011 — templates: parameter is not a name

```stdout
```
```stderr
error: expected names after template
at test.ura:1:10
  |
1 | template<3>:
  |          ^
help: use template<T, V>
aborting due to 1 error
```
```status
1
```

## 012 — templates: body holds something else

```stdout
```
```stderr
error: expected struct, mod or fn after template
at test.ura:2:4
  |
2 |    value T
  |    ^^^^^
aborting due to 1 error
```
```status
1
```

## 013 — templates: missing colon

```stdout
```
```stderr
error: expected ':' after 'template'
at test.ura:1:11
  |
1 | template<T>
  |           ^
help: use template<T>:
aborting due to 1 error
```
```status
1
```

## 014 — template: declared inside a function

```stdout
```
```stderr
```
```status
4
```

## 015 — templates: used outside the scope it is declared in

```stdout
```
```stderr
```
```status
0
```

## 016 — template: Maybe<T> is some(value) or none()

```stdout
```
```stderr
```
```status
33
```

## 017 — template: Promise<T> is pending, ok(value) or fail(String)

```stdout
```
```stderr
```
```status
42
```

## 018 — template: Vec of T filled with Array push

```stdout
```
```stderr
```
```status
7
```

## 019 — heap: Raw alloc copy release returns Mem ok or err

```stdout
10 20 30
0 7
```
```stderr
```
```status
0
```

## 020 — template: Raw of i8[] rows, sizeof through T

```stdout
a b
```
```stderr
```
```status
0
```

## 021 — template: method on a struct uses self

```stdout
```
```stderr
```
```status
42
```

