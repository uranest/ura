# builtins llvm

## 001 — sizeof: types, values, structs and template parameters

```llvm
%P = type { i32, i64 }

@str = private global [17 x i8] c"%lu %lu %lu %lu\0A\00"
@str.1 = private global [13 x i8] c"%lu %lu %lu\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  store i16 0, i16* %x, align 2
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i64 ptrtoint (%P* getelementptr (%P, %P* null, i32 1) to i64), i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64))
  %1 = call i64 @"size<i16>"()
  %2 = call i64 @"size<P>"()
  %3 = call i64 @"size<i32[]>"()
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.1, i32 0, i32 0), i64 %1, i64 %2, i64 %3)
  ret i32 0
}

define i64 @"size<i16>"() {
entry:
  ret i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64)
}

define i64 @"size<P>"() {
entry:
  ret i64 ptrtoint (%P* getelementptr (%P, %P* null, i32 1) to i64)
}

define i64 @"size<i32[]>"() {
entry:
  ret i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
}
```

## 002 — typeof: the type name as text, also in a template

```llvm
%P = type { i32 }

@str = private global [13 x i8] c"%s %s %s %s\0A\00"
@str.1 = private global [4 x i8] c"i16\00"
@str.2 = private global [2 x i8] c"P\00"
@str.3 = private global [2 x i8] c"P\00"
@str.4 = private global [4 x i8] c"P[]\00"
@str.5 = private global [10 x i8] c"%s %s %s\0A\00"
@str.6 = private global [6 x i8] c"i32[]\00"
@str.7 = private global [3 x i8] c"u8\00"
@str.8 = private global [4 x i8] c"f64\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  %p = alloca %P, align 8
  %ps = alloca %P*, align 8
  store i16 0, i16* %x, align 2
  store %P zeroinitializer, %P* %p, align 4
  store %P* null, %P** %ps, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0))
  %1 = call i8* @"name<f64>"()
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.7, i32 0, i32 0), i8* %1)
  ret i32 0
}

define i8* @"name<f64>"() {
entry:
  ret i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0)
}
```

## 003 — builtin: output picks the spec from each argument

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [3 x i8] c"hi\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [19 x i8] c"%s%d%s%d%s%s%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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
  %n = alloca i32, align 4
  %c = alloca i8, align 1
  %s = alloca i8*, align 8
  %flag = alloca i1, align 1
  store i32 42, i32* %n, align 4
  store i8 122, i8* %c, align 1
  store i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0), i8** %s, align 8
  %n1 = load i32, i32* %n, align 4
  %0 = icmp sgt i32 %n1, 1
  store i1 %0, i1* %flag, align 1
  %n2 = load i32, i32* %n, align 4
  %c3 = load i8, i8* %c, align 1
  %1 = sext i8 %c3 to i32
  %s4 = load i8*, i8** %s, align 8
  %flag5 = load i1, i1* %flag, align 1
  %2 = select i1 %flag5, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %n2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %s4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %n2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %s4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 004 — builtin: output with literals and escapes

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [3 x i8] c"n=\00"
@str.2 = private global [6 x i8] c"\09tab\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [11 x i8] c"no newline\00"
@str.4 = private global [2 x i8] c"\0A\00"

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
  %n = alloca i32, align 4
  store i32 3, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  call void @io.out(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 005 — output: basic output: strings, ints, floats, bools

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [35 x i8] c"=== Aldric enters the dungeon ===\0A\00"
@str.2 = private global [8 x i8] c"Floor: \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.4 = private global [8 x i8] c"Alive: \00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.6 = private global [8 x i8] c"Speed: \00"
@str.7 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.8 = private global [17 x i8] c"Ready to fight!\0A\00"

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
  call void @io.out(i8* getelementptr inbounds ([35 x i8], [35 x i8]* @str.1, i32 0, i32 0))
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i32 1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i32 1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.6, i32 0, i32 0), double 1.500000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.6, i32 0, i32 0), double 1.500000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  call void @io.out(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.8, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 006 — output: output with expressions: arithmetic inline

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [15 x i8] c"Damage dealt: \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [15 x i8] c"XP gained:    \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [15 x i8] c"Gold split:   \00"
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [15 x i8] c"Bonus:        \00"
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.1, i32 0, i32 0), i32 17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.1, i32 0, i32 0), i32 17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.3, i32 0, i32 0), i32 150, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.3, i32 0, i32 0), i32 150, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.5, i32 0, i32 0), i32 30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.5, i32 0, i32 0), i32 30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.7, i32 0, i32 0), i32 37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %16 = add i32 %15, 1
  %17 = sext i32 %16 to i64
  %18 = call i8* @malloc(i64 %17)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %18, i64 %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.7, i32 0, i32 0), i32 37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %18)
  call void @free(i8* %18)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 007 — output: output all supported types in one block

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [7 x i8] c"Aldric\00"
@str.2 = private global [8 x i8] c"Name:  \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.4 = private global [8 x i8] c"HP:    \00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.6 = private global [8 x i8] c"Grade: \00"
@str.7 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%c%s\00", align 1
@str.8 = private global [8 x i8] c"Alive: \00"
@str.9 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@4 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@5 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.10 = private global [8 x i8] c"Speed: \00"
@str.11 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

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
  %name = alloca i8*, align 8
  %hp = alloca i32, align 4
  %grade = alloca i8, align 1
  %alive = alloca i1, align 1
  %speed = alloca float, align 4
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i8** %name, align 8
  store i32 100, i32* %hp, align 4
  store i8 83, i8* %grade, align 1
  store i1 true, i1* %alive, align 1
  store float 1.750000e+00, float* %speed, align 4
  %name1 = load i8*, i8** %name, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %hp2 = load i32, i32* %hp, align 4
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %grade3 = load i8, i8* %grade, align 1
  %10 = sext i8 %grade3 to i32
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.6, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.6, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  %alive4 = load i1, i1* %alive, align 1
  %16 = select i1 %alive4, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @5, i32 0, i32 0)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.8, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.8, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
  %speed5 = load float, float* %speed, align 4
  %22 = fpext float %speed5 to double
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), double %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), double %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 008 — output: output() auto-formats each argument by its type

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [4 x i8] c"ura\00"
@str.2 = private global [7 x i8] c"hello \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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
  %name = alloca i8*, align 8
  %n = alloca i32, align 4
  %ok = alloca i1, align 1
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8** %name, align 8
  store i32 42, i32* %n, align 4
  store i1 true, i1* %ok, align 1
  %name1 = load i8*, i8** %name, align 8
  %n2 = load i32, i32* %n, align 4
  %ok3 = load i1, i1* %ok, align 1
  %0 = select i1 %ok3, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %n2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %n2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 009 — builtin: typeof on a value, a string and a struct

