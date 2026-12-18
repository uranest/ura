# parser llvm

## 021 — array: 1D i32 array: literal, index read, indexed write

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"a[0]=\00"
@str.2 = private global [7 x i8] c" a[1]=\00"
@str.3 = private global [7 x i8] c" a[2]=\00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@str.5 = private global [16 x i8] c"after a[1]=99: \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  store i32 10, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 20, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 30, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 0
  %access2 = load i32, i32* %access, align 4
  %a3 = load i32*, i32** %a, align 8
  %access4 = getelementptr inbounds i32, i32* %a3, i32 1
  %access5 = load i32, i32* %access4, align 4
  %a6 = load i32*, i32** %a, align 8
  %access7 = getelementptr inbounds i32, i32* %a6, i32 2
  %access8 = load i32, i32* %access7, align 4
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  %a9 = load i32*, i32** %a, align 8
  %access10 = getelementptr inbounds i32, i32* %a9, i32 1
  store i32 99, i32* %access10, align 4
  %a11 = load i32*, i32** %a, align 8
  %access12 = getelementptr inbounds i32, i32* %a11, i32 1
  %access13 = load i32, i32* %access12, align 4
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.5, i32 0, i32 0), i32 %access13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.5, i32 0, i32 0), i32 %access13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 022 — array: variable index and element arithmetic

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"a[i]=\00"
@str.2 = private global [9 x i8] c" a[i-1]=\00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.4 = private global [11 x i8] c"a[0]+a[3]=\00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %0 = alloca [4 x i32], align 4
  %i = alloca i32, align 4
  %1 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32 5, i32* %1, align 4
  %2 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 1
  store i32 10, i32* %2, align 4
  %3 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 2
  store i32 15, i32* %3, align 4
  %4 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 3
  store i32 20, i32* %4, align 4
  %5 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32* %5, i32** %a, align 8
  store i32 3, i32* %i, align 4
  %a1 = load i32*, i32** %a, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %a1, i32 %i2
  %access3 = load i32, i32* %access, align 4
  %a4 = load i32*, i32** %a, align 8
  %i5 = load i32, i32* %i, align 4
  %6 = sub i32 %i5, 1
  %access6 = getelementptr inbounds i32, i32* %a4, i32 %6
  %access7 = load i32, i32* %access6, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access3, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access3, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %a8 = load i32*, i32** %a, align 8
  %access9 = getelementptr inbounds i32, i32* %a8, i32 0
  %access10 = load i32, i32* %access9, align 4
  %a11 = load i32*, i32** %a, align 8
  %access12 = getelementptr inbounds i32, i32* %a11, i32 3
  %access13 = load i32, i32* %access12, align 4
  %12 = add i32 %access10, %access13
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.4, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.4, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 023 — array: arrays of bool, char, f32

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"b[0]=\00"
@str.2 = private global [7 x i8] c" c[1]=\00"
@str.3 = private global [7 x i8] c" f[2]=\00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%s%s%c%s%f%s\00", align 1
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
  %b = alloca i1*, align 8
  %0 = alloca [3 x i1], align 1
  %c = alloca i8*, align 8
  %1 = alloca [3 x i8], align 1
  %f = alloca float*, align 8
  %2 = alloca [3 x float], align 4
  %3 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 0
  store i1 true, i1* %3, align 1
  %4 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 1
  store i1 false, i1* %4, align 1
  %5 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 2
  store i1 true, i1* %5, align 1
  %6 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 0
  store i1* %6, i1** %b, align 8
  %7 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  store i8 97, i8* %7, align 1
  %8 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 1
  store i8 98, i8* %8, align 1
  %9 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 2
  store i8 99, i8* %9, align 1
  %10 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  store i8* %10, i8** %c, align 8
  %11 = getelementptr inbounds [3 x float], [3 x float]* %2, i32 0, i32 0
  store float 1.500000e+00, float* %11, align 4
  %12 = getelementptr inbounds [3 x float], [3 x float]* %2, i32 0, i32 1
  store float 2.500000e+00, float* %12, align 4
  %13 = getelementptr inbounds [3 x float], [3 x float]* %2, i32 0, i32 2
  store float 3.000000e+00, float* %13, align 4
  %14 = getelementptr inbounds [3 x float], [3 x float]* %2, i32 0, i32 0
  store float* %14, float** %f, align 8
  %b1 = load i1*, i1** %b, align 8
  %access = getelementptr inbounds i1, i1* %b1, i32 0
  %access2 = load i1, i1* %access, align 1
  %c3 = load i8*, i8** %c, align 8
  %access4 = getelementptr inbounds i8, i8* %c3, i32 1
  %access5 = load i8, i8* %access4, align 1
  %15 = sext i8 %access5 to i32
  %f6 = load float*, float** %f, align 8
  %access7 = getelementptr inbounds float, float* %f6, i32 2
  %access8 = load float, float* %access7, align 4
  %16 = fpext float %access8 to double
  %17 = select i1 %access2, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), double %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %19 = add i32 %18, 1
  %20 = sext i32 %19 to i64
  %21 = call i8* @malloc(i64 %20)
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %21, i64 %20, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), double %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %21)
  call void @free(i8* %21)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 024 — function: single ref param: buff hero hp

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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

