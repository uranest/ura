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

## 013 — match: over an enum inside a function

```llvm
declare i32 @printf(i8*, ...)

define i32 @describe(i32 %0) {
entry:
  %s = alloca i32, align 4
  store i32 %0, i32* %s, align 4
  %s1 = load i32, i32* %s, align 4
  %1 = icmp eq i32 %s1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  ret i32 0

elif:                                             ; preds = %entry
  %2 = icmp eq i32 %s1, 1
  br i1 %2, label %then2, label %else

then2:                                            ; preds = %elif
  ret i32 1

else:                                             ; preds = %elif
  ret i32 -1

end:                                              ; No predecessors!
  ret i32 -2
}

define i32 @main() {
entry:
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
  %9 = call i32 @describe(i32 1)
  %10 = call i32 @describe(i32 2)
  %11 = call i32 (i8*, ...) @printf(i8* %8, i32 %9, i32 %10)
  ret i32 0
}
```

## 014 — match: a single-value case matches

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = alloca [5 x i8], align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  store i8 111, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 1
  store i8 110, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 2
  store i8 101, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 3
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 4
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  br label %end

else:                                             ; preds = %entry
  %9 = alloca [7 x i8], align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 0
  store i8 111, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 1
  store i8 116, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 2
  store i8 104, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 3
  store i8 101, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 4
  store i8 114, i8* %14, align 1
  %15 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 5
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 6
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 0
  %18 = call i32 (i8*, ...) @printf(i8* %17)
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 015 — match: a case with several values

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 3, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  %1 = icmp eq i32 %a1, 2
  %2 = or i1 %0, %1
  %3 = icmp eq i32 %a1, 3
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %else

then:                                             ; preds = %entry
  %5 = alloca [7 x i8], align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 0
  store i8 115, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 1
  store i8 109, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 2
  store i8 97, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 3
  store i8 108, i8* %9, align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 4
  store i8 108, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 5
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 6
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %5, i32 0, i32 0
  %14 = call i32 (i8*, ...) @printf(i8* %13)
  br label %end

else:                                             ; preds = %entry
  %15 = alloca [5 x i8], align 1
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 0
  store i8 98, i8* %16, align 1
  %17 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 1
  store i8 105, i8* %17, align 1
  %18 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 2
  store i8 103, i8* %18, align 1
  %19 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 3
  store i8 10, i8* %19, align 1
  %20 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 4
  store i8 0, i8* %20, align 1
  %21 = getelementptr inbounds [5 x i8], [5 x i8]* %15, i32 0, i32 0
  %22 = call i32 (i8*, ...) @printf(i8* %21)
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 016 — match: default runs when nothing matches

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 99, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = alloca [5 x i8], align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  store i8 111, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 1
  store i8 110, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 2
  store i8 101, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 3
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 4
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  br label %end

else:                                             ; preds = %entry
  %9 = alloca [10 x i8], align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 0
  store i8 102, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 1
  store i8 97, i8* %11, align 1
  %12 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 2
  store i8 108, i8* %12, align 1
  %13 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 3
  store i8 108, i8* %13, align 1
  %14 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 4
  store i8 98, i8* %14, align 1
  %15 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 5
  store i8 97, i8* %15, align 1
  %16 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 6
  store i8 99, i8* %16, align 1
  %17 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 7
  store i8 107, i8* %17, align 1
  %18 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 8
  store i8 10, i8* %18, align 1
  %19 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 9
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [10 x i8], [10 x i8]* %9, i32 0, i32 0
  %21 = call i32 (i8*, ...) @printf(i8* %20)
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 017 — match: break leaves the match early

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = alloca [8 x i8], align 1
  %2 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  store i8 98, i8* %2, align 1
  %3 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 1
  store i8 101, i8* %3, align 1
  %4 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 2
  store i8 102, i8* %4, align 1
  %5 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 3
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 4
  store i8 114, i8* %6, align 1
  %7 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 5
  store i8 101, i8* %7, align 1
  %8 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 6
  store i8 10, i8* %8, align 1
  %9 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 7
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  %11 = call i32 (i8*, ...) @printf(i8* %10)
  br label %end
  %12 = alloca [7 x i8], align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 0
  store i8 97, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 1
  store i8 102, i8* %14, align 1
  %15 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 2
  store i8 116, i8* %15, align 1
  %16 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 3
  store i8 101, i8* %16, align 1
  %17 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 4
  store i8 114, i8* %17, align 1
  %18 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 5
  store i8 10, i8* %18, align 1
  %19 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 6
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [7 x i8], [7 x i8]* %12, i32 0, i32 0
  %21 = call i32 (i8*, ...) @printf(i8* %20)
  br label %end

