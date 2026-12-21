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
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [5 x i8] c"\1B[0m\00"
@str.4 = private global [5 x i8] c"\1B[1m\00"
@str.5 = private global [5 x i8] c"\1B[2m\00"
@str.6 = private global [6 x i8] c"\1B[31m\00"
@str.7 = private global [6 x i8] c"\1B[32m\00"
@str.8 = private global [6 x i8] c"\1B[33m\00"
@str.9 = private global [6 x i8] c"\1B[34m\00"
@str.10 = private global [6 x i8] c"\1B[35m\00"
@str.11 = private global [6 x i8] c"\1B[36m\00"
@str.12 = private global [6 x i8] c"\1B[37m\00"
@str.13 = private global [9 x i8] c"m[0][0]=\00"
@str.14 = private global [10 x i8] c" m[1][1]=\00"
@str.15 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.16 = private global [9 x i8] c"m[0][1]=\00"
@str.17 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %m = alloca i32**, align 8
  %2 = alloca [2 x i32], align 4
  %3 = alloca [2 x i32], align 4
  %4 = alloca [2 x i32*], align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %5 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %6 = call %"Array<String>" @os.args()
  store %"Array<String>" %6, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %7 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  %8 = getelementptr inbounds [2 x i32], [2 x i32]* %2, i32 0, i32 0
  store i32 1, i32* %8, align 4
  %9 = getelementptr inbounds [2 x i32], [2 x i32]* %2, i32 0, i32 1
  store i32 2, i32* %9, align 4
  %10 = getelementptr inbounds [2 x i32], [2 x i32]* %2, i32 0, i32 0
  %11 = getelementptr inbounds [2 x i32], [2 x i32]* %3, i32 0, i32 0
  store i32 3, i32* %11, align 4
  %12 = getelementptr inbounds [2 x i32], [2 x i32]* %3, i32 0, i32 1
  store i32 4, i32* %12, align 4
  %13 = getelementptr inbounds [2 x i32], [2 x i32]* %3, i32 0, i32 0
  %14 = getelementptr inbounds [2 x i32*], [2 x i32*]* %4, i32 0, i32 0
  store i32* %10, i32** %14, align 8
  %15 = getelementptr inbounds [2 x i32*], [2 x i32*]* %4, i32 0, i32 1
  store i32* %13, i32** %15, align 8
  %16 = getelementptr inbounds [2 x i32*], [2 x i32*]* %4, i32 0, i32 0
  store i32** %16, i32*** %m, align 8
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
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.13, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.14, i32 0, i32 0), i32 %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.13, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.14, i32 0, i32 0), i32 %access9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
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
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.16, i32 0, i32 0), i32 %access18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %23 = add i32 %22, 1
  %24 = sext i32 %23 to i64
  %25 = call i8* @malloc(i64 %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %25, i64 %24, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.16, i32 0, i32 0), i32 %access18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %25)
  call void @free(i8* %25)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.6993 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.6993, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.6993, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.699328 = load %HeapChunk*, %HeapChunk** %match.6993, align 8
  store %HeapChunk* %match.699328, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8468 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8468, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8468, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.846828 = load %String*, %String** %match.8468, align 8
  store %String* %match.846828, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 079 — lexer: :: must be followed by a name

```llvm
```

## 080 — struct: destructor must take no parameters

```llvm
```