define void @buff(i32* %0) {
entry:
  %hp = alloca i32*, align 8
  store i32* %0, i32** %hp, align 8
  %hp1 = load i32*, i32** %hp, align 8
  %hp2 = load i32*, i32** %hp, align 8
  %hp3 = load i32, i32* %hp2, align 4
  %1 = add i32 %hp3, 20
  store i32 %1, i32* %hp1, align 4
  ret void
}

define i32 @main() {
entry:
  %hero_hp = alloca i32, align 4
  store i32 80, i32* %hero_hp, align 4
  call void @buff(i32* %hero_hp)
  %hero_hp1 = load i32, i32* %hero_hp, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hero_hp1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hero_hp1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 025 — function: swap two weapon damage values via refs

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [3 x i8] c">\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define void @swap_weapons(i32* %0, i32* %1) {
entry:
  %a = alloca i32*, align 8
  %b = alloca i32*, align 8
  %temp = alloca i32, align 4
  store i32* %0, i32** %a, align 8
  store i32* %1, i32** %b, align 8
  %a1 = load i32*, i32** %a, align 8
  %a2 = load i32, i32* %a1, align 4
  store i32 %a2, i32* %temp, align 4
  %a3 = load i32*, i32** %a, align 8
  %b4 = load i32*, i32** %b, align 8
  %b5 = load i32, i32* %b4, align 4
  store i32 %b5, i32* %a3, align 4
  %b6 = load i32*, i32** %b, align 8
  %temp7 = load i32, i32* %temp, align 4
  store i32 %temp7, i32* %b6, align 4
  ret void
}

