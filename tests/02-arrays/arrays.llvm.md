# arrays llvm

## 001 — array: literal and indexing

```llvm
define i32 @main() {
entry:
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 4, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 5, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 6, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 0
  %access2 = load i32, i32* %access, align 4
  %a3 = load i32*, i32** %a, align 8
  %access4 = getelementptr inbounds i32, i32* %a3, i32 2
  %access5 = load i32, i32* %access4, align 4
  %5 = add i32 %access2, %access5
  ret i32 %5
}
```

## 002 — array: write through an index

```llvm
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
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 1
  store i32 9, i32* %access, align 4
  %a2 = load i32*, i32** %a, align 8
  %access3 = getelementptr inbounds i32, i32* %a2, i32 1
  %access4 = load i32, i32* %access3, align 4
  ret i32 %access4
}
```

## 003 — array: index from a variable

```llvm
define i32 @main() {
entry:
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %i = alloca i32, align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 7, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 8, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 9, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  store i32 2, i32* %i, align 4
  %a1 = load i32*, i32** %a, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %a1, i32 %i2
  %access3 = load i32, i32* %access, align 4
  ret i32 %access3
}
```

## 004 — array: index from an expression

```llvm
define i32 @main() {
entry:
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %i = alloca i32, align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 7, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 8, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 9, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  store i32 2, i32* %i, align 4
  %a1 = load i32*, i32** %a, align 8
  %i2 = load i32, i32* %i, align 4
  %5 = sub i32 %i2, 1
  %access = getelementptr inbounds i32, i32* %a1, i32 %5
  %access3 = load i32, i32* %access, align 4
  ret i32 %access3
}
```

## 005 — array: literal made of variables

```llvm
define i32 @main() {
entry:
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  store i32 10, i32* %x, align 4
  store i32 4, i32* %y, align 4
  %x1 = load i32, i32* %x, align 4
  %y2 = load i32, i32* %y, align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 %x1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 %y2, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  %a3 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a3, i32 0
  %access4 = load i32, i32* %access, align 4
  %a5 = load i32*, i32** %a, align 8
  %access6 = getelementptr inbounds i32, i32* %a5, i32 1
  %access7 = load i32, i32* %access6, align 4
  %5 = add i32 %access4, %access7
  %a8 = load i32*, i32** %a, align 8
  %access9 = getelementptr inbounds i32, i32* %a8, i32 2
  %access10 = load i32, i32* %access9, align 4
  %6 = add i32 %5, %access10
  ret i32 %6
}
```

## 006 — array: compound assignment on an element

```llvm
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
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 0
  %access2 = load i32, i32* %access, align 4
  %5 = add i32 %access2, 4
  store i32 %5, i32* %access, align 4
  %a3 = load i32*, i32** %a, align 8
  %access4 = getelementptr inbounds i32, i32* %a3, i32 2
  %access5 = load i32, i32* %access4, align 4
  %6 = mul i32 %access5, 3
  store i32 %6, i32* %access4, align 4
  %a6 = load i32*, i32** %a, align 8
  %access7 = getelementptr inbounds i32, i32* %a6, i32 0
  %access8 = load i32, i32* %access7, align 4
  %a9 = load i32*, i32** %a, align 8
  %access10 = getelementptr inbounds i32, i32* %a9, i32 1
  %access11 = load i32, i32* %access10, align 4
  %7 = add i32 %access8, %access11
  %a12 = load i32*, i32** %a, align 8
  %access13 = getelementptr inbounds i32, i32* %a12, i32 2
  %access14 = load i32, i32* %access13, align 4
  %8 = add i32 %7, %access14
  %9 = add i32 %8, 2
  ret i32 %9
}
```

## 007 — array: loop over an array

```llvm
@str = private global [3 x i8] c"%d\00"
@str.1 = private global [2 x i8] c" \00"
@str.2 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32*, align 8
  %0 = alloca [5 x i32], align 4
  %sum = alloca i32, align 4
  %i = alloca i32, align 4
  %1 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32 3, i32* %1, align 4
  %2 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 1
  store i32 1, i32* %2, align 4
  %3 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 2
  store i32 4, i32* %3, align 4
  %4 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 3
  store i32 1, i32* %4, align 4
  %5 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 4
  store i32 5, i32* %5, align 4
  %6 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32* %6, i32** %a, align 8
  store i32 0, i32* %sum, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end5, %entry
  %i1 = load i32, i32* %i, align 4
  %7 = icmp slt i32 %i1, 5
  br i1 %7, label %then, label %end

then:                                             ; preds = %loop
  %a2 = load i32*, i32** %a, align 8
  %i3 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %a2, i32 %i3
  %access4 = load i32, i32* %access, align 4
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i32 %access4)
  %i6 = load i32, i32* %i, align 4
  %9 = icmp slt i32 %i6, 4
  br i1 %9, label %then7, label %end5

then7:                                            ; preds = %then
  %10 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  br label %end5

end5:                                             ; preds = %then7, %then
  %a8 = load i32*, i32** %a, align 8
  %i9 = load i32, i32* %i, align 4
  %access10 = getelementptr inbounds i32, i32* %a8, i32 %i9
  %access11 = load i32, i32* %access10, align 4
  %sum12 = load i32, i32* %sum, align 4
  %11 = add i32 %sum12, %access11
  store i32 %11, i32* %sum, align 4
  %i13 = load i32, i32* %i, align 4
  %12 = add i32 %i13, 1
  store i32 %12, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %sum14 = load i32, i32* %sum, align 4
  ret i32 %sum14
}
```

## 008 — array: an array passed to a function

```llvm
define i32 @sum(i32* %0, i32 %1) {
entry:
  %a = alloca i32*, align 8
  %n = alloca i32, align 4
  %total = alloca i32, align 4
  %i = alloca i32, align 4
  store i32* %0, i32** %a, align 8
  store i32 %1, i32* %n, align 4
  store i32 0, i32* %total, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %n2 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %i1, %n2
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load i32*, i32** %a, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %a3, i32 %i4
  %access5 = load i32, i32* %access, align 4
  %total6 = load i32, i32* %total, align 4
  %3 = add i32 %total6, %access5
  store i32 %3, i32* %total, align 4
  %i7 = load i32, i32* %i, align 4
  %4 = add i32 %i7, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %total8 = load i32, i32* %total, align 4
  ret i32 %total8
}

define i32 @main() {
entry:
  %values = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %values, align 8
  %values1 = load i32*, i32** %values, align 8
  %5 = call i32 @sum(i32* %values1, i32 3)
  ret i32 %5
}
```

## 009 — array: a function writes into the caller's array

```llvm
define void @set_first(i32* %0, i32 %1) {
entry:
  %a = alloca i32*, align 8
  %v = alloca i32, align 4
  store i32* %0, i32** %a, align 8
  store i32 %1, i32* %v, align 4
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 0
  %v2 = load i32, i32* %v, align 4
  store i32 %v2, i32* %access, align 4
  ret void
}

define i32 @main() {
entry:
  %values = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %values, align 8
  %values1 = load i32*, i32** %values, align 8
  call void @set_first(i32* %values1, i32 7)
  %values2 = load i32*, i32** %values, align 8
  %access = getelementptr inbounds i32, i32* %values2, i32 0
  %access3 = load i32, i32* %access, align 4
  ret i32 %access3
}
```

## 010 — array: a string is a writable i8[]

```llvm
@str = private global [4 x i8] c"abc\00"
@str.1 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %s = alloca i8*, align 8
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i8** %s, align 8
  %s1 = load i8*, i8** %s, align 8
  %access = getelementptr inbounds i8, i8* %s1, i32 0
  store i8 120, i8* %access, align 1
  %s2 = load i8*, i8** %s, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8* %s2)
  %s3 = load i8*, i8** %s, align 8
  %access4 = getelementptr inbounds i8, i8* %s3, i32 1
  %access5 = load i8, i8* %access4, align 1
  %1 = icmp eq i8 %access5, 98
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 011 — array: an array of bools

```llvm
define i32 @main() {
entry:
  %flags = alloca i1*, align 8
  %0 = alloca [3 x i1], align 1
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %1 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 0
  store i1 true, i1* %1, align 1
  %2 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 1
  store i1 false, i1* %2, align 1
  %3 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 2
  store i1 true, i1* %3, align 1
  %4 = getelementptr inbounds [3 x i1], [3 x i1]* %0, i32 0, i32 0
  store i1* %4, i1** %flags, align 8
  store i32 0, i32* %n, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %i1 = load i32, i32* %i, align 4
  %5 = icmp slt i32 %i1, 3
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %flags3 = load i1*, i1** %flags, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i1, i1* %flags3, i32 %i4
  %access5 = load i1, i1* %access, align 1
  br i1 %access5, label %then6, label %end2

then6:                                            ; preds = %then
  %n7 = load i32, i32* %n, align 4
  %6 = add i32 %n7, 1
  store i32 %6, i32* %n, align 4
  br label %end2

end2:                                             ; preds = %then6, %then
  %i8 = load i32, i32* %i, align 4
  %7 = add i32 %i8, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %n9 = load i32, i32* %n, align 4
  ret i32 %n9
}
```

## 012 — proto: a string in a variable

```llvm
@str = private global [7 x i8] c"abcdef\00"
@str.1 = private global [6 x i8] c"<%s>\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %str = alloca i8*, align 8
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i8** %str, align 8
  %str1 = load i8*, i8** %str, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8* %str1)
  ret i32 0
}
```

## 014 — proto: proto variadic function

```llvm
@str = private global [7 x i8] c"abcdef\00"
@str.1 = private global [5 x i8] c"<%s>\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %str = alloca i8*, align 8
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i8** %str, align 8
  %str1 = load i8*, i8** %str, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i8* %str1)
  ret i32 0
}
```

## 015 — proto: chars type

```llvm
@str = private global [7 x i8] c"abcdef\00"

define i32 @main() {
entry:
  %str = alloca i8*, align 8
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i8** %str, align 8
  ret i32 0
}
```

## 016 — ref: write through a ref

```llvm
@str = private global [8 x i8] c"a = %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  store i32 12, i32* %p1, align 4
  %a2 = load i32, i32* %a, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0), i32 %a2)
  %a3 = load i32, i32* %a, align 4
  ret i32 %a3
}
```

## 017 — ref: read through a ref, then write

```llvm
@str = private global [9 x i8] c"p = %d, \00"
@str.1 = private global [8 x i8] c"a = %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32, i32* %p1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %p2)
  %p3 = load i32*, i32** %p, align 8
  %p4 = load i32*, i32** %p, align 8
  %p5 = load i32, i32* %p4, align 4
  %1 = add i32 %p5, 5
  store i32 %1, i32* %p3, align 4
  %a6 = load i32, i32* %a, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.1, i32 0, i32 0), i32 %a6)
  %a7 = load i32, i32* %a, align 4
  ret i32 %a7
}
```

## 018 — ref: compound assignment through a ref

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32, i32* %p1, align 4
  %0 = add i32 %p2, 2
  store i32 %0, i32* %p1, align 4
  %p3 = load i32*, i32** %p, align 8
  %p4 = load i32, i32* %p3, align 4
  %1 = mul i32 %p4, 2
  store i32 %1, i32* %p3, align 4
  %a5 = load i32, i32* %a, align 4
  ret i32 %a5
}
```

## 019 — ref: swap with ref parameters

```llvm
@str = private global [16 x i8] c"a = %d, b = %d\0A\00"

declare i32 @printf(i8*, ...)

define void @swap(i32* %0, i32* %1) {
entry:
  %x = alloca i32*, align 8
  %y = alloca i32*, align 8
  %t = alloca i32, align 4
  store i32* %0, i32** %x, align 8
  store i32* %1, i32** %y, align 8
  %x1 = load i32*, i32** %x, align 8
  %x2 = load i32, i32* %x1, align 4
  store i32 %x2, i32* %t, align 4
  %x3 = load i32*, i32** %x, align 8
  %y4 = load i32*, i32** %y, align 8
  %y5 = load i32, i32* %y4, align 4
  store i32 %y5, i32* %x3, align 4
  %y6 = load i32*, i32** %y, align 8
  %t7 = load i32, i32* %t, align 4
  store i32 %t7, i32* %y6, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  call void @swap(i32* %a, i32* %b)
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str, i32 0, i32 0), i32 %a1, i32 %b2)
  %a3 = load i32, i32* %a, align 4
  %1 = mul i32 %a3, 10
  %b4 = load i32, i32* %b, align 4
  %2 = add i32 %1, %b4
  ret i32 %2
}
```