```llvm
%User = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [4 x i8] c"abc\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [4 x i8] c"i32\00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [5 x i8] c"i8[]\00"
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [5 x i8] c"User\00"
@str.8 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%s%s%s%s%s%s\00", align 1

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
  %x = alloca i32, align 4
  %s = alloca i8*, align 8
  %u = alloca %User, align 8
  store i32 1, i32* %x, align 4
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8** %s, align 8
  store %User zeroinitializer, %User* %u, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 010 — builtin: typeof on a ref and on a type name

```llvm
%User = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [6 x i8] c"&User\00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [4 x i8] c"i32\00"
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1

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
  %u = alloca %User, align 8
  %p = alloca %User*, align 8
  store %User zeroinitializer, %User* %u, align 4
  store %User* %u, %User** %p, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 011 — builtin: typeof / sizeof on scalars

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [12 x i8] c"typeof x = \00"
@str.2 = private global [4 x i8] c"i32\00"
@str.3 = private global [14 x i8] c", sizeof x = \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [13 x i8] c"%s%s%s%llu%s\00", align 1
@str.5 = private global [12 x i8] c"typeof f = \00"
@str.6 = private global [4 x i8] c"f32\00"
@str.7 = private global [14 x i8] c", sizeof f = \00"
@str.8 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [13 x i8] c"%s%s%s%llu%s\00", align 1
@str.9 = private global [14 x i8] c"sizeof i64 = \00"
@str.10 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [9 x i8] c"%s%llu%s\00", align 1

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
  %x = alloca i32, align 4
  %f = alloca float, align 4
  store i32 5, i32* %x, align 4
  store float 1.500000e+00, float* %f, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (float* getelementptr (float, float* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (float* getelementptr (float, float* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 012 — builtin: typeof / sizeof on an array

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [12 x i8] c"typeof a = \00"
@str.2 = private global [6 x i8] c"i32[]\00"
@str.3 = private global [14 x i8] c", sizeof a = \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [13 x i8] c"%s%s%s%llu%s\00", align 1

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
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 013 — builtin: sizeof of every scalar type

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [27 x i8] c"%s%llu%s%llu%s%llu%s%llu%s\00", align 1
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [27 x i8] c"%s%llu%s%llu%s%llu%s%llu%s\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [15 x i8] c"%s%llu%s%llu%s\00", align 1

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
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i64 ptrtoint (float* getelementptr (float, float* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (double* getelementptr (double, double* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i64 ptrtoint (float* getelementptr (float, float* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (double* getelementptr (double, double* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i64 ptrtoint (i1* getelementptr (i1, i1* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i64 ptrtoint (i1* getelementptr (i1, i1* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 014 — builtin: sizeof of a struct honours ABI padding

```llvm
%Point = type { i32, i64 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [9 x i8] c"%s%llu%s\00", align 1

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
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 ptrtoint (%Point* getelementptr (%Point, %Point* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 ptrtoint (%Point* getelementptr (%Point, %Point* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 015 — builtin: typeof of a struct gives its name

```llvm
%Point = type { i32, i64 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [6 x i8] c"Point\00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 016 — cast: as casting + i64 / i16 via explicit cast

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1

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
  %a = alloca i32, align 4
  %big = alloca i64, align 8
  %small = alloca i16, align 2
  %c = alloca i32, align 4
  store i32 300, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = sext i32 %a1 to i64
  store i64 %0, i64* %big, align 8
  %a2 = load i32, i32* %a, align 4
  %1 = trunc i32 %a2 to i16
  store i16 %1, i16* %small, align 2
  %big3 = load i64, i64* %big, align 8
  %2 = trunc i64 %big3 to i32
  store i32 %2, i32* %c, align 4
  %big4 = load i64, i64* %big, align 8
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %big4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %big4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %small5 = load i16, i16* %small, align 2
  %8 = sext i16 %small5 to i32
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %c6 = load i32, i32* %c, align 4
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %c6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %c6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 017 — cast: as converts between f32 and the integer types

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [10 x i8] c"i32->f32 \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.3 = private global [10 x i8] c"f32->i32 \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.6 = private global [10 x i8] c"i64->f32 \00"
@str.7 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.8 = private global [10 x i8] c"i16->f32 \00"
@str.9 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.10 = private global [11 x i8] c"char->f32 \00"
@str.11 = private global [12 x i8] c" char->i32 \00"
@str.12 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [11 x i8] c"%s%f%s%d%s\00", align 1
@str.13 = private global [11 x i8] c"bool->f32 \00"
@str.14 = private global [12 x i8] c" bool->i32 \00"
@str.15 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [11 x i8] c"%s%f%s%d%s\00", align 1
@str.16 = private global [10 x i8] c"f32->i64 \00"
@str.17 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.18 = private global [12 x i8] c"round trip \00"
@str.19 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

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
  %i = alloca i32, align 4
  %f = alloca float, align 4
  %l = alloca i64, align 8
  %s = alloca i16, align 2
  %c = alloca i8, align 1
  %b = alloca i1, align 1
  store i32 300, i32* %i, align 4
  %i1 = load i32, i32* %i, align 4
  %0 = sitofp i32 %i1 to float
  store float %0, float* %f, align 4
  %f2 = load float, float* %f, align 4
  %1 = fpext float %f2 to double
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.3, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 -2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.3, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 -2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  store i64 7, i64* %l, align 8
  %l3 = load i64, i64* %l, align 8
  %12 = sitofp i64 %l3 to float
  %13 = fpext float %12 to double
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.6, i32 0, i32 0), double %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.6, i32 0, i32 0), double %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  store i16 5, i16* %s, align 2
  %s4 = load i16, i16* %s, align 2
  %19 = sitofp i16 %s4 to float
  %20 = fpext float %19 to double
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.8, i32 0, i32 0), double %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %22 = add i32 %21, 1
  %23 = sext i32 %22 to i64
  %24 = call i8* @malloc(i64 %23)
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %24, i64 %23, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.8, i32 0, i32 0), double %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %24)
  call void @free(i8* %24)
  store i8 65, i8* %c, align 1
  %c5 = load i8, i8* %c, align 1
  %26 = sitofp i8 %c5 to float
  %27 = fpext float %26 to double
  %c6 = load i8, i8* %c, align 1
  %28 = sext i8 %c6 to i32
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.10, i32 0, i32 0), double %27, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.11, i32 0, i32 0), i32 %28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %30 = add i32 %29, 1
  %31 = sext i32 %30 to i64
  %32 = call i8* @malloc(i64 %31)
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %32, i64 %31, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.10, i32 0, i32 0), double %27, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.11, i32 0, i32 0), i32 %28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %32)
  call void @free(i8* %32)
  store i1 true, i1* %b, align 1
  %b7 = load i1, i1* %b, align 1
  %34 = uitofp i1 %b7 to float
  %35 = fpext float %34 to double
  %b8 = load i1, i1* %b, align 1
  %36 = zext i1 %b8 to i32
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.13, i32 0, i32 0), double %35, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.14, i32 0, i32 0), i32 %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %38 = add i32 %37, 1
  %39 = sext i32 %38 to i64
  %40 = call i8* @malloc(i64 %39)
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %40, i64 %39, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.13, i32 0, i32 0), double %35, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.14, i32 0, i32 0), i32 %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %40)
  call void @free(i8* %40)
  %42 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.16, i32 0, i32 0), i64 9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %43 = add i32 %42, 1
  %44 = sext i32 %43 to i64
  %45 = call i8* @malloc(i64 %44)
  %46 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %45, i64 %44, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.16, i32 0, i32 0), i64 9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %45)
  call void @free(i8* %45)
  %47 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.18, i32 0, i32 0), double 4.000000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  %48 = add i32 %47, 1
  %49 = sext i32 %48 to i64
  %50 = call i8* @malloc(i64 %49)
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %50, i64 %49, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.18, i32 0, i32 0), double 4.000000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  call void @io.out(i8* %50)
  call void @free(i8* %50)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 018 — cast: char arithmetic and an expression cast back to char

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%c%s%d%s%c%s\00", align 1
@str.5 = private global [13 x i8] c"'d' - 'a' = \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [4 x i8] c"orc\00"
@str.8 = private global [7 x i8] c"spider\00"
@str.9 = private global [7 x i8] c"dragon\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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
  %grade = alloca i8, align 1
  %code = alloca i32, align 4
  %back = alloca i8, align 1
  %diff = alloca i32, align 4
  %roll = alloca i32, align 4
  %names = alloca i8**, align 8
  %0 = alloca [3 x i8*], align 8
  store i8 65, i8* %grade, align 1
  %grade1 = load i8, i8* %grade, align 1
  %1 = sext i8 %grade1 to i32
  store i32 %1, i32* %code, align 4
  %code2 = load i32, i32* %code, align 4
  %2 = add i32 %code2, 1
  %3 = trunc i32 %2 to i8
  store i8 %3, i8* %back, align 1
  %grade3 = load i8, i8* %grade, align 1
  %4 = sext i8 %grade3 to i32
  %code4 = load i32, i32* %code, align 4
  %back5 = load i8, i8* %back, align 1
  %5 = sext i8 %back5 to i32
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %code4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %code4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  store i32 3, i32* %diff, align 4
  %diff6 = load i32, i32* %diff, align 4
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.5, i32 0, i32 0), i32 %diff6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.5, i32 0, i32 0), i32 %diff6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  store i32 7, i32* %roll, align 4
  %16 = getelementptr inbounds [3 x i8*], [3 x i8*]* %0, i32 0, i32 0
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.7, i32 0, i32 0), i8** %16, align 8
  %17 = getelementptr inbounds [3 x i8*], [3 x i8*]* %0, i32 0, i32 1
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i8** %17, align 8
  %18 = getelementptr inbounds [3 x i8*], [3 x i8*]* %0, i32 0, i32 2
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.9, i32 0, i32 0), i8** %18, align 8
  %19 = getelementptr inbounds [3 x i8*], [3 x i8*]* %0, i32 0, i32 0
  store i8** %19, i8*** %names, align 8
  %names7 = load i8**, i8*** %names, align 8
  %roll8 = load i32, i32* %roll, align 4
  %20 = srem i32 %roll8, 3
  %access = getelementptr inbounds i8*, i8** %names7, i32 %20
  %access9 = load i8*, i8** %access, align 8
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %22 = add i32 %21, 1
  %23 = sext i32 %22 to i64
  %24 = call i8* @malloc(i64 %23)
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %24, i64 %23, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %24)
  call void @free(i8* %24)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 019 — literal: f32 literals: declare, print, zero-init, in a function

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define float @half() {
entry:
  ret float 5.000000e-01
}