define i32 @main() {
entry:
  %sword = alloca i32, align 4
  %dagger = alloca i32, align 4
  store i32 30, i32* %sword, align 4
  store i32 15, i32* %dagger, align 4
  call void @swap_weapons(i32* %sword, i32* %dagger)
  %sword1 = load i32, i32* %sword, align 4
  %dagger2 = load i32, i32* %dagger, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %sword1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %dagger2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %sword1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %dagger2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 026 — function: refs used in expression, return result

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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

define i32 @add_xp(i32* %0, i32* %1) {
entry:
  %a = alloca i32*, align 8
  %b = alloca i32*, align 8
  %result = alloca i32, align 4
  store i32* %0, i32** %a, align 8
  store i32* %1, i32** %b, align 8
  %a1 = load i32*, i32** %a, align 8
  %a2 = load i32, i32* %a1, align 4
  %b3 = load i32*, i32** %b, align 8
  %b4 = load i32, i32* %b3, align 4
  %2 = add i32 %a2, %b4
  store i32 %2, i32* %result, align 4
  %result5 = load i32, i32* %result, align 4
  ret i32 %result5
}

define i32 @main() {
entry:
  %kill_xp = alloca i32, align 4
  %bonus_xp = alloca i32, align 4
  %z = alloca i32, align 4
  store i32 30, i32* %kill_xp, align 4
  store i32 20, i32* %bonus_xp, align 4
  store i32 0, i32* %z, align 4
  %0 = call i32 @add_xp(i32* %kill_xp, i32* %bonus_xp)
  store i32 %0, i32* %z, align 4
  %z1 = load i32, i32* %z, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %z1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %z1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 027 — function: compound ref assign through in a loop

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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

define void @tick(i32* %0) {
entry:
  %kills = alloca i32*, align 8
  store i32* %0, i32** %kills, align 8
  %kills1 = load i32*, i32** %kills, align 8
  %kills2 = load i32, i32* %kills1, align 4
  %1 = add i32 %kills2, 1
  store i32 %1, i32* %kills1, align 4
  ret void
}

define i32 @main() {
entry:
  %kills = alloca i32, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %kills, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  call void @tick(i32* %kills)
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %kills3 = load i32, i32* %kills, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 028 — function: ref-to-value: ref passing a where value is expected

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [5 x i8] c"HP: \00"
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

define void @show_hp(i32 %0) {
entry:
  %hp = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %hp1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %hp1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  %hero_hp = alloca i32, align 4
  %r = alloca i32*, align 8
  store i32 75, i32* %hero_hp, align 4
  store i32* %hero_hp, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  %r2 = load i32, i32* %r1, align 4
  call void @show_hp(i32 %r2)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 029 — ref: basic ref: bind to hp, ref write through

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  store i32 100, i32* %hp, align 4
  store i32* %hp, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  store i32 0, i32* %r1, align 4
  %hp2 = load i32, i32* %hp, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 030 — ref: aliasing: two refs to same hp, both see mutations

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  %a = alloca i32*, align 8
  %b = alloca i32*, align 8
  store i32 100, i32* %hp, align 4
  store i32* %hp, i32** %a, align 8
  store i32* %hp, i32** %b, align 8
  %a1 = load i32*, i32** %a, align 8
  store i32 80, i32* %a1, align 4
  %b2 = load i32*, i32** %b, align 8
  %b3 = load i32*, i32** %b, align 8
  %b4 = load i32, i32* %b3, align 4
  %0 = sub i32 %b4, 10
  store i32 %0, i32* %b2, align 4
  %hp5 = load i32, i32* %hp, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hp5, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %hp5, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 031 — ref: compound ref assignment through in a loop

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  %xp = alloca i32, align 4
  %xp_gain = alloca i32, align 4
  %r = alloca i32*, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %xp, align 4
  store i32 50, i32* %xp_gain, align 4
  store i32* %xp, i32** %r, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 4
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %r2 = load i32*, i32** %r, align 8
  %xp_gain3 = load i32, i32* %xp_gain, align 4
  %r4 = load i32, i32* %r2, align 4
  %1 = add i32 %r4, %xp_gain3
  store i32 %1, i32* %r2, align 4
  %i5 = load i32, i32* %i, align 4
  %2 = add i32 %i5, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %xp6 = load i32, i32* %xp, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %xp6, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %xp6, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 032 — ref: separate refs to different vars: hp ref ref and mp

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [17 x i8] c"HP after hit:   \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [17 x i8] c"MP after spell: \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %mp = alloca i32, align 4
  %shield = alloca i32*, align 8
  %mana = alloca i32*, align 8
  store i32 100, i32* %hp, align 4
  store i32 50, i32* %mp, align 4
  store i32* %hp, i32** %shield, align 8
  %shield1 = load i32*, i32** %shield, align 8
  %shield2 = load i32*, i32** %shield, align 8
  %shield3 = load i32, i32* %shield2, align 4
  %0 = sub i32 %shield3, 30
  store i32 %0, i32* %shield1, align 4
  %hp4 = load i32, i32* %hp, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.1, i32 0, i32 0), i32 %hp4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.1, i32 0, i32 0), i32 %hp4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  store i32* %mp, i32** %mana, align 8
  %mana5 = load i32*, i32** %mana, align 8
  %mana6 = load i32*, i32** %mana, align 8
  %mana7 = load i32, i32* %mana6, align 4
  %6 = sub i32 %mana7, 20
  store i32 %6, i32* %mana5, align 4
  %mp8 = load i32, i32* %mp, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.3, i32 0, i32 0), i32 %mp8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.3, i32 0, i32 0), i32 %mp8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [3 x i8] c">\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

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
  %shield = alloca i32, align 4
  %mp = alloca i32, align 4
  %s = alloca i32*, align 8
  %m = alloca i32*, align 8
  store i32 10, i32* %shield, align 4
  store i32 80, i32* %mp, align 4
  store i32* %shield, i32** %s, align 8
  store i32* %mp, i32** %m, align 8
  %s1 = load i32*, i32** %s, align 8
  %s2 = load i32, i32* %s1, align 4
  %0 = mul i32 %s2, 2
  store i32 %0, i32* %s1, align 4
  %m3 = load i32*, i32** %m, align 8
  %m4 = load i32, i32* %m3, align 4
  %1 = sub i32 %m4, 25
  store i32 %1, i32* %m3, align 4
  %shield5 = load i32, i32* %shield, align 4
  %mp6 = load i32, i32* %mp, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %shield5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %mp6, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %shield5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %mp6, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 034 — ref: chain of compound mutations ref through a

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  %score = alloca i32, align 4
  %r = alloca i32*, align 8
  store i32 0, i32* %score, align 4
  store i32* %score, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  %r2 = load i32, i32* %r1, align 4
  %0 = add i32 %r2, 100
  store i32 %0, i32* %r1, align 4
  %r3 = load i32*, i32** %r, align 8
  %r4 = load i32, i32* %r3, align 4
  %1 = add i32 %r4, 50
  store i32 %1, i32* %r3, align 4
  %r5 = load i32*, i32** %r, align 8
  %r6 = load i32, i32* %r5, align 4
  %2 = mul i32 %r6, 2
  store i32 %2, i32* %r5, align 4
  %r7 = load i32*, i32** %r, align 8
  %r8 = load i32, i32* %r7, align 4
  %3 = sub i32 %r8, 30
  store i32 %3, i32* %r7, align 4
  %score9 = load i32, i32* %score, align 4
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %score9, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %score9, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 035 — ref: reference in conditional

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [9 x i8] c"healthy\0A\00"
@str.2 = private global [10 x i8] c"critical\0A\00"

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
  store i32 75, i32* %hp, align 4
  store i32* %hp, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  %r2 = load i32, i32* %r1, align 4
  %0 = icmp sgt i32 %r2, 50
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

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
@3 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@4 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@5 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@7 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@8 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [2 x i8] c"\0A\00"
@12 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.19 = private global [1 x i8] zeroinitializer
@str.20 = private global [2 x i8] c"\0A\00"
@13 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @twice(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = mul i32 %n1, 2
  ret i32 %1
}