## 020 — ref: a ref parameter changes the caller

```llvm
define void @inc(i32* %0) {
entry:
  %c = alloca i32*, align 8
  store i32* %0, i32** %c, align 8
  %c1 = load i32*, i32** %c, align 8
  %c2 = load i32, i32* %c1, align 4
  %1 = add i32 %c2, 1
  store i32 %1, i32* %c1, align 4
  ret void
}

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  call void @inc(i32* %n)
  call void @inc(i32* %n)
  call void @inc(i32* %n)
  %n1 = load i32, i32* %n, align 4
  ret i32 %n1
}
```

## 021 — ref: p1 = p2 copies the value

```llvm
@str = private global [16 x i8] c"a = %d, b = %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %p1 = alloca i32*, align 8
  %p2 = alloca i32*, align 8
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  store i32* %a, i32** %p1, align 8
  store i32* %b, i32** %p2, align 8
  %p11 = load i32*, i32** %p1, align 8
  %p22 = load i32*, i32** %p2, align 8
  %p23 = load i32, i32* %p22, align 4
  store i32 %p23, i32* %p11, align 4
  %a4 = load i32, i32* %a, align 4
  %b5 = load i32, i32* %b, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str, i32 0, i32 0), i32 %a4, i32 %b5)
  %a6 = load i32, i32* %a, align 4
  ret i32 %a6
}
```

## 022 — ref: p1 = &p2 rebinds

```llvm
@str = private global [16 x i8] c"a = %d, b = %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %p1 = alloca i32*, align 8
  %p2 = alloca i32*, align 8
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  store i32* %a, i32** %p1, align 8
  store i32* %b, i32** %p2, align 8
  %p21 = load i32*, i32** %p2, align 8
  store i32* %p21, i32** %p1, align 8
  %p12 = load i32*, i32** %p1, align 8
  store i32 9, i32* %p12, align 4
  %a3 = load i32, i32* %a, align 4
  %b4 = load i32, i32* %b, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str, i32 0, i32 0), i32 %a3, i32 %b4)
  %b5 = load i32, i32* %b, align 4
  ret i32 %b5
}
```

## 023 — ref: pass a ref parameter on to another function

```llvm
define void @add_one(i32* %0) {
entry:
  %p = alloca i32*, align 8
  store i32* %0, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32, i32* %p1, align 4
  %1 = add i32 %p2, 1
  store i32 %1, i32* %p1, align 4
  ret void
}

define void @add_two(i32* %0) {
entry:
  %p = alloca i32*, align 8
  store i32* %0, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  call void @add_one(i32* %p1)
  %p2 = load i32*, i32** %p, align 8
  call void @add_one(i32* %p2)
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  call void @add_two(i32* %a)
  %a1 = load i32, i32* %a, align 4
  ret i32 %a1
}
```

## 024 — ref: a ref to a bool

```llvm
define i32 @main() {
entry:
  %b = alloca i1, align 1
  %p = alloca i1*, align 8
  store i1 false, i1* %b, align 1
  store i1* %b, i1** %p, align 8
  %p1 = load i1*, i1** %p, align 8
  store i1 true, i1* %p1, align 1
  %b2 = load i1, i1* %b, align 1
  br i1 %b2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 025 — ref: a ref in a loop

```llvm
@str = private global [4 x i8] c"%d \00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %total = alloca i32, align 4
  %p = alloca i32*, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %total, align 4
  store i32* %total, i32** %p, align 8
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp sle i32 %i1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %i2)
  %p3 = load i32*, i32** %p, align 8
  %i4 = load i32, i32* %i, align 4
  %p5 = load i32, i32* %p3, align 4
  %2 = add i32 %p5, %i4
  store i32 %2, i32* %p3, align 4
  %i6 = load i32, i32* %i, align 4
  %3 = add i32 %i6, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %total7 = load i32, i32* %total, align 4
  ret i32 %total7
}
```

## 026 — ref: take the address of a variable

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  ret i32 0
}
```

## 027 — crazy: fibonacci with a memo array

```llvm
define i32 @fib(i32 %0, i32* %1) {
entry:
  %n = alloca i32, align 4
  %memo = alloca i32*, align 8
  store i32 %0, i32* %n, align 4
  store i32* %1, i32** %memo, align 8
  %n1 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %n1, 2
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  ret i32 %n2

end:                                              ; preds = %entry
  %memo4 = load i32*, i32** %memo, align 8
  %n5 = load i32, i32* %n, align 4
  %access = getelementptr inbounds i32, i32* %memo4, i32 %n5
  %access6 = load i32, i32* %access, align 4
  %3 = icmp ne i32 %access6, 0
  br i1 %3, label %then7, label %end3

then7:                                            ; preds = %end
  %memo8 = load i32*, i32** %memo, align 8
  %n9 = load i32, i32* %n, align 4
  %access10 = getelementptr inbounds i32, i32* %memo8, i32 %n9
  %access11 = load i32, i32* %access10, align 4
  ret i32 %access11

end3:                                             ; preds = %end
  %memo12 = load i32*, i32** %memo, align 8
  %n13 = load i32, i32* %n, align 4
  %access14 = getelementptr inbounds i32, i32* %memo12, i32 %n13
  %n15 = load i32, i32* %n, align 4
  %4 = sub i32 %n15, 1
  %memo16 = load i32*, i32** %memo, align 8
  %5 = call i32 @fib(i32 %4, i32* %memo16)
  %n17 = load i32, i32* %n, align 4
  %6 = sub i32 %n17, 2
  %memo18 = load i32*, i32** %memo, align 8
  %7 = call i32 @fib(i32 %6, i32* %memo18)
  %8 = add i32 %5, %7
  store i32 %8, i32* %access14, align 4
  %memo19 = load i32*, i32** %memo, align 8
  %n20 = load i32, i32* %n, align 4
  %access21 = getelementptr inbounds i32, i32* %memo19, i32 %n20
  %access22 = load i32, i32* %access21, align 4
  ret i32 %access22
}

define i32 @main() {
entry:
  %memo = alloca i32*, align 8
  %0 = alloca [21 x i32], align 4
  %1 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 0
  store i32 0, i32* %1, align 4
  %2 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 1
  store i32 0, i32* %2, align 4
  %3 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 2
  store i32 0, i32* %3, align 4
  %4 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 3
  store i32 0, i32* %4, align 4
  %5 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 4
  store i32 0, i32* %5, align 4
  %6 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 5
  store i32 0, i32* %6, align 4
  %7 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 6
  store i32 0, i32* %7, align 4
  %8 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 7
  store i32 0, i32* %8, align 4
  %9 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 8
  store i32 0, i32* %9, align 4
  %10 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 9
  store i32 0, i32* %10, align 4
  %11 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 10
  store i32 0, i32* %11, align 4
  %12 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 11
  store i32 0, i32* %12, align 4
  %13 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 12
  store i32 0, i32* %13, align 4
  %14 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 13
  store i32 0, i32* %14, align 4
  %15 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 14
  store i32 0, i32* %15, align 4
  %16 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 15
  store i32 0, i32* %16, align 4
  %17 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 16
  store i32 0, i32* %17, align 4
  %18 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 17
  store i32 0, i32* %18, align 4
  %19 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 18
  store i32 0, i32* %19, align 4
  %20 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 19
  store i32 0, i32* %20, align 4
  %21 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 20
  store i32 0, i32* %21, align 4
  %22 = getelementptr inbounds [21 x i32], [21 x i32]* %0, i32 0, i32 0
  store i32* %22, i32** %memo, align 8
  %memo1 = load i32*, i32** %memo, align 8
  %23 = call i32 @fib(i32 20, i32* %memo1)
  %24 = srem i32 %23, 256
  ret i32 %24
}
```

## 028 — crazy: upper-case a string in place

```llvm
@str = private global [11 x i8] c"hello, ura\00"
@str.1 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define i32 @length(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %n = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %s1 = load i8*, i8** %s, align 8
  %n2 = load i32, i32* %n, align 4
  %access = getelementptr inbounds i8, i8* %s1, i32 %n2
  %access3 = load i8, i8* %access, align 1
  %1 = icmp ne i8 %access3, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %n4 = load i32, i32* %n, align 4
  %2 = add i32 %n4, 1
  store i32 %2, i32* %n, align 4
  br label %loop

end:                                              ; preds = %loop
  %n5 = load i32, i32* %n, align 4
  ret i32 %n5
}

define void @upper(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %i = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %s1 = load i8*, i8** %s, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %s1, i32 %i2
  %access3 = load i8, i8* %access, align 1
  %1 = icmp ne i8 %access3, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %s5 = load i8*, i8** %s, align 8
  %i6 = load i32, i32* %i, align 4
  %access7 = getelementptr inbounds i8, i8* %s5, i32 %i6
  %access8 = load i8, i8* %access7, align 1
  %2 = icmp sge i8 %access8, 97
  %s9 = load i8*, i8** %s, align 8
  %i10 = load i32, i32* %i, align 4
  %access11 = getelementptr inbounds i8, i8* %s9, i32 %i10
  %access12 = load i8, i8* %access11, align 1
  %3 = icmp sle i8 %access12, 122
  %4 = and i1 %2, %3
  br i1 %4, label %then13, label %end4

then13:                                           ; preds = %then
  %s14 = load i8*, i8** %s, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %s14, i32 %i15
  %access17 = load i8, i8* %access16, align 1
  %5 = sub i8 %access17, 32
  store i8 %5, i8* %access16, align 1
  br label %end4

end4:                                             ; preds = %then13, %then
  %i18 = load i32, i32* %i, align 4
  %6 = add i32 %i18, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @main() {
entry:
  %s = alloca i8*, align 8
  store i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str, i32 0, i32 0), i8** %s, align 8
  %s1 = load i8*, i8** %s, align 8
  call void @upper(i8* %s1)
  %s2 = load i8*, i8** %s, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8* %s2)
  %s3 = load i8*, i8** %s, align 8
  %1 = call i32 @length(i8* %s3)
  ret i32 %1
}
```

## 029 — crazy: not and ! on bools, in a loop

```llvm
define i32 @main() {
entry:
  %a = alloca i1, align 1
  %b = alloca i1, align 1
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  store i1 true, i1* %a, align 1
  %a1 = load i1, i1* %a, align 1
  %0 = xor i1 %a1, true
  store i1 %0, i1* %b, align 1
  store i32 0, i32* %n, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i2 = load i32, i32* %i, align 4
  %1 = icmp slt i32 %i2, 5
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load i1, i1* %a, align 1
  %2 = xor i1 %a3, true
  store i1 %2, i1* %a, align 1
  %a5 = load i1, i1* %a, align 1
  br i1 %a5, label %then6, label %end4

then6:                                            ; preds = %then
  %n7 = load i32, i32* %n, align 4
  %3 = add i32 %n7, 1
  store i32 %3, i32* %n, align 4
  br label %end4

end4:                                             ; preds = %then6, %then
  %i8 = load i32, i32* %i, align 4
  %4 = add i32 %i8, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %b10 = load i1, i1* %b, align 1
  %5 = xor i1 %b10, true
  %n11 = load i32, i32* %n, align 4
  %6 = icmp eq i32 %n11, 3
  %7 = xor i1 %6, true
  %8 = and i1 %5, %7
  br i1 %8, label %then12, label %end9

then12:                                           ; preds = %end
  %n13 = load i32, i32* %n, align 4
  %9 = add i32 %n13, 10
  store i32 %9, i32* %n, align 4
  br label %end9

end9:                                             ; preds = %then12, %end
  %n14 = load i32, i32* %n, align 4
  ret i32 %n14
}
```

## 030 — crazy: count trues with as, then a cast that wraps

