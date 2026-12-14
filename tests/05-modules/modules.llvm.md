# modules llvm

## 001 — macro: @if/@elif/@else selects the matching platform branch

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [6 x i8], align 1
  %1 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  store i8 117, i8* %1, align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 1
  store i8 110, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 2
  store i8 105, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 3
  store i8 120, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 4
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 5
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  ret i32 0
}
```

## 002 — macro: or joins two platform checks

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [7 x i8], align 1
  %1 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  store i8 112, i8* %1, align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 1
  store i8 111, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 2
  store i8 115, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 3
  store i8 105, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 4
  store i8 120, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 5
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 6
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  %9 = call i32 (i8*, ...) @printf(i8* %8)
  ret i32 0
}
```

## 003 — macro: a non-matching branch is dropped before parsing

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [6 x i8], align 1
  %1 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  store i8 107, i8* %1, align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 1
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 2
  store i8 112, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 3
  store i8 116, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 4
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 5
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  ret i32 0
}
```

## 004 — macro: a platform-gated top-level declaration

```llvm
@n = global i32 0

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  store i32 7, i32* @n, align 4
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %n = load i32, i32* @n, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %n)
  ret i32 0
}
```

## 005 — macro: @if selects a return inside a function

```llvm
declare i32 @printf(i8*, ...)

define i32 @tag() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 @tag()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 006 — macro: @if inside a struct picks an attribute

```llvm
%Box = type { i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %b = alloca %Box, align 8
  store %Box zeroinitializer, %Box* %b, align 4
  %attr = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %attr1 = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %attr2)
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
declare i32 @printf(i8*, ...)

define i32 @lib.foo() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 @lib.foo()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 012 — mod: nested modules: a::b::f()

```llvm
declare i32 @printf(i8*, ...)

define i32 @a.b.f() {
entry:
  ret i32 42
}

define i32 @main() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 @a.b.f()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 014 — mod: a module may be referenced before it is declared

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 @later.hi()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}

define i32 @later.hi() {
entry:
  ret i32 7
}
```

## 015 — mod: a module function calls a sibling unqualified

```llvm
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
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 @m.use_it()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 016 — mod: a struct declared in a module, used as mod::Type

```llvm
%Point = type { i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 9, i32* %attr, align 4
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %attr1 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %attr2)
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
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %lib.x = load i32, i32* @lib.x, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %lib.x)
  call void @lib.bump()
  %7 = alloca [4 x i8], align 1
  %8 = getelementptr inbounds [4 x i8], [4 x i8]* %7, i32 0, i32 0
  store i8 37, i8* %8, align 1
  %9 = getelementptr inbounds [4 x i8], [4 x i8]* %7, i32 0, i32 1
  store i8 100, i8* %9, align 1
  %10 = getelementptr inbounds [4 x i8], [4 x i8]* %7, i32 0, i32 2
  store i8 10, i8* %10, align 1
  %11 = getelementptr inbounds [4 x i8], [4 x i8]* %7, i32 0, i32 3
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [4 x i8], [4 x i8]* %7, i32 0, i32 0
  %lib.x1 = load i32, i32* @lib.x, align 4
  %13 = call i32 (i8*, ...) @printf(i8* %12, i32 %lib.x1)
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

declare i32 @printf(i8*, ...)

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 37, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 100, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 32, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %geo.x = load i32, i32* @geo.x, align 4
  %self1 = load %Point*, %Point** %self, align 8
  %attr = getelementptr inbounds %Point, %Point* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 %geo.x, i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  store i32 1, i32* @geo.x, align 4
  %p = alloca %Point, align 8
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

declare i32 @printf(i8*, ...)

define void @where() {
entry:
  %0 = alloca [13 x i8], align 1
  %1 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 1
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 2
  store i8 58, i8* %3, align 1
  %4 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 3
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 4
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 5
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 6
  store i8 105, i8* %7, align 1
  %8 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 7
  store i8 110, i8* %8, align 1
  %9 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 8
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 9
  store i8 37, i8* %10, align 1
  %11 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 10
  store i8 115, i8* %11, align 1
  %12 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 11
  store i8 10, i8* %12, align 1
  %13 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 12
  store i8 0, i8* %13, align 1
  %14 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 0
  %15 = alloca [9 x i8], align 1
  %16 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 0
  store i8 116, i8* %16, align 1
  %17 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 1
  store i8 101, i8* %17, align 1
  %18 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 2
  store i8 115, i8* %18, align 1
  %19 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 3
  store i8 116, i8* %19, align 1
  %20 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 4
  store i8 46, i8* %20, align 1
  %21 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 5
  store i8 117, i8* %21, align 1
  %22 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 6
  store i8 114, i8* %22, align 1
  %23 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 7
  store i8 97, i8* %23, align 1
  %24 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 8
  store i8 0, i8* %24, align 1
  %25 = getelementptr inbounds [9 x i8], [9 x i8]* %15, i32 0, i32 0
  %26 = alloca [6 x i8], align 1
  %27 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 0
  store i8 119, i8* %27, align 1
  %28 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 1
  store i8 104, i8* %28, align 1
  %29 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 2
  store i8 101, i8* %29, align 1
  %30 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 3
  store i8 114, i8* %30, align 1
  %31 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 4
  store i8 101, i8* %31, align 1
  %32 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 5
  store i8 0, i8* %32, align 1
  %33 = getelementptr inbounds [6 x i8], [6 x i8]* %26, i32 0, i32 0
  %34 = call i32 (i8*, ...) @printf(i8* %14, i8* %25, i32 8, i8* %33)
  ret void
}

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 37, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 115, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 32, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %10 = alloca [5 x i8], align 1
  %11 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 0
  store i8 115, i8* %11, align 1
  %12 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 1
  store i8 104, i8* %12, align 1
  %13 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 2
  store i8 111, i8* %13, align 1
  %14 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 3
  store i8 119, i8* %14, align 1
  %15 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 4
  store i8 0, i8* %15, align 1
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %10, i32 0, i32 0
  %17 = call i32 (i8*, ...) @printf(i8* %9, i8* %16, i32 13)
  ret void
}

define i32 @main() {
entry:
  call void @where()
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  call void @Point.show(%Point* %p)
  %n = alloca i32, align 4
  store i32 20, i32* %n, align 4
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %n1)
  ret i32 0
}
```

## 030 — macro: has() is false for a library that is not there

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [12 x i8], align 1
  %1 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 0
  store i8 110, i8* %1, align 1
  %2 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 1
  store i8 111, i8* %2, align 1
  %3 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 3
  store i8 110, i8* %4, align 1
  %5 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 4
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 5
  store i8 116, i8* %6, align 1
  %7 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 6
  store i8 104, i8* %7, align 1
  %8 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 7
  store i8 105, i8* %8, align 1
  %9 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 8
  store i8 110, i8* %9, align 1
  %10 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 9
  store i8 103, i8* %10, align 1
  %11 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 10
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 11
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 0
  %14 = call i32 (i8*, ...) @printf(i8* %13)
  ret i32 0
}
```

## 031 — macro: @error stops the build with a message

```llvm
```

## 032 — macro: @if on something it can't check

```llvm
```