define i32 @main() {
entry:
  %x = alloca float, align 4
  %y = alloca float, align 4
  store float 0x40091EB860000000, float* %x, align 4
  %x1 = load float, float* %x, align 4
  %0 = fpext float %x1 to double
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double 2.710000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double 2.710000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  %11 = call float @half()
  %12 = fpext float %11 to double
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), double %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), double %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  store float 0.000000e+00, float* %y, align 4
  %y2 = load float, float* %y, align 4
  %18 = fpext float %y2 to double
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), double %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), double %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 020 — literal: f32 arithmetic + comparison, compound assignment

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@8 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@9 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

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
  %a = alloca float, align 4
  %b = alloca float, align 4
  store float 3.000000e+00, float* %a, align 4
  store float 2.000000e+00, float* %b, align 4
  %a1 = load float, float* %a, align 4
  %b2 = load float, float* %b, align 4
  %0 = fadd float %a1, %b2
  %1 = fpext float %0 to double
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  %a3 = load float, float* %a, align 4
  %b4 = load float, float* %b, align 4
  %7 = fsub float %a3, %b4
  %8 = fpext float %7 to double
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %a5 = load float, float* %a, align 4
  %b6 = load float, float* %b, align 4
  %14 = fmul float %a5, %b6
  %15 = fpext float %14 to double
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), double %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), double %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  %a7 = load float, float* %a, align 4
  %b8 = load float, float* %b, align 4
  %21 = fdiv float %a7, %b8
  %22 = fpext float %21 to double
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), double %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), double %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  %a9 = load float, float* %a, align 4
  %b10 = load float, float* %b, align 4
  %28 = fcmp ogt float %a9, %b10
  %29 = select i1 %28, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %31 = add i32 %30, 1
  %32 = sext i32 %31 to i64
  %33 = call i8* @malloc(i64 %32)
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %33, i64 %32, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %33)
  call void @free(i8* %33)
  %a11 = load float, float* %a, align 4
  %b12 = load float, float* %b, align 4
  %35 = fcmp oeq float %a11, %b12
  %36 = select i1 %35, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @9, i32 0, i32 0)
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %38 = add i32 %37, 1
  %39 = sext i32 %38 to i64
  %40 = call i8* @malloc(i64 %39)
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %40, i64 %39, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %40)
  call void @free(i8* %40)
  %a13 = load float, float* %a, align 4
  %42 = fadd float %a13, 1.500000e+00
  store float %42, float* %a, align 4
  %a14 = load float, float* %a, align 4
  %43 = fpext float %a14 to double
  %44 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), double %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %45 = add i32 %44, 1
  %46 = sext i32 %45 to i64
  %47 = call i8* @malloc(i64 %46)
  %48 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %47, i64 %46, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), double %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %47)
  call void @free(i8* %47)
  %a15 = load float, float* %a, align 4
  %49 = fmul float %a15, 2.000000e+00
  store float %49, float* %a, align 4
  %a16 = load float, float* %a, align 4
  %50 = fpext float %a16 to double
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), double %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %52 = add i32 %51, 1
  %53 = sext i32 %52 to i64
  %54 = call i8* @malloc(i64 %53)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %54, i64 %53, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), double %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %54)
  call void @free(i8* %54)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 021 — literal: f64 declaration, arithmetic and compound assignment

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%f%s%f%s\00", align 1
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [19 x i8] c"%s%f%s%f%s%f%s%f%s\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [15 x i8] c"%s%s%s%s%s%s%s\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@7 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@8 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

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
  %d = alloca double, align 8
  %e = alloca double, align 8
  %c = alloca double, align 8
  %z = alloca double, align 8
  store double 0x400921FB54442D18, double* %d, align 8
  store double 2.000000e+00, double* %e, align 8
  %d1 = load double, double* %d, align 8
  %e2 = load double, double* %e, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %d1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), double %e2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %d1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), double %e2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %d3 = load double, double* %d, align 8
  %e4 = load double, double* %e, align 8
  %5 = fadd double %d3, %e4
  %d5 = load double, double* %d, align 8
  %e6 = load double, double* %e, align 8
  %6 = fsub double %d5, %e6
  %d7 = load double, double* %d, align 8
  %e8 = load double, double* %e, align 8
  %7 = fmul double %d7, %e8
  %d9 = load double, double* %d, align 8
  %e10 = load double, double* %e, align 8
  %8 = fdiv double %d9, %e10
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), double %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), double %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), double %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), double %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), double %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), double %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %d11 = load double, double* %d, align 8
  %e12 = load double, double* %e, align 8
  %14 = fcmp ogt double %d11, %e12
  %d13 = load double, double* %d, align 8
  %d14 = load double, double* %d, align 8
  %15 = fcmp oeq double %d13, %d14
  %d15 = load double, double* %d, align 8
  %e16 = load double, double* %e, align 8
  %16 = fcmp une double %d15, %e16
  %17 = select i1 %14, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %18 = select i1 %15, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %19 = select i1 %16, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @8, i32 0, i32 0)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i8* %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %21 = add i32 %20, 1
  %22 = sext i32 %21 to i64
  %23 = call i8* @malloc(i64 %22)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %23, i64 %22, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i8* %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %23)
  call void @free(i8* %23)
  store double 1.000000e+01, double* %c, align 8
  %c17 = load double, double* %c, align 8
  %25 = fadd double %c17, 2.500000e+00
  store double %25, double* %c, align 8
  %c18 = load double, double* %c, align 8
  %26 = fsub double %c18, 5.000000e-01
  store double %26, double* %c, align 8
  %c19 = load double, double* %c, align 8
  %27 = fmul double %c19, 2.000000e+00
  store double %27, double* %c, align 8
  %c20 = load double, double* %c, align 8
  %28 = fdiv double %c20, 4.000000e+00
  store double %28, double* %c, align 8
  %c21 = load double, double* %c, align 8
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), double %c21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %30 = add i32 %29, 1
  %31 = sext i32 %30 to i64
  %32 = call i8* @malloc(i64 %31)
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %32, i64 %31, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), double %c21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %32)
  call void @free(i8* %32)
  store double 0.000000e+00, double* %z, align 8
  %z22 = load double, double* %z, align 8
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), double %z22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %35 = add i32 %34, 1
  %36 = sext i32 %35 to i64
  %37 = call i8* @malloc(i64 %36)
  %38 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %37, i64 %36, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), double %z22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %37)
  call void @free(i8* %37)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 022 — literal: a f32 literal takes the type of its target

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [11 x i8] c"%s%f%s%f%s\00", align 1
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define double @half() {
entry:
  ret double 5.000000e-01
}