```llvm
define i32 @main() {
entry:
  %flags = alloca i1*, align 8
  %0 = alloca [4 x i1], align 1
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %big = alloca i32, align 4
  %1 = getelementptr inbounds [4 x i1], [4 x i1]* %0, i32 0, i32 0
  store i1 true, i1* %1, align 1
  %2 = getelementptr inbounds [4 x i1], [4 x i1]* %0, i32 0, i32 1
  store i1 false, i1* %2, align 1
  %3 = getelementptr inbounds [4 x i1], [4 x i1]* %0, i32 0, i32 2
  store i1 true, i1* %3, align 1
  %4 = getelementptr inbounds [4 x i1], [4 x i1]* %0, i32 0, i32 3
  store i1 true, i1* %4, align 1
  %5 = getelementptr inbounds [4 x i1], [4 x i1]* %0, i32 0, i32 0
  store i1* %5, i1** %flags, align 8
  store i32 0, i32* %n, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %6 = icmp slt i32 %i1, 4
  br i1 %6, label %then, label %end

then:                                             ; preds = %loop
  %flags2 = load i1*, i1** %flags, align 8
  %i3 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i1, i1* %flags2, i32 %i3
  %access4 = load i1, i1* %access, align 1
  %7 = zext i1 %access4 to i32
  %n5 = load i32, i32* %n, align 4
  %8 = add i32 %n5, %7
  store i32 %8, i32* %n, align 4
  %i6 = load i32, i32* %i, align 4
  %9 = add i32 %i6, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  store i32 1000, i32* %big, align 4
  %n7 = load i32, i32* %n, align 4
  %10 = mul i32 %n7, 10
  %big8 = load i32, i32* %big, align 4
  %11 = trunc i32 %big8 to i8
  %12 = sext i8 %11 to i32
  %13 = add i32 %10, %12
  ret i32 %13
}
```

## 031 — crazy: caesar cipher: char arithmetic with as

```llvm
@str = private global [13 x i8] c"hello, world\00"
@str.1 = private global [6 x i8] c"%s | \00"
@str.2 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define i8 @shift(i8 %0, i32 %1) {
entry:
  %c = alloca i8, align 1
  %k = alloca i32, align 4
  %n = alloca i32, align 4
  store i8 %0, i8* %c, align 1
  store i32 %1, i32* %k, align 4
  %c1 = load i8, i8* %c, align 1
  %2 = icmp slt i8 %c1, 97
  %c2 = load i8, i8* %c, align 1
  %3 = icmp sgt i8 %c2, 122
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %c3 = load i8, i8* %c, align 1
  ret i8 %c3

end:                                              ; preds = %entry
  %c4 = load i8, i8* %c, align 1
  %5 = sext i8 %c4 to i32
  %6 = sub i32 %5, 97
  store i32 %6, i32* %n, align 4
  %n5 = load i32, i32* %n, align 4
  %k6 = load i32, i32* %k, align 4
  %7 = add i32 %n5, %k6
  %8 = srem i32 %7, 26
  store i32 %8, i32* %n, align 4
  %n7 = load i32, i32* %n, align 4
  %9 = add i32 %n7, 97
  %10 = trunc i32 %9 to i8
  ret i8 %10
}

define void @encode(i8* %0, i32 %1) {
entry:
  %s = alloca i8*, align 8
  %k = alloca i32, align 4
  %i = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 %1, i32* %k, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %s1 = load i8*, i8** %s, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %s1, i32 %i2
  %access3 = load i8, i8* %access, align 1
  %2 = icmp ne i8 %access3, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %s4 = load i8*, i8** %s, align 8
  %i5 = load i32, i32* %i, align 4
  %access6 = getelementptr inbounds i8, i8* %s4, i32 %i5
  %s7 = load i8*, i8** %s, align 8
  %i8 = load i32, i32* %i, align 4
  %access9 = getelementptr inbounds i8, i8* %s7, i32 %i8
  %access10 = load i8, i8* %access9, align 1
  %k11 = load i32, i32* %k, align 4
  %3 = call i8 @shift(i8 %access10, i32 %k11)
  store i8 %3, i8* %access6, align 1
  %i12 = load i32, i32* %i, align 4
  %4 = add i32 %i12, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @main() {
entry:
  %s = alloca i8*, align 8
  store i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i8** %s, align 8
  %s1 = load i8*, i8** %s, align 8
  call void @encode(i8* %s1, i32 3)
  %s2 = load i8*, i8** %s, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8* %s2)
  %s3 = load i8*, i8** %s, align 8
  call void @encode(i8* %s3, i32 23)
  %s4 = load i8*, i8** %s, align 8
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0), i8* %s4)
  %s5 = load i8*, i8** %s, align 8
  %access = getelementptr inbounds i8, i8* %s5, i32 0
  %access6 = load i8, i8* %access, align 1
  %2 = sext i8 %access6 to i32
  ret i32 %2
}
```

## 032 — crazy: print the alphabet with a char counter

```llvm
@str = private global [3 x i8] c"%c\00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 97, i8* %c, align 1
  br label %loop

loop:                                             ; preds = %then, %entry
  %c1 = load i8, i8* %c, align 1
  %0 = icmp sle i8 %c1, 101
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %c2 = load i8, i8* %c, align 1
  %1 = sext i8 %c2 to i32
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i32 %1)
  %c3 = load i8, i8* %c, align 1
  %3 = sext i8 %c3 to i32
  %4 = add i32 %3, 1
  %5 = trunc i32 %4 to i8
  store i8 %5, i8* %c, align 1
  br label %loop

end:                                              ; preds = %loop
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %c4 = load i8, i8* %c, align 1
  %7 = sext i8 %c4 to i32
  ret i32 %7
}
```

## 034 — crazy: transpose a 3x3 matrix stored flat

```llvm
define i32 @get(i32* %0, i32 %1, i32 %2, i32 %3) {
entry:
  %m = alloca i32*, align 8
  %w = alloca i32, align 4
  %r = alloca i32, align 4
  %c = alloca i32, align 4
  store i32* %0, i32** %m, align 8
  store i32 %1, i32* %w, align 4
  store i32 %2, i32* %r, align 4
  store i32 %3, i32* %c, align 4
  %m1 = load i32*, i32** %m, align 8
  %r2 = load i32, i32* %r, align 4
  %w3 = load i32, i32* %w, align 4
  %4 = mul i32 %r2, %w3
  %c4 = load i32, i32* %c, align 4
  %5 = add i32 %4, %c4
  %access = getelementptr inbounds i32, i32* %m1, i32 %5
  %access5 = load i32, i32* %access, align 4
  ret i32 %access5
}

define i32 @main() {
entry:
  %m = alloca i32*, align 8
  %0 = alloca [9 x i32], align 4
  %t = alloca i32*, align 8
  %1 = alloca [9 x i32], align 4
  %r = alloca i32, align 4
  %c = alloca i32, align 4
  %trace = alloca i32, align 4
  %i = alloca i32, align 4
  %2 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %2, align 4
  %3 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %3, align 4
  %4 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %4, align 4
  %5 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 3
  store i32 4, i32* %5, align 4
  %6 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 4
  store i32 5, i32* %6, align 4
  %7 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 5
  store i32 6, i32* %7, align 4
  %8 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 6
  store i32 7, i32* %8, align 4
  %9 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 7
  store i32 8, i32* %9, align 4
  %10 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 8
  store i32 9, i32* %10, align 4
  %11 = getelementptr inbounds [9 x i32], [9 x i32]* %0, i32 0, i32 0
  store i32* %11, i32** %m, align 8
  %12 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 0
  store i32 0, i32* %12, align 4
  %13 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 1
  store i32 0, i32* %13, align 4
  %14 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 2
  store i32 0, i32* %14, align 4
  %15 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 3
  store i32 0, i32* %15, align 4
  %16 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 4
  store i32 0, i32* %16, align 4
  %17 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 5
  store i32 0, i32* %17, align 4
  %18 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 6
  store i32 0, i32* %18, align 4
  %19 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 7
  store i32 0, i32* %19, align 4
  %20 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 8
  store i32 0, i32* %20, align 4
  %21 = getelementptr inbounds [9 x i32], [9 x i32]* %1, i32 0, i32 0
  store i32* %21, i32** %t, align 8
  store i32 0, i32* %r, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %r1 = load i32, i32* %r, align 4
  %22 = icmp slt i32 %r1, 3
  br i1 %22, label %then, label %end

then:                                             ; preds = %loop
  store i32 0, i32* %c, align 4
  br label %loop2

loop2:                                            ; preds = %then5, %then
  %c4 = load i32, i32* %c, align 4
  %23 = icmp slt i32 %c4, 3
  br i1 %23, label %then5, label %end3

then5:                                            ; preds = %loop2
  %t6 = load i32*, i32** %t, align 8
  %c7 = load i32, i32* %c, align 4
  %24 = mul i32 %c7, 3
  %r8 = load i32, i32* %r, align 4
  %25 = add i32 %24, %r8
  %access = getelementptr inbounds i32, i32* %t6, i32 %25
  %m9 = load i32*, i32** %m, align 8
  %r10 = load i32, i32* %r, align 4
  %c11 = load i32, i32* %c, align 4
  %26 = call i32 @get(i32* %m9, i32 3, i32 %r10, i32 %c11)
  store i32 %26, i32* %access, align 4
  %c12 = load i32, i32* %c, align 4
  %27 = add i32 %c12, 1
  store i32 %27, i32* %c, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %r13 = load i32, i32* %r, align 4
  %28 = add i32 %r13, 1
  store i32 %28, i32* %r, align 4
  br label %loop

end:                                              ; preds = %loop
  store i32 0, i32* %trace, align 4
  store i32 0, i32* %i, align 4
  br label %loop14

loop14:                                           ; preds = %then17, %end
  %i16 = load i32, i32* %i, align 4
  %29 = icmp slt i32 %i16, 3
  br i1 %29, label %then17, label %end15

then17:                                           ; preds = %loop14
  %t18 = load i32*, i32** %t, align 8
  %i19 = load i32, i32* %i, align 4
  %30 = mul i32 %i19, 3
  %i20 = load i32, i32* %i, align 4
  %31 = add i32 %30, %i20
  %access21 = getelementptr inbounds i32, i32* %t18, i32 %31
  %access22 = load i32, i32* %access21, align 4
  %trace23 = load i32, i32* %trace, align 4
  %32 = add i32 %trace23, %access22
  store i32 %32, i32* %trace, align 4
  %i24 = load i32, i32* %i, align 4
  %33 = add i32 %i24, 1
  store i32 %33, i32* %i, align 4
  br label %loop14

end15:                                            ; preds = %loop14
  %trace25 = load i32, i32* %trace, align 4
  %34 = mul i32 %trace25, 10
  %t26 = load i32*, i32** %t, align 8
  %access27 = getelementptr inbounds i32, i32* %t26, i32 1
  %access28 = load i32, i32* %access27, align 4
  %35 = add i32 %34, %access28
  ret i32 %35
}
```

## 035 — crazy: a ref to an array element

```llvm
define void @inc(i32* %0) {
entry:
  %p = alloca i32*, align 8
  store i32* %0, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32, i32* %p1, align 4
  %1 = add i32 %p2, 1
  store i32 %1, i32* %p1, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %p = alloca i32*, align 8
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 10, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 20, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 30, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 1
  call void @inc(i32* %access)
  %a2 = load i32*, i32** %a, align 8
  %access3 = getelementptr inbounds i32, i32* %a2, i32 1
  call void @inc(i32* %access3)
  %a4 = load i32*, i32** %a, align 8
  %access5 = getelementptr inbounds i32, i32* %a4, i32 2
  store i32* %access5, i32** %p, align 8
  %p6 = load i32*, i32** %p, align 8
  %p7 = load i32, i32* %p6, align 4
  %5 = mul i32 %p7, 2
  store i32 %5, i32* %p6, align 4
  %a8 = load i32*, i32** %a, align 8
  %access9 = getelementptr inbounds i32, i32* %a8, i32 0
  %access10 = load i32, i32* %access9, align 4
  %a11 = load i32*, i32** %a, align 8
  %access12 = getelementptr inbounds i32, i32* %a11, i32 1
  %access13 = load i32, i32* %access12, align 4
  %6 = add i32 %access10, %access13
  %a14 = load i32*, i32** %a, align 8
  %access15 = getelementptr inbounds i32, i32* %a14, i32 2
  %access16 = load i32, i32* %access15, align 4
  %7 = add i32 %6, %access16
  ret i32 %7
}
```

