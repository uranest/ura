# modules llvm

## 001 — macro: @if/@elif/@else selects the matching platform branch

```llvm
@str = private global [6 x i8] c"unix\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 002 — macro: or joins two platform checks

```llvm
@str = private global [7 x i8] c"posix\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 003 — macro: a non-matching branch is cleaned before parsing

```llvm
@str = private global [6 x i8] c"kept\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 004 — macro: a platform-gated top-level declaration

```llvm
@n = global i32 0
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  store i32 7, i32* @n, align 4
  %n = load i32, i32* @n, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %n)
  ret i32 0
}
```

## 005 — macro: @if selects a return inside a function

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @tag() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = call i32 @tag()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 006 — macro: @if inside a struct picks an attribute

```llvm
%Box = type { i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %b = alloca %Box, align 8
  store %Box zeroinitializer, %Box* %b, align 4
  %attr = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret i32 0
}
```

## 007 — lexer: use missing opening quote

```llvm
```

## 008 — lexer: use with unclosed quote

```llvm
```

## 009 — lexer: link missing opening quote

```llvm
```

## 010 — lexer: link with unclosed quote

```llvm
```

## 011 — mod: a module function is called with ::

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @lib.foo() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = call i32 @lib.foo()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 012 — mod: nested modules: a::b::f()

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @a.b.f() {
entry:
  ret i32 42
}

define i32 @main() {
entry:
  %0 = call i32 @a.b.f()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 014 — mod: a module may be referenced before it is declared

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 @later.hi()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}

define i32 @later.hi() {
entry:
  ret i32 7
}
```

## 015 — mod: a module function calls a sibling unqualified

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @m.helper() {
entry:
  ret i32 5
}

define i32 @m.use_it() {
entry:
  %0 = call i32 @m.helper()
  %1 = add i32 %0, 1
  ret i32 %1
}

define i32 @main() {
entry:
  %0 = call i32 @m.use_it()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 016 — mod: a struct declared in a module, used as mod::Type

```llvm
%Point = type { i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 9, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret i32 0
}
```

## 018 — mod: calling a module member with . is an error

```llvm
```

## 019 — mod: an unknown member of a known module is an error

```llvm
```

## 020 — mod: a global inside a module, read and written with ::

```llvm
@lib.x = global i32 0
@str = private global [4 x i8] c"%d \00"
@str.1 = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define void @lib.bump() {
entry:
  %lib.x = load i32, i32* @lib.x, align 4
  %0 = add i32 %lib.x, 1
  store i32 %0, i32* @lib.x, align 4
  ret void
}

define i32 @main() {
entry:
  store i32 5, i32* @lib.x, align 4
  %lib.x = load i32, i32* @lib.x, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %lib.x)
  call void @lib.bump()
  %lib.x1 = load i32, i32* @lib.x, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i32 %lib.x1)
  ret i32 0
}
```

## 021 — mod: a module call is arity-checked

```llvm
```

## 023 — mod: a struct attribute with the name of a module global

```llvm
%Point = type { i32 }

@geo.x = global i32 0
@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %geo.x = load i32, i32* @geo.x, align 4
  %self1 = load %Point*, %Point** %self, align 8
  %attr = getelementptr inbounds %Point, %Point* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %geo.x, i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store i32 1, i32* @geo.x, align 4
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 2, i32* %attr, align 4
  call void @Point.show(%Point* %p)
  ret i32 0
}
```

## 024 — ura::line, ura::filename, ura::function

```llvm
%Point = type { i32 }

@str = private global [13 x i8] c"%s:%d in %s\0A\00"
@str.1 = private global [9 x i8] c"test.ura\00"
@str.2 = private global [6 x i8] c"where\00"
@str.3 = private global [7 x i8] c"%s %d\0A\00"
@str.4 = private global [5 x i8] c"show\00"
@str.5 = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define void @where() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 8, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  ret void
}

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.4, i32 0, i32 0), i32 13)
  ret void
}

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  %n = alloca i32, align 4
  call void @where()
  store %Point zeroinitializer, %Point* %p, align 4
  call void @Point.show(%Point* %p)
  store i32 20, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i32 %n1)
  ret i32 0
}
```

## 030 — macro: has() is false for a library that is not there

```llvm
@str = private global [12 x i8] c"no nothing\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 031 — macro: @error stops the build with a message

```llvm
```

## 032 — macro: @if on something it can't check

```llvm
```

## 033 — macros: @if / @elif / @else on os and has()

```llvm
@name = global i8* null
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [5 x i8] c"unix\00"
@str.2 = private global [7 x i8] c"other\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i8** @name, align 8
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0))
  ret i32 0
}
```