define double @scale(double %0) {
entry:
  %x = alloca double, align 8
  store double %0, double* %x, align 8
  %x1 = load double, double* %x, align 8
  %1 = fmul double %x1, 2.000000e+00
  ret double %1
}

define i32 @main() {
entry:
  %d = alloca double, align 8
  %f = alloca float, align 4
  store double 0x400921FB54442D18, double* %d, align 8
  store float 0x400921FB60000000, float* %f, align 4
  %f1 = load float, float* %f, align 4
  %0 = fpext float %f1 to double
  %d2 = load double, double* %d, align 8
  %1 = fcmp oeq double %0, %d2
  %2 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %8 = call double @scale(double -2.500000e+00)
  %9 = call double @scale(double 1.500000e+00)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), double %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), double %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  %15 = call double @half()
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), double %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), double %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 023 — literal: casts between f64, f32 and the integer types

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [8 x i8] c"d->f32 \00"
@str.2 = private global [10 x i8] c"  f->f64 \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%f%s%f%s\00", align 1
@str.4 = private global [8 x i8] c"d->i32 \00"
@str.5 = private global [10 x i8] c"  d->i64 \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [13 x i8] c"%s%d%s%lld%s\00", align 1
@str.7 = private global [8 x i8] c"d->i16 \00"
@str.8 = private global [11 x i8] c"  d->char \00"
@str.9 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [11 x i8] c"%s%d%s%c%s\00", align 1
@str.10 = private global [8 x i8] c"i32->d \00"
@str.11 = private global [11 x i8] c"  bool->d \00"
@str.12 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [11 x i8] c"%s%f%s%f%s\00", align 1
@str.13 = private global [12 x i8] c"round trip \00"
@str.14 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%f%s\00", align 1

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
  %d = alloca double, align 8
  %f = alloca float, align 4
  store double 3.750000e+00, double* %d, align 8
  store float 1.500000e+00, float* %f, align 4
  %d1 = load double, double* %d, align 8
  %0 = fptrunc double %d1 to float
  %1 = fpext float %0 to double
  %f2 = load float, float* %f, align 4
  %2 = fpext float %f2 to double
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), double %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.1, i32 0, i32 0), double %1, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), double %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %d3 = load double, double* %d, align 8
  %8 = fptosi double %d3 to i32
  %d4 = load double, double* %d, align 8
  %9 = fptosi double %d4 to i64
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.5, i32 0, i32 0), i64 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.5, i32 0, i32 0), i64 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  %d5 = load double, double* %d, align 8
  %15 = fptosi double %d5 to i16
  %16 = sext i16 %15 to i32
  %d6 = load double, double* %d, align 8
  %17 = fptosi double %d6 to i8
  %18 = sext i8 %17 to i32
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.7, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.8, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.7, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.8, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), double 7.000000e+00, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.11, i32 0, i32 0), double 1.000000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %25 = add i32 %24, 1
  %26 = sext i32 %25 to i64
  %27 = call i8* @malloc(i64 %26)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %27, i64 %26, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), double 7.000000e+00, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.11, i32 0, i32 0), double 1.000000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %27)
  call void @free(i8* %27)
  %d7 = load double, double* %d, align 8
  %29 = fptosi double %d7 to i32
  %30 = sitofp i32 %29 to double
  %31 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.13, i32 0, i32 0), double %30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %32 = add i32 %31, 1
  %33 = sext i32 %32 to i64
  %34 = call i8* @malloc(i64 %33)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %34, i64 %33, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.13, i32 0, i32 0), double %30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %34)
  call void @free(i8* %34)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 024 — literal: integer literals at the edge of each type's range

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%lld%s%lld%s\00", align 1
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1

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
  %i64_max = alloca i64, align 8
  %i64_min = alloca i64, align 8
  %i32_max = alloca i32, align 4
  %i32_min = alloca i32, align 4
  %exact = alloca i64, align 8
  store i64 9223372036854775807, i64* %i64_max, align 8
  store i64 -9223372036854775807, i64* %i64_min, align 8
  store i32 2147483647, i32* %i32_max, align 4
  store i32 -2147483647, i32* %i32_min, align 4
  store i64 9007199254740993, i64* %exact, align 8
  %i64_max1 = load i64, i64* %i64_max, align 8
  %i64_min2 = load i64, i64* %i64_min, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %i64_max1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i64 %i64_min2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %i64_max1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i64 %i64_min2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %i32_max3 = load i32, i32* %i32_max, align 4
  %i32_min4 = load i32, i32* %i32_min, align 4
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i32_max3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %i32_min4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i32_max3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %i32_min4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %exact5 = load i64, i64* %exact, align 8
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 %exact5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 %exact5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 025 — literal: a negative literal at the low edge still fits

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [19 x i8] c"%s%d%s%d%s%u%s%u%s\00", align 1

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
  %a = alloca i8, align 1
  %b = alloca i16, align 2
  %c = alloca i8, align 1
  %d = alloca i16, align 2
  store i8 -128, i8* %a, align 1
  store i16 -32768, i16* %b, align 2
  store i8 -1, i8* %c, align 1
  store i16 -1, i16* %d, align 2
  %a1 = load i8, i8* %a, align 1
  %0 = sext i8 %a1 to i32
  %b2 = load i16, i16* %b, align 2
  %1 = sext i16 %b2 to i32
  %c3 = load i8, i8* %c, align 1
  %2 = zext i8 %c3 to i32
  %d4 = load i16, i16* %d, align 2
  %3 = zext i16 %d4 to i32
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 026 — operator: bitwise & | ^ << >>

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store i32 12, i32* %a, align 4
  store i32 10, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %0 = and i32 %a1, %b2
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %a3 = load i32, i32* %a, align 4
  %b4 = load i32, i32* %b, align 4
  %6 = or i32 %a3, %b4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %a5 = load i32, i32* %a, align 4
  %b6 = load i32, i32* %b, align 4
  %12 = xor i32 %a5, %b6
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  %a7 = load i32, i32* %a, align 4
  %18 = shl i32 %a7, 2
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  %a8 = load i32, i32* %a, align 4
  %24 = ashr i32 %a8, 1
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %26 = add i32 %25, 1
  %27 = sext i32 %26 to i64
  %28 = call i8* @malloc(i64 %27)
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %28, i64 %27, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %28)
  call void @free(i8* %28)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 027 — operator: unary not / minus / bitwise-not

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@6 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@7 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %a = alloca i32, align 4
  %t = alloca i1, align 1
  store i32 5, i32* %a, align 4
  store i1 true, i1* %t, align 1
  %a1 = load i32, i32* %a, align 4
  %0 = sub i32 0, %a1
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %t2 = load i1, i1* %t, align 1
  %6 = xor i1 %t2, true
  %7 = select i1 %6, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  %a3 = load i32, i32* %a, align 4
  %13 = xor i32 %a3, -1
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  %a4 = load i32, i32* %a, align 4
  %19 = icmp slt i32 %a4, 3
  %20 = xor i1 %19, true
  %21 = select i1 %20, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @7, i32 0, i32 0)
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %23 = add i32 %22, 1
  %24 = sext i32 %23 to i64
  %25 = call i8* @malloc(i64 %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %25, i64 %24, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %25)
  call void @free(i8* %25)
  %a5 = load i32, i32* %a, align 4
  %27 = sub i32 0, %a5
  %28 = add i32 %27, 10
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %30 = add i32 %29, 1
  %31 = sext i32 %30 to i64
  %32 = call i8* @malloc(i64 %31)
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %32, i64 %31, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %32)
  call void @free(i8* %32)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 028 — operator: compound bitwise assignment

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [5 x i8] c"and \00"
@str.2 = private global [6 x i8] c"  or \00"
@str.3 = private global [7 x i8] c"  xor \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@str.5 = private global [5 x i8] c"shl \00"
@str.6 = private global [7 x i8] c"  shr \00"
@str.7 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.8 = private global [14 x i8] c"unsigned shr \00"
@str.9 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%u%s\00", align 1
@str.10 = private global [12 x i8] c"signed shr \00"
@str.11 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %c = alloca i32, align 4
  %d = alloca i32, align 4
  %e = alloca i32, align 4
  %u = alloca i32, align 4
  %s = alloca i32, align 4
  store i32 12, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = and i32 %a1, 10
  store i32 %0, i32* %a, align 4
  store i32 12, i32* %b, align 4
  %b2 = load i32, i32* %b, align 4
  %1 = or i32 %b2, 3
  store i32 %1, i32* %b, align 4
  store i32 12, i32* %c, align 4
  %c3 = load i32, i32* %c, align 4
  %2 = xor i32 %c3, 10
  store i32 %2, i32* %c, align 4
  %a4 = load i32, i32* %a, align 4
  %b5 = load i32, i32* %b, align 4
  %c6 = load i32, i32* %c, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %a4, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %b5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %c6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %a4, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %b5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %c6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store i32 3, i32* %d, align 4
  %d7 = load i32, i32* %d, align 4
  %8 = shl i32 %d7, 4
  store i32 %8, i32* %d, align 4
  store i32 48, i32* %e, align 4
  %e8 = load i32, i32* %e, align 4
  %9 = ashr i32 %e8, 2
  store i32 %9, i32* %e, align 4
  %d9 = load i32, i32* %d, align 4
  %e10 = load i32, i32* %e, align 4
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i32 %d9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.6, i32 0, i32 0), i32 %e10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i32 %d9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.6, i32 0, i32 0), i32 %e10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  store i32 -294967296, i32* %u, align 4
  %u11 = load i32, i32* %u, align 4
  %15 = lshr i32 %u11, 1
  store i32 %15, i32* %u, align 4
  %u12 = load i32, i32* %u, align 4
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.8, i32 0, i32 0), i32 %u12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.8, i32 0, i32 0), i32 %u12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  store i32 -16, i32* %s, align 4
  %s13 = load i32, i32* %s, align 4
  %21 = ashr i32 %s13, 2
  store i32 %21, i32* %s, align 4
  %s14 = load i32, i32* %s, align 4
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.10, i32 0, i32 0), i32 %s14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %23 = add i32 %22, 1
  %24 = sext i32 %23 to i64
  %25 = call i8* @malloc(i64 %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %25, i64 %24, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.10, i32 0, i32 0), i32 %s14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %25)
  call void @free(i8* %25)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 029 — directive: a platform-gated top-level proto

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