## 081 — array: Array push, insert, pop, first, last, resize, reverse

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32, %"Maybe<&Heap>" }
%"Array<i8>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<i32>.ok" = type { i32* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}
%"Mem<i32>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.8 = private global [5 x i8] c"\1B[0m\00"
@str.9 = private global [5 x i8] c"\1B[1m\00"
@str.10 = private global [5 x i8] c"\1B[2m\00"
@str.11 = private global [6 x i8] c"\1B[31m\00"
@str.12 = private global [6 x i8] c"\1B[32m\00"
@str.13 = private global [6 x i8] c"\1B[33m\00"
@str.14 = private global [6 x i8] c"\1B[34m\00"
@str.15 = private global [6 x i8] c"\1B[35m\00"
@str.16 = private global [6 x i8] c"\1B[36m\00"
@str.17 = private global [6 x i8] c"\1B[37m\00"
@str.18 = private global [1 x i8] zeroinitializer
@str.19 = private global [2 x i8] c" \00"
@str.20 = private global [2 x i8] c" \00"
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [2 x i8] c" \00"
@str.23 = private global [7 x i8] c" size \00"
@str.24 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [27 x i8] c"%s%d%s%d%s%d%s%d%s%d%s%d%s\00", align 1
@str.25 = private global [1 x i8] zeroinitializer
@str.26 = private global [2 x i8] c" \00"
@str.27 = private global [2 x i8] c" \00"
@str.28 = private global [2 x i8] c" \00"
@str.29 = private global [2 x i8] c" \00"
@str.30 = private global [2 x i8] c" \00"
@str.31 = private global [2 x i8] c" \00"
@str.32 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [31 x i8] c"%s%d%s%d%s%d%s%d%s%d%s%d%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.33 = private global [1 x i8] zeroinitializer
@str.34 = private global [2 x i8] c" \00"
@str.35 = private global [2 x i8] c" \00"
@str.36 = private global [2 x i8] c" \00"
@str.37 = private global [6 x i8] c" cap \00"
@str.38 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [23 x i8] c"%s%d%s%d%s%d%s%d%s%d%s\00", align 1
@str.39 = private global [1 x i8] zeroinitializer
@str.40 = private global [2 x i8] c" \00"
@str.41 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@6 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@7 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.42 = private global [1 x i8] zeroinitializer
@str.43 = private global [1 x i8] zeroinitializer
@str.44 = private global [2 x i8] c" \00"
@str.45 = private global [10 x i8] c"Array<i8>\00"
@str.46 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%s%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %a = alloca %"Array<i32>", align 8
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %z = alloca i32, align 4
  %c = alloca %"Array<i8>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %a, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 1)
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 2)
  call void @"Array<i32>.push"(%"Array<i32>"* %a, i32 3)
  call void @"Array<i32>.insert"(%"Array<i32>"* %a, i32 0, i32 0)
  call void @"Array<i32>.insert"(%"Array<i32>"* %a, i32 2, i32 7)
  %5 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 0)
  %6 = load i32, i32* %5, align 4
  store i32 10, i32* %5, align 4
  %7 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 0)
  %8 = load i32, i32* %7, align 4
  %9 = load i32, i32* %7, align 4
  %10 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 1)
  %11 = load i32, i32* %10, align 4
  %12 = load i32, i32* %10, align 4
  %13 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 2)
  %14 = load i32, i32* %13, align 4
  %15 = load i32, i32* %13, align 4
  %16 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 3)
  %17 = load i32, i32* %16, align 4
  %18 = load i32, i32* %16, align 4
  %19 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 4)
  %20 = load i32, i32* %19, align 4
  %21 = load i32, i32* %19, align 4
  %22 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.23, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.23, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  %28 = call i32 @"Array<i32>.pop.5"(%"Array<i32>"* %a)
  store i32 %28, i32* %x, align 4
  %29 = call i32 @"Array<i32>.pop"(%"Array<i32>"* %a, i32 0)
  store i32 %29, i32* %y, align 4
  %30 = call i32 @"Array<i32>.pop"(%"Array<i32>"* %a, i32 1)
  store i32 %30, i32* %z, align 4
  %31 = call i32* @"Array<i32>.last"(%"Array<i32>"* %a)
  %32 = load i32, i32* %31, align 4
  store i32 9, i32* %31, align 4
  %x1 = load i32, i32* %x, align 4
  %y2 = load i32, i32* %y, align 4
  %z3 = load i32, i32* %z, align 4
  %33 = call i32* @"Array<i32>.first"(%"Array<i32>"* %a)
  %34 = load i32, i32* %33, align 4
  %35 = call i32* @"Array<i32>.last"(%"Array<i32>"* %a)
  %36 = load i32, i32* %35, align 4
  %37 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %38 = call i1 @"Array<i32>.isEmpty"(%"Array<i32>"* %a)
  %39 = select i1 %38, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %40 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([31 x i8], [31 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i32 %y2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i32 %z3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i32 %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0), i32 %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i32 %37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0), i8* %39, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  %41 = add i32 %40, 1
  %42 = sext i32 %41 to i64
  %43 = call i8* @malloc(i64 %42)
  %44 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %43, i64 %42, i8* getelementptr inbounds ([31 x i8], [31 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i32 %x1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i32 %y2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i32 %z3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i32 %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0), i32 %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i32 %37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0), i8* %39, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  call void @io.out(i8* %43)
  call void @free(i8* %43)
  call void @"Array<i32>.resize"(%"Array<i32>"* %a, i32 4)
  call void @"Array<i32>.reverse"(%"Array<i32>"* %a)
  %45 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 0)
  %46 = load i32, i32* %45, align 4
  %47 = load i32, i32* %45, align 4
  %48 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 1)
  %49 = load i32, i32* %48, align 4
  %50 = load i32, i32* %48, align 4
  %51 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 2)
  %52 = load i32, i32* %51, align 4
  %53 = load i32, i32* %51, align 4
  %54 = call i32* @"operator[].6"(%"Array<i32>"* %a, i32 3)
  %55 = load i32, i32* %54, align 4
  %56 = load i32, i32* %54, align 4
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %a, i32 0, i32 2
  %attr4 = load i32, i32* %attr, align 4
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.33, i32 0, i32 0), i32 %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.35, i32 0, i32 0), i32 %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.37, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0))
  %58 = add i32 %57, 1
  %59 = sext i32 %58 to i64
  %60 = call i8* @malloc(i64 %59)
  %61 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %60, i64 %59, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.33, i32 0, i32 0), i32 %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.35, i32 0, i32 0), i32 %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.37, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0))
  call void @io.out(i8* %60)
  call void @free(i8* %60)
  call void @"Array<i32>.clear"(%"Array<i32>"* %a)
  %62 = call i32 @"Array<i32>.size"(%"Array<i32>"* %a)
  %63 = call i1 @"Array<i32>.isEmpty"(%"Array<i32>"* %a)
  %64 = select i1 %63, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @7, i32 0, i32 0)
  %65 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i32 %62, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0), i8* %64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.41, i32 0, i32 0))
  %66 = add i32 %65, 1
  %67 = sext i32 %66 to i64
  %68 = call i8* @malloc(i64 %67)
  %69 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %68, i64 %67, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i32 %62, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0), i8* %64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.41, i32 0, i32 0))
  call void @io.out(i8* %68)
  call void @free(i8* %68)
  store %"Array<i8>" zeroinitializer, %"Array<i8>"* %c, align 8
  call void @"Array<i8>.push"(%"Array<i8>"* %c, i8 104)
  call void @"Array<i8>.push"(%"Array<i8>"* %c, i8 105)
  %70 = call i8* @"operator[].3"(%"Array<i8>"* %c, i32 0)
  %71 = load i8, i8* %70, align 1
  %72 = load i8, i8* %70, align 1
  %73 = sext i8 %72 to i32
  %74 = call i8* @"operator[].3"(%"Array<i8>"* %c, i32 1)
  %75 = load i8, i8* %74, align 1
  %76 = load i8, i8* %74, align 1
  %77 = sext i8 %76 to i32
  %78 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %73, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.43, i32 0, i32 0), i32 %77, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.45, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0))
  %79 = add i32 %78, 1
  %80 = sext i32 %79 to i64
  %81 = call i8* @malloc(i64 %80)
  %82 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %81, i64 %80, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %73, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.43, i32 0, i32 0), i32 %77, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0), i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.45, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0))
  call void @io.out(i8* %81)
  call void @free(i8* %81)
  call void @operator.clean.4(%"Array<i8>"* %c)
  call void @operator.clean.7(%"Array<i32>"* %a)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.7114 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.7114, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.7114, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.711428 = load %HeapChunk*, %HeapChunk** %match.7114, align 8
  store %HeapChunk* %match.711428, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define %"Mem<i8>" @"Raw<i8>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %attr10 = alloca %"Mem<i8>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i8>.err"*
  %attr6 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<i8>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<i8>", %"Mem<i8>"* %attr10, align 8
  ret %"Mem<i8>" %attr15
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8589 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8589, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8589, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.858928 = load %String*, %String** %match.8589, align 8
  store %String* %match.858928, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i8>.grow"(%"Array<i8>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i8>.reserve"(%"Array<i8>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.9405 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<i8>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i8>.grow"(%"Array<i8>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.9405, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %capacity17)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %6, %"Mem<i8>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i8>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.9405, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.940528 = load i8*, i8** %match.9405, align 8
  store i8* %match.940528, i8** %grown, align 8
  %self30 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i8>" @"Raw<i8>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %copy.value, align 8
  store %"Mem<i8>" %11, %"Mem<i8>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<i8>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<i8>.release"(i8* %attr52)
  %self53 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define i8* @"operator[].3"(%"Array<i8>"* %0, i32 %1) {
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

define void @operator.clean.4(%"Array<i8>"* %0) {
entry:
  %list = alloca %"Array<i8>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %list, align 8
  %list1 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  call void @"Array<i8>.clear"(%"Array<i8>"* %list1)
  %list2 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i8>"*, %"Array<i8>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i32>.grow"(%"Array<i32>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i32*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to i32*
  store i32* %7, i32** %grown, align 8
  %grown4 = load i32*, i32** %grown, align 8
  %8 = icmp eq i32* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i32*, i32** %grown, align 8
  %10 = bitcast i32* %grown9 to i8*
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %11 = bitcast i32* %attr12 to i8*
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %15 = bitcast i32* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %grown22 = load i32*, i32** %grown, align 8
  store i32* %grown22, i32** %attr21, align 8
  %self23 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i32*, align 8
  %match.11481 = alloca i32*, align 8
  %alloc.value = alloca %"Mem<i32>", align 8
  %ptr = alloca i32**, align 8
  %copy.value = alloca %"Mem<i32>", align 8
  %p = alloca i32**, align 8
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
  %self4 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i32>.grow"(%"Array<i32>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i32* null, i32** %match.11481, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 %capacity17)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %alloc.value, align 8
  store %"Mem<i32>" %6, %"Mem<i32>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %9, i32 0, i32 0
  store i32** %attr25, i32*** %ptr, align 8
  %ptr26 = load i32**, i32*** %ptr, align 8
  %ptr27 = load i32*, i32** %ptr26, align 8
  store i32* %ptr27, i32** %match.11481, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1148128 = load i32*, i32** %match.11481, align 8
  store i32* %match.1148128, i32** %grown, align 8
  %self30 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i32*, i32** %grown, align 8
  %self35 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self35, i32 0, i32 0
  %attr37 = load i32*, i32** %attr36, align 8
  %self38 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i32>" @"Raw<i32>.copy"(i32* %grown34, i32* %attr37, i32 %attr40)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %copy.value, align 8
  store %"Mem<i32>" %11, %"Mem<i32>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i32*, i32** %grown, align 8
  call void @"Raw<i32>.release"(i32* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i32>.ok"*
  store i32** null, i32*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32** %attr49, i32*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self50, i32 0, i32 0
  %attr52 = load i32*, i32** %attr51, align 8
  call void @"Raw<i32>.release"(i32* %attr52)
  %self53 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self53, i32 0, i32 0
  %grown55 = load i32*, i32** %grown, align 8
  store i32* %grown55, i32** %attr54, align 8
  %self56 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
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

define void @"Array<i32>.insert"(%"Array<i32>"* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i32, align 4
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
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
  %index13 = load i32, i32* %index, align 4
  %6 = call %Range @Range.new(i32 %attr12, i32 %index13)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %6, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then15, %end
  %7 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %7, label %then15, label %end14

then15:                                           ; preds = %loop
  %self16 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self16, i32 0, i32 0
  %attr18 = load i32*, i32** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr18, i32 %i19
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %attr22 = load i32*, i32** %attr21, align 8
  %i23 = load i32, i32* %i, align 4
  %8 = sub i32 %i23, 1
  %access24 = getelementptr inbounds i32, i32* %attr22, i32 %8
  %access25 = load i32, i32* %access24, align 4
  store i32 %access25, i32* %access, align 4
  br label %loop

end14:                                            ; preds = %loop
  %self26 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr27 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self26, i32 0, i32 0
  %attr28 = load i32*, i32** %attr27, align 8
  %index29 = load i32, i32* %index, align 4
  %access30 = getelementptr inbounds i32, i32* %attr28, i32 %index29
  %value31 = load i32, i32* %value, align 4
  store i32 %value31, i32* %access30, align 4
  %self32 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr33 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self32, i32 0, i32 1
  %attr34 = load i32, i32* %attr33, align 4
  %9 = add i32 %attr34, 1
  store i32 %9, i32* %attr33, align 4
  ret void
}

define void @"Array<i32>.remove"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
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
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = sub i32 %attr8, 1
  %6 = call %Range @Range.new(i32 %index5, i32 %5)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %6, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then10, %end
  %7 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %7, label %then10, label %end9

then10:                                           ; preds = %loop
  %self11 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr12 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self11, i32 0, i32 0
  %attr13 = load i32*, i32** %attr12, align 8
  %i14 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr13, i32 %i14
  %self15 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self15, i32 0, i32 0
  %attr17 = load i32*, i32** %attr16, align 8
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  %access19 = getelementptr inbounds i32, i32* %attr17, i32 %8
  %access20 = load i32, i32* %access19, align 4
  store i32 %access20, i32* %access, align 4
  br label %loop

end9:                                             ; preds = %loop
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %9 = sub i32 %attr23, 1
  store i32 %9, i32* %attr22, align 4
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

define i32 @"Array<i32>.pop.5"(%"Array<i32>"* %0) {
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

define i1 @"Array<i32>.isEmpty"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define i32* @"operator[].6"(%"Array<i32>"* %0, i32 %1) {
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

define void @operator.clean.7(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %3 = bitcast i32* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %5 = bitcast i32* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<i32>" @"Raw<i32>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i32>", align 8
  %attr13 = alloca %"Mem<i32>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i32>.err"*
  %attr4 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i32>.err"*
  %attr12 = load %"Mem<i32>", %"Mem<i32>"* %attr9, align 8
  ret %"Mem<i32>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i32>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to i32*
  %attr17 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %7, i32 0, i32 0
  store i32* %8, i32** %attr17, align 8
  %attr18 = load %"Mem<i32>", %"Mem<i32>"* %attr13, align 8
  ret %"Mem<i32>" %attr18
}

define %"Mem<i32>" @"Raw<i32>.copy"(i32* %0, i32* %1, i32 %2) {
entry:
  %dst = alloca i32*, align 8
  %src = alloca i32*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %attr10 = alloca %"Mem<i32>", align 8
  store i32* %0, i32** %dst, align 8
  store i32* %1, i32** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i32*, i32** %dst, align 8
  %4 = icmp eq i32* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i32*, i32** %src, align 8
  %6 = icmp eq i32* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i32>.err"*
  %attr6 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i32*, i32** %dst, align 8
  %9 = bitcast i32* %dst7 to i8*
  %src8 = load i32*, i32** %src, align 8
  %10 = bitcast i32* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<i32>.ok"*
  %dst13 = load i32*, i32** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32* %dst13, i32** %attr14, align 8
  %attr15 = load %"Mem<i32>", %"Mem<i32>"* %attr10, align 8
  ret %"Mem<i32>" %attr15
}

define void @"Raw<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 082 — array: heap array with calloc, zero-init, write, free

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [5 x i8] c"\1B[0m\00"
@str.4 = private global [5 x i8] c"\1B[1m\00"
@str.5 = private global [5 x i8] c"\1B[2m\00"
@str.6 = private global [6 x i8] c"\1B[31m\00"
@str.7 = private global [6 x i8] c"\1B[32m\00"
@str.8 = private global [6 x i8] c"\1B[33m\00"
@str.9 = private global [6 x i8] c"\1B[34m\00"
@str.10 = private global [6 x i8] c"\1B[35m\00"
@str.11 = private global [6 x i8] c"\1B[36m\00"
@str.12 = private global [6 x i8] c"\1B[37m\00"
@str.13 = private global [6 x i8] c"a[0]=\00"
@str.14 = private global [7 x i8] c" a[2]=\00"
@str.15 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %a = alloca i32*, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  %5 = call i8* @calloc(i64 5, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %6 = bitcast i8* %5 to i32*
  store i32* %6, i32** %a, align 8
  %a1 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a1, i32 2
  store i32 42, i32* %access, align 4
  %a2 = load i32*, i32** %a, align 8
  %access3 = getelementptr inbounds i32, i32* %a2, i32 0
  %access4 = load i32, i32* %access3, align 4
  %a5 = load i32*, i32** %a, align 8
  %access6 = getelementptr inbounds i32, i32* %a5, i32 2
  %access7 = load i32, i32* %access6, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.13, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.14, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.13, i32 0, i32 0), i32 %access4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.14, i32 0, i32 0), i32 %access7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %a8 = load i32*, i32** %a, align 8
  %12 = bitcast i32* %a8 to i8*
  call void @free(i8* %12)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.6982 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.6982, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.6982, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.698228 = load %HeapChunk*, %HeapChunk** %match.6982, align 8
  store %HeapChunk* %match.698228, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8457 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8457, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8457, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.845728 = load %String*, %String** %match.8457, align 8
  store %String* %match.845728, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 083 — array: heap array with a runtime size via calloc

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [5 x i8] c"\1B[0m\00"
@str.4 = private global [5 x i8] c"\1B[1m\00"
@str.5 = private global [5 x i8] c"\1B[2m\00"
@str.6 = private global [6 x i8] c"\1B[31m\00"
@str.7 = private global [6 x i8] c"\1B[32m\00"
@str.8 = private global [6 x i8] c"\1B[33m\00"
@str.9 = private global [6 x i8] c"\1B[34m\00"
@str.10 = private global [6 x i8] c"\1B[35m\00"
@str.11 = private global [6 x i8] c"\1B[36m\00"
@str.12 = private global [6 x i8] c"\1B[37m\00"
@str.13 = private global [6 x i8] c"a[5]=\00"
@str.14 = private global [7 x i8] c" a[0]=\00"
@str.15 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %n = alloca i32, align 4
  %a = alloca i32*, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  store i32 3, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %5 = mul i32 %n1, 2
  %6 = sext i32 %5 to i64
  %7 = call i8* @calloc(i64 %6, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %8 = bitcast i8* %7 to i32*
  store i32* %8, i32** %a, align 8
  %a2 = load i32*, i32** %a, align 8
  %access = getelementptr inbounds i32, i32* %a2, i32 5
  store i32 7, i32* %access, align 4
  %a3 = load i32*, i32** %a, align 8
  %access4 = getelementptr inbounds i32, i32* %a3, i32 5
  %access5 = load i32, i32* %access4, align 4
  %a6 = load i32*, i32** %a, align 8
  %access7 = getelementptr inbounds i32, i32* %a6, i32 0
  %access8 = load i32, i32* %access7, align 4
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.13, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.14, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.13, i32 0, i32 0), i32 %access5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.14, i32 0, i32 0), i32 %access8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %a9 = load i32*, i32** %a, align 8
  %14 = bitcast i32* %a9 to i8*
  call void @free(i8* %14)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.6986 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.6986, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.6986, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.698628 = load %HeapChunk*, %HeapChunk** %match.6986, align 8
  store %HeapChunk* %match.698628, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8461 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8461, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8461, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.846128 = load %String*, %String** %match.8461, align 8
  store %String* %match.846128, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 084 — array: fill a heap char buffer by index, print it, free it

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [5 x i8] c"\1B[0m\00"
@str.4 = private global [5 x i8] c"\1B[1m\00"
@str.5 = private global [5 x i8] c"\1B[2m\00"
@str.6 = private global [6 x i8] c"\1B[31m\00"
@str.7 = private global [6 x i8] c"\1B[32m\00"
@str.8 = private global [6 x i8] c"\1B[33m\00"
@str.9 = private global [6 x i8] c"\1B[34m\00"
@str.10 = private global [6 x i8] c"\1B[35m\00"
@str.11 = private global [6 x i8] c"\1B[36m\00"
@str.12 = private global [6 x i8] c"\1B[37m\00"
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %str = alloca i8*, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  %5 = call i8* @calloc(i64 8, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %5, i8** %str, align 8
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
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %str16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %str16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  %str17 = load i8*, i8** %str, align 8
  call void @free(i8* %str17)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.6998 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.6998, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.6998, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.699828 = load %HeapChunk*, %HeapChunk** %match.6998, align 8
  store %HeapChunk* %match.699828, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8473 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8473, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8473, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.847328 = load %String*, %String** %match.8473, align 8
  store %String* %match.847328, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 085 — array: array literals: one element, expressions, and strings

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32, %"Maybe<&Heap>" }
%"Array<i8[]>" = type { i8**, i32, i32, %"Maybe<&Heap>" }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i8[]>" = type { i32, [1 x i64] }
%"Mem<i8[]>.ok" = type { i8** }
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<i32>.ok" = type { i32* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}
%"Mem<i8[]>.err" = type {}
%"Mem<i32>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"\1B[0m\00"
@str.8 = private global [5 x i8] c"\1B[1m\00"
@str.9 = private global [5 x i8] c"\1B[2m\00"
@str.10 = private global [6 x i8] c"\1B[31m\00"
@str.11 = private global [6 x i8] c"\1B[32m\00"
@str.12 = private global [6 x i8] c"\1B[33m\00"
@str.13 = private global [6 x i8] c"\1B[34m\00"
@str.14 = private global [6 x i8] c"\1B[35m\00"
@str.15 = private global [6 x i8] c"\1B[36m\00"
@str.16 = private global [6 x i8] c"\1B[37m\00"
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.19 = private global [2 x i8] c" \00"
@str.20 = private global [1 x i8] zeroinitializer
@str.21 = private global [1 x i8] zeroinitializer
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.22 = private global [2 x i8] c"\0A\00"
@str.23 = private global [4 x i8] c"ada\00"
@str.24 = private global [6 x i8] c"grace\00"
@str.25 = private global [5 x i8] c"alan\00"
@str.26 = private global [2 x i8] c" \00"
@str.27 = private global [1 x i8] zeroinitializer
@str.28 = private global [1 x i8] zeroinitializer
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.29 = private global [2 x i8] c"\0A\00"

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @twice(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = mul i32 %n1, 2
  ret i32 %1
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %one = alloca i32*, align 8
  %2 = alloca [1 x i32], align 4
  %x = alloca i32, align 4
  %ex = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  %i = alloca i32, align 4
  %names = alloca %"Array<i8[]>", align 8
  %list14 = alloca %"Array<i8[]>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %3 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %4 = call %"Array<String>" @os.args()
  store %"Array<String>" %4, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %5 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  %6 = getelementptr inbounds [1 x i32], [1 x i32]* %2, i32 0, i32 0
  store i32 42, i32* %6, align 4
  %7 = getelementptr inbounds [1 x i32], [1 x i32]* %2, i32 0, i32 0
  store i32* %7, i32** %one, align 8
  %one1 = load i32*, i32** %one, align 8
  %access = getelementptr inbounds i32, i32* %one1, i32 0
  %access2 = load i32, i32* %access, align 4
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %access2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  store i32 5, i32* %x, align 4
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  %x3 = load i32, i32* %x, align 4
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %x3)
  %x4 = load i32, i32* %x, align 4
  %13 = add i32 %x4, 1
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %13)
  %x5 = load i32, i32* %x, align 4
  %14 = mul i32 %x5, 2
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %14)
  %x6 = load i32, i32* %x, align 4
  %15 = call i32 @twice(i32 %x6)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %15)
  %list7 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  store %"Array<i32>" %list7, %"Array<i32>"* %ex, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i8 = load i32, i32* %i, align 4
  %16 = call i32 @"Array<i32>.size"(%"Array<i32>"* %ex)
  %17 = icmp slt i32 %i8, %16
  br i1 %17, label %then, label %end