define i32 @main() {
entry:
  %x = alloca i32, align 4
  %r = alloca i32*, align 8
  store i32 12, i32* %x, align 4
  store i32* %x, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  %r2 = load i32, i32* %r1, align 4
  %0 = add i32 %r2, 3
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %r3 = load i32*, i32** %r, align 8
  %r4 = load i32, i32* %r3, align 4
  %6 = sub i32 %r4, 5
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %r5 = load i32*, i32** %r, align 8
  %r6 = load i32, i32* %r5, align 4
  %12 = mul i32 %r6, 2
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  %r7 = load i32*, i32** %r, align 8
  %r8 = load i32, i32* %r7, align 4
  %18 = icmp sgt i32 %r8, 10
  %19 = select i1 %18, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @5, i32 0, i32 0)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %21 = add i32 %20, 1
  %22 = sext i32 %21 to i64
  %23 = call i8* @malloc(i64 %22)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %23, i64 %22, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %23)
  call void @free(i8* %23)
  %r9 = load i32*, i32** %r, align 8
  %r10 = load i32, i32* %r9, align 4
  %25 = icmp eq i32 %r10, 12
  %26 = select i1 %25, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @8, i32 0, i32 0)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %28 = add i32 %27, 1
  %29 = sext i32 %28 to i64
  %30 = call i8* @malloc(i64 %29)
  %31 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %30, i64 %29, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %30)
  call void @free(i8* %30)
  %r11 = load i32*, i32** %r, align 8
  %r12 = load i32, i32* %r11, align 4
  %32 = and i32 %r12, 10
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %34 = add i32 %33, 1
  %35 = sext i32 %34 to i64
  %36 = call i8* @malloc(i64 %35)
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %36, i64 %35, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %36)
  call void @free(i8* %36)
  %r13 = load i32*, i32** %r, align 8
  %r14 = load i32, i32* %r13, align 4
  %38 = shl i32 %r14, 1
  %39 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %40 = add i32 %39, 1
  %41 = sext i32 %40 to i64
  %42 = call i8* @malloc(i64 %41)
  %43 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %42, i64 %41, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %42)
  call void @free(i8* %42)
  %r15 = load i32*, i32** %r, align 8
  %r16 = load i32, i32* %r15, align 4
  %44 = sub i32 0, %r16
  %45 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %44, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %46 = add i32 %45, 1
  %47 = sext i32 %46 to i64
  %48 = call i8* @malloc(i64 %47)
  %49 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %48, i64 %47, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %44, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %48)
  call void @free(i8* %48)
  %r17 = load i32*, i32** %r, align 8
  %r18 = load i32, i32* %r17, align 4
  %50 = xor i32 %r18, -1
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %52 = add i32 %51, 1
  %53 = sext i32 %52 to i64
  %54 = call i8* @malloc(i64 %53)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %54, i64 %53, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %54)
  call void @free(i8* %54)
  %r19 = load i32*, i32** %r, align 8
  %r20 = load i32, i32* %r19, align 4
  %56 = call i32 @twice(i32 %r20)
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  %58 = add i32 %57, 1
  %59 = sext i32 %58 to i64
  %60 = call i8* @malloc(i64 %59)
  %61 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %60, i64 %59, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  call void @io.out(i8* %60)
  call void @free(i8* %60)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %m = alloca i32*, align 8
  store i32 42, i32* %x, align 4
  store i32* %x, i32** %m, align 8
  %m1 = load i32*, i32** %m, align 8
  %m2 = load i32, i32* %m1, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %m2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %m2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %m3 = load i32*, i32** %m, align 8
  store i32 7, i32* %m3, align 4
  %x4 = load i32, i32* %x, align 4
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %x4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %x4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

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
  %x = alloca i32, align 4
  store i32 5, i32* %x, align 4
  call void @main.bump(i32* %x)
  %x1 = load i32, i32* %x, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