declare i32 @getpid()

define i32 @main() {
entry:
  %0 = call i32 @getpid()
  %1 = icmp sgt i32 %0, 0
  %2 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 030 — function: nested non-capturing helper function

```llvm
define i32 @main() {
entry:
  %0 = call i32 @main.dbl(i32 21)
  ret i32 %0
}

define i32 @main.dbl(i32 %0) {
entry:
  %k = alloca i32, align 4
  store i32 %0, i32* %k, align 4
  %k1 = load i32, i32* %k, align 4
  %k2 = load i32, i32* %k, align 4
  %1 = add i32 %k1, %k2
  ret i32 %1
}
```

## 031 — function: infinite recursion overflows the stack

```llvm
define i32 @recurse(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = call i32 @recurse(i32 %n1)
  ret i32 %1
}

define i32 @main() {
entry:
  %0 = call i32 @recurse(i32 1)
  ret i32 %0
}
```

## 032 — dungeon: floor04

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [11 x i8] c"Orc takes \00"
@str.2 = private global [19 x i8] c" damage \E2\80\94 dead: \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.4 = private global [12 x i8] c"4 squared: \00"
@str.5 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @clamp(i32 %0, i32 %1, i32 %2) {
entry:
  %val = alloca i32, align 4
  %lo = alloca i32, align 4
  %hi = alloca i32, align 4
  store i32 %0, i32* %val, align 4
  store i32 %1, i32* %lo, align 4
  store i32 %2, i32* %hi, align 4
  %val1 = load i32, i32* %val, align 4
  %lo2 = load i32, i32* %lo, align 4
  %3 = icmp slt i32 %val1, %lo2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %lo3 = load i32, i32* %lo, align 4
  ret i32 %lo3

end:                                              ; preds = %entry
  %val5 = load i32, i32* %val, align 4
  %hi6 = load i32, i32* %hi, align 4
  %4 = icmp sgt i32 %val5, %hi6
  br i1 %4, label %then7, label %end4

then7:                                            ; preds = %end
  %hi8 = load i32, i32* %hi, align 4
  ret i32 %hi8

end4:                                             ; preds = %end
  %val9 = load i32, i32* %val, align 4
  ret i32 %val9
}

define i32 @damage(i32 %0, i32 %1) {
entry:
  %atk = alloca i32, align 4
  %def = alloca i32, align 4
  store i32 %0, i32* %atk, align 4
  store i32 %1, i32* %def, align 4
  %atk1 = load i32, i32* %atk, align 4
  %def2 = load i32, i32* %def, align 4
  %2 = sub i32 %atk1, %def2
  %3 = call i32 @clamp(i32 %2, i32 0, i32 999)
  ret i32 %3
}

define i1 @is_dead(i32 %0) {
entry:
  %hp = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %1 = icmp sle i32 %hp1, 0
  ret i1 %1
}

define i32 @square(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %n2 = load i32, i32* %n, align 4
  %1 = mul i32 %n1, %n2
  ret i32 %1
}

define i32 @main() {
entry:
  %d = alloca i32, align 4
  %0 = call i32 @damage(i32 25, i32 8)
  store i32 %0, i32* %d, align 4
  %d1 = load i32, i32* %d, align 4
  %d2 = load i32, i32* %d, align 4
  %1 = sub i32 %d2, 60
  %2 = call i1 @is_dead(i32 %1)
  %3 = select i1 %2, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @str.2, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @str.2, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  %9 = call i32 @square(i32 4)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.4, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.4, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 033 — dungeon: floor09b

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %hp = alloca i32, align 4
  %r = alloca i32*, align 8
  store i32 80, i32* %hp, align 4
  store i32* %hp, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  store i32 100, i32* %r1, align 4
  %hp2 = load i32, i32* %hp, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 034 — libft: isalnum

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [10 x i8] c"is alnum\0A\00"
@str.2 = private global [14 x i8] c"is not alnum\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i1 @isalpha(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %1 = icmp sge i8 %c1, 97
  %c2 = load i8, i8* %c, align 1
  %2 = icmp sle i8 %c2, 122
  %3 = and i1 %1, %2
  ret i1 %3
}

define i1 @isdigit(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %1 = icmp sge i8 %c1, 49
  %c2 = load i8, i8* %c, align 1
  %2 = icmp sle i8 %c2, 57
  %3 = and i1 %1, %2
  ret i1 %3
}

define i1 @isalnum(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %1 = call i1 @isalpha(i8 %c1)
  %c2 = load i8, i8* %c, align 1
  %2 = call i1 @isdigit(i8 %c2)
  %3 = or i1 %1, %2
  ret i1 %3
}

define i32 @main() {
entry:
  %0 = call i1 @isalnum(i8 49)
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 035 — libft: isalpha

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [10 x i8] c"is alpha\0A\00"
@str.2 = private global [14 x i8] c"is not alpha\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i1 @isalpha(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %1 = icmp sge i8 %c1, 97
  %c2 = load i8, i8* %c, align 1
  %2 = icmp sle i8 %c2, 122
  %3 = and i1 %1, %2
  ret i1 %3
}

define i32 @main() {
entry:
  %0 = call i1 @isalpha(i8 49)
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 036 — libft: isdigit

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [10 x i8] c"is alnum\0A\00"
@str.2 = private global [14 x i8] c"is not alnum\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i1 @isdigit(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %1 = icmp sge i8 %c1, 49
  %c2 = load i8, i8* %c, align 1
  %2 = icmp sle i8 %c2, 57
  %3 = and i1 %1, %2
  ret i1 %3
}

define i32 @main() {
entry:
  %0 = call i1 @isdigit(i8 49)
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 037 — builtin: sizeof without parentheses

```llvm
```

## 038 — builtin: typeof without parentheses

```llvm
```

## 039 — literal: a return that does not match the function's type

```llvm
```

## 040 — operator: bitwise operator on f32 operands is rejected

```llvm
```

## 041 — joined strings: three pieces, one of them a space

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [12 x i8] c"hello world\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %grown, align 8
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp sgt i32 %attr8, 0
  br i1 %5, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %6 = sext i32 %attr12 to i64
  %7 = mul i64 %6, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %grown13 = load i8*, i8** %grown, align 8
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %used17 = load i64, i64* %used, align 8
  %8 = call i8* @memcpy(i8* %grown13, i8* %attr16, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %String*, %String** %self, align 8
  %attr19 = getelementptr inbounds %String, %String* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  call void @free(i8* %attr20)
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %grown23 = load i8*, i8** %grown, align 8
  store i8* %grown23, i8** %attr22, align 8
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @String.clear(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @String.push(%String* %0, i8 %1) {
entry:
  %self = alloca %String*, align 8
  %letter = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i8 %1, i8* %letter, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %2 = add i32 %attr2, 2
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp sgt i32 %2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 2
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %letter16 = load i8, i8* %letter, align 1
  store i8 %letter16, i8* %access, align 1
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %6 = add i32 %attr19, 1
  store i32 %6, i32* %attr18, align 4
  ret void
}

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %count4 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i3, %count4
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %left5 = load %String*, %String** %left, align 8
  %right6 = load i8*, i8** %right, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  call void @String.push(%String* %left5, i8 %access8)
  %i9 = load i32, i32* %i, align 4
  %5 = add i32 %i9, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8* @"operator$"(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0)

end:                                              ; preds = %entry
  %value3 = load %String*, %String** %value, align 8
  %attr4 = getelementptr inbounds %String, %String* %value3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  ret i8* %attr5
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %text = alloca %String, align 8
  %copy = alloca %String, align 8
  store i32 12, i32* %a, align 4
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.2, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %text, align 8
  %0 = call i8* @"operator$"(%String* %text)
  %a2 = load i32, i32* %a, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %a2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %a2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = bitcast %String* %text to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
  ret i32 0
}

define void @"Array<char>.clear"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @operator.clean(%"Array<char>"* %0) {
entry:
  %list = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr3)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 042 — literal: an integer literal too wide for i32 keeps its width

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i64 @twice(i64 %0) {
entry:
  %n = alloca i64, align 8
  store i64 %0, i64* %n, align 8
  %n1 = load i64, i64* %n, align 8
  %1 = mul i64 %n1, 2
  ret i64 %1
}

define i32 @main() {
entry:
  %with_target = alloca i64, align 8
  store i64 9000000000, i64* %with_target, align 8
  %with_target1 = load i64, i64* %with_target, align 8
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %with_target1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i64 %with_target1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i64 9000000000, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i64 9000000000, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i64 9000000001, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i64 9000000001, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 9000000001, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %16 = add i32 %15, 1
  %17 = sext i32 %16 to i64
  %18 = call i8* @malloc(i64 %17)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %18, i64 %17, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 9000000001, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %18)
  call void @free(i8* %18)
  %20 = call i64 @twice(i64 9000000000)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i64 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %22 = add i32 %21, 1
  %23 = sext i32 %22 to i64
  %24 = call i8* @malloc(i64 %23)
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %24, i64 %23, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i64 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %24)
  call void @free(i8* %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 42, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 2147483647, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %27 = add i32 %26, 1
  %28 = sext i32 %27 to i64
  %29 = call i8* @malloc(i64 %28)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %29, i64 %28, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 42, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 2147483647, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %29)
  call void @free(i8* %29)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 043 — builtin: sizeof folds to a constant

```llvm
%Pad = type { i8, i32 }

define i32 @main() {
entry:
  %x = alloca i32, align 4
  %s = alloca i8*, align 8
  %p = alloca %Pad, align 8
  store i32 0, i32* %x, align 4
  store i8* null, i8** %s, align 8
  store %Pad zeroinitializer, %Pad* %p, align 4
  ret i32 trunc (i64 add (i64 add (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)), i64 ptrtoint (%Pad* getelementptr (%Pad, %Pad* null, i32 1) to i64)) to i32)
}
```

## 044 — literal: f32 and f64 math, casts and printf

```llvm
@str = private global [13 x i8] c"%f %f %f %f\0A\00"
@str.1 = private global [10 x i8] c"%f %f %f\0A\00"
@str.2 = private global [13 x i8] c"%f %d %f %f\0A\00"

declare i32 @printf(i8*, ...)

define float @half() {
entry:
  ret float 5.000000e-01
}

define i32 @main() {
entry:
  %a = alloca float, align 4
  %b = alloca float, align 4
  %c = alloca double, align 8
  %d = alloca double, align 8
  store float 3.000000e+00, float* %a, align 4
  store float 2.000000e+00, float* %b, align 4
  %a1 = load float, float* %a, align 4
  %b2 = load float, float* %b, align 4
  %0 = fadd float %a1, %b2
  %1 = fpext float %0 to double
  %a3 = load float, float* %a, align 4
  %b4 = load float, float* %b, align 4
  %2 = fsub float %a3, %b4
  %3 = fpext float %2 to double
  %a5 = load float, float* %a, align 4
  %b6 = load float, float* %b, align 4
  %4 = fmul float %a5, %b6
  %5 = fpext float %4 to double
  %a7 = load float, float* %a, align 4
  %b8 = load float, float* %b, align 4
  %6 = fdiv float %a7, %b8
  %7 = fpext float %6 to double
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), double %1, double %3, double %5, double %7)
  %a9 = load float, float* %a, align 4
  %9 = fadd float %a9, 1.500000e+00
  store float %9, float* %a, align 4
  store double 4.500000e+00, double* %c, align 8
  %c10 = load double, double* %c, align 8
  %10 = fmul double %c10, 2.000000e+00
  store double %10, double* %c, align 8
  %a11 = load float, float* %a, align 4
  %11 = fpext float %a11 to double
  %c12 = load double, double* %c, align 8
  %c13 = load double, double* %c, align 8
  %12 = fneg double %c13
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), double %11, double %c12, double %12)
  store double 3.750000e+00, double* %d, align 8
  %d14 = load double, double* %d, align 8
  %d15 = load double, double* %d, align 8
  %14 = fptosi double %d15 to i32
  %15 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.2, i32 0, i32 0), double %d14, i32 %14, double 7.000000e+00, double 1.000000e+00)
  %a16 = load float, float* %a, align 4
  %b17 = load float, float* %b, align 4
  %16 = fcmp ogt float %a16, %b17
  %17 = call float @half()
  %18 = fcmp oeq float %17, 5.000000e-01
  %19 = and i1 %16, %18
  br i1 %19, label %then, label %end

then:                                             ; preds = %entry
  ret i32 7

end:                                              ; preds = %entry
  ret i32 0
}
```

## 045 — builtin: default argument promotion in a user variadic call

```llvm
@str = private global [18 x i8] c"%.2f %c %d %d %d\0A\00"
@str.1 = private global [5 x i8] c"%ld\0A\00"
@str.2 = private global [12 x i8] c"%.2f %c %d\0A\00"
@str.3 = private global [9 x i8] c"%.2f %d\0A\00"
@str.4 = private global [7 x i8] c"%d %d\0A\00"
@str.5 = private global [6 x i8] c"none\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %f = alloca float, align 4
  %c = alloca i8, align 1
  %s = alloca i16, align 2
  %b = alloca i1, align 1
  %l = alloca i64, align 8
  %i = alloca i32, align 4
  store float 3.500000e+00, float* %f, align 4
  store i8 65, i8* %c, align 1
  store i16 7, i16* %s, align 2
  store i1 true, i1* %b, align 1
  store i64 123456789, i64* %l, align 8
  store i32 42, i32* %i, align 4
  %f1 = load float, float* %f, align 4
  %0 = fpext float %f1 to double
  %c2 = load i8, i8* %c, align 1
  %1 = sext i8 %c2 to i32
  %s3 = load i16, i16* %s, align 2
  %2 = sext i16 %s3 to i32
  %b4 = load i1, i1* %b, align 1
  %3 = zext i1 %b4 to i32
  %i5 = load i32, i32* %i, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([18 x i8], [18 x i8]* @str, i32 0, i32 0), double %0, i32 %1, i32 %2, i32 %3, i32 %i5)
  %l6 = load i64, i64* %l, align 8
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i64 %l6)
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.2, i32 0, i32 0), double 2.500000e+00, i32 90, i32 9)
  %f7 = load float, float* %f, align 4
  %f8 = load float, float* %f, align 4
  %7 = fadd float %f7, %f8
  %8 = fpext float %7 to double
  %i9 = load i32, i32* %i, align 4
  %9 = add i32 %i9, 1
  %10 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), double %8, i32 %9)
  %11 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0), i32 1, i32 0)
  %12 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.5, i32 0, i32 0))
  ret i32 0
}
```

## 046 — builtins: typeof without an argument

```llvm
```

## 047 — builtins: sizeof with two arguments

```llvm
```

## 048 — builtin: typeof and sizeof on chars, bool, and a literal

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"hello\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [5 x i8] c"i8[]\00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [5 x i8] c"bool\00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [21 x i8] c"%s%llu%s%llu%s%llu%s\00", align 1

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
  %s = alloca i8*, align 8
  %b = alloca i1, align 1
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8** %s, align 8
  store i1 true, i1* %b, align 1
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (i1* getelementptr (i1, i1* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i64 ptrtoint (i1* getelementptr (i1, i1* null, i32 1) to i64), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 049 — input: read two lines from stdin

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [1 x i8] zeroinitializer
@str.3 = private global [3 x i8] c"%s\00"
@str.4 = private global [7 x i8] c"name? \00"
@str.5 = private global [7 x i8] c"hello \00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.7 = private global [6 x i8] c"age? \00"
@str.8 = private global [10 x i8] c"you said \00"
@str.9 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i64 @read(i32, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %grown, align 8
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp sgt i32 %attr8, 0
  br i1 %5, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %6 = sext i32 %attr12 to i64
  %7 = mul i64 %6, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %grown13 = load i8*, i8** %grown, align 8
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %used17 = load i64, i64* %used, align 8
  %8 = call i8* @memcpy(i8* %grown13, i8* %attr16, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %String*, %String** %self, align 8
  %attr19 = getelementptr inbounds %String, %String* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  call void @free(i8* %attr20)
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %grown23 = load i8*, i8** %grown, align 8
  store i8* %grown23, i8** %attr22, align 8
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @String.clear(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %String @String.create(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %text1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  %result3 = load %String, %String* %result, align 8
  ret %String %result3
}

define void @String.push(%String* %0, i8 %1) {
entry:
  %self = alloca %String*, align 8
  %letter = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i8 %1, i8* %letter, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %2 = add i32 %attr2, 2
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp sgt i32 %2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 2
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %letter16 = load i8, i8* %letter, align 1
  store i8 %letter16, i8* %access, align 1
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %6 = add i32 %attr19, 1
  store i32 %6, i32* %attr18, align 4
  ret void
}

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %count4 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i3, %count4
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %left5 = load %String*, %String** %left, align 8
  %right6 = load i8*, i8** %right, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  call void @String.push(%String* %left5, i8 %access8)
  %i9 = load i32, i32* %i, align 4
  %5 = add i32 %i9, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %right3 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %2 = icmp slt i32 %i2, %attr4
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %left5 = load %String*, %String** %left, align 8
  %right6 = load %String*, %String** %right, align 8
  %attr7 = getelementptr inbounds %String, %String* %right6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %i9 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %i9
  %access10 = load i8, i8* %access, align 1
  call void @String.push(%String* %left5, i8 %access10)
  %i11 = load i32, i32* %i, align 4
  %3 = add i32 %i11, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8* @"operator$"(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0)

end:                                              ; preds = %entry
  %value3 = load %String*, %String** %value, align 8
  %attr4 = getelementptr inbounds %String, %String* %value3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  ret i8* %attr5
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0), i8* %text1)
  ret void
}

define %String @io.input() {
entry:
  %line = alloca %String, align 8
  %slot = alloca i8, align 1
  %n = alloca i64, align 8
  store %String zeroinitializer, %String* %line, align 8
  store i8 0, i8* %slot, align 1
  br label %loop

loop:                                             ; preds = %end4, %entry
  br i1 true, label %then, label %end

then:                                             ; preds = %loop
  %0 = call i64 @read(i32 0, i8* %slot, i64 1)
  store i64 %0, i64* %n, align 8
  %n2 = load i64, i64* %n, align 8
  %1 = icmp ne i64 %n2, 1
  br i1 %1, label %then3, label %end1

then3:                                            ; preds = %then
  br label %end

end1:                                             ; preds = %then
  %slot5 = load i8, i8* %slot, align 1
  %2 = icmp eq i8 %slot5, 10
  br i1 %2, label %then6, label %end4

then6:                                            ; preds = %end1
  br label %end

end4:                                             ; preds = %end1
  %slot7 = load i8, i8* %slot, align 1
  call void @String.push(%String* %line, i8 %slot7)
  br label %loop

end:                                              ; preds = %then6, %then3, %loop
  %line8 = load %String, %String* %line, align 8
  ret %String %line8
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = icmp slt i32 %i1, %ura.argc
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i2
  %access3 = load i8*, i8** %access, align 8
  %1 = call %String @String.create(i8* %access3)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %1)
  %i4 = load i32, i32* %i, align 4
  %2 = add i32 %i4, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %res5 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res5
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %name = alloca %String, align 8
  %age = alloca %String, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0))
  %3 = call %String @io.input()
  store %String %3, %String* %name, align 8
  %4 = call i8* @"operator$"(%String* %name)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.7, i32 0, i32 0))
  %10 = call %String @io.input()
  store %String %10, %String* %age, align 8
  %11 = call i8* @"operator$"(%String* %age)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.8, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.8, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  %17 = bitcast %String* %age to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %17)
  %18 = bitcast %String* %name to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %18)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<char>.clear"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @operator.clean(%"Array<char>"* %0) {