then:                                             ; preds = %loop
  %i10 = load i32, i32* %i, align 4
  %18 = icmp sgt i32 %i10, 0
  br i1 %18, label %then11, label %end9

then11:                                           ; preds = %then
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  br label %end9

end9:                                             ; preds = %then11, %then
  %i12 = load i32, i32* %i, align 4
  %19 = call i32* @"operator[].5"(%"Array<i32>"* %ex, i32 %i12)
  %20 = load i32, i32* %19, align 4
  %21 = load i32, i32* %19, align 4
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0))
  %23 = add i32 %22, 1
  %24 = sext i32 %23 to i64
  %25 = call i8* @malloc(i64 %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %25, i64 %24, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0))
  call void @io.out(i8* %25)
  call void @free(i8* %25)
  %i13 = load i32, i32* %i, align 4
  %27 = add i32 %i13, 1
  store i32 %27, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  store %"Array<i8[]>" zeroinitializer, %"Array<i8[]>"* %list14, align 8
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.23, i32 0, i32 0))
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.24, i32 0, i32 0))
  call void @"Array<i8[]>.push"(%"Array<i8[]>"* %list14, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.25, i32 0, i32 0))
  %list15 = load %"Array<i8[]>", %"Array<i8[]>"* %list14, align 8
  store %"Array<i8[]>" %list15, %"Array<i8[]>"* %names, align 8
  store i32 0, i32* %i, align 4
  br label %loop16

loop16:                                           ; preds = %end20, %end
  %i18 = load i32, i32* %i, align 4
  %28 = call i32 @"Array<i8[]>.size"(%"Array<i8[]>"* %names)
  %29 = icmp slt i32 %i18, %28
  br i1 %29, label %then19, label %end17

then19:                                           ; preds = %loop16
  %i21 = load i32, i32* %i, align 4
  %30 = icmp sgt i32 %i21, 0
  br i1 %30, label %then22, label %end20

then22:                                           ; preds = %then19
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0))
  br label %end20

end20:                                            ; preds = %then22, %then19
  %i23 = load i32, i32* %i, align 4
  %31 = call i8** @"operator[].3"(%"Array<i8[]>"* %names, i32 %i23)
  %32 = load i8*, i8** %31, align 8
  %33 = load i8*, i8** %31, align 8
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0))
  %35 = add i32 %34, 1
  %36 = sext i32 %35 to i64
  %37 = call i8* @malloc(i64 %36)
  %38 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %37, i64 %36, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0))
  call void @io.out(i8* %37)
  call void @free(i8* %37)
  %i24 = load i32, i32* %i, align 4
  %39 = add i32 %i24, 1
  store i32 %39, i32* %i, align 4
  br label %loop16