## 036 — crazy: an array literal made of calls

```llvm
define i32 @sq(i32 %0) {
entry:
  %x = alloca i32, align 4
  store i32 %0, i32* %x, align 4
  %x1 = load i32, i32* %x, align 4
  %x2 = load i32, i32* %x, align 4
  %1 = mul i32 %x1, %x2
  ret i32 %1
}

define i32 @main() {
entry:
  %k = alloca i32, align 4
  %a = alloca i32*, align 8
  %0 = alloca [5 x i32], align 4
  store i32 2, i32* %k, align 4
  %1 = call i32 @sq(i32 1)
  %k1 = load i32, i32* %k, align 4
  %2 = call i32 @sq(i32 %k1)
  %k2 = load i32, i32* %k, align 4
  %3 = add i32 %k2, 1
  %4 = call i32 @sq(i32 %3)
  %k3 = load i32, i32* %k, align 4
  %5 = mul i32 %k3, 10
  %k4 = load i32, i32* %k, align 4
  %6 = call i32 @sq(i32 %k4)
  %7 = call i32 @sq(i32 %6)
  %8 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32 %1, i32* %8, align 4
  %9 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 1
  store i32 %2, i32* %9, align 4
  %10 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 2
  store i32 %4, i32* %10, align 4
  %11 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 3
  store i32 %5, i32* %11, align 4
  %12 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 4
  store i32 %7, i32* %12, align 4
  %13 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32* %13, i32** %a, align 8
  %a5 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a5, i32 0
  %access6 = load i32, i32* %access, align 4
  %a7 = load i32*, i32** %a, align 8
  %access8 = getelementptr inbounds i32, i32* %a7, i32 1
  %access9 = load i32, i32* %access8, align 4
  %14 = add i32 %access6, %access9
  %a10 = load i32*, i32** %a, align 8
  %access11 = getelementptr inbounds i32, i32* %a10, i32 2
  %access12 = load i32, i32* %access11, align 4
  %15 = add i32 %14, %access12
  %a13 = load i32*, i32** %a, align 8
  %access14 = getelementptr inbounds i32, i32* %a13, i32 3
  %access15 = load i32, i32* %access14, align 4
  %16 = add i32 %15, %access15
  %a16 = load i32*, i32** %a, align 8
  %access17 = getelementptr inbounds i32, i32* %a16, i32 4
  %access18 = load i32, i32* %access17, align 4
  %17 = add i32 %16, %access18
  ret i32 %17
}
```

## 037 — crazy: elif chain on one line each, with not / and / or

```llvm
define i8 @grade(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp sge i32 %n1, 90
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  ret i8 65

elif:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = icmp sge i32 %n2, 80
  %n3 = load i32, i32* %n, align 4
  %3 = icmp eq i32 %n3, 85
  %4 = xor i1 %3, true
  %5 = and i1 %2, %4
  br i1 %5, label %then4, label %elif5

then4:                                            ; preds = %elif
  ret i8 66

elif5:                                            ; preds = %elif
  %n6 = load i32, i32* %n, align 4
  %6 = icmp eq i32 %n6, 85
  %n7 = load i32, i32* %n, align 4
  %7 = icmp sge i32 %n7, 70
  %8 = or i1 %6, %7
  br i1 %8, label %then8, label %else

then8:                                            ; preds = %elif5
  ret i8 67

else:                                             ; preds = %elif5
  ret i8 70

end:                                              ; No predecessors!
  ret i8 0
}

define i32 @main() {
entry:
  %r = alloca i32, align 4
  store i32 0, i32* %r, align 4
  %0 = call i8 @grade(i32 95)
  %1 = icmp eq i8 %0, 65
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %r1 = load i32, i32* %r, align 4
  %2 = add i32 %r1, 1
  store i32 %2, i32* %r, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %3 = call i8 @grade(i32 82)
  %4 = icmp eq i8 %3, 66
  br i1 %4, label %then3, label %end2

then3:                                            ; preds = %end
  %r4 = load i32, i32* %r, align 4
  %5 = add i32 %r4, 2
  store i32 %5, i32* %r, align 4
  br label %end2

end2:                                             ; preds = %then3, %end
  %6 = call i8 @grade(i32 85)
  %7 = icmp eq i8 %6, 67
  br i1 %7, label %then6, label %end5

then6:                                            ; preds = %end2
  %r7 = load i32, i32* %r, align 4
  %8 = add i32 %r7, 4
  store i32 %8, i32* %r, align 4
  br label %end5

end5:                                             ; preds = %then6, %end2
  %9 = call i8 @grade(i32 72)
  %10 = icmp eq i8 %9, 67
  br i1 %10, label %then9, label %end8

then9:                                            ; preds = %end5
  %r10 = load i32, i32* %r, align 4
  %11 = add i32 %r10, 8
  store i32 %11, i32* %r, align 4
  br label %end8

end8:                                             ; preds = %then9, %end5
  %12 = call i8 @grade(i32 50)
  %13 = icmp eq i8 %12, 70
  br i1 %13, label %then12, label %end11

then12:                                           ; preds = %end8
  %r13 = load i32, i32* %r, align 4
  %14 = add i32 %r13, 16
  store i32 %14, i32* %r, align 4
  br label %end11

end11:                                            ; preds = %then12, %end8
  %r14 = load i32, i32* %r, align 4
  ret i32 %r14
}
```

## 038 — crazy: reverse a string, palindromes, a while on one line

```llvm
@str = private global [8 x i8] c"racecar\00"
@str.1 = private global [9 x i8] c"ura lang\00"
@str.2 = private global [4 x i8] c"%s\0A\00"

define i32 @len(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %n = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %s1 = load i8*, i8** %s, align 8
  %n2 = load i32, i32* %n, align 4
  %access = getelementptr inbounds i8, i8* %s1, i32 %n2
  %access3 = load i8, i8* %access, align 1
  %1 = icmp ne i8 %access3, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %n4 = load i32, i32* %n, align 4
  %2 = add i32 %n4, 1
  store i32 %2, i32* %n, align 4
  br label %loop

end:                                              ; preds = %loop
  %n5 = load i32, i32* %n, align 4
  ret i32 %n5
}

define i1 @is_palindrome(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %i, align 4
  %s1 = load i8*, i8** %s, align 8
  %1 = call i32 @len(i8* %s1)
  %2 = sub i32 %1, 1
  store i32 %2, i32* %j, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i2 = load i32, i32* %i, align 4
  %j3 = load i32, i32* %j, align 4
  %3 = icmp slt i32 %i2, %j3
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %s5 = load i8*, i8** %s, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %s5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  %s8 = load i8*, i8** %s, align 8
  %j9 = load i32, i32* %j, align 4
  %access10 = getelementptr inbounds i8, i8* %s8, i32 %j9
  %access11 = load i8, i8* %access10, align 1
  %4 = icmp ne i8 %access7, %access11
  br i1 %4, label %then12, label %end4

then12:                                           ; preds = %then
  ret i1 false

end4:                                             ; preds = %then
  %i13 = load i32, i32* %i, align 4
  %5 = add i32 %i13, 1
  store i32 %5, i32* %i, align 4
  %j14 = load i32, i32* %j, align 4
  %6 = sub i32 %j14, 1
  store i32 %6, i32* %j, align 4
  br label %loop

end:                                              ; preds = %loop
  ret i1 true
}

define void @reverse(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %t = alloca i8, align 1
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %i, align 4
  %s1 = load i8*, i8** %s, align 8
  %1 = call i32 @len(i8* %s1)
  %2 = sub i32 %1, 1
  store i32 %2, i32* %j, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %j3 = load i32, i32* %j, align 4
  %3 = icmp slt i32 %i2, %j3
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %s4 = load i8*, i8** %s, align 8
  %i5 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %s4, i32 %i5
  %access6 = load i8, i8* %access, align 1
  store i8 %access6, i8* %t, align 1
  %s7 = load i8*, i8** %s, align 8
  %i8 = load i32, i32* %i, align 4
  %access9 = getelementptr inbounds i8, i8* %s7, i32 %i8
  %s10 = load i8*, i8** %s, align 8
  %j11 = load i32, i32* %j, align 4
  %access12 = getelementptr inbounds i8, i8* %s10, i32 %j11
  %access13 = load i8, i8* %access12, align 1
  store i8 %access13, i8* %access9, align 1
  %s14 = load i8*, i8** %s, align 8
  %j15 = load i32, i32* %j, align 4
  %access16 = getelementptr inbounds i8, i8* %s14, i32 %j15
  %t17 = load i8, i8* %t, align 1
  store i8 %t17, i8* %access16, align 1
  %i18 = load i32, i32* %i, align 4
  %4 = add i32 %i18, 1
  store i32 %4, i32* %i, align 4
  %j19 = load i32, i32* %j, align 4
  %5 = sub i32 %j19, 1
  store i32 %5, i32* %j, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i8*, align 8
  %b = alloca i8*, align 8
  %r = alloca i32, align 4
  store i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0), i8** %a, align 8
  store i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i8** %b, align 8
  %b1 = load i8*, i8** %b, align 8
  call void @reverse(i8* %b1)
  %b2 = load i8*, i8** %b, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0), i8* %b2)
  store i32 0, i32* %r, align 4
  %a3 = load i8*, i8** %a, align 8
  %1 = call i1 @is_palindrome(i8* %a3)
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %r4 = load i32, i32* %r, align 4
  %2 = add i32 %r4, 1
  store i32 %2, i32* %r, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %b6 = load i8*, i8** %b, align 8
  %3 = call i1 @is_palindrome(i8* %b6)
  %4 = xor i1 %3, true
  br i1 %4, label %then7, label %end5

then7:                                            ; preds = %end
  %r8 = load i32, i32* %r, align 4
  %5 = add i32 %r8, 2
  store i32 %5, i32* %r, align 4
  br label %end5

end5:                                             ; preds = %then7, %end
  %r9 = load i32, i32* %r, align 4
  %b10 = load i8*, i8** %b, align 8
  %6 = call i32 @len(i8* %b10)
  %7 = mul i32 %6, 10
  %8 = add i32 %r9, %7
  ret i32 %8
}
```

## 039 — crazy: sieve of eratosthenes on a bool array

```llvm
define i32 @main() {
entry:
  %composite = alloca i1*, align 8
  %0 = alloca [20 x i1], align 1
  %sum = alloca i32, align 4
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %1 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 0
  store i1 false, i1* %1, align 1
  %2 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 1
  store i1 false, i1* %2, align 1
  %3 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 2
  store i1 false, i1* %3, align 1
  %4 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 3
  store i1 false, i1* %4, align 1
  %5 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 4
  store i1 false, i1* %5, align 1
  %6 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 5
  store i1 false, i1* %6, align 1
  %7 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 6
  store i1 false, i1* %7, align 1
  %8 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 7
  store i1 false, i1* %8, align 1
  %9 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 8
  store i1 false, i1* %9, align 1
  %10 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 9
  store i1 false, i1* %10, align 1
  %11 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 10
  store i1 false, i1* %11, align 1
  %12 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 11
  store i1 false, i1* %12, align 1
  %13 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 12
  store i1 false, i1* %13, align 1
  %14 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 13
  store i1 false, i1* %14, align 1
  %15 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 14
  store i1 false, i1* %15, align 1
  %16 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 15
  store i1 false, i1* %16, align 1
  %17 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 16
  store i1 false, i1* %17, align 1
  %18 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 17
  store i1 false, i1* %18, align 1
  %19 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 18
  store i1 false, i1* %19, align 1
  %20 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 19
  store i1 false, i1* %20, align 1
  %21 = getelementptr inbounds [20 x i1], [20 x i1]* %0, i32 0, i32 0
  store i1* %21, i1** %composite, align 8
  store i32 0, i32* %sum, align 4
  store i32 2, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %i1 = load i32, i32* %i, align 4
  %22 = icmp slt i32 %i1, 20
  br i1 %22, label %then, label %end

then:                                             ; preds = %loop
  %composite3 = load i1*, i1** %composite, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i1, i1* %composite3, i32 %i4
  %access5 = load i1, i1* %access, align 1
  %23 = xor i1 %access5, true
  br i1 %23, label %then6, label %end2

then6:                                            ; preds = %then
  %i7 = load i32, i32* %i, align 4
  %sum8 = load i32, i32* %sum, align 4
  %24 = add i32 %sum8, %i7
  store i32 %24, i32* %sum, align 4
  %i9 = load i32, i32* %i, align 4
  %i10 = load i32, i32* %i, align 4
  %25 = mul i32 %i9, %i10
  store i32 %25, i32* %j, align 4
  br label %loop11

loop11:                                           ; preds = %then14, %then6
  %j13 = load i32, i32* %j, align 4
  %26 = icmp slt i32 %j13, 20
  br i1 %26, label %then14, label %end12

then14:                                           ; preds = %loop11
  %composite15 = load i1*, i1** %composite, align 8
  %j16 = load i32, i32* %j, align 4
  %access17 = getelementptr inbounds i1, i1* %composite15, i32 %j16
  store i1 true, i1* %access17, align 1
  %i18 = load i32, i32* %i, align 4
  %j19 = load i32, i32* %j, align 4
  %27 = add i32 %j19, %i18
  store i32 %27, i32* %j, align 4
  br label %loop11

end12:                                            ; preds = %loop11
  br label %end2

end2:                                             ; preds = %end12, %then
  %i20 = load i32, i32* %i, align 4
  %28 = add i32 %i20, 1
  store i32 %28, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %sum21 = load i32, i32* %sum, align 4
  ret i32 %sum21
}
```

