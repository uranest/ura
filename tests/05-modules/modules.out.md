# modules out

## 001 — macro: @if/@elif/@else selects the matching platform branch

```stdout
unix
```
```stderr
```
```status
0
```

## 002 — macro: or joins two platform checks

```stdout
posix
```
```stderr
```
```status
0
```

## 003 — macro: a non-matching branch is cleaned before parsing

```stdout
kept
```
```stderr
```
```status
0
```

## 004 — macro: a platform-gated top-level declaration

```stdout
7
```
```stderr
```
```status
0
```

## 005 — macro: @if selects a return inside a function

```stdout
1
```
```stderr
```
```status
0
```

## 006 — macro: @if inside a struct picks an attribute

```stdout
4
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

## 030 — macro: has() is false for a library that is not there

```stdout
no nothing
```
```stderr
```
```status
0
```

## 031 — macro: @error stops the build with a message

```stdout
```
```stderr
error: nothing_like_this is not installed
at test.ura:3:5
  |
3 |     @error "nothing_like_this is not installed" "linux: sudo apt install libnothing-dev"
  |     ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
help: linux: sudo apt install libnothing-dev
aborting due to 1 error
```
```status
1
```

## 032 — macro: @if on something it can't check

```stdout
```
```stderr
error: @if checks os, arch and has("lib")
at test.ura:2:13
  |
2 | @if version == 2:
  |             ^^
help: use @if os == "linux" and has("SDL2"):
aborting due to 1 error
```
```status
1
```

## 033 — macros: @if / @elif / @else on os and has()

```stdout
other
```
```stderr
```
```status
0
```

## 034 — os: argc and argv from mod os

```stdout
argc: 1
argv: 1
```
```stderr
```
```status
0
```

## 035 — mod: two modules may share a global name

```stdout
2147483647 -2147483648
```
```stderr
```
```status
0
```