end17:                                            ; preds = %loop16
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  call void @operator.clean.4(%"Array<i8[]>"* %names)
  call void @operator.clean.6(%"Array<i32>"* %ex)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.7072 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.7072, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.7072, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.707228 = load %HeapChunk*, %HeapChunk** %match.7072, align 8
  store %HeapChunk* %match.707228, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8547 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8547, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8547, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.854728 = load %String*, %String** %match.8547, align 8
  store %String* %match.854728, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i8[]>.grow"(%"Array<i8[]>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8**, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to i8**
  store i8** %7, i8*** %grown, align 8
  %grown4 = load i8**, i8*** %grown, align 8
  %8 = icmp eq i8** %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8**, i8*** %grown, align 8
  %10 = bitcast i8** %grown9 to i8*
  %self10 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self10, i32 0, i32 0
  %attr12 = load i8**, i8*** %attr11, align 8
  %11 = bitcast i8** %attr12 to i8*
  %self13 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self17, i32 0, i32 0
  %attr19 = load i8**, i8*** %attr18, align 8
  %15 = bitcast i8** %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self20, i32 0, i32 0
  %grown22 = load i8**, i8*** %grown, align 8
  store i8** %grown22, i8*** %attr21, align 8
  %self23 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i8[]>.reserve"(%"Array<i8[]>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i8[]>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8**, align 8
  %match.10747 = alloca i8**, align 8
  %alloc.value = alloca %"Mem<i8[]>", align 8
  %ptr = alloca i8***, align 8
  %copy.value = alloca %"Mem<i8[]>", align 8
  %p = alloca i8***, align 8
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
  %self4 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i8[]>.grow"(%"Array<i8[]>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8** null, i8*** %match.10747, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i8[]>" @"Raw<i8[]>.alloc"(i32 %capacity17)
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %alloc.value, align 8
  store %"Mem<i8[]>" %6, %"Mem<i8[]>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i8[]>.ok"*
  store i8*** null, i8**** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %9, i32 0, i32 0
  store i8*** %attr25, i8**** %ptr, align 8
  %ptr26 = load i8***, i8**** %ptr, align 8
  %ptr27 = load i8**, i8*** %ptr26, align 8
  store i8** %ptr27, i8*** %match.10747, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1074728 = load i8**, i8*** %match.10747, align 8
  store i8** %match.1074728, i8*** %grown, align 8
  %self30 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8**, i8*** %grown, align 8
  %self35 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self35, i32 0, i32 0
  %attr37 = load i8**, i8*** %attr36, align 8
  %self38 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i8[]>" @"Raw<i8[]>.copy"(i8** %grown34, i8** %attr37, i32 %attr40)
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %copy.value, align 8
  store %"Mem<i8[]>" %11, %"Mem<i8[]>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8**, i8*** %grown, align 8
  call void @"Raw<i8[]>.release"(i8** %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i8[]>.ok"*
  store i8*** null, i8**** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %14, i32 0, i32 0
  store i8*** %attr49, i8**** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self50, i32 0, i32 0
  %attr52 = load i8**, i8*** %attr51, align 8
  call void @"Raw<i8[]>.release"(i8** %attr52)
  %self53 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self53, i32 0, i32 0
  %grown55 = load i8**, i8*** %grown, align 8
  store i8** %grown55, i8*** %attr54, align 8
  %self56 = load %"Array<i8[]>"*, %"Array<i8[]>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define i8** @"operator[].3"(%"Array<i8[]>"* %0, i32 %1) {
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

define void @operator.clean.4(%"Array<i8[]>"* %0) {
entry:
  %list = alloca %"Array<i8[]>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i8[]>"* %0, %"Array<i8[]>"** %list, align 8
  %list1 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  call void @"Array<i8[]>.clear"(%"Array<i8[]>"* %list1)
  %list2 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %list9, i32 0, i32 0
  %attr11 = load i8**, i8*** %attr10, align 8
  %3 = bitcast i8** %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i8[]>"*, %"Array<i8[]>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i8[]>", %"Array<i8[]>"* %list13, i32 0, i32 0
  %attr15 = load i8**, i8*** %attr14, align 8
  %5 = bitcast i8** %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i32>.grow"(%"Array<i32>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i32*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to i32*
  store i32* %7, i32** %grown, align 8
  %grown4 = load i32*, i32** %grown, align 8
  %8 = icmp eq i32* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i32*, i32** %grown, align 8
  %10 = bitcast i32* %grown9 to i8*
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %11 = bitcast i32* %attr12 to i8*
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %15 = bitcast i32* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %grown22 = load i32*, i32** %grown, align 8
  store i32* %grown22, i32** %attr21, align 8
  %self23 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i32*, align 8
  %match.11439 = alloca i32*, align 8
  %alloc.value = alloca %"Mem<i32>", align 8
  %ptr = alloca i32**, align 8
  %copy.value = alloca %"Mem<i32>", align 8
  %p = alloca i32**, align 8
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
  %self4 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i32>.grow"(%"Array<i32>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i32* null, i32** %match.11439, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 %capacity17)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %alloc.value, align 8
  store %"Mem<i32>" %6, %"Mem<i32>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %9, i32 0, i32 0
  store i32** %attr25, i32*** %ptr, align 8
  %ptr26 = load i32**, i32*** %ptr, align 8
  %ptr27 = load i32*, i32** %ptr26, align 8
  store i32* %ptr27, i32** %match.11439, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1143928 = load i32*, i32** %match.11439, align 8
  store i32* %match.1143928, i32** %grown, align 8
  %self30 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i32*, i32** %grown, align 8
  %self35 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self35, i32 0, i32 0
  %attr37 = load i32*, i32** %attr36, align 8
  %self38 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i32>" @"Raw<i32>.copy"(i32* %grown34, i32* %attr37, i32 %attr40)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %copy.value, align 8
  store %"Mem<i32>" %11, %"Mem<i32>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i32*, i32** %grown, align 8
  call void @"Raw<i32>.release"(i32* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i32>.ok"*
  store i32** null, i32*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32** %attr49, i32*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self50, i32 0, i32 0
  %attr52 = load i32*, i32** %attr51, align 8
  call void @"Raw<i32>.release"(i32* %attr52)
  %self53 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self53, i32 0, i32 0
  %grown55 = load i32*, i32** %grown, align 8
  store i32* %grown55, i32** %attr54, align 8
  %self56 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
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

define i32* @"operator[].5"(%"Array<i32>"* %0, i32 %1) {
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

define void @operator.clean.6(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %3 = bitcast i32* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %5 = bitcast i32* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<i8[]>" @"Raw<i8[]>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8[]>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8[]>", align 8
  %attr13 = alloca %"Mem<i8[]>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8[]>.err"*
  %attr4 = load %"Mem<i8[]>", %"Mem<i8[]>"* %attr, align 8
  ret %"Mem<i8[]>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8[]>.err"*
  %attr12 = load %"Mem<i8[]>", %"Mem<i8[]>"* %attr9, align 8
  ret %"Mem<i8[]>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8[]>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to i8**
  %attr17 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %7, i32 0, i32 0
  store i8** %8, i8*** %attr17, align 8
  %attr18 = load %"Mem<i8[]>", %"Mem<i8[]>"* %attr13, align 8
  ret %"Mem<i8[]>" %attr18
}

define %"Mem<i8[]>" @"Raw<i8[]>.copy"(i8** %0, i8** %1, i32 %2) {
entry:
  %dst = alloca i8**, align 8
  %src = alloca i8**, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8[]>", align 8
  %attr10 = alloca %"Mem<i8[]>", align 8
  store i8** %0, i8*** %dst, align 8
  store i8** %1, i8*** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8**, i8*** %dst, align 8
  %4 = icmp eq i8** %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8**, i8*** %src, align 8
  %6 = icmp eq i8** %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i8[]>.err"*
  %attr6 = load %"Mem<i8[]>", %"Mem<i8[]>"* %attr, align 8
  ret %"Mem<i8[]>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8**, i8*** %dst, align 8
  %9 = bitcast i8** %dst7 to i8*
  %src8 = load i8**, i8*** %src, align 8
  %10 = bitcast i8** %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<i8[]>.ok"*
  %dst13 = load i8**, i8*** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %14, i32 0, i32 0
  store i8** %dst13, i8*** %attr14, align 8
  %attr15 = load %"Mem<i8[]>", %"Mem<i8[]>"* %attr10, align 8
  ret %"Mem<i8[]>" %attr15
}

define void @"Raw<i8[]>.release"(i8** %0) {
entry:
  %data = alloca i8**, align 8
  store i8** %0, i8*** %data, align 8
  %data1 = load i8**, i8*** %data, align 8
  %1 = bitcast i8** %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<i32>" @"Raw<i32>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i32>", align 8
  %attr13 = alloca %"Mem<i32>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i32>.err"*
  %attr4 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i32>.err"*
  %attr12 = load %"Mem<i32>", %"Mem<i32>"* %attr9, align 8
  ret %"Mem<i32>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i32>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to i32*
  %attr17 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %7, i32 0, i32 0
  store i32* %8, i32** %attr17, align 8
  %attr18 = load %"Mem<i32>", %"Mem<i32>"* %attr13, align 8
  ret %"Mem<i32>" %attr18
}

define %"Mem<i32>" @"Raw<i32>.copy"(i32* %0, i32* %1, i32 %2) {
entry:
  %dst = alloca i32*, align 8
  %src = alloca i32*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %attr10 = alloca %"Mem<i32>", align 8
  store i32* %0, i32** %dst, align 8
  store i32* %1, i32** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i32*, i32** %dst, align 8
  %4 = icmp eq i32* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i32*, i32** %src, align 8
  %6 = icmp eq i32* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i32>.err"*
  %attr6 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i32*, i32** %dst, align 8
  %9 = bitcast i32* %dst7 to i8*
  %src8 = load i32*, i32** %src, align 8
  %10 = bitcast i32* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<i32>.ok"*
  %dst13 = load i32*, i32** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32* %dst13, i32** %attr14, align 8
  %attr15 = load %"Mem<i32>", %"Mem<i32>"* %attr10, align 8
  ret %"Mem<i32>" %attr15
}

define void @"Raw<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 086 — array: indexed literal with holes, an enum index, and a u32 index

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32, %"Maybe<&Heap>" }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<i32>.ok" = type { i32* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}
%"Mem<i32>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i32Type = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.8 = private global [5 x i8] c"\1B[0m\00"
@str.9 = private global [5 x i8] c"\1B[1m\00"
@str.10 = private global [5 x i8] c"\1B[2m\00"
@str.11 = private global [6 x i8] c"\1B[31m\00"
@str.12 = private global [6 x i8] c"\1B[32m\00"
@str.13 = private global [6 x i8] c"\1B[33m\00"
@str.14 = private global [6 x i8] c"\1B[34m\00"
@str.15 = private global [6 x i8] c"\1B[35m\00"
@str.16 = private global [6 x i8] c"\1B[36m\00"
@str.17 = private global [6 x i8] c"\1B[37m\00"
@str.18 = private global [1 x i8] zeroinitializer
@str.19 = private global [2 x i8] c" \00"
@str.20 = private global [2 x i8] c" \00"
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [2 x i8] c" \00"
@str.23 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [23 x i8] c"%s%d%s%d%s%d%s%d%s%d%s\00", align 1
@str.24 = private global [4 x i8] c"add\00"
@str.25 = private global [4 x i8] c"mul\00"
@str.26 = private global [1 x i8] zeroinitializer
@str.27 = private global [2 x i8] c" \00"
@str.28 = private global [2 x i8] c" \00"
@str.29 = private global [2 x i8] c" \00"
@str.30 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [19 x i8] c"%s%d%s%s%s%s%s%s%s\00", align 1
@str.31 = private global [1 x i8] zeroinitializer
@str.32 = private global [2 x i8] c" \00"
@str.33 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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

define i8* @String.chars(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %nums = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  %words = alloca %"Array<String>", align 8
  %list2 = alloca %"Array<String>", align 8
  %copy = alloca %String, align 8
  %copy4 = alloca %String, align 8
  %wide = alloca %"Array<i32>", align 8
  %list7 = alloca %"Array<i32>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i32 2147483647, i32* @max.i32Type, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"operator[]=.5"(%"Array<i32>"* %list, i32 1, i32 10)
  call void @"operator[]=.5"(%"Array<i32>"* %list, i32 3, i32 40)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  store %"Array<i32>" %list1, %"Array<i32>"* %nums, align 8
  %5 = call i32 @"Array<i32>.size"(%"Array<i32>"* %nums)
  %6 = call i32* @"operator[].4"(%"Array<i32>"* %nums, i32 0)
  %7 = load i32, i32* %6, align 4
  %8 = load i32, i32* %6, align 4
  %9 = call i32* @"operator[].4"(%"Array<i32>"* %nums, i32 1)
  %10 = load i32, i32* %9, align 4
  %11 = load i32, i32* %9, align 4
  %12 = call i32* @"operator[].4"(%"Array<i32>"* %nums, i32 2)
  %13 = load i32, i32* %12, align 4
  %14 = load i32, i32* %12, align 4
  %15 = call i32* @"operator[].4"(%"Array<i32>"* %nums, i32 3)
  %16 = load i32, i32* %15, align 4
  %17 = load i32, i32* %15, align 4
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  %19 = add i32 %18, 1
  %20 = sext i32 %19 to i64
  %21 = call i8* @malloc(i64 %20)
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %21, i64 %20, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  call void @io.out(i8* %21)
  call void @free(i8* %21)
  store %"Array<String>" zeroinitializer, %"Array<String>"* %list2, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.24, i32 0, i32 0))
  %copy3 = load %String, %String* %copy, align 8
  call void @"operator[]="(%"Array<String>"* %list2, i32 0, %String %copy3)
  store %String zeroinitializer, %String* %copy4, align 8
  call void @"operator="(%String* %copy4, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.25, i32 0, i32 0))
  %copy5 = load %String, %String* %copy4, align 8
  call void @"operator[]="(%"Array<String>"* %list2, i32 2, %String %copy5)
  %list6 = load %"Array<String>", %"Array<String>"* %list2, align 8
  store %"Array<String>" %list6, %"Array<String>"* %words, align 8
  %23 = call i32 @"Array<String>.size"(%"Array<String>"* %words)
  %24 = call %String* @"operator[].2"(%"Array<String>"* %words, i32 0)
  %25 = load %String, %String* %24, align 8
  %26 = call i8* @String.chars(%String* %24)
  %27 = call %String* @"operator[].2"(%"Array<String>"* %words, i32 1)
  %28 = load %String, %String* %27, align 8
  %29 = call i8* @String.chars(%String* %27)
  %30 = call %String* @"operator[].2"(%"Array<String>"* %words, i32 2)
  %31 = load %String, %String* %30, align 8
  %32 = call i8* @String.chars(%String* %30)
  %33 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i32 %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0), i8* %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  %34 = add i32 %33, 1
  %35 = sext i32 %34 to i64
  %36 = call i8* @malloc(i64 %35)
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %36, i64 %35, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i32 %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0), i8* %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  call void @io.out(i8* %36)
  call void @free(i8* %36)
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list7, align 8
  call void @"operator[]=.6"(%"Array<i32>"* %list7, i64 2, i32 7)
  %list8 = load %"Array<i32>", %"Array<i32>"* %list7, align 8
  store %"Array<i32>" %list8, %"Array<i32>"* %wide, align 8
  %38 = call i32 @"Array<i32>.size"(%"Array<i32>"* %wide)
  %39 = call i32* @"operator[].4"(%"Array<i32>"* %wide, i32 2)
  %40 = load i32, i32* %39, align 4
  %41 = load i32, i32* %39, align 4
  %42 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.31, i32 0, i32 0), i32 %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0), i32 %41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  %43 = add i32 %42, 1
  %44 = sext i32 %43 to i64
  %45 = call i8* @malloc(i64 %44)
  %46 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %45, i64 %44, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.31, i32 0, i32 0), i32 %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0), i32 %41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  call void @io.out(i8* %45)
  call void @free(i8* %45)
  call void @operator.clean.7(%"Array<i32>"* %wide)
  call void @operator.clean.3(%"Array<String>"* %words)
  call void @operator.clean.7(%"Array<i32>"* %nums)
  call void @operator.clean.3(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.7063 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.7063, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.7063, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.706328 = load %HeapChunk*, %HeapChunk** %match.7063, align 8
  store %HeapChunk* %match.706328, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8538 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8538, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8538, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.853828 = load %String*, %String** %match.8538, align 8
  store %String* %match.853828, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
  ret void
}

define void @"Array<String>.resize"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %size = alloca i32, align 4
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<String>.reserve"(%"Array<String>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  %self9 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %access = getelementptr inbounds %String, %String* %attr11, i32 %attr14
  %4 = bitcast %String* %access to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %4)
  store %String zeroinitializer, %String* %access, align 8
  br label %loop

end:                                              ; preds = %loop
  %self15 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self15, i32 0, i32 1
  %size17 = load i32, i32* %size, align 4
  store i32 %size17, i32* %attr16, align 4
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

define i32 @"Array<String>.size"(%"Array<String>"* %0) {
entry:
  %self = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define %String* @"operator[].2"(%"Array<String>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<String>"*, align 8
  %index = alloca i32, align 4
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list1, i32 0, i32 0
  %attr2 = load %String*, %String** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %String, %String* %attr2, i32 %index3
  ret %String* %access
}

define void @"operator[]="(%"Array<String>"* %0, i32 %1, %String %2) {
entry:
  %list = alloca %"Array<String>"*, align 8
  %index = alloca i32, align 4
  %value = alloca %String, align 8
  %copy = alloca %String, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  store i32 %1, i32* %index, align 4
  store %String %2, %String* %value, align 8
  %index1 = load i32, i32* %index, align 4
  %3 = icmp slt i32 %index1, 0
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %4 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %4)
  ret void

end:                                              ; preds = %entry
  %index3 = load i32, i32* %index, align 4
  %list4 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %5 = icmp sge i32 %index3, %attr5
  br i1 %5, label %then6, label %end2

then6:                                            ; preds = %end
  %list7 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %index8 = load i32, i32* %index, align 4
  %6 = add i32 %index8, 1
  call void @"Array<String>.resize"(%"Array<String>"* %list7, i32 %6)
  br label %end2

end2:                                             ; preds = %then6, %end
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %index12 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %String, %String* %attr11, i32 %index12
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %value)
  %copy13 = load %String, %String* %copy, align 8
  store %String %copy13, %String* %access, align 8
  %7 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %7)
  ret void
}