## 040 — crazy: atoi: parse numbers from strings

```llvm
@str = private global [4 x i8] c"123\00"
@str.1 = private global [4 x i8] c"-45\00"
@str.2 = private global [3 x i8] c"7x\00"

define i32 @atoi(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %neg = alloca i1, align 1
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %n, align 4
  store i32 0, i32* %i, align 4
  store i1 false, i1* %neg, align 1
  %s1 = load i8*, i8** %s, align 8
  %access = getelementptr inbounds i8, i8* %s1, i32 0
  %access2 = load i8, i8* %access, align 1
  %1 = icmp eq i8 %access2, 45
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store i1 true, i1* %neg, align 1
  store i32 1, i32* %i, align 4
  br label %end

end:                                              ; preds = %then, %entry
  br label %loop

loop:                                             ; preds = %then12, %end
  %s4 = load i8*, i8** %s, align 8
  %i5 = load i32, i32* %i, align 4
  %access6 = getelementptr inbounds i8, i8* %s4, i32 %i5
  %access7 = load i8, i8* %access6, align 1
  %2 = icmp sge i8 %access7, 48
  %s8 = load i8*, i8** %s, align 8
  %i9 = load i32, i32* %i, align 4
  %access10 = getelementptr inbounds i8, i8* %s8, i32 %i9
  %access11 = load i8, i8* %access10, align 1
  %3 = icmp sle i8 %access11, 57
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end3

then12:                                           ; preds = %loop
  %n13 = load i32, i32* %n, align 4
  %5 = mul i32 %n13, 10
  %s14 = load i8*, i8** %s, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %s14, i32 %i15
  %access17 = load i8, i8* %access16, align 1
  %6 = sext i8 %access17 to i32
  %7 = add i32 %5, %6
  %8 = sub i32 %7, 48
  store i32 %8, i32* %n, align 4
  %i18 = load i32, i32* %i, align 4
  %9 = add i32 %i18, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end3:                                             ; preds = %loop
  %neg20 = load i1, i1* %neg, align 1
  br i1 %neg20, label %then21, label %end19

then21:                                           ; preds = %end3
  %n22 = load i32, i32* %n, align 4
  %10 = sub i32 0, %n22
  ret i32 %10

end19:                                            ; preds = %end3
  %n23 = load i32, i32* %n, align 4
  ret i32 %n23
}

define i32 @main() {
entry:
  %0 = call i32 @atoi(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0))
  %1 = call i32 @atoi(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0))
  %2 = add i32 %0, %1
  %3 = call i32 @atoi(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %2, %3
  ret i32 %4
}
```

## 041 — crazy: itoa: write a number's digits into a buffer

```llvm
@str = private global [11 x i8] c"0000000000\00"
@str.1 = private global [13 x i8] c"............\00"
@str.2 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define void @itoa(i32 %0, i8* %1) {
entry:
  %n = alloca i32, align 4
  %out = alloca i8*, align 8
  %digits = alloca i8*, align 8
  %k = alloca i32, align 4
  %i = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  store i8* %1, i8** %out, align 8
  store i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str, i32 0, i32 0), i8** %digits, align 8
  store i32 0, i32* %k, align 4
  %n1 = load i32, i32* %n, align 4
  %2 = icmp eq i32 %n1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %out2 = load i8*, i8** %out, align 8
  %access = getelementptr inbounds i8, i8* %out2, i32 0
  store i8 48, i8* %access, align 1
  %out3 = load i8*, i8** %out, align 8
  %access4 = getelementptr inbounds i8, i8* %out3, i32 1
  store i8 0, i8* %access4, align 1
  ret void

end:                                              ; preds = %entry
  br label %loop

loop:                                             ; preds = %then7, %end
  %n6 = load i32, i32* %n, align 4
  %3 = icmp sgt i32 %n6, 0
  br i1 %3, label %then7, label %end5

then7:                                            ; preds = %loop
  %digits8 = load i8*, i8** %digits, align 8
  %k9 = load i32, i32* %k, align 4
  %access10 = getelementptr inbounds i8, i8* %digits8, i32 %k9
  %n11 = load i32, i32* %n, align 4
  %4 = srem i32 %n11, 10
  %5 = add i32 %4, 48
  %6 = trunc i32 %5 to i8
  store i8 %6, i8* %access10, align 1
  %n12 = load i32, i32* %n, align 4
  %7 = sdiv i32 %n12, 10
  store i32 %7, i32* %n, align 4
  %k13 = load i32, i32* %k, align 4
  %8 = add i32 %k13, 1
  store i32 %8, i32* %k, align 4
  br label %loop

end5:                                             ; preds = %loop
  store i32 0, i32* %i, align 4
  br label %loop14

loop14:                                           ; preds = %then18, %end5
  %i16 = load i32, i32* %i, align 4
  %k17 = load i32, i32* %k, align 4
  %9 = icmp slt i32 %i16, %k17
  br i1 %9, label %then18, label %end15

then18:                                           ; preds = %loop14
  %out19 = load i8*, i8** %out, align 8
  %i20 = load i32, i32* %i, align 4
  %access21 = getelementptr inbounds i8, i8* %out19, i32 %i20
  %digits22 = load i8*, i8** %digits, align 8
  %k23 = load i32, i32* %k, align 4
  %10 = sub i32 %k23, 1
  %i24 = load i32, i32* %i, align 4
  %11 = sub i32 %10, %i24
  %access25 = getelementptr inbounds i8, i8* %digits22, i32 %11
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access21, align 1
  %i27 = load i32, i32* %i, align 4
  %12 = add i32 %i27, 1
  store i32 %12, i32* %i, align 4
  br label %loop14

end15:                                            ; preds = %loop14
  %out28 = load i8*, i8** %out, align 8
  %k29 = load i32, i32* %k, align 4
  %access30 = getelementptr inbounds i8, i8* %out28, i32 %k29
  store i8 0, i8* %access30, align 1
  ret void
}

define i32 @main() {
entry:
  %buf = alloca i8*, align 8
  store i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.1, i32 0, i32 0), i8** %buf, align 8
  %buf1 = load i8*, i8** %buf, align 8
  call void @itoa(i32 9071, i8* %buf1)
  %buf2 = load i8*, i8** %buf, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0), i8* %buf2)
  %buf3 = load i8*, i8** %buf, align 8
  %access = getelementptr inbounds i8, i8* %buf3, i32 0
  %access4 = load i8, i8* %access, align 1
  %1 = sext i8 %access4 to i32
  ret i32 %1
}
```

## 042 — crazy: print a number in hex with as

```llvm
@buf = global i8* null
@str = private global [10 x i8] c".........\00"
@str.1 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define i8 @hex_digit(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp slt i32 %n1, 10
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = add i32 48, %n2
  %3 = trunc i32 %2 to i8
  ret i8 %3

end:                                              ; preds = %entry
  %n3 = load i32, i32* %n, align 4
  %4 = add i32 97, %n3
  %5 = sub i32 %4, 10
  %6 = trunc i32 %5 to i8
  ret i8 %6
}

define void @to_hex(i32 %0, i8* %1) {
entry:
  %n = alloca i32, align 4
  %out = alloca i8*, align 8
  %i = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  store i8* %1, i8** %out, align 8
  store i32 7, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %2 = icmp sge i32 %i1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %out2 = load i8*, i8** %out, align 8
  %i3 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %out2, i32 %i3
  %n4 = load i32, i32* %n, align 4
  %3 = srem i32 %n4, 16
  %4 = call i8 @hex_digit(i32 %3)
  store i8 %4, i8* %access, align 1
  %n5 = load i32, i32* %n, align 4
  %5 = sdiv i32 %n5, 16
  store i32 %5, i32* %n, align 4
  %i6 = load i32, i32* %i, align 4
  %6 = sub i32 %i6, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %out7 = load i8*, i8** %out, align 8
  %access8 = getelementptr inbounds i8, i8* %out7, i32 8
  store i8 0, i8* %access8, align 1
  ret void
}

define i32 @main() {
entry:
  store i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i8** @buf, align 8
  %buf = load i8*, i8** @buf, align 8
  call void @to_hex(i32 48879, i8* %buf)
  %buf1 = load i8*, i8** @buf, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8* %buf1)
  %buf2 = load i8*, i8** @buf, align 8
  %access = getelementptr inbounds i8, i8* %buf2, i32 4
  %access3 = load i8, i8* %access, align 1
  %1 = sext i8 %access3 to i32
  ret i32 %1
}
```

## 043 — crazy: a string builder on a global buffer

```llvm
@out = global i8* null
@len = global i32 0
@str = private global [33 x i8] c"                                \00"
@str.1 = private global [3 x i8] c"x=\00"
@str.2 = private global [5 x i8] c", y=\00"
@str.3 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

define void @put(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %out = load i8*, i8** @out, align 8
  %len = load i32, i32* @len, align 4
  %access = getelementptr inbounds i8, i8* %out, i32 %len
  %c1 = load i8, i8* %c, align 1
  store i8 %c1, i8* %access, align 1
  %len2 = load i32, i32* @len, align 4
  %1 = add i32 %len2, 1
  store i32 %1, i32* @len, align 4
  ret void
}

define void @put_num(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp sge i32 %n1, 10
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = sdiv i32 %n2, 10
  call void @put_num(i32 %2)
  br label %end

end:                                              ; preds = %then, %entry
  %n3 = load i32, i32* %n, align 4
  %3 = srem i32 %n3, 10
  %4 = add i32 48, %3
  %5 = trunc i32 %4 to i8
  call void @put(i8 %5)
  ret void
}

define void @put_str(i8* %0) {
entry:
  %s = alloca i8*, align 8
  %i = alloca i32, align 4
  store i8* %0, i8** %s, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %s1 = load i8*, i8** %s, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %s1, i32 %i2
  %access3 = load i8, i8* %access, align 1
  %1 = icmp ne i8 %access3, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %s4 = load i8*, i8** %s, align 8
  %i5 = load i32, i32* %i, align 4
  %access6 = getelementptr inbounds i8, i8* %s4, i32 %i5
  %access7 = load i8, i8* %access6, align 1
  call void @put(i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %2 = add i32 %i8, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @main() {
entry:
  store i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str, i32 0, i32 0), i8** @out, align 8
  store i32 0, i32* @len, align 4
  call void @put_str(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0))
  call void @put_num(i32 1234)
  call void @put_str(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0))
  call void @put_num(i32 7)
  call void @put(i8 0)
  %out = load i8*, i8** @out, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0), i8* %out)
  %len = load i32, i32* @len, align 4
  ret i32 %len
}
```

## 044 — parser error: unclosed [ in an array literal

```llvm
```

## 045 — refs: address of a literal

```llvm
```

## 046 — refs: address of an expression

