# m05 output

## 011 — mod: a module function is called with ::

```stdout
1
```
```stderr
```
```status
0
```

## 012 — mod: nested modules: a::b::f()

```stdout
42
```
```stderr
```
```status
0
```

## 014 — mod: a module may be referenced before it is declared

```stdout
7
```
```stderr
```
```status
0
```

## 015 — mod: a module function calls a sibling unqualified

```stdout
6
```
```stderr
```
```status
0
```

## 016 — mod: a struct declared in a module, used as mod::Type

```stdout
9
```
```stderr
```
```status
0
```

## 018 — mod: calling a module member with . is an error

```stdout
```
```stderr
error: 'lib' is a mod, not a value
at test.ura:8:20
  |
8 |     printf("%d\n", lib.foo())
  |                    ^^^
help: reach its members with ::, like: lib::name
aborting due to 1 error
```
```status
1
```

## 019 — mod: an unknown member of a known module is an error

```stdout
```
```stderr
error: 'lib' has no function 'bar'
at test.ura:8:25
  |
8 |     printf("%d\n", lib::bar())
  |                         ^^^
aborting due to 1 error
```
```status
1
```

## 020 — mod: a global inside a module, read and written with ::

```stdout
5 6
```
```stderr
```
```status
0
```

## 021 — mod: a module call is arity-checked

```stdout
```
```stderr
error: 'foo' expects 1 arguments, found 2
at test.ura:8:25
  |
8 |     printf("%d\n", lib::foo(1, 2))
  |                         ^^^
aborting due to 1 error
```
```status
1
```

## 023 — mod: a struct attribute with the name of a module global

```stdout
1 2
```
```stderr
```
```status
0
```

## 007 — lexer: use missing opening quote

```stdout
```
```stderr
error: expected '"' after 'use'
at test.ura:2:1
  |
2 | use @/header
  | ^^^
help: write the path in quotes, like: use "name"
aborting due to 1 error
```
```status
1
```

## 008 — lexer: use with unclosed quote

```stdout
```
```stderr
error: unterminated 'use' path, expected closing '"'
at test.ura:2:5
  |
2 | use "@/header
  |     ^^^^^^^^^
aborting due to 1 error
```
```status
1
```

## 009 — lexer: link missing opening quote

```stdout
```
```stderr
error: expected '"' after 'link'
at test.ura:3:1
  |
3 | link header.h
  | ^^^^
help: write the path in quotes, like: link "name"
aborting due to 1 error
```
```status
1
```

## 010 — lexer: link with unclosed quote

```stdout
```
```stderr
error: unterminated 'link' path, expected closing '"'
at test.ura:3:6
  |
3 | link "header.h
  |      ^^^^^^^^^
aborting due to 1 error
```
```status
1
```

## 024 — ura::line, ura::filename, ura::function

```stdout
test.ura:8 in where
show 13
20
```
```stderr
```
```status
0
```