end:                                              ; preds = %then, %then, %entry
  ret i32 0
}
```

## 018 — match: break exits the match, not the enclosing loop

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  %i3 = load i32, i32* %i, align 4
  %2 = icmp eq i32 %i3, 2
  br i1 %2, label %then5, label %end4

then5:                                            ; preds = %then
  br label %end4

end4:                                             ; preds = %then5, %then
  %3 = alloca [4 x i8], align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 1
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 2
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 3
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  %i6 = load i32, i32* %i, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %i6)
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %then5, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  %i3 = load i32, i32* %i, align 4
  %2 = icmp eq i32 %i3, 2
  br i1 %2, label %then5, label %end4

then5:                                            ; preds = %then
  br label %loop

end4:                                             ; preds = %then
  %3 = alloca [4 x i8], align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 1
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 2
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 3
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  %i6 = load i32, i32* %i, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %i6)
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}
```

## 020 — match: a case needs at least one value

```llvm
```

## 021 — match: case value type must match the subject

```llvm
```

## 022 — match: a case with no enclosing match

```llvm
```

## 023 — match: a default with no enclosing match

```llvm
```

## 024 — match: default must be the last branch

```llvm
```

## 025 — match: the subject must be an integer or an enum

```llvm
```

## 026 — match: the subject is evaluated once

```llvm
declare i32 @printf(i8*, ...)

define i32 @next() {
entry:
  %0 = alloca [6 x i8], align 1
  %1 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  store i8 110, i8* %1, align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 1
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 2
  store i8 120, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 3
  store i8 116, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 4
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 5
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  ret i32 2
}

define i32 @main() {
entry:
  %0 = call i32 @next()
  %1 = icmp eq i32 %0, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %2 = alloca [5 x i8], align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  store i8 111, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 1
  store i8 110, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 2
  store i8 101, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 3
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 4
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  %9 = call i32 (i8*, ...) @printf(i8* %8)
  br label %end

elif:                                             ; preds = %entry
  %10 = icmp eq i32 %0, 2
  br i1 %10, label %then1, label %else

then1:                                            ; preds = %elif
  %11 = alloca [5 x i8], align 1
  %12 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 0
  store i8 116, i8* %12, align 1
  %13 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 1
  store i8 119, i8* %13, align 1
  %14 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 2
  store i8 111, i8* %14, align 1
  %15 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 3
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 4
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [5 x i8], [5 x i8]* %11, i32 0, i32 0
  %18 = call i32 (i8*, ...) @printf(i8* %17)
  br label %end

else:                                             ; preds = %elif
  %19 = alloca [7 x i8], align 1
  %20 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 0
  store i8 111, i8* %20, align 1
  %21 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 1
  store i8 116, i8* %21, align 1
  %22 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 2
  store i8 104, i8* %22, align 1
  %23 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 3
  store i8 101, i8* %23, align 1
  %24 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 4
  store i8 114, i8* %24, align 1
  %25 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 5
  store i8 10, i8* %25, align 1
  %26 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 6
  store i8 0, i8* %26, align 1
  %27 = getelementptr inbounds [7 x i8], [7 x i8]* %19, i32 0, i32 0
  %28 = call i32 (i8*, ...) @printf(i8* %27)
  br label %end

end:                                              ; preds = %else, %then1, %then
  ret i32 0
}
```