```llvm
```

## 047 — refs: ref to a different type

```llvm
```

## 048 — calls: missing & on a ref argument

```llvm
```

## 049 — arrays: unclosed type

```llvm
```

## 050 — arrays: index a non-array

```llvm
```

## 051 — arrays: index with a string

```llvm
```

## 052 — arrays: mixed element types

```llvm
```

## 053 — arrays: array into a scalar

```llvm
```

## 054 — arrays: unclosed literal

```llvm
```

## 055 — array: string as i8[] is writable

```llvm
@str = private global [4 x i8] c"abc\00"

define i32 @main() {
entry:
  %s = alloca i8*, align 8
  %c = alloca i8, align 1
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i8** %s, align 8
  %s1 = load i8*, i8** %s, align 8
  %access = getelementptr inbounds i8, i8* %s1, i32 0
  store i8 120, i8* %access, align 1
  %s2 = load i8*, i8** %s, align 8
  %access3 = getelementptr inbounds i8, i8* %s2, i32 1
  %access4 = load i8, i8* %access3, align 1
  store i8 %access4, i8* %c, align 1
  %c5 = load i8, i8* %c, align 1
  %0 = icmp eq i8 %c5, 98
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 056 — array: array passed to a function

```llvm
define i32 @sum(i32* %0) {
entry:
  %a = alloca i32*, align 8
  %total = alloca i32, align 4
  %i = alloca i32, align 4
  store i32* %0, i32** %a, align 8
  store i32 0, i32* %total, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %1 = icmp slt i32 %i1, 3
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %a2 = load i32*, i32** %a, align 8
  %i3 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %a2, i32 %i3
  %access4 = load i32, i32* %access, align 4
  %total5 = load i32, i32* %total, align 4
  %2 = add i32 %total5, %access4
  store i32 %2, i32* %total, align 4
  %i6 = load i32, i32* %i, align 4
  %3 = add i32 %i6, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %total7 = load i32, i32* %total, align 4
  ret i32 %total7
}

define i32 @main() {
entry:
  %values = alloca i32*, align 8
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %values, align 8
  %values1 = load i32*, i32** %values, align 8
  %5 = call i32 @sum(i32* %values1)
  ret i32 %5
}
```

## 057 — ref: write through a ref

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  store i32 12, i32* %p1, align 4
  %a2 = load i32, i32* %a, align 4
  ret i32 %a2
}
```

## 058 — ref: ref as parameter

```llvm
define void @foo(i32* %0) {
entry:
  %a = alloca i32*, align 8
  store i32* %0, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  store i32 2, i32* %a1, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  call void @foo(i32* %a)
  %a1 = load i32, i32* %a, align 4
  ret i32 %a1
}
```

## 059 — ref: read through a ref

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  %b = alloca i32, align 4
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32, i32* %p1, align 4
  store i32 %p2, i32* %b, align 4
  %b3 = load i32, i32* %b, align 4
  ret i32 %b3
}
```

## 060 — ref: math through a ref

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %p = alloca i32*, align 8
  store i32 10, i32* %a, align 4
  store i32* %a, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  %p2 = load i32*, i32** %p, align 8
  %p3 = load i32, i32* %p2, align 4
  %0 = add i32 %p3, 5
  store i32 %0, i32* %p1, align 4
  %a4 = load i32, i32* %a, align 4
  ret i32 %a4
}
```

## 061 — ref: copy the pointed value between refs

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %p1 = alloca i32*, align 8
  %p2 = alloca i32*, align 8
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  store i32* %a, i32** %p1, align 8
  store i32* %b, i32** %p2, align 8
  %p11 = load i32*, i32** %p1, align 8
  %p22 = load i32*, i32** %p2, align 8
  %p23 = load i32, i32* %p22, align 4
  store i32 %p23, i32* %p11, align 4
  %a4 = load i32, i32* %a, align 4
  ret i32 %a4
}
```

## 062 — ref: rebind a ref

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %p1 = alloca i32*, align 8
  %p2 = alloca i32*, align 8
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  store i32* %a, i32** %p1, align 8
  store i32* %b, i32** %p2, align 8
  %p21 = load i32*, i32** %p2, align 8
  store i32* %p21, i32** %p1, align 8
  %p12 = load i32*, i32** %p1, align 8
  store i32 9, i32* %p12, align 4
  %b3 = load i32, i32* %b, align 4
  ret i32 %b3
}
```

## 063 — function: fn returns ref

```llvm
define i32* @same(i32* %0) {
entry:
  %p = alloca i32*, align 8
  store i32* %0, i32** %p, align 8
  %p1 = load i32*, i32** %p, align 8
  ret i32* %p1
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %q = alloca i32*, align 8
  store i32 6, i32* %a, align 4
  %0 = call i32* @same(i32* %a)
  %1 = load i32, i32* %0, align 4
  store i32* %0, i32** %q, align 8
  %q1 = load i32*, i32** %q, align 8
  %q2 = load i32, i32* %q1, align 4
  ret i32 %q2
}
```

## 064 — function: swap

```llvm
define void @swap(i32* %0, i32* %1) {
entry:
  %x = alloca i32*, align 8
  %y = alloca i32*, align 8
  %t = alloca i32, align 4
  store i32* %0, i32** %x, align 8
  store i32* %1, i32** %y, align 8
  %x1 = load i32*, i32** %x, align 8
  %x2 = load i32, i32* %x1, align 4
  store i32 %x2, i32* %t, align 4
  %x3 = load i32*, i32** %x, align 8
  %y4 = load i32*, i32** %y, align 8
  %y5 = load i32, i32* %y4, align 4
  store i32 %y5, i32* %x3, align 4
  %y6 = load i32*, i32** %y, align 8
  %t7 = load i32, i32* %t, align 4
  store i32 %t7, i32* %y6, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store i32 1, i32* %a, align 4
  store i32 2, i32* %b, align 4
  call void @swap(i32* %a, i32* %b)
  %a1 = load i32, i32* %a, align 4
  %0 = mul i32 %a1, 10
  %b2 = load i32, i32* %b, align 4
  %1 = add i32 %0, %b2
  ret i32 %1
}
```

## 065 — function: overloaded function

```llvm
@str = private global [8 x i8] c"int %d\0A\00"
@str.2 = private global [8 x i8] c"str %s\0A\00"
@str.3 = private global [3 x i8] c"hi\00"

declare void @printf(i8*, ...)

define void @show(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  call void (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0), i32 %n1)
  ret void
}

define void @show.1(i8* %0) {
entry:
  %s = alloca i8*, align 8
  store i8* %0, i8** %s, align 8
  %s1 = load i8*, i8** %s, align 8
  call void (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i8* %s1)
  ret void
}

define i32 @main() {
entry:
  call void @show(i32 42)
  call void @show.1(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  ret i32 0
}
```

## 066 — array: array literal with mixed element types

```llvm
```

## 067 — array: missing closing bracket on index

```llvm
```

## 068 — function: ref parameter mutates the caller (counter)

```llvm
define i32 @tick(i32* %0) {
entry:
  %n = alloca i32*, align 8
  store i32* %0, i32** %n, align 8
  %n1 = load i32*, i32** %n, align 8
  %n2 = load i32*, i32** %n, align 8
  %n3 = load i32, i32* %n2, align 4
  %1 = add i32 %n3, 1
  store i32 %1, i32* %n1, align 4
  %n4 = load i32*, i32** %n, align 8
  %n5 = load i32, i32* %n4, align 4
  ret i32 %n5
}

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %0 = call i32 @tick(i32* %n)
  %1 = call i32 @tick(i32* %n)
  %n1 = load i32, i32* %n, align 4
  ret i32 %n1
}
```

## 069 — function: a void function with a ref parameter

```llvm
define void @bump(i32* %0) {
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

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 5, i32* %n, align 4
  call void @bump(i32* %n)
  %n1 = load i32, i32* %n, align 4
  ret i32 %n1
}
```

## 070 — ref: binding a reference to the wrong type

```llvm
```

## 071 — ref: a ref parameter given a value

```llvm
```

## 072 — ref: taking a reference to a literal

```llvm
```

## 073 — ref: a by-value parameter given a reference

```llvm
```

## 074 — ref: a reference to a name that does not exist

```llvm
```

## 075 — use: an error after a use points at the user's file and line

```llvm
```

## 076 — refs: address of a call

```llvm
```

## 077 — array: an empty literal is no array, safe to compare and free

```llvm
%Box = type { i8* }

@str = private global [5 x i8] c"set\0A\00"
@str.1 = private global [7 x i8] c"empty\0A\00"
@str.2 = private global [5 x i8] c"text\00"

declare i32 @printf(i8*, ...)

declare void @free(i8*)

define void @show(%Box* %0) {
entry:
  %box = alloca %Box*, align 8
  store %Box* %0, %Box** %box, align 8
  %box1 = load %Box*, %Box** %box, align 8
  %attr = getelementptr inbounds %Box, %Box* %box1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %1 = icmp ne i8* %attr2, null
  br i1 %1, label %then, label %else

then:                                             ; preds = %entry
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret void
}

define i32 @main() {
entry:
  %box = alloca %Box, align 8
  store %Box zeroinitializer, %Box* %box, align 8
  call void @show(%Box* %box)
  %attr = getelementptr inbounds %Box, %Box* %box, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0), i8** %attr, align 8
  call void @show(%Box* %box)
  %attr1 = getelementptr inbounds %Box, %Box* %box, i32 0, i32 0
  store i8* null, i8** %attr1, align 8
  call void @show(%Box* %box)
  %attr2 = getelementptr inbounds %Box, %Box* %box, i32 0, i32 0
  %attr3 = load i8*, i8** %attr2, align 8
  call void @free(i8* %attr3)
  ret i32 0
}
```

## 078 — (was milestone08 001) array: 2D array literal and nested indexing

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [9 x i8] c"m[0][0]=\00"
@str.2 = private global [10 x i8] c" m[1][1]=\00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.4 = private global [9 x i8] c"m[0][1]=\00"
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
  %m = alloca i32**, align 8
  %0 = alloca [2 x i32], align 4
  %1 = alloca [2 x i32], align 4
  %2 = alloca [2 x i32*], align 8
  %3 = getelementptr inbounds [2 x i32], [2 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %3, align 4
  %4 = getelementptr inbounds [2 x i32], [2 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %4, align 4
  %5 = getelementptr inbounds [2 x i32], [2 x i32]* %0, i32 0, i32 0
  %6 = getelementptr inbounds [2 x i32], [2 x i32]* %1, i32 0, i32 0
  store i32 3, i32* %6, align 4
  %7 = getelementptr inbounds [2 x i32], [2 x i32]* %1, i32 0, i32 1
  store i32 4, i32* %7, align 4
  %8 = getelementptr inbounds [2 x i32], [2 x i32]* %1, i32 0, i32 0
  %9 = getelementptr inbounds [2 x i32*], [2 x i32*]* %2, i32 0, i32 0
  store i32* %5, i32** %9, align 8
  %10 = getelementptr inbounds [2 x i32*], [2 x i32*]* %2, i32 0, i32 1
  store i32* %8, i32** %10, align 8
  %11 = getelementptr inbounds [2 x i32*], [2 x i32*]* %2, i32 0, i32 0
  store i32** %11, i32*** %m, align 8
  %m1 = load i32**, i32*** %m, align 8
  %access = getelementptr inbounds i32*, i32** %m1, i32 0
  %access2 = load i32*, i32** %access, align 8
  %access3 = getelementptr inbounds i32, i32* %access2, i32 0
  %access4 = load i32, i32* %access3, align 4
  %m5 = load i32**, i32*** %m, align 8
  %access6 = getelementptr inbounds i32*, i32** %m5, i32 1
  %access7 = load i32*, i32** %access6, align 8
  %access8 = getelementptr inbounds i32, i32* %access7, i32 1
  %access9 = load i32, i32* %access8, align 4
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  %m10 = load i32**, i32*** %m, align 8
  %access11 = getelementptr inbounds i32*, i32** %m10, i32 0
  %access12 = load i32*, i32** %access11, align 8
  %access13 = getelementptr inbounds i32, i32* %access12, i32 1
  store i32 99, i32* %access13, align 4
  %m14 = load i32**, i32*** %m, align 8
  %access15 = getelementptr inbounds i32*, i32** %m14, i32 0
  %access16 = load i32*, i32** %access15, align 8
  %access17 = getelementptr inbounds i32, i32* %access16, i32 1
  %access18 = load i32, i32* %access17, align 4
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.4, i32 0, i32 0), i32 %access18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.4, i32 0, i32 0), i32 %access18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 079 — lexer: :: must be followed by a name