define void @main.bump(i32* %0) {
entry:
  %n = alloca i32*, align 8
  store i32* %0, i32** %n, align 8
  %n1 = load i32*, i32** %n, align 8
  %n2 = load i32*, i32** %n, align 8
  %n3 = load i32, i32* %n2, align 4
  %1 = add i32 %n3, 1
  store i32 %1, i32* %n1, align 4
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops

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
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@6 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@7 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@9 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@10 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@12 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@13 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@14 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c"\0A\00"
@15 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [2 x i8] c"\0A\00"
@16 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.19 = private global [1 x i8] zeroinitializer
@str.20 = private global [2 x i8] c"\0A\00"
@17 = private unnamed_addr constant [9 x i8] c"%s%lld%s\00", align 1
@str.21 = private global [1 x i8] zeroinitializer
@str.22 = private global [2 x i8] c"\0A\00"
@18 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@19 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@20 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.23 = private global [1 x i8] zeroinitializer
@str.24 = private global [2 x i8] c"\0A\00"
@21 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@22 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@23 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.25 = private global [1 x i8] zeroinitializer
@str.26 = private global [2 x i8] c"\0A\00"
@24 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@25 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@26 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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
  %r = alloca i32*, align 8
  %flag = alloca i1, align 1
  %b = alloca i1*, align 8
  store i32 20, i32* %a, align 4
  store i32* %a, i32** %r, align 8
  %r1 = load i32*, i32** %r, align 8
  %r2 = load i32, i32* %r1, align 4
  %0 = sdiv i32 %r2, 6
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %r3 = load i32*, i32** %r, align 8
  %r4 = load i32, i32* %r3, align 4
  %6 = srem i32 %r4, 6
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %r5 = load i32*, i32** %r, align 8
  %r6 = load i32, i32* %r5, align 4
  %12 = icmp ne i32 %r6, 20
  %13 = select i1 %12, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  %r7 = load i32*, i32** %r, align 8
  %r8 = load i32, i32* %r7, align 4
  %19 = icmp slt i32 %r8, 25
  %20 = select i1 %19, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @7, i32 0, i32 0)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %22 = add i32 %21, 1
  %23 = sext i32 %22 to i64
  %24 = call i8* @malloc(i64 %23)
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %24, i64 %23, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i8* %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %24)
  call void @free(i8* %24)
  %r9 = load i32*, i32** %r, align 8
  %r10 = load i32, i32* %r9, align 4
  %26 = icmp sle i32 %r10, 20
  %27 = select i1 %26, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @10, i32 0, i32 0)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %27, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %29 = add i32 %28, 1
  %30 = sext i32 %29 to i64
  %31 = call i8* @malloc(i64 %30)
  %32 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %31, i64 %30, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %27, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %31)
  call void @free(i8* %31)
  %r11 = load i32*, i32** %r, align 8
  %r12 = load i32, i32* %r11, align 4
  %33 = icmp sge i32 %r12, 21
  %34 = select i1 %33, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @13, i32 0, i32 0)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %36 = add i32 %35, 1
  %37 = sext i32 %36 to i64
  %38 = call i8* @malloc(i64 %37)
  %39 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %38, i64 %37, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %38)
  call void @free(i8* %38)
  %r13 = load i32*, i32** %r, align 8
  %r14 = load i32, i32* %r13, align 4
  %40 = or i32 %r14, 3
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %40, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %42 = add i32 %41, 1
  %43 = sext i32 %42 to i64
  %44 = call i8* @malloc(i64 %43)
  %45 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %44, i64 %43, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %40, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %44)
  call void @free(i8* %44)
  %r15 = load i32*, i32** %r, align 8
  %r16 = load i32, i32* %r15, align 4
  %46 = xor i32 %r16, 4
  %47 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %46, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %48 = add i32 %47, 1
  %49 = sext i32 %48 to i64
  %50 = call i8* @malloc(i64 %49)
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %50, i64 %49, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %46, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %50)
  call void @free(i8* %50)
  %r17 = load i32*, i32** %r, align 8
  %r18 = load i32, i32* %r17, align 4
  %52 = ashr i32 %r18, 2
  %53 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @16, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %54 = add i32 %53, 1
  %55 = sext i32 %54 to i64
  %56 = call i8* @malloc(i64 %55)
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %56, i64 %55, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @16, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %56)
  call void @free(i8* %56)
  %r19 = load i32*, i32** %r, align 8
  %r20 = load i32, i32* %r19, align 4
  %58 = sext i32 %r20 to i64
  %59 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i64 %58, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  %60 = add i32 %59, 1
  %61 = sext i32 %60 to i64
  %62 = call i8* @malloc(i64 %61)
  %63 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %62, i64 %61, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i64 %58, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  call void @io.out(i8* %62)
  call void @free(i8* %62)
  store i1 true, i1* %flag, align 1
  store i1* %flag, i1** %b, align 8
  %b21 = load i1*, i1** %b, align 8
  %b22 = load i1, i1* %b21, align 1
  %64 = and i1 %b22, false
  %65 = select i1 %64, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @19, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @20, i32 0, i32 0)
  %66 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @18, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i8* %65, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  %67 = add i32 %66, 1
  %68 = sext i32 %67 to i64
  %69 = call i8* @malloc(i64 %68)
  %70 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %69, i64 %68, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @18, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i8* %65, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  call void @io.out(i8* %69)
  call void @free(i8* %69)
  %b23 = load i1*, i1** %b, align 8
  %b24 = load i1, i1* %b23, align 1
  %71 = or i1 %b24, false
  %72 = select i1 %71, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @22, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @23, i32 0, i32 0)
  %73 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @21, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %72, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %74 = add i32 %73, 1
  %75 = sext i32 %74 to i64
  %76 = call i8* @malloc(i64 %75)
  %77 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %76, i64 %75, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @21, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %72, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %76)
  call void @free(i8* %76)
  %b25 = load i1*, i1** %b, align 8
  %b26 = load i1, i1* %b25, align 1
  %78 = xor i1 %b26, true
  %79 = select i1 %78, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @25, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @26, i32 0, i32 0)
  %80 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @24, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i8* %79, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0))
  %81 = add i32 %80, 1
  %82 = sext i32 %81 to i64
  %83 = call i8* @malloc(i64 %82)
  %84 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %83, i64 %82, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @24, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i8* %79, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0))
  call void @io.out(i8* %83)
  call void @free(i8* %83)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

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
  %y = alloca i32, align 4
  %cur = alloca i32*, align 8
  store i32 10, i32* %x, align 4
  store i32 20, i32* %y, align 4
  store i32* %x, i32** %cur, align 8
  %cur1 = load i32*, i32** %cur, align 8
  store i32 99, i32* %cur1, align 4
  %x2 = load i32, i32* %x, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %x2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %x2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  store i32* %y, i32** %cur, align 8
  %cur3 = load i32*, i32** %cur, align 8
  store i32 88, i32* %cur3, align 4
  %x4 = load i32, i32* %x, align 4
  %y5 = load i32, i32* %y, align 4
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %x4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %y5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %x4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %y5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %8)
  call void @free(i8* %8)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