entry:
  %list = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr3)
  ret void
}

define void @"Array<String>.push"(%"Array<String>"* %0, %String %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %value = alloca %String, align 8
  %copy = alloca %String, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %String %1, %String* %value, align 8
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %self7 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<String>.reserve"(%"Array<String>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %String, %String* %attr12, i32 %attr15
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %value)
  %copy16 = load %String, %String* %copy, align 8
  %5 = bitcast %String* %access to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %5)
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %6 = add i32 %attr19, 1
  store i32 %6, i32* %attr18, align 4
  %7 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %7)
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %String*, align 8
  %used = alloca i64, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  %5 = bitcast i8* %4 to %String*
  store %String* %5, %String** %grown, align 8
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load %String*, %String** %grown, align 8
  %9 = bitcast %String* %grown13 to i8*
  %self14 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self14, i32 0, i32 0
  %attr16 = load %String*, %String** %attr15, align 8
  %10 = bitcast %String* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self18, i32 0, i32 0
  %attr20 = load %String*, %String** %attr19, align 8
  %12 = bitcast %String* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self21, i32 0, i32 0
  %grown23 = load %String*, %String** %grown, align 8
  store %String* %grown23, %String** %attr22, align 8
  %self24 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<String>.clear"(%"Array<String>"* %0) {
