# m05 llvm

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