```llvm
```

## 080 — struct: destructor must take no parameters

```llvm
```

## 081 — array: Array push, insert, pop, first, last, resize, reverse

```llvm
%"Array<i32>" = type { i32*, i32, i32 }
%"Array<i8>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [7 x i8] c" size \00"
@str.10 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [27 x i8] c"%s%d%s%d%s%d%s%d%s%d%s%d%s\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c" \00"
@str.14 = private global [2 x i8] c" \00"
@str.15 = private global [2 x i8] c" \00"
@str.16 = private global [2 x i8] c" \00"
@str.17 = private global [2 x i8] c" \00"
@str.18 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [31 x i8] c"%s%d%s%d%s%d%s%d%s%d%s%d%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.19 = private global [1 x i8] zeroinitializer
@str.20 = private global [2 x i8] c" \00"
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [2 x i8] c" \00"
@str.23 = private global [6 x i8] c" cap \00"
@str.24 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [23 x i8] c"%s%d%s%d%s%d%s%d%s%d%s\00", align 1
@str.25 = private global [1 x i8] zeroinitializer
@str.26 = private global [2 x i8] c" \00"
@str.27 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@6 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@7 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.28 = private global [1 x i8] zeroinitializer
@str.29 = private global [1 x i8] zeroinitializer
@str.30 = private global [2 x i8] c" \00"
@str.31 = private global [10 x i8] c"Array<i8>\00"
@str.32 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%s%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %a = alloca %"Array<i32>", align 8
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %z = alloca i32, align 4
  %c = alloca %"Array<i8>", align 8
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %a, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 1)
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 2)
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 3)
  call void @"Array<i32>.insert"(%"Array<i32>"* %a, i32 0, i32 0)
  call void @"Array<i32>.insert"(%"Array<i32>"* %a, i32 2, i32 7)
  %0 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 0)
  %1 = load i32, i32* %0, align 4
  store i32 10, i32* %0, align 4
  %2 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 0)
  %3 = load i32, i32* %2, align 4
  %4 = load i32, i32* %2, align 4
  %5 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 1)
  %6 = load i32, i32* %5, align 4
  %7 = load i32, i32* %5, align 4
  %8 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 2)
  %9 = load i32, i32* %8, align 4
  %10 = load i32, i32* %8, align 4
  %11 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 3)
  %12 = load i32, i32* %11, align 4
  %13 = load i32, i32* %11, align 4
  %14 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 4)
  %15 = load i32, i32* %14, align 4
  %16 = load i32, i32* %14, align 4
  %17 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.9, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %19 = add i32 %18, 1
  %20 = sext i32 %19 to i64
  %21 = call i8* @malloc(i64 %20)
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %21, i64 %20, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.9, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %21)
  call void @free(i8* %21)
  %23 = call i32 @"Array<i32>.pop.1"(%"Array<i32>"* %a)
  store i32 %23, i32* %x, align 4
  %24 = call i32 @"Array<i32>.pop"(%"Array<i32>"* %a, i32 0)
  store i32 %24, i32* %y, align 4
  %25 = call i32 @"Array<i32>.pop"(%"Array<i32>"* %a, i32 1)
  store i32 %25, i32* %z, align 4
  %26 = call i32* @"Array<i32>.last"(%"Array<i32>"* %a)
  %27 = load i32, i32* %26, align 4
  store i32 9, i32* %26, align 4
  %x1 = load i32, i32* %x, align 4
  %y2 = load i32, i32* %y, align 4
  %z3 = load i32, i32* %z, align 4
  %28 = call i32* @"Array<i32>.first"(%"Array<i32>"* %a)
  %29 = load i32, i32* %28, align 4
  %30 = call i32* @"Array<i32>.last"(%"Array<i32>"* %a)
  %31 = load i32, i32* %30, align 4
  %32 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %33 = call i1 @"Array<i32>.is_empty"(%"Array<i32>"* %a)
  %34 = select i1 %33, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([31 x i8], [31 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %y2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %z3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i32 %31, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %36 = add i32 %35, 1
  %37 = sext i32 %36 to i64
  %38 = call i8* @malloc(i64 %37)
  %39 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %38, i64 %37, i8* getelementptr inbounds ([31 x i8], [31 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %y2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %z3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i32 %31, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %38)
  call void @free(i8* %38)
  call void @"Array<i32>.resize"(%"Array<i32>"* %a, i32 4)
  call void @"Array<i32>.reverse"(%"Array<i32>"* %a)
  %40 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 0)
  %41 = load i32, i32* %40, align 4
  %42 = load i32, i32* %40, align 4
  %43 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 1)
  %44 = load i32, i32* %43, align 4
  %45 = load i32, i32* %43, align 4
  %46 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 2)
  %47 = load i32, i32* %46, align 4
  %48 = load i32, i32* %46, align 4
  %49 = call i32* @"operator[]"(%"Array<i32>"* %a, i32 3)
  %50 = load i32, i32* %49, align 4
  %51 = load i32, i32* %49, align 4
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %a, i32 0, i32 2
  %attr4 = load i32, i32* %attr, align 4
  %52 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %42, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %48, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %51, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.23, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %53 = add i32 %52, 1
  %54 = sext i32 %53 to i64
  %55 = call i8* @malloc(i64 %54)
  %56 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %55, i64 %54, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %42, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %48, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %51, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.23, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %55)
  call void @free(i8* %55)
  call void @"Array<i32>.clear"(%"Array<i32>"* %a)
  %57 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %58 = call i1 @"Array<i32>.is_empty"(%"Array<i32>"* %a)
  %59 = select i1 %58, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @7, i32 0, i32 0)
  %60 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i32 %57, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0))
  %61 = add i32 %60, 1
  %62 = sext i32 %61 to i64
  %63 = call i8* @malloc(i64 %62)
  %64 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %63, i64 %62, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i32 %57, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0))
  call void @io.out(i8* %63)
  call void @free(i8* %63)
  store %"Array<i8>" zeroinitializer, %"Array<i8>"* %c, align 8
  call void @"Array<i8>.push"(%"Array<i8>"* %c, i8 104)
  call void @"Array<i8>.push"(%"Array<i8>"* %c, i8 105)
  %65 = call i8* @"operator[].2"(%"Array<i8>"* %c, i32 0)
  %66 = load i8, i8* %65, align 1
  %67 = load i8, i8* %65, align 1
  %68 = sext i8 %67 to i32
  %69 = call i8* @"operator[].2"(%"Array<i8>"* %c, i32 1)
  %70 = load i8, i8* %69, align 1
  %71 = load i8, i8* %69, align 1
  %72 = sext i8 %71 to i32
  %73 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i32 %68, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i32 %72, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.31, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  %74 = add i32 %73, 1
  %75 = sext i32 %74 to i64
  %76 = call i8* @malloc(i64 %75)
  %77 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %76, i64 %75, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i32 %68, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i32 %72, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.31, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  call void @io.out(i8* %76)
  call void @free(i8* %76)
  call void @operator.clean.3(%"Array<i8>"* %c)
  call void @operator.clean(%"Array<i32>"* %a)
  ret i32 0
}

define void @"Array<i32>.push"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %value = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %value, align 4
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %self7 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<i32>.reserve"(%"Array<i32>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i32, i32* %attr12, i32 %attr15
  %value16 = load i32, i32* %value, align 4
  store i32 %value16, i32* %access, align 4
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i32*, align 8
  %used = alloca i64, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %5 = bitcast i8* %4 to i32*
  store i32* %5, i32** %grown, align 8
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load i32*, i32** %grown, align 8
  %9 = bitcast i32* %grown13 to i8*
  %self14 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self14, i32 0, i32 0
  %attr16 = load i32*, i32** %attr15, align 8
  %10 = bitcast i32* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self18, i32 0, i32 0
  %attr20 = load i32*, i32** %attr19, align 8
  %12 = bitcast i32* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 0
  %grown23 = load i32*, i32** %grown, align 8
  store i32* %grown23, i32** %attr22, align 8
  %self24 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<i32>.insert"(%"Array<i32>"* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i32 %2, i32* %value, align 4
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %self7 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<i32>.reserve"(%"Array<i32>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr19, i32 %i20
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 0
  %attr23 = load i32*, i32** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i32, i32* %attr23, i32 %7
  %access26 = load i32, i32* %access25, align 4
  store i32 %access26, i32* %access, align 4
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self28, i32 0, i32 0
  %attr30 = load i32*, i32** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i32, i32* %attr30, i32 %index31
  %value33 = load i32, i32* %value, align 4
  store i32 %value33, i32* %access32, align 4
  %self34 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<i32>.remove"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self12, i32 0, i32 0
  %attr14 = load i32*, i32** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr14, i32 %i15
  %self16 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self16, i32 0, i32 0
  %attr18 = load i32*, i32** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i32, i32* %attr18, i32 %7
  %access21 = load i32, i32* %access20, align 4
  store i32 %access21, i32* %access, align 4
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i32 @"Array<i32>.pop"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i32 0, i32* %value, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i32, i32* %value, align 4
  ret i32 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 0
  %attr8 = load i32*, i32** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr8, i32 %index9
  %access10 = load i32, i32* %access, align 4
  store i32 %access10, i32* %value, align 4
  %self11 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<i32>.remove"(%"Array<i32>"* %self11, i32 %index12)
  %value13 = load i32, i32* %value, align 4
  ret i32 %value13
}

define i32 @"Array<i32>.pop.1"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %self2 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i32 @"Array<i32>.pop"(%"Array<i32>"* %self1, i32 %1)
  ret i32 %2
}

define void @"Array<i32>.resize"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %size = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<i32>.reserve"(%"Array<i32>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
  ret void
}

define void @"Array<i32>.clear"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"Array<i32>.reverse"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr2, 1
  store i32 %1, i32* %j, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %j4 = load i32, i32* %j, align 4
  %2 = icmp slt i32 %i3, %j4
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self5 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self5, i32 0, i32 0
  %attr7 = load i32*, i32** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr7, i32 %i8
  %access9 = load i32, i32* %access, align 4
  store i32 %access9, i32* %tmp, align 4
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i32, i32* %attr12, i32 %i13
  %self15 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self15, i32 0, i32 0
  %attr17 = load i32*, i32** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i32, i32* %attr17, i32 %j18
  %access20 = load i32, i32* %access19, align 4
  store i32 %access20, i32* %access14, align 4
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 0
  %attr23 = load i32*, i32** %attr22, align 8
  %j24 = load i32, i32* %j, align 4
  %access25 = getelementptr inbounds i32, i32* %attr23, i32 %j24
  %tmp26 = load i32, i32* %tmp, align 4
  store i32 %tmp26, i32* %access25, align 4
  %i27 = load i32, i32* %i, align 4
  %3 = add i32 %i27, 1
  store i32 %3, i32* %i, align 4
  %j28 = load i32, i32* %j, align 4
  %4 = sub i32 %j28, 1
  store i32 %4, i32* %j, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32* @"Array<i32>.first"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %access = getelementptr inbounds i32, i32* %attr2, i32 0
  ret i32* %access
}

define i32* @"Array<i32>.last"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = sub i32 %attr5, 1
  %access = getelementptr inbounds i32, i32* %attr2, i32 %1
  ret i32* %access
}

define i32 @"Array<i32>.size"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i1 @"Array<i32>.is_empty"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define i32* @"operator[]"(%"Array<i32>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %index3
  ret i32* %access
}

define void @operator.clean(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 0
  %attr3 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

define void @"Array<i8>.push"(%"Array<i8>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  %value = alloca i8, align 1
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  store i8 %1, i8* %value, align 1
  %self1 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %self7 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<i8>.reserve"(%"Array<i8>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<i8>.reserve"(%"Array<i8>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self2, i32 0, i32 2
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
  %self6 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp sgt i32 %attr8, 0
  br i1 %5, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %6 = sext i32 %attr12 to i64
  %7 = mul i64 %6, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %grown13 = load i8*, i8** %grown, align 8
  %self14 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %used17 = load i64, i64* %used, align 8
  %8 = call i8* @memcpy(i8* %grown13, i8* %attr16, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  call void @free(i8* %attr20)
  %self21 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self21, i32 0, i32 0
  %grown23 = load i8*, i8** %grown, align 8
  store i8* %grown23, i8** %attr22, align 8
  %self24 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<i8>.clear"(%"Array<i8>"* %0) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8* @"operator[].2"(%"Array<i8>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<i8>"*, align 8
  %index = alloca i32, align 4
  store %"Array<i8>"* %0, %"Array<i8>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %list1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr2, i32 %index3
  ret i8* %access
}

define void @operator.clean.3(%"Array<i8>"* %0) {
entry:
  %list = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %list, align 8
  %list1 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  call void @"Array<i8>.clear"(%"Array<i8>"* %list1)
  %list2 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %list2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr3)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 082 — array: heap array with calloc, zero-init, write, free

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"a[0]=\00"
@str.2 = private global [7 x i8] c" a[2]=\00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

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
  %0 = call i8* @calloc(i64 5, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %1 = bitcast i8* %0 to i32*
  store i32* %1, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 2
  store i32 42, i32* %access, align 4
  %a2 = load i32*, i32** %a, align 8
  %access3 = getelementptr inbounds i32, i32* %a2, i32 0
  %access4 = load i32, i32* %access3, align 4
  %a5 = load i32*, i32** %a, align 8
  %access6 = getelementptr inbounds i32, i32* %a5, i32 2
  %access7 = load i32, i32* %access6, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  %a8 = load i32*, i32** %a, align 8
  %7 = bitcast i32* %a8 to i8*
  call void @free(i8* %7)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 083 — array: heap array with a runtime size via calloc

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"a[5]=\00"
@str.2 = private global [7 x i8] c" a[0]=\00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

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
  %a = alloca i32*, align 8
  store i32 3, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = mul i32 %n1, 2
  %1 = sext i32 %0 to i64
  %2 = call i8* @calloc(i64 %1, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %3 = bitcast i8* %2 to i32*
  store i32* %3, i32** %a, align 8
  %a2 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a2, i32 5
  store i32 7, i32* %access, align 4
  %a3 = load i32*, i32** %a, align 8
  %access4 = getelementptr inbounds i32, i32* %a3, i32 5
  %access5 = load i32, i32* %access4, align 4
  %a6 = load i32*, i32** %a, align 8
  %access7 = getelementptr inbounds i32, i32* %a6, i32 0
  %access8 = load i32, i32* %access7, align 4
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  %a9 = load i32*, i32** %a, align 8
  %9 = bitcast i32* %a9 to i8*
  call void @free(i8* %9)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 084 — array: fill a heap char buffer by index, print it, free it

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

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
  %str = alloca i8*, align 8
  %0 = call i8* @calloc(i64 8, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %0, i8** %str, align 8
  %str1 = load i8*, i8** %str, align 8
  %access = getelementptr inbounds i8, i8* %str1, i32 0
  store i8 68, i8* %access, align 1
  %str2 = load i8*, i8** %str, align 8
  %access3 = getelementptr inbounds i8, i8* %str2, i32 1
  store i8 85, i8* %access3, align 1
  %str4 = load i8*, i8** %str, align 8
  %access5 = getelementptr inbounds i8, i8* %str4, i32 2
  store i8 78, i8* %access5, align 1
  %str6 = load i8*, i8** %str, align 8
  %access7 = getelementptr inbounds i8, i8* %str6, i32 3
  store i8 71, i8* %access7, align 1
  %str8 = load i8*, i8** %str, align 8
  %access9 = getelementptr inbounds i8, i8* %str8, i32 4
  store i8 69, i8* %access9, align 1
  %str10 = load i8*, i8** %str, align 8
  %access11 = getelementptr inbounds i8, i8* %str10, i32 5
  store i8 79, i8* %access11, align 1
  %str12 = load i8*, i8** %str, align 8
  %access13 = getelementptr inbounds i8, i8* %str12, i32 6
  store i8 78, i8* %access13, align 1
  %str14 = load i8*, i8** %str, align 8
  %access15 = getelementptr inbounds i8, i8* %str14, i32 7
  store i8 0, i8* %access15, align 1
  %str16 = load i8*, i8** %str, align 8
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %str16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %str16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %str17 = load i8*, i8** %str, align 8
  call void @free(i8* %str17)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 085 — array: array literals: one element, expressions, and strings

```llvm
%"Array<i32>" = type { i32*, i32, i32 }
%"Array<i8[]>" = type { i8**, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [1 x i8] zeroinitializer
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.8 = private global [2 x i8] c"\0A\00"
@str.9 = private global [4 x i8] c"ada\00"
@str.10 = private global [6 x i8] c"grace\00"
@str.11 = private global [5 x i8] c"alan\00"
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [1 x i8] zeroinitializer
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.15 = private global [2 x i8] c"\0A\00"

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %one = alloca i32*, align 8
  %0 = alloca [1 x i32], align 4
  %x = alloca i32, align 4
  %ex = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  %i = alloca i32, align 4
  %names = alloca %"Array<i8[]>", align 8
  %list14 = alloca %"Array<i8[]>", align 8
  %1 = getelementptr inbounds [1 x i32], [1 x i32]* %0, i32 0, i32 0
  store i32 42, i32* %1, align 4
  %2 = getelementptr inbounds [1 x i32], [1 x i32]* %0, i32 0, i32 0
  store i32* %2, i32** %one, align 8
  %one1 = load i32*, i32** %one, align 8
  %access = getelementptr inbounds i32, i32* %one1, i32 0
  %access2 = load i32, i32* %access, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store i32 5, i32* %x, align 4
  %x3 = load i32, i32* %x, align 4
  %x4 = load i32, i32* %x, align 4
  %8 = add i32 %x4, 1
  %x5 = load i32, i32* %x, align 4
  %9 = mul i32 %x5, 2
  %x6 = load i32, i32* %x, align 4
  %10 = call i32 @twice(i32 %x6)
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %x3)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %8)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %9)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %10)
  %list7 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  store %"Array<i32>" %list7, %"Array<i32>"* %ex, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i8 = load i32, i32* %i, align 4
  %11 = call i32 @"Array<i32>.size"(%"Array<i32>"* %ex)
  %12 = icmp slt i32 %i8, %11
  br i1 %12, label %then, label %end