entry:
  %self = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 0
  %attr8 = load %String*, %String** %attr7, align 8
  %self9 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %access = getelementptr inbounds %String, %String* %attr8, i32 %attr11
  %3 = bitcast %String* %access to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %3)
  store %String zeroinitializer, %String* %access, align 8
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @operator.clean.2(%"Array<String>"* %0) {
entry:
  %list = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 0
  %attr3 = load %String*, %String** %attr, align 8
  %1 = bitcast %String* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 050 — io: io::out, io::err and io::input from ura-core

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [1 x i8] zeroinitializer
@str.3 = private global [3 x i8] c"%s\00"
@str.4 = private global [3 x i8] c"%s\00"
@str.5 = private global [7 x i8] c"name? \00"
@str.6 = private global [7 x i8] c"hello \00"
@str.7 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.8 = private global [21 x i8] c"this goes to stderr\0A\00"
@str.9 = private global [16 x i8] c"3 letters? no, \00"
@str.10 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i64 @read(i32, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %grown, align 8
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp sgt i32 %attr8, 0
  br i1 %5, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %6 = sext i32 %attr12 to i64
  %7 = mul i64 %6, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %grown13 = load i8*, i8** %grown, align 8
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %used17 = load i64, i64* %used, align 8
  %8 = call i8* @memcpy(i8* %grown13, i8* %attr16, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %String*, %String** %self, align 8
  %attr19 = getelementptr inbounds %String, %String* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  call void @free(i8* %attr20)
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %grown23 = load i8*, i8** %grown, align 8
  store i8* %grown23, i8** %attr22, align 8
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @String.clear(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @String.len(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define %String @String.create(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %text1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  %result3 = load %String, %String* %result, align 8
  ret %String %result3
}

define void @String.push(%String* %0, i8 %1) {
entry:
  %self = alloca %String*, align 8
  %letter = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i8 %1, i8* %letter, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %2 = add i32 %attr2, 2
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp sgt i32 %2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 2
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %letter16 = load i8, i8* %letter, align 1
  store i8 %letter16, i8* %access, align 1
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %6 = add i32 %attr19, 1
  store i32 %6, i32* %attr18, align 4
  ret void
}

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %count4 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i3, %count4
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %left5 = load %String*, %String** %left, align 8
  %right6 = load i8*, i8** %right, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  call void @String.push(%String* %left5, i8 %access8)
  %i9 = load i32, i32* %i, align 4
  %5 = add i32 %i9, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %right3 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %2 = icmp slt i32 %i2, %attr4
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %left5 = load %String*, %String** %left, align 8
  %right6 = load %String*, %String** %right, align 8
  %attr7 = getelementptr inbounds %String, %String* %right6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %i9 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %i9
  %access10 = load i8, i8* %access, align 1
  call void @String.push(%String* %left5, i8 %access10)
  %i11 = load i32, i32* %i, align 4
  %3 = add i32 %i11, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8* @"operator$"(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0)

end:                                              ; preds = %entry
  %value3 = load %String*, %String** %value, align 8
  %attr4 = getelementptr inbounds %String, %String* %value3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  ret i8* %attr5
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.4, i32 0, i32 0), i8* %text1)
  ret void
}

define %String @io.input() {
entry:
  %line = alloca %String, align 8
  %slot = alloca i8, align 1
  %n = alloca i64, align 8
  store %String zeroinitializer, %String* %line, align 8
  store i8 0, i8* %slot, align 1
  br label %loop

loop:                                             ; preds = %end4, %entry
  br i1 true, label %then, label %end

then:                                             ; preds = %loop
  %0 = call i64 @read(i32 0, i8* %slot, i64 1)
  store i64 %0, i64* %n, align 8
  %n2 = load i64, i64* %n, align 8
  %1 = icmp ne i64 %n2, 1
  br i1 %1, label %then3, label %end1

then3:                                            ; preds = %then
  br label %end

end1:                                             ; preds = %then
  %slot5 = load i8, i8* %slot, align 1
  %2 = icmp eq i8 %slot5, 10
  br i1 %2, label %then6, label %end4

then6:                                            ; preds = %end1
  br label %end

end4:                                             ; preds = %end1
  %slot7 = load i8, i8* %slot, align 1
  call void @String.push(%String* %line, i8 %slot7)
  br label %loop

end:                                              ; preds = %then6, %then3, %loop
  %line8 = load %String, %String* %line, align 8
  ret %String %line8
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = icmp slt i32 %i1, %ura.argc
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i2
  %access3 = load i8*, i8** %access, align 8
  %1 = call %String @String.create(i8* %access3)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %1)
  %i4 = load i32, i32* %i, align 4
  %2 = add i32 %i4, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %res5 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res5
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %name = alloca %String, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0))
  %3 = call %String @io.input()
  store %String %3, %String* %name, align 8
  %4 = call i8* @"operator$"(%String* %name)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.6, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.6, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  call void @io.err(i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.8, i32 0, i32 0))
  %10 = call i32 @String.len(%String* %name)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.9, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.9, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  %16 = bitcast %String* %name to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %16)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<char>.clear"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @operator.clean(%"Array<char>"* %0) {