```llvm
%N = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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
  %a = alloca %N, align 8
  %b = alloca %N, align 8
  store %N zeroinitializer, %N* %a, align 4
  store %N zeroinitializer, %N* %b, align 4
  %0 = icmp eq %N* %a, %a
  %1 = icmp eq %N* %a, %b
  %2 = select i1 %0, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 067 — logic: a lone && shows '&&' in the error

```llvm
```

## 068 — logic: a lone and shows 'and' in the error

```llvm
```

## 081 — array: indexing a non-array

```llvm
```

## 082 — array: non-integer index

```llvm
```

## 083 — array: unknown member

```llvm
```

## 104 — expressions: compound assign on chars

```llvm
```

## 105 — expressions: negate a string

```llvm
```

## 106 — refs: ref to a ref

```llvm
```

## 107 — refs: missing type after &

```llvm
```

## 108 — refs: initialized with a value

```llvm
```

## 109 — refs: address of an address

```llvm
```

## 110 — null: assigned to a value

```llvm
```

## 111 — null: compared with a value

```llvm
```

## 112 — null: address of null

```llvm
```

## 113 — arrays: missing comma between elements

```llvm
```

## 114 — ref: a ref declaration cannot be bound to a plain value

```llvm
```

## 115 — ref: a non-nullable value cannot be compared to null

```llvm
```