then:                                             ; preds = %loop
  %i10 = load i32, i32* %i, align 4
  %13 = icmp sgt i32 %i10, 0
  br i1 %13, label %then11, label %end9

then11:                                           ; preds = %then
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  br label %end9

end9:                                             ; preds = %then11, %then
  %i12 = load i32, i32* %i, align 4
  %14 = call i32* @"operator[]"(%"Array<i32>"* %ex, i32 %i12)
  %15 = load i32, i32* %14, align 4
  %16 = load i32, i32* %14, align 4
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
  %i13 = load i32, i32* %i, align 4
  %22 = add i32 %i13, 1
  store i32 %22, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  store %"Array<i8[]>" zeroinitializer, %"Array<i8[]>"* %list14, align 8
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.9, i32 0, i32 0))
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.10, i32 0, i32 0))
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.11, i32 0, i32 0))
  %list15 = load %"Array<i8[]>", %"Array<i8[]>"* %list14, align 8
  store %"Array<i8[]>" %list15, %"Array<i8[]>"* %names, align 8
  store i32 0, i32* %i, align 4
  br label %loop16

loop16:                                           ; preds = %end20, %end
  %i18 = load i32, i32* %i, align 4
  %23 = call i32 @"Array<i8[]>.size"(%"Array<i8[]>"* %names)
  %24 = icmp slt i32 %i18, %23
  br i1 %24, label %then19, label %end17

then19:                                           ; preds = %loop16
  %i21 = load i32, i32* %i, align 4
  %25 = icmp sgt i32 %i21, 0
  br i1 %25, label %then22, label %end20

then22:                                           ; preds = %then19
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  br label %end20

end20:                                            ; preds = %then22, %then19
  %i23 = load i32, i32* %i, align 4
  %26 = call i8** @"operator[].1"(%"Array<i8[]>"* %names, i32 %i23)
  %27 = load i8*, i8** %26, align 8
  %28 = load i8*, i8** %26, align 8
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %28, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0))
  %30 = add i32 %29, 1
  %31 = sext i32 %30 to i64
  %32 = call i8* @malloc(i64 %31)
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %32, i64 %31, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %28, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %32)
  call void @free(i8* %32)
  %i24 = load i32, i32* %i, align 4
  %34 = add i32 %i24, 1
  store i32 %34, i32* %i, align 4
  br label %loop16

end17:                                            ; preds = %loop16
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @operator.clean.2(%"Array<i8[]>"* %names)
  call void @operator.clean(%"Array<i32>"* %ex)
  ret i32 0
}

define void @"Array<i32>.push"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %value = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %value, align 4
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %self7 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<i32>.reserve"(%"Array<i32>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i32, i32* %attr12, i32 %attr15
  %value16 = load i32, i32* %value, align 4
  store i32 %value16, i32* %access, align 4
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i32*, align 8
  %used = alloca i64, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %5 = bitcast i8* %4 to i32*
  store i32* %5, i32** %grown, align 8
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load i32*, i32** %grown, align 8
  %9 = bitcast i32* %grown13 to i8*
  %self14 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self14, i32 0, i32 0
  %attr16 = load i32*, i32** %attr15, align 8
  %10 = bitcast i32* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self18, i32 0, i32 0
  %attr20 = load i32*, i32** %attr19, align 8
  %12 = bitcast i32* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 0
  %grown23 = load i32*, i32** %grown, align 8
  store i32* %grown23, i32** %attr22, align 8
  %self24 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<i32>.clear"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @"Array<i32>.size"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32* @"operator[]"(%"Array<i32>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %index3
  ret i32* %access
}

define void @operator.clean(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 0
  %attr3 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

define void @"Array<i8[]>.push"(%"Array<i8[]>"* %0, i8* %1) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  %value = alloca i8*, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %self, align 8
  store i8* %1, i8** %value, align 8
  %self1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %self7 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<i8[]>.reserve"(%"Array<i8[]>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self10, i32 0, i32 0
  %attr12 = load i8**, i8*** %attr11, align 8
  %self13 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8*, i8** %attr12, i32 %attr15
  %value16 = load i8*, i8** %value, align 8
  store i8* %value16, i8** %access, align 8
  %self17 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<i8[]>.reserve"(%"Array<i8[]>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8**, align 8
  %used = alloca i64, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64))
  %5 = bitcast i8* %4 to i8**
  store i8** %5, i8*** %grown, align 8
  %self6 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load i8**, i8*** %grown, align 8
  %9 = bitcast i8** %grown13 to i8*
  %self14 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self14, i32 0, i32 0
  %attr16 = load i8**, i8*** %attr15, align 8
  %10 = bitcast i8** %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self18, i32 0, i32 0
  %attr20 = load i8**, i8*** %attr19, align 8
  %12 = bitcast i8** %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self21, i32 0, i32 0
  %grown23 = load i8**, i8*** %grown, align 8
  store i8** %grown23, i8*** %attr22, align 8
  %self24 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<i8[]>.clear"(%"Array<i8[]>"* %0) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @"Array<i8[]>.size"(%"Array<i8[]>"* %0) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %self, align 8
  %self1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i8** @"operator[].1"(%"Array<i8[]>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<i8[]>"*, align 8
  %index = alloca i32, align 4
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %list1, i32 0, i32 0
  %attr2 = load i8**, i8*** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8*, i8** %attr2, i32 %index3
  ret i8** %access
}

define void @operator.clean.2(%"Array<i8[]>"* %0) {
entry:
  %list = alloca %"Array<i8[]>"*, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %list, align 8
  %list1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  call void @"Array<i8[]>.clear"(%"Array<i8[]>"* %list1)
  %list2 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %list2, i32 0, i32 0
  %attr3 = load i8**, i8*** %attr, align 8
  %1 = bitcast i8** %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