entry:
  %list = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr3)
  ret void
}

define void @"Array<String>.push"(%"Array<String>"* %0, %String %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %value = alloca %String, align 8
  %copy = alloca %String, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %String %1, %String* %value, align 8
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %self7 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<String>.reserve"(%"Array<String>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %String, %String* %attr12, i32 %attr15
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %value)
  %copy16 = load %String, %String* %copy, align 8
  %5 = bitcast %String* %access to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %5)
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %6 = add i32 %attr19, 1
  store i32 %6, i32* %attr18, align 4
  %7 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %7)
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %String*, align 8
  %used = alloca i64, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  %5 = bitcast i8* %4 to %String*
  store %String* %5, %String** %grown, align 8
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load %String*, %String** %grown, align 8
  %9 = bitcast %String* %grown13 to i8*
  %self14 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self14, i32 0, i32 0
  %attr16 = load %String*, %String** %attr15, align 8
  %10 = bitcast %String* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self18, i32 0, i32 0
  %attr20 = load %String*, %String** %attr19, align 8
  %12 = bitcast %String* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self21, i32 0, i32 0
  %grown23 = load %String*, %String** %grown, align 8
  store %String* %grown23, %String** %attr22, align 8
  %self24 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<String>.clear"(%"Array<String>"* %0) {
entry:
  %self = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 0
  %attr8 = load %String*, %String** %attr7, align 8
  %self9 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %access = getelementptr inbounds %String, %String* %attr8, i32 %attr11
  %3 = bitcast %String* %access to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %3)
  store %String zeroinitializer, %String* %access, align 8
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @operator.clean.2(%"Array<String>"* %0) {
entry:
  %list = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 0
  %attr3 = load %String*, %String** %attr, align 8
  %1 = bitcast %String* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