define void @operator.clean.3(%"Array<String>"* %0) {
entry:
  %list = alloca %"Array<String>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i32>.grow"(%"Array<i32>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i32*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to i32*
  store i32* %7, i32** %grown, align 8
  %grown4 = load i32*, i32** %grown, align 8
  %8 = icmp eq i32* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i32*, i32** %grown, align 8
  %10 = bitcast i32* %grown9 to i8*
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %11 = bitcast i32* %attr12 to i8*
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %15 = bitcast i32* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %grown22 = load i32*, i32** %grown, align 8
  store i32* %grown22, i32** %attr21, align 8
  %self23 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i32*, align 8
  %match.11430 = alloca i32*, align 8
  %alloc.value = alloca %"Mem<i32>", align 8
  %ptr = alloca i32**, align 8
  %copy.value = alloca %"Mem<i32>", align 8
  %p = alloca i32**, align 8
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
  %self4 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i32>.grow"(%"Array<i32>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i32* null, i32** %match.11430, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 %capacity17)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %alloc.value, align 8
  store %"Mem<i32>" %6, %"Mem<i32>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %9, i32 0, i32 0
  store i32** %attr25, i32*** %ptr, align 8
  %ptr26 = load i32**, i32*** %ptr, align 8
  %ptr27 = load i32*, i32** %ptr26, align 8
  store i32* %ptr27, i32** %match.11430, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1143028 = load i32*, i32** %match.11430, align 8
  store i32* %match.1143028, i32** %grown, align 8
  %self30 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i32*, i32** %grown, align 8
  %self35 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self35, i32 0, i32 0
  %attr37 = load i32*, i32** %attr36, align 8
  %self38 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i32>" @"Raw<i32>.copy"(i32* %grown34, i32* %attr37, i32 %attr40)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %copy.value, align 8
  store %"Mem<i32>" %11, %"Mem<i32>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i32*, i32** %grown, align 8
  call void @"Raw<i32>.release"(i32* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i32>.ok"*
  store i32** null, i32*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32** %attr49, i32*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self50, i32 0, i32 0
  %attr52 = load i32*, i32** %attr51, align 8
  call void @"Raw<i32>.release"(i32* %attr52)
  %self53 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self53, i32 0, i32 0
  %grown55 = load i32*, i32** %grown, align 8
  store i32* %grown55, i32** %attr54, align 8
  %self56 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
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

define i32 @"Array<i32>.size"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32* @"operator[].4"(%"Array<i32>"* %0, i32 %1) {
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

define void @"operator[]=.5"(%"Array<i32>"* %0, i32 %1, i32 %2) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i32 %1, i32* %index, align 4
  store i32 %2, i32* %value, align 4
  %index1 = load i32, i32* %index, align 4
  %3 = icmp slt i32 %index1, 0
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index3 = load i32, i32* %index, align 4
  %list4 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %4 = icmp sge i32 %index3, %attr5
  br i1 %4, label %then6, label %end2

then6:                                            ; preds = %end
  %list7 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %index8 = load i32, i32* %index, align 4
  %5 = add i32 %index8, 1
  call void @"Array<i32>.resize"(%"Array<i32>"* %list7, i32 %5)
  br label %end2

end2:                                             ; preds = %then6, %end
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %index12 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr11, i32 %index12
  %value13 = load i32, i32* %value, align 4
  store i32 %value13, i32* %access, align 4
  ret void
}

define void @"operator[]=.6"(%"Array<i32>"* %0, i64 %1, i32 %2) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %index = alloca i64, align 8
  %value = alloca i32, align 4
  %at = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i64 %1, i64* %index, align 8
  store i32 %2, i32* %value, align 4
  %index1 = load i64, i64* %index, align 8
  %3 = icmp slt i64 %index1, 0
  %index2 = load i64, i64* %index, align 8
  %max.i32Type = load i32, i32* @max.i32Type, align 4
  %4 = sext i32 %max.i32Type to i64
  %5 = icmp sgt i64 %index2, %4
  %6 = or i1 %3, %5
  br i1 %6, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index3 = load i64, i64* %index, align 8
  %7 = trunc i64 %index3 to i32
  store i32 %7, i32* %at, align 4
  %at5 = load i32, i32* %at, align 4
  %list6 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sge i32 %at5, %attr7
  br i1 %8, label %then8, label %end4

then8:                                            ; preds = %end
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %at10 = load i32, i32* %at, align 4
  %9 = add i32 %at10, 1
  call void @"Array<i32>.resize"(%"Array<i32>"* %list9, i32 %9)
  br label %end4

end4:                                             ; preds = %then8, %end
  %list11 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr12 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list11, i32 0, i32 0
  %attr13 = load i32*, i32** %attr12, align 8
  %at14 = load i32, i32* %at, align 4
  %access = getelementptr inbounds i32, i32* %attr13, i32 %at14
  %value15 = load i32, i32* %value, align 4
  store i32 %value15, i32* %access, align 4
  ret void
}

define void @operator.clean.7(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %3 = bitcast i32* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %5 = bitcast i32* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<i32>" @"Raw<i32>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i32>", align 8
  %attr13 = alloca %"Mem<i32>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i32>.err"*
  %attr4 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i32>.err"*
  %attr12 = load %"Mem<i32>", %"Mem<i32>"* %attr9, align 8
  ret %"Mem<i32>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i32>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to i32*
  %attr17 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %7, i32 0, i32 0
  store i32* %8, i32** %attr17, align 8
  %attr18 = load %"Mem<i32>", %"Mem<i32>"* %attr13, align 8
  ret %"Mem<i32>" %attr18
}

define %"Mem<i32>" @"Raw<i32>.copy"(i32* %0, i32* %1, i32 %2) {
entry:
  %dst = alloca i32*, align 8
  %src = alloca i32*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %attr10 = alloca %"Mem<i32>", align 8
  store i32* %0, i32** %dst, align 8
  store i32* %1, i32** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i32*, i32** %dst, align 8
  %4 = icmp eq i32* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i32*, i32** %src, align 8
  %6 = icmp eq i32* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i32>.err"*
  %attr6 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i32*, i32** %dst, align 8
  %9 = bitcast i32* %dst7 to i8*
  %src8 = load i32*, i32** %src, align 8
  %10 = bitcast i32* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<i32>.ok"*
  %dst13 = load i32*, i32** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32* %dst13, i32** %attr14, align 8
  %attr15 = load %"Mem<i32>", %"Mem<i32>"* %attr10, align 8
  ret %"Mem<i32>" %attr15
}

define void @"Raw<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 087 — array: indexed literal as an argument, a return, and an assignment

```llvm
%"Array<String>" = type { %String*, i32, i32, %"Maybe<&Heap>" }
%String = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Maybe<&Heap>" = type { i32, [1 x i64] }
%Heap = type { %"Array<HeapChunk>", i32, i1 }
%"Array<HeapChunk>" = type { %HeapChunk*, i32, i32, %"Maybe<&Heap>" }
%HeapChunk = type { i8*, i32, i32 }
%"Mem<i8>" = type { i32, [1 x i64] }
%"Mem<i8>.ok" = type { i8* }
%"Mem<char>" = type { i32, [1 x i64] }
%"Maybe<&Heap>.some" = type { %Heap* }
%"Mem<char>.ok" = type { i8* }
%Range = type { i32, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32, %"Maybe<&Heap>" }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<i32>.ok" = type { i32* }
%"Mem<HeapChunk>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}
%"Mem<i32>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@cstd.S_IRUSR = global i32 0
@cstd.S_IWUSR = global i32 0
@max.i256Type = global i256 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@str.9 = private global [5 x i8] c"\1B[0m\00"
@str.10 = private global [5 x i8] c"\1B[1m\00"
@str.11 = private global [5 x i8] c"\1B[2m\00"
@str.12 = private global [6 x i8] c"\1B[31m\00"
@str.13 = private global [6 x i8] c"\1B[32m\00"
@str.14 = private global [6 x i8] c"\1B[33m\00"
@str.15 = private global [6 x i8] c"\1B[34m\00"
@str.16 = private global [6 x i8] c"\1B[35m\00"
@str.17 = private global [6 x i8] c"\1B[36m\00"
@str.18 = private global [6 x i8] c"\1B[37m\00"
@str.19 = private global [1 x i8] zeroinitializer
@str.20 = private global [2 x i8] c" \00"
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

define void @Heap.addChunk(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %need = alloca i32, align 4
  %cap = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %attr15 = alloca %HeapChunk, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %need, align 4
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %cap, align 4
  %need3 = load i32, i32* %need, align 4
  %cap4 = load i32, i32* %cap, align 4
  %2 = icmp sgt i32 %need3, %cap4
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %need5 = load i32, i32* %need, align 4
  store i32 %need5, i32* %cap, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %cap6 = load i32, i32* %cap, align 4
  %3 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %cap6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %3, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %4 = icmp eq i32 %attr8, 0
  br i1 %4, label %then10, label %elif

then10:                                           ; preds = %end
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %5, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %self13 = load %Heap*, %Heap** %self, align 8
  %attr14 = getelementptr inbounds %Heap, %Heap* %self13, i32 0, i32 0
  store %HeapChunk zeroinitializer, %HeapChunk* %attr15, align 8
  %p16 = load i8**, i8*** %p, align 8
  %p17 = load i8*, i8** %p16, align 8
  %attr18 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 0
  store i8* %p17, i8** %attr18, align 8
  %cap19 = load i32, i32* %cap, align 4
  %attr20 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 1
  store i32 %cap19, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %HeapChunk, %HeapChunk* %attr15, i32 0, i32 2
  store i32 0, i32* %attr21, align 4
  %attr22 = load %HeapChunk, %HeapChunk* %attr15, align 8
  call void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %attr14, %HeapChunk %attr22)
  br label %end9

elif:                                             ; preds = %end
  %6 = icmp eq i32 %attr8, 1
  br i1 %6, label %then23, label %end9

then23:                                           ; preds = %elif
  ret void

end9:                                             ; preds = %elif, %then10
  ret void
}

define i8* @Heap.alloc(%Heap* %0, i32 %1) {
entry:
  %self = alloca %Heap*, align 8
  %bytes = alloca i32, align 4
  %alloc.value = alloca %"Mem<i8>", align 8
  %p = alloca i8**, align 8
  %i = alloca i32, align 4
  %pad = alloca i32, align 4
  %start = alloca i32, align 4
  store %Heap* %0, %Heap** %self, align 8
  store i32 %1, i32* %bytes, align 4
  %bytes1 = load i32, i32* %bytes, align 4
  %2 = icmp sle i32 %bytes1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i8* null

end:                                              ; preds = %entry
  %self3 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self3, i32 0, i32 2
  %attr4 = load i1, i1* %attr, align 1
  %3 = xor i1 %attr4, true
  br i1 %3, label %then5, label %end2

then5:                                            ; preds = %end
  %bytes6 = load i32, i32* %bytes, align 4
  %4 = call %"Mem<i8>" @"Raw<i8>.alloc"(i32 %bytes6)
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %alloc.value, align 8
  store %"Mem<i8>" %4, %"Mem<i8>"* %alloc.value, align 8
  %attr7 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp eq i32 %attr8, 0
  br i1 %5, label %then10, label %elif

then10:                                           ; preds = %then5
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %alloc.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.ok"*
  store i8** null, i8*** %p, align 8
  %attr12 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %6, i32 0, i32 0
  store i8** %attr12, i8*** %p, align 8
  %p13 = load i8**, i8*** %p, align 8
  %p14 = load i8*, i8** %p13, align 8
  ret i8* %p14

elif:                                             ; preds = %then5
  %7 = icmp eq i32 %attr8, 1
  br i1 %7, label %then15, label %end9

then15:                                           ; preds = %elif
  ret i8* null

end9:                                             ; preds = %elif
  br label %end2

end2:                                             ; preds = %end9, %end
  %self17 = load %Heap*, %Heap** %self, align 8
  %attr18 = getelementptr inbounds %Heap, %Heap* %self17, i32 0, i32 0
  %attr19 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr18, i32 0, i32 1
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 0
  br i1 %8, label %then21, label %end16

then21:                                           ; preds = %end2
  %self22 = load %Heap*, %Heap** %self, align 8
  %bytes23 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self22, i32 %bytes23)
  br label %end16

end16:                                            ; preds = %then21, %end2
  %self25 = load %Heap*, %Heap** %self, align 8
  %attr26 = getelementptr inbounds %Heap, %Heap* %self25, i32 0, i32 0
  %attr27 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %9 = icmp eq i32 %attr28, 0
  br i1 %9, label %then29, label %end24

then29:                                           ; preds = %end16
  ret i8* null

end24:                                            ; preds = %end16
  %self30 = load %Heap*, %Heap** %self, align 8
  %attr31 = getelementptr inbounds %Heap, %Heap* %self30, i32 0, i32 0
  %attr32 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr31, i32 0, i32 1
  %attr33 = load i32, i32* %attr32, align 4
  %10 = sub i32 %attr33, 1
  store i32 %10, i32* %i, align 4
  %self34 = load %Heap*, %Heap** %self, align 8
  %attr35 = getelementptr inbounds %Heap, %Heap* %self34, i32 0, i32 0
  %i36 = load i32, i32* %i, align 4
  %11 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr35, i32 %i36)
  %12 = load %HeapChunk, %HeapChunk* %11, align 8
  %attr37 = getelementptr inbounds %HeapChunk, %HeapChunk* %11, i32 0, i32 2
  %attr38 = load i32, i32* %attr37, align 4
  %13 = srem i32 %attr38, 8
  %14 = sub i32 8, %13
  %15 = srem i32 %14, 8
  store i32 %15, i32* %pad, align 4
  %self40 = load %Heap*, %Heap** %self, align 8
  %attr41 = getelementptr inbounds %Heap, %Heap* %self40, i32 0, i32 0
  %i42 = load i32, i32* %i, align 4
  %16 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr41, i32 %i42)
  %17 = load %HeapChunk, %HeapChunk* %16, align 8
  %attr43 = getelementptr inbounds %HeapChunk, %HeapChunk* %16, i32 0, i32 2
  %attr44 = load i32, i32* %attr43, align 4
  %pad45 = load i32, i32* %pad, align 4
  %18 = add i32 %attr44, %pad45
  %bytes46 = load i32, i32* %bytes, align 4
  %19 = add i32 %18, %bytes46
  %self47 = load %Heap*, %Heap** %self, align 8
  %attr48 = getelementptr inbounds %Heap, %Heap* %self47, i32 0, i32 0
  %i49 = load i32, i32* %i, align 4
  %20 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr48, i32 %i49)
  %21 = load %HeapChunk, %HeapChunk* %20, align 8
  %attr50 = getelementptr inbounds %HeapChunk, %HeapChunk* %20, i32 0, i32 1
  %attr51 = load i32, i32* %attr50, align 4
  %22 = icmp sgt i32 %19, %attr51
  br i1 %22, label %then52, label %end39

then52:                                           ; preds = %end24
  %self53 = load %Heap*, %Heap** %self, align 8
  %bytes54 = load i32, i32* %bytes, align 4
  call void @Heap.addChunk(%Heap* %self53, i32 %bytes54)
  %self55 = load %Heap*, %Heap** %self, align 8
  %attr56 = getelementptr inbounds %Heap, %Heap* %self55, i32 0, i32 0
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr56, i32 0, i32 1
  %attr58 = load i32, i32* %attr57, align 4
  %23 = sub i32 %attr58, 1
  store i32 %23, i32* %i, align 4
  store i32 0, i32* %pad, align 4
  %self60 = load %Heap*, %Heap** %self, align 8
  %attr61 = getelementptr inbounds %Heap, %Heap* %self60, i32 0, i32 0
  %attr62 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %attr61, i32 0, i32 1
  %attr63 = load i32, i32* %attr62, align 4
  %24 = icmp eq i32 %attr63, 0
  br i1 %24, label %then64, label %end59

then64:                                           ; preds = %then52
  ret i8* null

end59:                                            ; preds = %then52
  br label %end39

end39:                                            ; preds = %end59, %end24
  %self65 = load %Heap*, %Heap** %self, align 8
  %attr66 = getelementptr inbounds %Heap, %Heap* %self65, i32 0, i32 0
  %i67 = load i32, i32* %i, align 4
  %25 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr66, i32 %i67)
  %26 = load %HeapChunk, %HeapChunk* %25, align 8
  %attr68 = getelementptr inbounds %HeapChunk, %HeapChunk* %25, i32 0, i32 2
  %pad69 = load i32, i32* %pad, align 4
  %attr70 = load i32, i32* %attr68, align 4
  %27 = add i32 %attr70, %pad69
  store i32 %27, i32* %attr68, align 4
  %self71 = load %Heap*, %Heap** %self, align 8
  %attr72 = getelementptr inbounds %Heap, %Heap* %self71, i32 0, i32 0
  %i73 = load i32, i32* %i, align 4
  %28 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr72, i32 %i73)
  %29 = load %HeapChunk, %HeapChunk* %28, align 8
  %attr74 = getelementptr inbounds %HeapChunk, %HeapChunk* %28, i32 0, i32 2
  %attr75 = load i32, i32* %attr74, align 4
  store i32 %attr75, i32* %start, align 4
  %self76 = load %Heap*, %Heap** %self, align 8
  %attr77 = getelementptr inbounds %Heap, %Heap* %self76, i32 0, i32 0
  %i78 = load i32, i32* %i, align 4
  %30 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr77, i32 %i78)
  %31 = load %HeapChunk, %HeapChunk* %30, align 8
  %attr79 = getelementptr inbounds %HeapChunk, %HeapChunk* %30, i32 0, i32 2
  %bytes80 = load i32, i32* %bytes, align 4
  %attr81 = load i32, i32* %attr79, align 4
  %32 = add i32 %attr81, %bytes80
  store i32 %32, i32* %attr79, align 4
  %self82 = load %Heap*, %Heap** %self, align 8
  %attr83 = getelementptr inbounds %Heap, %Heap* %self82, i32 0, i32 0
  %i84 = load i32, i32* %i, align 4
  %33 = call %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %attr83, i32 %i84)
  %34 = load %HeapChunk, %HeapChunk* %33, align 8
  %attr85 = getelementptr inbounds %HeapChunk, %HeapChunk* %33, i32 0, i32 0
  %attr86 = load i8*, i8** %attr85, align 8
  %start87 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr86, i32 %start87
  ret i8* %access
}

define void @Heap.free(%Heap* %0, i8* %1) {
entry:
  %self = alloca %Heap*, align 8
  %data = alloca i8*, align 8
  store %Heap* %0, %Heap** %self, align 8
  store i8* %1, i8** %data, align 8
  %self1 = load %Heap*, %Heap** %self, align 8
  %attr = getelementptr inbounds %Heap, %Heap* %self1, i32 0, i32 2
  %attr2 = load i1, i1* %attr, align 1
  %data3 = load i8*, i8** %data, align 8
  %2 = icmp eq i8* %data3, null
  %3 = or i1 %attr2, %2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %data4 = load i8*, i8** %data, align 8
  call void @"Raw<i8>.release"(i8* %data4)
  ret void
}

define void @String.grow(%String* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  store i8* %6, i8** %grown, align 8
  %grown4 = load i8*, i8** %grown, align 8
  %7 = icmp eq i8* %grown4, null
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %8 = icmp sgt i32 %attr7, 0
  br i1 %8, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i8*, i8** %grown, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %String*, %String** %self, align 8
  %attr14 = getelementptr inbounds %String, %String* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %9 = sext i32 %attr15 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %grown9, i8* %attr12, i64 %10)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  call void @Heap.free(%Heap* %h16, i8* %attr19)
  %self20 = load %String*, %String** %self, align 8
  %attr21 = getelementptr inbounds %String, %String* %self20, i32 0, i32 0
  %grown22 = load i8*, i8** %grown, align 8
  store i8* %grown22, i8** %attr21, align 8
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i8*, align 8
  %match.1137 = alloca i8*, align 8
  %alloc.value = alloca %"Mem<char>", align 8
  %ptr = alloca i8**, align 8
  %copy.value = alloca %"Mem<char>", align 8
  %p = alloca i8**, align 8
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
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %String*, %String** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @String.grow(%String* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i8* null, i8** %match.1137, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<char>" @"Raw<char>.alloc"(i32 %capacity17)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %6, %"Mem<char>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<char>.ok"*
  store i8** null, i8*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %9, i32 0, i32 0
  store i8** %attr25, i8*** %ptr, align 8
  %ptr26 = load i8**, i8*** %ptr, align 8
  %ptr27 = load i8*, i8** %ptr26, align 8
  store i8* %ptr27, i8** %match.1137, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113728 = load i8*, i8** %match.1137, align 8
  store i8* %match.113728, i8** %grown, align 8
  %self30 = load %String*, %String** %self, align 8
  %attr31 = getelementptr inbounds %String, %String* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i8*, i8** %grown, align 8
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 0
  %attr37 = load i8*, i8** %attr36, align 8
  %self38 = load %String*, %String** %self, align 8
  %attr39 = getelementptr inbounds %String, %String* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<char>" @"Raw<char>.copy"(i8* %grown34, i8* %attr37, i32 %attr40)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %11, %"Mem<char>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i8*, i8** %grown, align 8
  call void @"Raw<char>.release"(i8* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %14, i32 0, i32 0
  store i8** %attr49, i8*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %String*, %String** %self, align 8
  %attr51 = getelementptr inbounds %String, %String* %self50, i32 0, i32 0
  %attr52 = load i8*, i8** %attr51, align 8
  call void @"Raw<char>.release"(i8* %attr52)
  %self53 = load %String*, %String** %self, align 8
  %attr54 = getelementptr inbounds %String, %String* %self53, i32 0, i32 0
  %grown55 = load i8*, i8** %grown, align 8
  store i8* %grown55, i8** %attr54, align 8
  %self56 = load %String*, %String** %self, align 8
  %attr57 = getelementptr inbounds %String, %String* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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

define %String @String.new(i8* %0) {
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
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = call %Range @Range.new(i32 0, i32 %count3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %4, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %5 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load i8*, i8** %right, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %right5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access7)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  call void @String.clear(%String* %left1)
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = call %Range @Range.new(i32 0, i32 %attr3)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %2, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %3 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Range @Range.new(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 1, i32* %attr5, align 4
  %attr6 = load %Range, %Range* %attr, align 4
  store %Range %attr6, %Range* %r, align 4
  %stop7 = load i32, i32* %stop, align 4
  %start8 = load i32, i32* %start, align 4
  %2 = icmp slt i32 %stop7, %start8
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr9 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %attr9, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r10 = load %Range, %Range* %r, align 4
  ret %Range %r10
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %r = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %n = alloca i32*, align 8
  %at = alloca i32, align 4
  store %Range* %0, %Range** %r, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %n, align 8
  %r1 = load %Range*, %Range** %r, align 8
  %attr = getelementptr inbounds %Range, %Range* %r1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %r5 = load %Range*, %Range** %r, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %r5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = mul i32 %i4, %attr7
  %4 = add i32 %attr2, %3
  store i32 %4, i32* %at, align 4
  %r8 = load %Range*, %Range** %r, align 8
  %attr9 = getelementptr inbounds %Range, %Range* %r8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %5 = icmp sgt i32 %attr10, 0
  %at11 = load i32, i32* %at, align 4
  %r12 = load %Range*, %Range** %r, align 8
  %attr13 = getelementptr inbounds %Range, %Range* %r12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sge i32 %at11, %attr14
  %7 = and i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %r16 = load %Range*, %Range** %r, align 8
  %attr17 = getelementptr inbounds %Range, %Range* %r16, i32 0, i32 2
  %attr18 = load i32, i32* %attr17, align 4
  %8 = icmp slt i32 %attr18, 0
  %at19 = load i32, i32* %at, align 4
  %r20 = load %Range*, %Range** %r, align 8
  %attr21 = getelementptr inbounds %Range, %Range* %r20, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %9 = icmp sle i32 %at19, %attr22
  %10 = and i1 %8, %9
  br i1 %10, label %then23, label %end15

then23:                                           ; preds = %end
  ret i1 false

end15:                                            ; preds = %end
  %n24 = load i32*, i32** %n, align 8
  %at25 = load i32, i32* %at, align 4
  store i32 %at25, i32* %n24, align 4
  %i26 = load i32*, i32** %i, align 8
  %i27 = load i32, i32* %i26, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i26, align 4
  ret i1 true
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %"Array<String>" @os.args() {
entry:
  %res = alloca %"Array<String>", align 8
  %new.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<String>" zeroinitializer, %"Array<String>"* %res, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  %0 = call %Range @Range.new(i32 0, i32 %ura.argc)
  store %Range zeroinitializer, %Range* %new.value, align 4
  store %Range %0, %Range* %new.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %new.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %ura.argv = load i8**, i8*** @ura.argv, align 8
  %i1 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8*, i8** %ura.argv, i32 %i1
  %access2 = load i8*, i8** %access, align 8
  %2 = call %String @String.new(i8* %access2)
  call void @"Array<String>.push"(%"Array<String>"* %res, %String %2)
  br label %loop

end:                                              ; preds = %loop
  %res3 = load %"Array<String>", %"Array<String>"* %res, align 8
  ret %"Array<String>" %res3
}

define void @show(%"Array<i32>" %0) {
entry:
  %nums = alloca %"Array<i32>", align 8
  store %"Array<i32>" %0, %"Array<i32>"* %nums, align 8
  %1 = call i32 @"Array<i32>.size"(%"Array<i32>"* %nums)
  %2 = call i32* @"operator[].3"(%"Array<i32>"* %nums, i32 0)
  %3 = load i32, i32* %2, align 4
  %4 = load i32, i32* %2, align 4
  %5 = call i32* @"operator[].3"(%"Array<i32>"* %nums, i32 2)
  %6 = load i32, i32* %5, align 4
  %7 = load i32, i32* %5, align 4
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i32 %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  call void @operator.clean.4(%"Array<i32>"* %nums)
  ret void
}

define %"Array<i32>" @make() {
entry:
  %list = alloca %"Array<i32>", align 8
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"operator[]="(%"Array<i32>"* %list, i32 0, i32 4)
  call void @"operator[]="(%"Array<i32>"* %list, i32 2, i32 9)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  ret %"Array<i32>" %list1
}

define i32 @main(i32 %0, i8** %1) {
entry:
  %nums = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %2 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %3 = call %"Array<String>" @os.args()
  store %"Array<String>" %3, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %4 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  %5 = call %"Array<i32>" @make()
  call void @show(%"Array<i32>" %5)
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %nums, align 8
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"operator[]="(%"Array<i32>"* %list, i32 1, i32 8)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  call void @operator.clean.4(%"Array<i32>"* %nums)
  store %"Array<i32>" %list1, %"Array<i32>"* %nums, align 8
  %6 = call i32 @"Array<i32>.size"(%"Array<i32>"* %nums)
  %7 = call i32* @"operator[].3"(%"Array<i32>"* %nums, i32 0)
  %8 = load i32, i32* %7, align 4
  %9 = load i32, i32* %7, align 4
  %10 = call i32* @"operator[].3"(%"Array<i32>"* %nums, i32 1)
  %11 = load i32, i32* %10, align 4
  %12 = load i32, i32* %10, align 4
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  call void @operator.clean.4(%"Array<i32>"* %nums)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 0
}

define void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %HeapChunk*, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %HeapChunk*
  store %HeapChunk* %7, %HeapChunk** %grown, align 8
  %grown4 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %8 = icmp eq %HeapChunk* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %10 = bitcast %HeapChunk* %grown9 to i8*
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %11 = bitcast %HeapChunk* %attr12 to i8*
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 0
  %attr19 = load %HeapChunk*, %HeapChunk** %attr18, align 8
  %15 = bitcast %HeapChunk* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self20, i32 0, i32 0
  %grown22 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown22, %HeapChunk** %attr21, align 8
  %self23 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %HeapChunk*, align 8
  %match.7017 = alloca %HeapChunk*, align 8
  %alloc.value = alloca %"Mem<HeapChunk>", align 8
  %ptr = alloca %HeapChunk**, align 8
  %copy.value = alloca %"Mem<HeapChunk>", align 8
  %p = alloca %HeapChunk**, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self4 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<HeapChunk>.grow"(%"Array<HeapChunk>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %HeapChunk* null, %HeapChunk** %match.7017, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %capacity17)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %alloc.value, align 8
  store %"Mem<HeapChunk>" %6, %"Mem<HeapChunk>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %9, i32 0, i32 0
  store %HeapChunk** %attr25, %HeapChunk*** %ptr, align 8
  %ptr26 = load %HeapChunk**, %HeapChunk*** %ptr, align 8
  %ptr27 = load %HeapChunk*, %HeapChunk** %ptr26, align 8
  store %HeapChunk* %ptr27, %HeapChunk** %match.7017, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.701728 = load %HeapChunk*, %HeapChunk** %match.7017, align 8
  store %HeapChunk* %match.701728, %HeapChunk** %grown, align 8
  %self30 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %HeapChunk*, %HeapChunk** %grown, align 8
  %self35 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self35, i32 0, i32 0
  %attr37 = load %HeapChunk*, %HeapChunk** %attr36, align 8
  %self38 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %grown34, %HeapChunk* %attr37, i32 %attr40)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %copy.value, align 8
  store %"Mem<HeapChunk>" %11, %"Mem<HeapChunk>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %HeapChunk*, %HeapChunk** %grown, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<HeapChunk>.ok"*
  store %HeapChunk** null, %HeapChunk*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk** %attr49, %HeapChunk*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self50, i32 0, i32 0
  %attr52 = load %HeapChunk*, %HeapChunk** %attr51, align 8
  call void @"Raw<HeapChunk>.release"(%HeapChunk* %attr52)
  %self53 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self53, i32 0, i32 0
  %grown55 = load %HeapChunk*, %HeapChunk** %grown, align 8
  store %HeapChunk* %grown55, %HeapChunk** %attr54, align 8
  %self56 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
}

define void @"Array<HeapChunk>.push"(%"Array<HeapChunk>"* %0, %HeapChunk %1) {
entry:
  %self = alloca %"Array<HeapChunk>"*, align 8
  %value = alloca %HeapChunk, align 8
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %self, align 8
  store %HeapChunk %1, %HeapChunk* %value, align 8
  %self1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %self7 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<HeapChunk>.reserve"(%"Array<HeapChunk>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self10, i32 0, i32 0
  %attr12 = load %HeapChunk*, %HeapChunk** %attr11, align 8
  %self13 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr12, i32 %attr15
  %value16 = load %HeapChunk, %HeapChunk* %value, align 8
  store %HeapChunk %value16, %HeapChunk* %access, align 8
  %self17 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define %HeapChunk* @"operator[]"(%"Array<HeapChunk>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<HeapChunk>"*, align 8
  %index = alloca i32, align 4
  store %"Array<HeapChunk>"* %0, %"Array<HeapChunk>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<HeapChunk>"*, %"Array<HeapChunk>"** %list, align 8
  %attr = getelementptr inbounds %"Array<HeapChunk>", %"Array<HeapChunk>"* %list1, i32 0, i32 0
  %attr2 = load %HeapChunk*, %HeapChunk** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %HeapChunk, %HeapChunk* %attr2, i32 %index3
  ret %HeapChunk* %access
}

define %"Mem<i8>" @"Raw<i8>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i8>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i8>", align 8
  %attr13 = alloca %"Mem<i8>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i8>.err"*
  %attr4 = load %"Mem<i8>", %"Mem<i8>"* %attr, align 8
  ret %"Mem<i8>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i8>.err"*
  %attr12 = load %"Mem<i8>", %"Mem<i8>"* %attr9, align 8
  ret %"Mem<i8>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i8>" zeroinitializer, %"Mem<i8>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i8>", %"Mem<i8>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i8>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<i8>.ok", %"Mem<i8>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<i8>", %"Mem<i8>"* %attr13, align 8
  ret %"Mem<i8>" %attr18
}

define void @"Raw<i8>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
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
  %h = alloca %Heap**, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  call void @"Array<char>.clear"(%"Array<char>"* %list1)
  %list2 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list9, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  call void @Heap.free(%Heap* %h8, i8* %attr11)
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr4, 0
  br i1 %3, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  call void @free(i8* %attr15)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<String>.grow"(%"Array<String>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca %String*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to %String*
  store %String* %7, %String** %grown, align 8
  %grown4 = load %String*, %String** %grown, align 8
  %8 = icmp eq %String* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load %String*, %String** %grown, align 8
  %10 = bitcast %String* %grown9 to i8*
  %self10 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self10, i32 0, i32 0
  %attr12 = load %String*, %String** %attr11, align 8
  %11 = bitcast %String* %attr12 to i8*
  %self13 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 0
  %attr19 = load %String*, %String** %attr18, align 8
  %15 = bitcast %String* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self20, i32 0, i32 0
  %grown22 = load %String*, %String** %grown, align 8
  store %String* %grown22, %String** %attr21, align 8
  %self23 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<String>.reserve"(%"Array<String>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<String>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca %String*, align 8
  %match.8492 = alloca %String*, align 8
  %alloc.value = alloca %"Mem<String>", align 8
  %ptr = alloca %String**, align 8
  %copy.value = alloca %"Mem<String>", align 8
  %p = alloca %String**, align 8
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
  %self4 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<String>.grow"(%"Array<String>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store %String* null, %String** %match.8492, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<String>" @"Raw<String>.alloc"(i32 %capacity17)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %6, %"Mem<String>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<String>.ok"*
  store %String** null, %String*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %9, i32 0, i32 0
  store %String** %attr25, %String*** %ptr, align 8
  %ptr26 = load %String**, %String*** %ptr, align 8
  %ptr27 = load %String*, %String** %ptr26, align 8
  store %String* %ptr27, %String** %match.8492, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.849228 = load %String*, %String** %match.8492, align 8
  store %String* %match.849228, %String** %grown, align 8
  %self30 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load %String*, %String** %grown, align 8
  %self35 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self35, i32 0, i32 0
  %attr37 = load %String*, %String** %attr36, align 8
  %self38 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<String>" @"Raw<String>.copy"(%String* %grown34, %String* %attr37, i32 %attr40)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %11, %"Mem<String>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load %String*, %String** %grown, align 8
  call void @"Raw<String>.release"(%String* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String** %attr49, %String*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self50, i32 0, i32 0
  %attr52 = load %String*, %String** %attr51, align 8
  call void @"Raw<String>.release"(%String* %attr52)
  %self53 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self53, i32 0, i32 0
  %grown55 = load %String*, %String** %grown, align 8
  store %String* %grown55, %String** %attr54, align 8
  %self56 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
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
  store %String %copy16, %String* %access, align 8
  %self17 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  %6 = bitcast %String* %value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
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
  %h = alloca %Heap**, align 8
  store %"Array<String>"* %0, %"Array<String>"** %list, align 8
  %list1 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  call void @"Array<String>.clear"(%"Array<String>"* %list1)
  %list2 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list9, i32 0, i32 0
  %attr11 = load %String*, %String** %attr10, align 8
  %3 = bitcast %String* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<String>"*, %"Array<String>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<String>", %"Array<String>"* %list13, i32 0, i32 0
  %attr15 = load %String*, %String** %attr14, align 8
  %5 = bitcast %String* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define void @"Array<i32>.grow"(%"Array<i32>"* %0, %Heap* %1, i32 %2) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap*, align 8
  %capacity = alloca i32, align 4
  %bytes = alloca i32, align 4
  %grown = alloca i32*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  store %Heap* %1, %Heap** %h, align 8
  store i32 %2, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity1 to i64
  %4 = mul i64 %3, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %5 = trunc i64 %4 to i32
  store i32 %5, i32* %bytes, align 4
  %h2 = load %Heap*, %Heap** %h, align 8
  %bytes3 = load i32, i32* %bytes, align 4
  %6 = call i8* @Heap.alloc(%Heap* %h2, i32 %bytes3)
  %7 = bitcast i8* %6 to i32*
  store i32* %7, i32** %grown, align 8
  %grown4 = load i32*, i32** %grown, align 8
  %8 = icmp eq i32* %grown4, null
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self6 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self6, i32 0, i32 1
  %attr7 = load i32, i32* %attr, align 4
  %9 = icmp sgt i32 %attr7, 0
  br i1 %9, label %then8, label %end5

then8:                                            ; preds = %end
  %grown9 = load i32*, i32** %grown, align 8
  %10 = bitcast i32* %grown9 to i8*
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %11 = bitcast i32* %attr12 to i8*
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %12 = sext i32 %attr15 to i64
  %13 = mul i64 %12, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %14 = call i8* @memcpy(i8* %10, i8* %11, i64 %13)
  br label %end5

end5:                                             ; preds = %then8, %end
  %h16 = load %Heap*, %Heap** %h, align 8
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %15 = bitcast i32* %attr19 to i8*
  call void @Heap.free(%Heap* %h16, i8* %15)
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %grown22 = load i32*, i32** %grown, align 8
  store i32* %grown22, i32** %attr21, align 8
  %self23 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self23, i32 0, i32 2
  %capacity25 = load i32, i32* %capacity, align 4
  store i32 %capacity25, i32* %attr24, align 4
  ret void
}

define void @"Array<i32>.reserve"(%"Array<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %capacity = alloca i32, align 4
  %h = alloca %Heap**, align 8
  %grown = alloca i32*, align 8
  %match.11384 = alloca i32*, align 8
  %alloc.value = alloca %"Mem<i32>", align 8
  %ptr = alloca i32**, align 8
  %copy.value = alloca %"Mem<i32>", align 8
  %p = alloca i32**, align 8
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
  %self4 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr5 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self4, i32 0, i32 3
  %attr6 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %elif

then9:                                            ; preds = %end
  %attr10 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr5, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr10 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr11 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %4, i32 0, i32 0
  store %Heap** %attr11, %Heap*** %h, align 8
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %h13 = load %Heap**, %Heap*** %h, align 8
  %h14 = load %Heap*, %Heap** %h13, align 8
  %capacity15 = load i32, i32* %capacity, align 4
  call void @"Array<i32>.grow"(%"Array<i32>"* %self12, %Heap* %h14, i32 %capacity15)
  ret void

elif:                                             ; preds = %end
  %5 = icmp eq i32 %attr7, 0
  br i1 %5, label %then16, label %end8

then16:                                           ; preds = %elif
  br label %end8

end8:                                             ; preds = %then16, %elif
  store i32* null, i32** %match.11384, align 8
  %capacity17 = load i32, i32* %capacity, align 4
  %6 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 %capacity17)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %alloc.value, align 8
  store %"Mem<i32>" %6, %"Mem<i32>"* %alloc.value, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %7 = icmp eq i32 %attr19, 1
  br i1 %7, label %then21, label %elif22

then21:                                           ; preds = %end8
  ret void

elif22:                                           ; preds = %end8
  %8 = icmp eq i32 %attr19, 0
  br i1 %8, label %then23, label %end20

then23:                                           ; preds = %elif22
  %attr24 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr24 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr25 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %9, i32 0, i32 0
  store i32** %attr25, i32*** %ptr, align 8
  %ptr26 = load i32**, i32*** %ptr, align 8
  %ptr27 = load i32*, i32** %ptr26, align 8
  store i32* %ptr27, i32** %match.11384, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1138428 = load i32*, i32** %match.11384, align 8
  store i32* %match.1138428, i32** %grown, align 8
  %self30 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr31 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self30, i32 0, i32 1
  %attr32 = load i32, i32* %attr31, align 4
  %10 = icmp sgt i32 %attr32, 0
  br i1 %10, label %then33, label %end29

then33:                                           ; preds = %end20
  %grown34 = load i32*, i32** %grown, align 8
  %self35 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr36 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self35, i32 0, i32 0
  %attr37 = load i32*, i32** %attr36, align 8
  %self38 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr39 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %11 = call %"Mem<i32>" @"Raw<i32>.copy"(i32* %grown34, i32* %attr37, i32 %attr40)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %copy.value, align 8
  store %"Mem<i32>" %11, %"Mem<i32>"* %copy.value, align 8
  %attr41 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %12 = icmp eq i32 %attr42, 1
  br i1 %12, label %then44, label %elif45

then44:                                           ; preds = %then33
  %grown46 = load i32*, i32** %grown, align 8
  call void @"Raw<i32>.release"(i32* %grown46)
  ret void

elif45:                                           ; preds = %then33
  %13 = icmp eq i32 %attr42, 0
  br i1 %13, label %then47, label %end43

then47:                                           ; preds = %elif45
  %attr48 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr48 to %"Mem<i32>.ok"*
  store i32** null, i32*** %p, align 8
  %attr49 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32** %attr49, i32*** %p, align 8
  br label %end43

end43:                                            ; preds = %then47, %elif45
  br label %end29

end29:                                            ; preds = %end43, %end20
  %self50 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr51 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self50, i32 0, i32 0
  %attr52 = load i32*, i32** %attr51, align 8
  call void @"Raw<i32>.release"(i32* %attr52)
  %self53 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr54 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self53, i32 0, i32 0
  %grown55 = load i32*, i32** %grown, align 8
  store i32* %grown55, i32** %attr54, align 8
  %self56 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr57 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self56, i32 0, i32 2
  %capacity58 = load i32, i32* %capacity, align 4
  store i32 %capacity58, i32* %attr57, align 4
  ret void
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

define i32 @"Array<i32>.size"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32* @"operator[].3"(%"Array<i32>"* %0, i32 %1) {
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

define void @"operator[]="(%"Array<i32>"* %0, i32 %1, i32 %2) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i32, align 4
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i32 %1, i32* %index, align 4
  store i32 %2, i32* %value, align 4
  %index1 = load i32, i32* %index, align 4
  %3 = icmp slt i32 %index1, 0
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index3 = load i32, i32* %index, align 4
  %list4 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %4 = icmp sge i32 %index3, %attr5
  br i1 %4, label %then6, label %end2

then6:                                            ; preds = %end
  %list7 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %index8 = load i32, i32* %index, align 4
  %5 = add i32 %index8, 1
  call void @"Array<i32>.resize"(%"Array<i32>"* %list7, i32 %5)
  br label %end2

end2:                                             ; preds = %then6, %end
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %index12 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr11, i32 %index12
  %value13 = load i32, i32* %value, align 4
  store i32 %value13, i32* %access, align 4
  ret void
}

define void @operator.clean.4(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %h = alloca %Heap**, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 3
  %attr3 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = icmp eq i32 %attr4, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr5 = getelementptr inbounds %"Maybe<&Heap>", %"Maybe<&Heap>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr5 to %"Maybe<&Heap>.some"*
  store %Heap** null, %Heap*** %h, align 8
  %attr6 = getelementptr inbounds %"Maybe<&Heap>.some", %"Maybe<&Heap>.some"* %2, i32 0, i32 0
  store %Heap** %attr6, %Heap*** %h, align 8
  %h7 = load %Heap**, %Heap*** %h, align 8
  %h8 = load %Heap*, %Heap** %h7, align 8
  %list9 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr10 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list9, i32 0, i32 0
  %attr11 = load i32*, i32** %attr10, align 8
  %3 = bitcast i32* %attr11 to i8*
  call void @Heap.free(%Heap* %h8, i8* %3)
  br label %end

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr4, 0
  br i1 %4, label %then12, label %end

then12:                                           ; preds = %elif
  %list13 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %5 = bitcast i32* %attr15 to i8*
  call void @free(i8* %5)
  br label %end

end:                                              ; preds = %then12, %elif, %then
  ret void
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<HeapChunk>", align 8
  %attr13 = alloca %"Mem<HeapChunk>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<HeapChunk>.err"*
  %attr4 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<HeapChunk>.err"*
  %attr12 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr9, align 8
  ret %"Mem<HeapChunk>" %attr12

end6:                                             ; preds = %end
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<HeapChunk>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %HeapChunk*
  %attr17 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %7, i32 0, i32 0
  store %HeapChunk* %8, %HeapChunk** %attr17, align 8
  %attr18 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr13, align 8
  ret %"Mem<HeapChunk>" %attr18
}

define %"Mem<HeapChunk>" @"Raw<HeapChunk>.copy"(%HeapChunk* %0, %HeapChunk* %1, i32 %2) {
entry:
  %dst = alloca %HeapChunk*, align 8
  %src = alloca %HeapChunk*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<HeapChunk>", align 8
  %attr10 = alloca %"Mem<HeapChunk>", align 8
  store %HeapChunk* %0, %HeapChunk** %dst, align 8
  store %HeapChunk* %1, %HeapChunk** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %4 = icmp eq %HeapChunk* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %HeapChunk*, %HeapChunk** %src, align 8
  %6 = icmp eq %HeapChunk* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<HeapChunk>.err"*
  %attr6 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr, align 8
  ret %"Mem<HeapChunk>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %9 = bitcast %HeapChunk* %dst7 to i8*
  %src8 = load %HeapChunk*, %HeapChunk** %src, align 8
  %10 = bitcast %HeapChunk* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%HeapChunk* getelementptr (%HeapChunk, %HeapChunk* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<HeapChunk>" zeroinitializer, %"Mem<HeapChunk>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<HeapChunk>.ok"*
  %dst13 = load %HeapChunk*, %HeapChunk** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<HeapChunk>.ok", %"Mem<HeapChunk>.ok"* %14, i32 0, i32 0
  store %HeapChunk* %dst13, %HeapChunk** %attr14, align 8
  %attr15 = load %"Mem<HeapChunk>", %"Mem<HeapChunk>"* %attr10, align 8
  ret %"Mem<HeapChunk>" %attr15
}

define void @"Raw<HeapChunk>.release"(%HeapChunk* %0) {
entry:
  %data = alloca %HeapChunk*, align 8
  store %HeapChunk* %0, %HeapChunk** %data, align 8
  %data1 = load %HeapChunk*, %HeapChunk** %data, align 8
  %1 = bitcast %HeapChunk* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<char>" @"Raw<char>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<char>", align 8
  %attr13 = alloca %"Mem<char>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<char>.err"*
  %attr4 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<char>.err"*
  %attr12 = load %"Mem<char>", %"Mem<char>"* %attr9, align 8
  ret %"Mem<char>" %attr12

end6:                                             ; preds = %end
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<char>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %attr17 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %7, i32 0, i32 0
  store i8* %raw16, i8** %attr17, align 8
  %attr18 = load %"Mem<char>", %"Mem<char>"* %attr13, align 8
  ret %"Mem<char>" %attr18
}

define %"Mem<char>" @"Raw<char>.copy"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<char>", align 8
  %attr10 = alloca %"Mem<char>", align 8
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i8*, i8** %dst, align 8
  %4 = icmp eq i8* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i8*, i8** %src, align 8
  %6 = icmp eq i8* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<char>.err"*
  %attr6 = load %"Mem<char>", %"Mem<char>"* %attr, align 8
  ret %"Mem<char>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i8*, i8** %dst, align 8
  %src8 = load i8*, i8** %src, align 8
  %count9 = load i32, i32* %count, align 4
  %9 = sext i32 %count9 to i64
  %10 = mul i64 %9, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  %11 = call i8* @memcpy(i8* %dst7, i8* %src8, i64 %10)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %attr10, i32 0, i32 1
  %12 = bitcast [1 x i64]* %attr12 to %"Mem<char>.ok"*
  %dst13 = load i8*, i8** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %12, i32 0, i32 0
  store i8* %dst13, i8** %attr14, align 8
  %attr15 = load %"Mem<char>", %"Mem<char>"* %attr10, align 8
  ret %"Mem<char>" %attr15
}

define void @"Raw<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Raw<String>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<String>", align 8
  %attr13 = alloca %"Mem<String>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<String>.err"*
  %attr4 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<String>.err"*
  %attr12 = load %"Mem<String>", %"Mem<String>"* %attr9, align 8
  ret %"Mem<String>" %attr12

end6:                                             ; preds = %end
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<String>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %String*
  %attr17 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %7, i32 0, i32 0
  store %String* %8, %String** %attr17, align 8
  %attr18 = load %"Mem<String>", %"Mem<String>"* %attr13, align 8
  ret %"Mem<String>" %attr18
}

define %"Mem<String>" @"Raw<String>.copy"(%String* %0, %String* %1, i32 %2) {
entry:
  %dst = alloca %String*, align 8
  %src = alloca %String*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<String>", align 8
  %attr10 = alloca %"Mem<String>", align 8
  store %String* %0, %String** %dst, align 8
  store %String* %1, %String** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load %String*, %String** %dst, align 8
  %4 = icmp eq %String* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load %String*, %String** %src, align 8
  %6 = icmp eq %String* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<String>.err"*
  %attr6 = load %"Mem<String>", %"Mem<String>"* %attr, align 8
  ret %"Mem<String>" %attr6

end:                                              ; preds = %entry
  %dst7 = load %String*, %String** %dst, align 8
  %9 = bitcast %String* %dst7 to i8*
  %src8 = load %String*, %String** %src, align 8
  %10 = bitcast %String* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (%String* getelementptr (%String, %String* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<String>.ok"*
  %dst13 = load %String*, %String** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %14, i32 0, i32 0
  store %String* %dst13, %String** %attr14, align 8
  %attr15 = load %"Mem<String>", %"Mem<String>"* %attr10, align 8
  ret %"Mem<String>" %attr15
}

define void @"Raw<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<i32>" @"Raw<i32>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<i32>", align 8
  %attr13 = alloca %"Mem<i32>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<i32>.err"*
  %attr4 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<i32>.err"*
  %attr12 = load %"Mem<i32>", %"Mem<i32>"* %attr9, align 8
  ret %"Mem<i32>" %attr12

end6:                                             ; preds = %end
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<i32>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to i32*
  %attr17 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %7, i32 0, i32 0
  store i32* %8, i32** %attr17, align 8
  %attr18 = load %"Mem<i32>", %"Mem<i32>"* %attr13, align 8
  ret %"Mem<i32>" %attr18
}

define %"Mem<i32>" @"Raw<i32>.copy"(i32* %0, i32* %1, i32 %2) {
entry:
  %dst = alloca i32*, align 8
  %src = alloca i32*, align 8
  %count = alloca i32, align 4
  %attr = alloca %"Mem<i32>", align 8
  %attr10 = alloca %"Mem<i32>", align 8
  store i32* %0, i32** %dst, align 8
  store i32* %1, i32** %src, align 8
  store i32 %2, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %count1, 0
  %dst2 = load i32*, i32** %dst, align 8
  %4 = icmp eq i32* %dst2, null
  %5 = or i1 %3, %4
  %src3 = load i32*, i32** %src, align 8
  %6 = icmp eq i32* %src3, null
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr, align 8
  %attr4 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr5 to %"Mem<i32>.err"*
  %attr6 = load %"Mem<i32>", %"Mem<i32>"* %attr, align 8
  ret %"Mem<i32>" %attr6

end:                                              ; preds = %entry
  %dst7 = load i32*, i32** %dst, align 8
  %9 = bitcast i32* %dst7 to i8*
  %src8 = load i32*, i32** %src, align 8
  %10 = bitcast i32* %src8 to i8*
  %count9 = load i32, i32* %count, align 4
  %11 = sext i32 %count9 to i64
  %12 = mul i64 %11, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  %13 = call i8* @memcpy(i8* %9, i8* %10, i64 %12)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %attr10, align 8
  %attr11 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 0
  store i32 0, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %attr10, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr12 to %"Mem<i32>.ok"*
  %dst13 = load i32*, i32** %dst, align 8
  %attr14 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %14, i32 0, i32 0
  store i32* %dst13, i32** %attr14, align 8
  %attr15 = load %"Mem<i32>", %"Mem<i32>"* %attr10, align 8
  ret %"Mem<i32>" %attr15
}

define void @"Raw<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

