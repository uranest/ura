# m07 llvm

## 001 — enum: auto values start at 0 and count up

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [10 x i8], align 1
  %1 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 3
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 4
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 5
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 6
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 7
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 8
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 9
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 0, i32 1, i32 2)
  ret i32 0
}
```

## 002 — enum: variants on one line, comma-separated

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [8 x i8], align 1
  %1 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 2
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 3
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 4
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 5
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 6
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 7
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 0, i32 1, i32 2)
  ret i32 0
}
```

## 003 — enum: an explicit value resets the running counter

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [10 x i8], align 1
  %1 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 2
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 3
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 4
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 5
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 6
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 7
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 8
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 9
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 1, i32 2, i32 3, i32 4)
  ret i32 0
}
```

## 004 — enum: an enum-typed variable compared to a variant

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %c = alloca i32, align 4
  store i32 1, i32* %c, align 4
  %c1 = load i32, i32* %c, align 4
  %0 = icmp eq i32 %c1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 103, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 101, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 101, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 110, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  br label %end

else:                                             ; preds = %entry
  %11 = alloca [7 x i8], align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 0
  store i8 111, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 1
  store i8 116, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 2
  store i8 104, i8* %14, align 1
  %15 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 3
  store i8 101, i8* %15, align 1
  %16 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 4
  store i8 114, i8* %16, align 1
  %17 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 5
  store i8 10, i8* %17, align 1
  %18 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 6
  store i8 0, i8* %18, align 1
  %19 = getelementptr inbounds [7 x i8], [7 x i8]* %11, i32 0, i32 0
  %20 = call i32 (i8*, ...) @printf(i8* %19)
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 005 — enum: an enum used as a struct field type

```llvm
%Hero = type { i32, i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %h = alloca %Hero, align 8
  store %Hero zeroinitializer, %Hero* %h, align 4
  %attr = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 1
  store i32 30, i32* %attr1, align 4
  %0 = alloca [7 x i8], align 1
  %1 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 3
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 4
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 5
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 6
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  %attr2 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 006 — enum: a variant used before the enum is declared

```llvm
declare i32 @printf(i8*, ...)

define i32 @first() {
entry:
  ret i32 0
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
  %6 = call i32 @first()
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 007 — enum: an enum must declare at least one variant

```llvm
```

## 008 — enum: a variant name cannot be declared twice

```llvm
```

## 009 — enum: an explicit variant value must be an integer

```llvm
```

## 010 — enum: an unknown variant

```llvm
```

## 011 — enum: a variant of another enum is a different type

```llvm
```

## 012 — enum: a variant is not an i32 without a cast

```llvm
```

