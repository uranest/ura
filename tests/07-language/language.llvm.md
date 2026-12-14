# language llvm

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

end:                                              ; preds = %then, %entry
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

## 027 — operator: + on two structs through &T params

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %right4 = load %Vec*, %Vec** %right, align 8
  %attr5 = getelementptr inbounds %Vec, %Vec* %right4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %2 = add i32 %attr3, %attr6
  store i32 %2, i32* %attr, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left8 = load %Vec*, %Vec** %left, align 8
  %attr9 = getelementptr inbounds %Vec, %Vec* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %right11 = load %Vec*, %Vec** %right, align 8
  %attr12 = getelementptr inbounds %Vec, %Vec* %right11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %attr10, %attr13
  store i32 %3, i32* %attr7, align 4
  %r14 = load %Vec, %Vec* %r, align 4
  ret %Vec %r14
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %c = alloca %Vec, align 8
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  store %Vec %0, %Vec* %c, align 4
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
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 %attr5, i32 %attr7)
  ret i32 0
}
```

## 028 — operator: a chain of + uses the result as a temporary

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %right4 = load %Vec*, %Vec** %right, align 8
  %attr5 = getelementptr inbounds %Vec, %Vec* %right4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %2 = add i32 %attr3, %attr6
  store i32 %2, i32* %attr, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left8 = load %Vec*, %Vec** %left, align 8
  %attr9 = getelementptr inbounds %Vec, %Vec* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %right11 = load %Vec*, %Vec** %right, align 8
  %attr12 = getelementptr inbounds %Vec, %Vec* %right11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %attr10, %attr13
  store i32 %3, i32* %attr7, align 4
  %r14 = load %Vec, %Vec* %r, align 4
  ret %Vec %r14
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %c = alloca %Vec, align 8
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  %"operator+.value" = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %"operator+.value", align 4
  store %Vec %0, %Vec* %"operator+.value", align 4
  %1 = call %Vec @"operator+"(%Vec* %"operator+.value", %Vec* %a)
  %"operator+.value4" = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %"operator+.value4", align 4
  store %Vec %1, %Vec* %"operator+.value4", align 4
  %2 = call %Vec @"operator+"(%Vec* %"operator+.value4", %Vec* %b)
  store %Vec %2, %Vec* %c, align 4
  %3 = alloca [7 x i8], align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 0
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 1
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 2
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 3
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 4
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 5
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 6
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %3, i32 0, i32 0
  %attr5 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr6, i32 %attr8)
  ret i32 0
}
```

## 029 — operator: == and != return bool

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define i1 @"operator=="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %Vec*, %Vec** %right, align 8
  %attr4 = getelementptr inbounds %Vec, %Vec* %right3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  %left6 = load %Vec*, %Vec** %left, align 8
  %attr7 = getelementptr inbounds %Vec, %Vec* %left6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %right9 = load %Vec*, %Vec** %right, align 8
  %attr10 = getelementptr inbounds %Vec, %Vec* %right9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %3 = icmp eq i32 %attr8, %attr11
  %4 = and i1 %2, %3
  ret i1 %4
}

define i1 @"operator!="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %Vec*, %Vec** %right, align 8
  %attr4 = getelementptr inbounds %Vec, %Vec* %right3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp ne i32 %attr2, %attr5
  %left6 = load %Vec*, %Vec** %left, align 8
  %attr7 = getelementptr inbounds %Vec, %Vec* %left6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %right9 = load %Vec*, %Vec** %right, align 8
  %attr10 = getelementptr inbounds %Vec, %Vec* %right9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %3 = icmp ne i32 %attr8, %attr11
  %4 = or i1 %2, %3
  ret i1 %4
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %0 = call i1 @"operator=="(%Vec* %a, %Vec* %b)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 113, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 117, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 97, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 108, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  br label %end

end:                                              ; preds = %then, %entry
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 5, i32* %attr2, align 4
  %11 = call i1 @"operator!="(%Vec* %a, %Vec* %b)
  br i1 %11, label %then4, label %end3

then4:                                            ; preds = %end
  %12 = alloca [11 x i8], align 1
  %13 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 0
  store i8 100, i8* %13, align 1
  %14 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 1
  store i8 105, i8* %14, align 1
  %15 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 2
  store i8 102, i8* %15, align 1
  %16 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 3
  store i8 102, i8* %16, align 1
  %17 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 4
  store i8 101, i8* %17, align 1
  %18 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 5
  store i8 114, i8* %18, align 1
  %19 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 6
  store i8 101, i8* %19, align 1
  %20 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 7
  store i8 110, i8* %20, align 1
  %21 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 8
  store i8 116, i8* %21, align 1
  %22 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 9
  store i8 10, i8* %22, align 1
  %23 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 10
  store i8 0, i8* %23, align 1
  %24 = getelementptr inbounds [11 x i8], [11 x i8]* %12, i32 0, i32 0
  %25 = call i32 (i8*, ...) @printf(i8* %24)
  br label %end3

end3:                                             ; preds = %then4, %end
  ret i32 0
}
```

## 030 — operator: += changes the left struct

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define void @"operator+="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %left2 = load %Vec*, %Vec** %left, align 8
  %attr3 = getelementptr inbounds %Vec, %Vec* %left2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %right5 = load %Vec*, %Vec** %right, align 8
  %attr6 = getelementptr inbounds %Vec, %Vec* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %2 = add i32 %attr4, %attr7
  store i32 %2, i32* %attr, align 4
  %left8 = load %Vec*, %Vec** %left, align 8
  %attr9 = getelementptr inbounds %Vec, %Vec* %left8, i32 0, i32 1
  %left10 = load %Vec*, %Vec** %left, align 8
  %attr11 = getelementptr inbounds %Vec, %Vec* %left10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %right13 = load %Vec*, %Vec** %right, align 8
  %attr14 = getelementptr inbounds %Vec, %Vec* %right13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %3 = add i32 %attr12, %attr15
  store i32 %3, i32* %attr9, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  call void @"operator+="(%Vec* %a, %Vec* %b)
  call void @"operator+="(%Vec* %a, %Vec* %b)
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
  %attr4 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %attr5, i32 %attr7)
  ret i32 0
}
```

## 031 — operator: the right operand may be another type

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Vec @"operator*"(%Vec* %0, i32 %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %n4 = load i32, i32* %n, align 4
  %2 = mul i32 %attr3, %n4
  store i32 %2, i32* %attr, align 4
  %attr5 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left6 = load %Vec*, %Vec** %left, align 8
  %attr7 = getelementptr inbounds %Vec, %Vec* %left6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %n9 = load i32, i32* %n, align 4
  %3 = mul i32 %attr8, %n9
  store i32 %3, i32* %attr5, align 4
  %r10 = load %Vec, %Vec* %r, align 4
  ret %Vec %r10
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 4, i32* %attr1, align 4
  %c = alloca %Vec, align 8
  %0 = call %Vec @"operator*"(%Vec* %a, i32 5)
  store %Vec %0, %Vec* %c, align 4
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
  %attr2 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 032 — operator: overloads are picked by the right operand type

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %right4 = load %Vec*, %Vec** %right, align 8
  %attr5 = getelementptr inbounds %Vec, %Vec* %right4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %2 = add i32 %attr3, %attr6
  store i32 %2, i32* %attr, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left8 = load %Vec*, %Vec** %left, align 8
  %attr9 = getelementptr inbounds %Vec, %Vec* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %right11 = load %Vec*, %Vec** %right, align 8
  %attr12 = getelementptr inbounds %Vec, %Vec* %right11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %attr10, %attr13
  store i32 %3, i32* %attr7, align 4
  %r14 = load %Vec, %Vec* %r, align 4
  ret %Vec %r14
}

define %Vec @"operator+.1"(%Vec* %0, i32 %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %n4 = load i32, i32* %n, align 4
  %2 = add i32 %attr3, %n4
  store i32 %2, i32* %attr, align 4
  %attr5 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left6 = load %Vec*, %Vec** %left, align 8
  %attr7 = getelementptr inbounds %Vec, %Vec* %left6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %n9 = load i32, i32* %n, align 4
  %3 = add i32 %attr8, %n9
  store i32 %3, i32* %attr5, align 4
  %r10 = load %Vec, %Vec* %r, align 4
  ret %Vec %r10
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %c = alloca %Vec, align 8
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  store %Vec %0, %Vec* %c, align 4
  %d = alloca %Vec, align 8
  %1 = call %Vec @"operator+.1"(%Vec* %a, i32 100)
  store %Vec %1, %Vec* %d, align 4
  %2 = alloca [15 x i8], align 1
  %3 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 0
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 1
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 2
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 3
  store i8 37, i8* %6, align 1
  %7 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 4
  store i8 100, i8* %7, align 1
  %8 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 5
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 6
  store i8 124, i8* %9, align 1
  %10 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 7
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 8
  store i8 37, i8* %11, align 1
  %12 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 9
  store i8 100, i8* %12, align 1
  %13 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 10
  store i8 32, i8* %13, align 1
  %14 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 11
  store i8 37, i8* %14, align 1
  %15 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 12
  store i8 100, i8* %15, align 1
  %16 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 13
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 14
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [15 x i8], [15 x i8]* %2, i32 0, i32 0
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Vec, %Vec* %d, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %attr10 = getelementptr inbounds %Vec, %Vec* %d, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %19 = call i32 (i8*, ...) @printf(i8* %18, i32 %attr5, i32 %attr7, i32 %attr9, i32 %attr11)
  ret i32 0
}
```

## 033 — operator: < and >= on structs

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define i1 @"operator<"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %Vec*, %Vec** %right, align 8
  %attr4 = getelementptr inbounds %Vec, %Vec* %right3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp slt i32 %attr2, %attr5
  ret i1 %2
}

define i1 @"operator>="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %Vec*, %Vec** %right, align 8
  %attr4 = getelementptr inbounds %Vec, %Vec* %right3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp sge i32 %attr2, %attr5
  ret i1 %2
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %0 = call i1 @"operator<"(%Vec* %a, %Vec* %b)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = alloca [6 x i8], align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  store i8 108, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 1
  store i8 101, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 2
  store i8 115, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 3
  store i8 115, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 4
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 5
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  %9 = call i32 (i8*, ...) @printf(i8* %8)
  br label %end

end:                                              ; preds = %then, %entry
  %10 = call i1 @"operator>="(%Vec* %a, %Vec* %b)
  br i1 %10, label %then3, label %end2

then3:                                            ; preds = %end
  %11 = alloca [13 x i8], align 1
  %12 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 0
  store i8 110, i8* %12, align 1
  %13 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 1
  store i8 111, i8* %13, align 1
  %14 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 2
  store i8 116, i8* %14, align 1
  %15 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 3
  store i8 32, i8* %15, align 1
  %16 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 4
  store i8 114, i8* %16, align 1
  %17 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 5
  store i8 101, i8* %17, align 1
  %18 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 6
  store i8 97, i8* %18, align 1
  %19 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 7
  store i8 99, i8* %19, align 1
  %20 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 8
  store i8 104, i8* %20, align 1
  %21 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 9
  store i8 101, i8* %21, align 1
  %22 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 10
  store i8 100, i8* %22, align 1
  %23 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 11
  store i8 10, i8* %23, align 1
  %24 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 12
  store i8 0, i8* %24, align 1
  %25 = getelementptr inbounds [13 x i8], [13 x i8]* %11, i32 0, i32 0
  %26 = call i32 (i8*, ...) @printf(i8* %25)
  br label %end2

end2:                                             ; preds = %then3, %end
  ret i32 0
}
```

## 034 — operator: used on ref parameters

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %right4 = load %Vec*, %Vec** %right, align 8
  %attr5 = getelementptr inbounds %Vec, %Vec* %right4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %2 = add i32 %attr3, %attr6
  store i32 %2, i32* %attr, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %left8 = load %Vec*, %Vec** %left, align 8
  %attr9 = getelementptr inbounds %Vec, %Vec* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %right11 = load %Vec*, %Vec** %right, align 8
  %attr12 = getelementptr inbounds %Vec, %Vec* %right11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %attr10, %attr13
  store i32 %3, i32* %attr7, align 4
  %r14 = load %Vec, %Vec* %r, align 4
  ret %Vec %r14
}

define i32 @sum(%Vec* %0, %Vec* %1) {
entry:
  %a = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %a, align 8
  %b = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %b, align 8
  %c = alloca %Vec, align 8
  %a1 = load %Vec*, %Vec** %a, align 8
  %b2 = load %Vec*, %Vec** %b, align 8
  %2 = call %Vec @"operator+"(%Vec* %a1, %Vec* %b2)
  store %Vec %2, %Vec* %c, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %3 = add i32 %attr3, %attr5
  ret i32 %3
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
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
  %6 = call i32 @sum(%Vec* %a, %Vec* %b)
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 035 — operator: a struct without the operator is an error

```llvm
```

## 036 — operator: the right operand type must match

```llvm
```

## 037 — operator: an operator inside a struct is an error

```llvm
```

## 038 — operator: missing the operator symbol

```llvm
```

## 039 — operator: += needs its own operator

```llvm
```

## 040 — for: over a struct that has operator in

```llvm
%Range = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  store i32 %0, i32* %start, align 4
  %end = alloca i32, align 4
  store i32 %1, i32* %end, align 4
  %r = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %r, align 4
  %attr = getelementptr inbounds %Range, %Range* %r, i32 0, i32 0
  %start1 = load i32, i32* %start, align 4
  store i32 %start1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 1
  %end3 = load i32, i32* %end, align 4
  store i32 %end3, i32* %attr2, align 4
  %r4 = load %Range, %Range* %r, align 4
  ret %Range %r4
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %value = alloca %Range*, align 8
  store %Range* %0, %Range** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i32*, align 8
  store i32* %2, i32** %x, align 8
  %value1 = load %Range*, %Range** %value, align 8
  %attr = getelementptr inbounds %Range, %Range* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %3 = add i32 %attr2, %i4
  %value5 = load %Range*, %Range** %value, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %value5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %4 = icmp sge i32 %3, %attr7
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x8 = load i32*, i32** %x, align 8
  %value9 = load %Range*, %Range** %value, align 8
  %attr10 = getelementptr inbounds %Range, %Range* %value9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32, i32* %i12, align 4
  %5 = add i32 %attr11, %i13
  store i32 %5, i32* %x8, align 4
  %i14 = load i32*, i32** %i, align 8
  %i15 = load i32*, i32** %i, align 8
  %i16 = load i32, i32* %i15, align 4
  %6 = add i32 %i16, 1
  store i32 %6, i32* %i14, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %r = alloca %Range, align 8
  %0 = call %Range @create(i32 0, i32 5)
  store %Range %0, %Range* %r, align 4
  %a.index = alloca i32, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %r, i32* %a.index, i32* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %2 = alloca [4 x i8], align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 1
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 2
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 3
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  %a1 = load i32, i32* %a, align 4
  %8 = call i32 (i8*, ...) @printf(i8* %7, i32 %a1)
  br label %loop

end:                                              ; preds = %loop
  %9 = alloca [2 x i8], align 1
  %10 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 0
  store i8 10, i8* %10, align 1
  %11 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 1
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 0
  %13 = call i32 (i8*, ...) @printf(i8* %12)
  ret i32 0
}
```

## 041 — for: over the result of a call

```llvm
%Range = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  store i32 %0, i32* %start, align 4
  %end = alloca i32, align 4
  store i32 %1, i32* %end, align 4
  %r = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %r, align 4
  %attr = getelementptr inbounds %Range, %Range* %r, i32 0, i32 0
  %start1 = load i32, i32* %start, align 4
  store i32 %start1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 1
  %end3 = load i32, i32* %end, align 4
  store i32 %end3, i32* %attr2, align 4
  %r4 = load %Range, %Range* %r, align 4
  ret %Range %r4
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %value = alloca %Range*, align 8
  store %Range* %0, %Range** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i32*, align 8
  store i32* %2, i32** %x, align 8
  %value1 = load %Range*, %Range** %value, align 8
  %attr = getelementptr inbounds %Range, %Range* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %3 = add i32 %attr2, %i4
  %value5 = load %Range*, %Range** %value, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %value5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %4 = icmp sge i32 %3, %attr7
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x8 = load i32*, i32** %x, align 8
  %value9 = load %Range*, %Range** %value, align 8
  %attr10 = getelementptr inbounds %Range, %Range* %value9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32, i32* %i12, align 4
  %5 = add i32 %attr11, %i13
  store i32 %5, i32* %x8, align 4
  %i14 = load i32*, i32** %i, align 8
  %i15 = load i32*, i32** %i, align 8
  %i16 = load i32, i32* %i15, align 4
  %6 = add i32 %i16, 1
  store i32 %6, i32* %i14, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %0 = call %Range @create(i32 3, i32 6)
  %create.value = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  %a.index = alloca i32, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %a.index, i32* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %2 = alloca [4 x i8], align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 1
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 2
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 3
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  %a1 = load i32, i32* %a, align 4
  %8 = call i32 (i8*, ...) @printf(i8* %7, i32 %a1)
  br label %loop

end:                                              ; preds = %loop
  %9 = alloca [2 x i8], align 1
  %10 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 0
  store i8 10, i8* %10, align 1
  %11 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 1
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [2 x i8], [2 x i8]* %9, i32 0, i32 0
  %13 = call i32 (i8*, ...) @printf(i8* %12)
  ret i32 0
}
```

## 042 — for: break and continue

```llvm
%Range = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  store i32 %0, i32* %start, align 4
  %end = alloca i32, align 4
  store i32 %1, i32* %end, align 4
  %r = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %r, align 4
  %attr = getelementptr inbounds %Range, %Range* %r, i32 0, i32 0
  %start1 = load i32, i32* %start, align 4
  store i32 %start1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 1
  %end3 = load i32, i32* %end, align 4
  store i32 %end3, i32* %attr2, align 4
  %r4 = load %Range, %Range* %r, align 4
  ret %Range %r4
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %value = alloca %Range*, align 8
  store %Range* %0, %Range** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i32*, align 8
  store i32* %2, i32** %x, align 8
  %value1 = load %Range*, %Range** %value, align 8
  %attr = getelementptr inbounds %Range, %Range* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %3 = add i32 %attr2, %i4
  %value5 = load %Range*, %Range** %value, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %value5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %4 = icmp sge i32 %3, %attr7
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x8 = load i32*, i32** %x, align 8
  %value9 = load %Range*, %Range** %value, align 8
  %attr10 = getelementptr inbounds %Range, %Range* %value9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32, i32* %i12, align 4
  %5 = add i32 %attr11, %i13
  store i32 %5, i32* %x8, align 4
  %i14 = load i32*, i32** %i, align 8
  %i15 = load i32*, i32** %i, align 8
  %i16 = load i32, i32* %i15, align 4
  %6 = add i32 %i16, 1
  store i32 %6, i32* %i14, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %0 = call %Range @create(i32 0, i32 10)
  %create.value = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  %a.index = alloca i32, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %end4, %then3, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %a.index, i32* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %a2 = load i32, i32* %a, align 4
  %2 = icmp eq i32 %a2, 2
  br i1 %2, label %then3, label %end1

then3:                                            ; preds = %then
  br label %loop

end1:                                             ; preds = %then
  %a5 = load i32, i32* %a, align 4
  %3 = icmp eq i32 %a5, 5
  br i1 %3, label %then6, label %end4

then6:                                            ; preds = %end1
  br label %end

end4:                                             ; preds = %end1
  %4 = alloca [4 x i8], align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %4, i32 0, i32 0
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %4, i32 0, i32 1
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %4, i32 0, i32 2
  store i8 32, i8* %7, align 1
  %8 = getelementptr inbounds [4 x i8], [4 x i8]* %4, i32 0, i32 3
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [4 x i8], [4 x i8]* %4, i32 0, i32 0
  %a7 = load i32, i32* %a, align 4
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 %a7)
  br label %loop

end:                                              ; preds = %then6, %loop
  %11 = alloca [2 x i8], align 1
  %12 = getelementptr inbounds [2 x i8], [2 x i8]* %11, i32 0, i32 0
  store i8 10, i8* %12, align 1
  %13 = getelementptr inbounds [2 x i8], [2 x i8]* %11, i32 0, i32 1
  store i8 0, i8* %13, align 1
  %14 = getelementptr inbounds [2 x i8], [2 x i8]* %11, i32 0, i32 0
  %15 = call i32 (i8*, ...) @printf(i8* %14)
  ret i32 0
}
```

## 043 — for: nested loops

```llvm
%Range = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  store i32 %0, i32* %start, align 4
  %end = alloca i32, align 4
  store i32 %1, i32* %end, align 4
  %r = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %r, align 4
  %attr = getelementptr inbounds %Range, %Range* %r, i32 0, i32 0
  %start1 = load i32, i32* %start, align 4
  store i32 %start1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 1
  %end3 = load i32, i32* %end, align 4
  store i32 %end3, i32* %attr2, align 4
  %r4 = load %Range, %Range* %r, align 4
  ret %Range %r4
}

define i1 @operator.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %value = alloca %Range*, align 8
  store %Range* %0, %Range** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i32*, align 8
  store i32* %2, i32** %x, align 8
  %value1 = load %Range*, %Range** %value, align 8
  %attr = getelementptr inbounds %Range, %Range* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %3 = add i32 %attr2, %i4
  %value5 = load %Range*, %Range** %value, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %value5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %4 = icmp sge i32 %3, %attr7
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x8 = load i32*, i32** %x, align 8
  %value9 = load %Range*, %Range** %value, align 8
  %attr10 = getelementptr inbounds %Range, %Range* %value9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32, i32* %i12, align 4
  %5 = add i32 %attr11, %i13
  store i32 %5, i32* %x8, align 4
  %i14 = load i32*, i32** %i, align 8
  %i15 = load i32*, i32** %i, align 8
  %i16 = load i32, i32* %i15, align 4
  %6 = add i32 %i16, 1
  store i32 %6, i32* %i14, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %0 = call %Range @create(i32 0, i32 2)
  %create.value = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  %i.index = alloca i32, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %2 = call %Range @create(i32 0, i32 3)
  %create.value1 = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %create.value1, align 4
  store %Range %2, %Range* %create.value1, align 4
  %j.index = alloca i32, align 4
  store i32 0, i32* %j.index, align 4
  store i32 0, i32* %j.index, align 4
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop2

loop2:                                            ; preds = %then4, %then
  %3 = call i1 @operator.in(%Range* %create.value1, i32* %j.index, i32* %j)
  br i1 %3, label %then4, label %end3

then4:                                            ; preds = %loop2
  %4 = alloca [6 x i8], align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 0
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 1
  store i8 100, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 2
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 3
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 4
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 5
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [6 x i8], [6 x i8]* %4, i32 0, i32 0
  %i5 = load i32, i32* %i, align 4
  %j6 = load i32, i32* %j, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %i5, i32 %j6)
  br label %loop2

end3:                                             ; preds = %loop2
  br label %loop

end:                                              ; preds = %loop
  %13 = alloca [2 x i8], align 1
  %14 = getelementptr inbounds [2 x i8], [2 x i8]* %13, i32 0, i32 0
  store i8 10, i8* %14, align 1
  %15 = getelementptr inbounds [2 x i8], [2 x i8]* %13, i32 0, i32 1
  store i8 0, i8* %15, align 1
  %16 = getelementptr inbounds [2 x i8], [2 x i8]* %13, i32 0, i32 0
  %17 = call i32 (i8*, ...) @printf(i8* %16)
  ret i32 0
}
```

## 044 — for: the loop variable takes the type of the operator's x

```llvm
%Range = type { i32, i32 }

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  store i32 %0, i32* %start, align 4
  %end = alloca i32, align 4
  store i32 %1, i32* %end, align 4
  %r = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %r, align 4
  %attr = getelementptr inbounds %Range, %Range* %r, i32 0, i32 0
  %start1 = load i32, i32* %start, align 4
  store i32 %start1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %r, i32 0, i32 1
  %end3 = load i32, i32* %end, align 4
  store i32 %end3, i32* %attr2, align 4
  %r4 = load %Range, %Range* %r, align 4
  ret %Range %r4
}

define i1 @operator.in(%Range* %0, i32* %1, i64* %2) {
entry:
  %value = alloca %Range*, align 8
  store %Range* %0, %Range** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i64*, align 8
  store i64* %2, i64** %x, align 8
  %value1 = load %Range*, %Range** %value, align 8
  %attr = getelementptr inbounds %Range, %Range* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %i3 = load i32*, i32** %i, align 8
  %i4 = load i32, i32* %i3, align 4
  %3 = add i32 %attr2, %i4
  %value5 = load %Range*, %Range** %value, align 8
  %attr6 = getelementptr inbounds %Range, %Range* %value5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %4 = icmp sge i32 %3, %attr7
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x8 = load i64*, i64** %x, align 8
  %value9 = load %Range*, %Range** %value, align 8
  %attr10 = getelementptr inbounds %Range, %Range* %value9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32, i32* %i12, align 4
  %5 = add i32 %attr11, %i13
  %6 = sext i32 %5 to i64
  store i64 %6, i64* %x8, align 8
  %i14 = load i32*, i32** %i, align 8
  %i15 = load i32*, i32** %i, align 8
  %i16 = load i32, i32* %i15, align 4
  %7 = add i32 %i16, 1
  store i32 %7, i32* %i14, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %big = alloca i64, align 8
  store i64 0, i64* %big, align 8
  %0 = call %Range @create(i32 0, i32 4)
  %create.value = alloca %Range, align 8
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  %a.index = alloca i32, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  %a = alloca i64, align 8
  store i64 0, i64* %a, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %a.index, i64* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %big1 = load i64, i64* %big, align 8
  %a2 = load i64, i64* %a, align 8
  %2 = mul i64 %a2, 1000000000
  %3 = add i64 %big1, %2
  store i64 %3, i64* %big, align 8
  br label %loop

end:                                              ; preds = %loop
  %4 = alloca [5 x i8], align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 0
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 1
  store i8 108, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 2
  store i8 100, i8* %7, align 1
  %8 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 3
  store i8 10, i8* %8, align 1
  %9 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 4
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 0
  %big3 = load i64, i64* %big, align 8
  %11 = call i32 (i8*, ...) @printf(i8* %10, i64 %big3)
  ret i32 0
}
```

## 045 — for: a non-iterable value is an error

```llvm
```

## 046 — for: a name is needed after for

```llvm
```

## 047 — for: in is needed after the name

```llvm
```

## 048 — for: a struct without operator in is an error

```llvm
```

## 049 — for: operator in needs i and x as refs

```llvm
```

## 050 — operator: an undeclared right operand reports one error

```llvm
```

## 051 — drop: locals are dropped at the end of the block, in reverse

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %a = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  %b = alloca %Tag, align 8
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %b, align 4
  %2 = alloca [6 x i8], align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 0
  store i8 98, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 1
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 2
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 3
  store i8 121, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 4
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 5
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  call void @operator.drop(%Tag* %b)
  call void @operator.drop(%Tag* %a)
  ret i32 0
}
```

## 052 — drop: return unwinds every scope and keeps the returned local

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @early() {
entry:
  %a = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  br i1 true, label %then, label %end

then:                                             ; preds = %entry
  %b = alloca %Tag, align 8
  %1 = call %Tag @create(i32 10)
  store %Tag %1, %Tag* %b, align 4
  call void @operator.drop(%Tag* %b)
  call void @operator.drop(%Tag* %a)
  ret i32 7

end:                                              ; preds = %entry
  call void @operator.drop(%Tag* %a)
  ret i32 0
}

define %Tag @giveback() {
entry:
  %t = alloca %Tag, align 8
  %0 = call %Tag @create(i32 99)
  store %Tag %0, %Tag* %t, align 4
  %t1 = load %Tag, %Tag* %t, align 4
  ret %Tag %t1
}

define i32 @main() {
entry:
  %r = alloca i32, align 4
  %0 = call i32 @early()
  store i32 %0, i32* %r, align 4
  %1 = alloca [10 x i8], align 1
  %2 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 0
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 1
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 2
  store i8 114, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 3
  store i8 108, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 4
  store i8 121, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 5
  store i8 32, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 6
  store i8 37, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 7
  store i8 100, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 8
  store i8 10, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 9
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [10 x i8], [10 x i8]* %1, i32 0, i32 0
  %r1 = load i32, i32* %r, align 4
  %13 = call i32 (i8*, ...) @printf(i8* %12, i32 %r1)
  %g = alloca %Tag, align 8
  %14 = call %Tag @giveback()
  store %Tag %14, %Tag* %g, align 4
  %15 = alloca [6 x i8], align 1
  %16 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 0
  store i8 103, i8* %16, align 1
  %17 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 1
  store i8 32, i8* %17, align 1
  %18 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 2
  store i8 37, i8* %18, align 1
  %19 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 3
  store i8 100, i8* %19, align 1
  %20 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 4
  store i8 10, i8* %20, align 1
  %21 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 5
  store i8 0, i8* %21, align 1
  %22 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 0
  %attr = getelementptr inbounds %Tag, %Tag* %g, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %23 = call i32 (i8*, ...) @printf(i8* %22, i32 %attr2)
  call void @operator.drop(%Tag* %g)
  ret i32 0
}
```

## 053 — drop: continue and break drop the loop body locals

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end7, %then6, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %h = alloca %Tag, align 8
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 20, %i2
  %2 = call %Tag @create(i32 %1)
  store %Tag %2, %Tag* %h, align 4
  %i3 = load i32, i32* %i, align 4
  %3 = add i32 %i3, 1
  store i32 %3, i32* %i, align 4
  %i5 = load i32, i32* %i, align 4
  %4 = icmp eq i32 %i5, 2
  br i1 %4, label %then6, label %end4

then6:                                            ; preds = %then
  call void @operator.drop(%Tag* %h)
  br label %loop

end4:                                             ; preds = %then
  %i8 = load i32, i32* %i, align 4
  %5 = icmp eq i32 %i8, 3
  br i1 %5, label %then9, label %end7

then9:                                            ; preds = %end4
  call void @operator.drop(%Tag* %h)
  br label %end

end7:                                             ; preds = %end4
  %6 = alloca [9 x i8], align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 0
  store i8 108, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 1
  store i8 111, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 2
  store i8 111, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 3
  store i8 112, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 4
  store i8 32, i8* %11, align 1
  %12 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 5
  store i8 37, i8* %12, align 1
  %13 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 6
  store i8 100, i8* %13, align 1
  %14 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 7
  store i8 10, i8* %14, align 1
  %15 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 8
  store i8 0, i8* %15, align 1
  %16 = getelementptr inbounds [9 x i8], [9 x i8]* %6, i32 0, i32 0
  %i10 = load i32, i32* %i, align 4
  %17 = call i32 (i8*, ...) @printf(i8* %16, i32 %i10)
  call void @operator.drop(%Tag* %h)
  br label %loop

end:                                              ; preds = %then9, %loop
  %18 = alloca [5 x i8], align 1
  %19 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 0
  store i8 101, i8* %19, align 1
  %20 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 1
  store i8 110, i8* %20, align 1
  %21 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 2
  store i8 100, i8* %21, align 1
  %22 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 3
  store i8 10, i8* %22, align 1
  %23 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 4
  store i8 0, i8* %23, align 1
  %24 = getelementptr inbounds [5 x i8], [5 x i8]* %18, i32 0, i32 0
  %25 = call i32 (i8*, ...) @printf(i8* %24)
  ret i32 0
}
```

## 054 — drop: a call result that is not stored is dropped at once

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %0 = call %Tag @create(i32 5)
  %create.value = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %create.value, align 4
  store %Tag %0, %Tag* %create.value, align 4
  call void @operator.drop(%Tag* %create.value)
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 97, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 102, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 116, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 101, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 114, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  ret i32 0
}
```

## 055 — drop: temporaries of operators die at the end of the statement

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define %Tag @"operator+"(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %Tag*, %Tag** %right, align 8
  %attr4 = getelementptr inbounds %Tag, %Tag* %right3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = add i32 %attr2, %attr5
  %3 = call %Tag @create(i32 %2)
  ret %Tag %3
}

define i32 @main() {
entry:
  %a = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  %b = alloca %Tag, align 8
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %b, align 4
  %2 = call %Tag @"operator+"(%Tag* %a, %Tag* %b)
  %"operator+.value" = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %"operator+.value", align 4
  store %Tag %2, %Tag* %"operator+.value", align 4
  call void @Tag.show(%Tag* %"operator+.value")
  call void @operator.drop(%Tag* %"operator+.value")
  %3 = alloca [4 x i8], align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  store i8 45, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 1
  store i8 45, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 2
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 3
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [4 x i8], [4 x i8]* %3, i32 0, i32 0
  %9 = call i32 (i8*, ...) @printf(i8* %8)
  %10 = call %Tag @"operator+"(%Tag* %a, %Tag* %b)
  %"operator+.value1" = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %"operator+.value1", align 4
  store %Tag %10, %Tag* %"operator+.value1", align 4
  %11 = call %Tag @"operator+"(%Tag* %"operator+.value1", %Tag* %a)
  %"operator+.value2" = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %"operator+.value2", align 4
  store %Tag %11, %Tag* %"operator+.value2", align 4
  call void @Tag.show(%Tag* %"operator+.value2")
  call void @operator.drop(%Tag* %"operator+.value2")
  call void @operator.drop(%Tag* %"operator+.value1")
  %12 = alloca [5 x i8], align 1
  %13 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 0
  store i8 101, i8* %13, align 1
  %14 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 1
  store i8 110, i8* %14, align 1
  %15 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 2
  store i8 100, i8* %15, align 1
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 3
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 4
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 0
  %19 = call i32 (i8*, ...) @printf(i8* %18)
  call void @operator.drop(%Tag* %b)
  call void @operator.drop(%Tag* %a)
  ret i32 0
}
```

## 056 — drop: attributes are dropped after the struct, in reverse

```llvm
%Tag = type { i32 }
%Pair = type { %Tag, %Tag, i32 }

declare i32 @printf(i8*, ...)

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [13 x i8], align 1
  %2 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 5
  store i8 116, i8* %7, align 1
  %8 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 6
  store i8 97, i8* %8, align 1
  %9 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 7
  store i8 103, i8* %9, align 1
  %10 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 8
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 9
  store i8 37, i8* %11, align 1
  %12 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 10
  store i8 100, i8* %12, align 1
  %13 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 11
  store i8 10, i8* %13, align 1
  %14 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 12
  store i8 0, i8* %14, align 1
  %15 = getelementptr inbounds [13 x i8], [13 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %16 = call i32 (i8*, ...) @printf(i8* %15, i32 %attr2)
  ret void
}

define void @operator.drop.1(%Pair* %0) {
entry:
  %value = alloca %Pair*, align 8
  store %Pair* %0, %Pair** %value, align 8
  %1 = alloca [14 x i8], align 1
  %2 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 5
  store i8 112, i8* %7, align 1
  %8 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 6
  store i8 97, i8* %8, align 1
  %9 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 7
  store i8 105, i8* %9, align 1
  %10 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 8
  store i8 114, i8* %10, align 1
  %11 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 9
  store i8 32, i8* %11, align 1
  %12 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 10
  store i8 37, i8* %12, align 1
  %13 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 11
  store i8 100, i8* %13, align 1
  %14 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 12
  store i8 10, i8* %14, align 1
  %15 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 13
  store i8 0, i8* %15, align 1
  %16 = getelementptr inbounds [14 x i8], [14 x i8]* %1, i32 0, i32 0
  %value1 = load %Pair*, %Pair** %value, align 8
  %attr = getelementptr inbounds %Pair, %Pair* %value1, i32 0, i32 2
  %attr2 = load i32, i32* %attr, align 4
  %17 = call i32 (i8*, ...) @printf(i8* %16, i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  %p = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %p, align 4
  %attr = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  %attr1 = getelementptr inbounds %Tag, %Tag* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  %attr3 = getelementptr inbounds %Tag, %Tag* %attr2, i32 0, i32 0
  store i32 2, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 2
  store i32 7, i32* %attr4, align 4
  call void @operator.drop.1(%Pair* %p)
  %attr5 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  call void @operator.drop(%Tag* %attr5)
  %attr6 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  call void @operator.drop(%Tag* %attr6)
  ret i32 0
}
```

## 057 — drop: a struct without operator drop calls nothing

```llvm
%Plain = type { i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %p = alloca %Plain, align 8
  store %Plain zeroinitializer, %Plain* %p, align 4
  %attr = getelementptr inbounds %Plain, %Plain* %p, i32 0, i32 0
  store i32 3, i32* %attr, align 4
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
  %attr1 = getelementptr inbounds %Plain, %Plain* %p, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %attr2)
  ret i32 0
}
```

## 058 — drop: locals of a match branch

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 2, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = icmp eq i32 %n1, 2
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %a = alloca %Tag, align 8
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %a, align 4
  %2 = alloca [6 x i8], align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 0
  store i8 99, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 1
  store i8 97, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 2
  store i8 115, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 3
  store i8 101, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 4
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 5
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [6 x i8], [6 x i8]* %2, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  call void @operator.drop(%Tag* %a)
  br label %end

else:                                             ; preds = %entry
  %b = alloca %Tag, align 8
  %11 = call %Tag @create(i32 3)
  store %Tag %11, %Tag* %b, align 4
  call void @operator.drop(%Tag* %b)
  br label %end

end:                                              ; preds = %else, %then
  %12 = alloca [5 x i8], align 1
  %13 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 0
  store i8 101, i8* %13, align 1
  %14 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 1
  store i8 110, i8* %14, align 1
  %15 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 2
  store i8 100, i8* %15, align 1
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 3
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 4
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [5 x i8], [5 x i8]* %12, i32 0, i32 0
  %19 = call i32 (i8*, ...) @printf(i8* %18)
  ret i32 0
}
```

## 059 — drop: locals of a for body, and the iterated temporary after the loop

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 104, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 119, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i1 @operator.in(%Tag* %0, i32* %1, i32* %2) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %i = alloca i32*, align 8
  store i32* %1, i32** %i, align 8
  %x = alloca i32*, align 8
  store i32* %2, i32** %x, align 8
  %i1 = load i32*, i32** %i, align 8
  %i2 = load i32, i32* %i1, align 4
  %value3 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value3, i32 0, i32 0
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %i2, %attr4
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %x5 = load i32*, i32** %x, align 8
  %i6 = load i32*, i32** %i, align 8
  %i7 = load i32, i32* %i6, align 4
  store i32 %i7, i32* %x5, align 4
  %i8 = load i32*, i32** %i, align 8
  %i9 = load i32*, i32** %i, align 8
  %i10 = load i32, i32* %i9, align 4
  %4 = add i32 %i10, 1
  store i32 %4, i32* %i8, align 4
  ret i1 true
}

define i32 @main() {
entry:
  %0 = call %Tag @create(i32 4)
  %create.value = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %create.value, align 4
  store %Tag %0, %Tag* %create.value, align 4
  %n.index = alloca i32, align 4
  store i32 0, i32* %n.index, align 4
  store i32 0, i32* %n.index, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %1 = call i1 @operator.in(%Tag* %create.value, i32* %n.index, i32* %n)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %t = alloca %Tag, align 8
  %n1 = load i32, i32* %n, align 4
  %2 = add i32 %n1, 100
  %3 = call %Tag @create(i32 %2)
  store %Tag %3, %Tag* %t, align 4
  %n3 = load i32, i32* %n, align 4
  %4 = icmp eq i32 %n3, 2
  br i1 %4, label %then4, label %end2

then4:                                            ; preds = %then
  call void @operator.drop(%Tag* %t)
  br label %end

end2:                                             ; preds = %then
  call void @operator.drop(%Tag* %t)
  br label %loop

end:                                              ; preds = %then4, %loop
  call void @operator.drop(%Tag* %create.value)
  %5 = alloca [5 x i8], align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 0
  store i8 101, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 1
  store i8 110, i8* %7, align 1
  %8 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 2
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 3
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 4
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 0
  %12 = call i32 (i8*, ...) @printf(i8* %11)
  ret i32 0
}
```

## 060 — drop: operator drop takes one &Struct

```llvm
```

## 061 — copy: operator = builds a declared struct from another

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %right2 = load %Vec*, %Vec** %right, align 8
  %attr3 = getelementptr inbounds %Vec, %Vec* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  store i32 %attr4, i32* %attr, align 4
  %left5 = load %Vec*, %Vec** %left, align 8
  %attr6 = getelementptr inbounds %Vec, %Vec* %left5, i32 0, i32 1
  store i32 99, i32* %attr6, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %b = alloca %Vec, align 8
  %copy = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, %Vec* %a)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %b, align 4
  %0 = alloca [12 x i8], align 1
  %1 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 0
  store i8 100, i8* %1, align 1
  %2 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 1
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 2
  store i8 99, i8* %3, align 1
  %4 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 3
  store i8 108, i8* %4, align 1
  %5 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 4
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 5
  store i8 37, i8* %6, align 1
  %7 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 6
  store i8 100, i8* %7, align 1
  %8 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 7
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 8
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 9
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 10
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 11
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [12 x i8], [12 x i8]* %0, i32 0, i32 0
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %14 = call i32 (i8*, ...) @printf(i8* %13, i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 062 — copy: operator = is used on reassignment

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %1, %Vec** %right, align 8
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %right2 = load %Vec*, %Vec** %right, align 8
  %attr3 = getelementptr inbounds %Vec, %Vec* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  store i32 %attr4, i32* %attr, align 4
  %left5 = load %Vec*, %Vec** %left, align 8
  %attr6 = getelementptr inbounds %Vec, %Vec* %left5, i32 0, i32 1
  store i32 99, i32* %attr6, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %c = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %c, align 4
  %copy = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, %Vec* %a)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %c, align 4
  %0 = alloca [14 x i8], align 1
  %1 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 0
  store i8 97, i8* %1, align 1
  %2 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 1
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 2
  store i8 115, i8* %3, align 1
  %4 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 3
  store i8 105, i8* %4, align 1
  %5 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 4
  store i8 103, i8* %5, align 1
  %6 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 5
  store i8 110, i8* %6, align 1
  %7 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 6
  store i8 32, i8* %7, align 1
  %8 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 7
  store i8 37, i8* %8, align 1
  %9 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 8
  store i8 100, i8* %9, align 1
  %10 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 9
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 10
  store i8 37, i8* %11, align 1
  %12 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 11
  store i8 100, i8* %12, align 1
  %13 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 12
  store i8 10, i8* %13, align 1
  %14 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 13
  store i8 0, i8* %14, align 1
  %15 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 0
  %attr2 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %16 = call i32 (i8*, ...) @printf(i8* %15, i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 063 — copy: operator = from another type, on declaration and assignment

```llvm
%Vec = type { i32, i32 }

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, i32 %1) {
entry:
  %left = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %left1 = load %Vec*, %Vec** %left, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %left1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  store i32 %n2, i32* %attr, align 4
  %left3 = load %Vec*, %Vec** %left, align 8
  %attr4 = getelementptr inbounds %Vec, %Vec* %left3, i32 0, i32 1
  %n5 = load i32, i32* %n, align 4
  %2 = mul i32 %n5, 2
  store i32 %2, i32* %attr4, align 4
  ret void
}

define i32 @main() {
entry:
  %v = alloca %Vec, align 8
  %copy = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, i32 4)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %v, align 4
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
  %attr = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 1
  %attr4 = load i32, i32* %attr3, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %attr2, i32 %attr4)
  %copy5 = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %copy5, align 4
  call void @"operator="(%Vec* %copy5, i32 7)
  %copy6 = load %Vec, %Vec* %copy5, align 4
  store %Vec %copy6, %Vec* %v, align 4
  %10 = alloca [7 x i8], align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 0
  store i8 37, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 1
  store i8 100, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 2
  store i8 32, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 3
  store i8 37, i8* %14, align 1
  %15 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 4
  store i8 100, i8* %15, align 1
  %16 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 5
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 6
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [7 x i8], [7 x i8]* %10, i32 0, i32 0
  %attr7 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %attr9 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %19 = call i32 (i8*, ...) @printf(i8* %18, i32 %attr8, i32 %attr10)
  ret i32 0
}
```

## 064 — copy: a call result is moved, not copied

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %3 = alloca [9 x i8], align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  store i8 99, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 1
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 2
  store i8 112, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 3
  store i8 121, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 4
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 5
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 6
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 7
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 8
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %14 = call i32 (i8*, ...) @printf(i8* %13, i32 %attr7)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %b = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %b, align 4
  %1 = alloca [6 x i8], align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  store i8 98, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 1
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 2
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 3
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 4
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 5
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  %attr = getelementptr inbounds %Tag, %Tag* %b, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %attr1)
  call void @operator.drop(%Tag* %b)
  ret i32 0
}
```

## 065 — copy: a by-value argument is copied and dropped by the callee

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %3 = alloca [9 x i8], align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  store i8 99, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 1
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 2
  store i8 112, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 3
  store i8 121, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 4
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 5
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 6
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 7
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 8
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %14 = call i32 (i8*, ...) @printf(i8* %13, i32 %attr7)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @take(%Tag %0) {
entry:
  %t = alloca %Tag, align 8
  store %Tag %0, %Tag* %t, align 4
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 116, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 107, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 101, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr1)
  %attr2 = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  call void @operator.drop(%Tag* %t)
  ret i32 %attr3
}

define i32 @main() {
entry:
  %a = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  %n = alloca i32, align 4
  %copy = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %copy, align 4
  call void @"operator="(%Tag* %copy, %Tag* %a)
  %copy1 = load %Tag, %Tag* %copy, align 4
  %1 = call i32 @take(%Tag %copy1)
  store i32 %1, i32* %n, align 4
  %2 = alloca [10 x i8], align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 0
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 1
  store i8 102, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 2
  store i8 116, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 3
  store i8 101, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 4
  store i8 114, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 5
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 6
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 7
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 8
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 9
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  %14 = call i32 (i8*, ...) @printf(i8* %13, i32 %n2)
  %m = alloca i32, align 4
  %15 = call %Tag @create(i32 2)
  %16 = call i32 @take(%Tag %15)
  store i32 %16, i32* %m, align 4
  %17 = alloca [8 x i8], align 1
  %18 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 0
  store i8 101, i8* %18, align 1
  %19 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 1
  store i8 110, i8* %19, align 1
  %20 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 2
  store i8 100, i8* %20, align 1
  %21 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 3
  store i8 32, i8* %21, align 1
  %22 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 4
  store i8 37, i8* %22, align 1
  %23 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 5
  store i8 100, i8* %23, align 1
  %24 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 6
  store i8 10, i8* %24, align 1
  %25 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 7
  store i8 0, i8* %25, align 1
  %26 = getelementptr inbounds [8 x i8], [8 x i8]* %17, i32 0, i32 0
  %m3 = load i32, i32* %m, align 4
  %27 = call i32 (i8*, ...) @printf(i8* %26, i32 %m3)
  call void @operator.drop(%Tag* %a)
  ret i32 0
}
```

## 066 — copy: a struct with drop and no operator = can't be copied

```llvm
```

## 067 — copy: a struct with drop and no operator = can't be passed by value

```llvm
```

## 068 — copy: returning an attribute copies it

```llvm
%Tag = type { i32 }
%Holder = type { %Tag }

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %3 = alloca [9 x i8], align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  store i8 99, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 1
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 2
  store i8 112, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 3
  store i8 121, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 4
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 5
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 6
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 7
  store i8 10, i8* %11, align 1
  %12 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 8
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [9 x i8], [9 x i8]* %3, i32 0, i32 0
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %14 = call i32 (i8*, ...) @printf(i8* %13, i32 %attr7)
  ret void
}

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define %Tag @inner(%Holder* %0) {
entry:
  %h = alloca %Holder*, align 8
  store %Holder* %0, %Holder** %h, align 8
  %h1 = load %Holder*, %Holder** %h, align 8
  %attr = getelementptr inbounds %Holder, %Holder* %h1, i32 0, i32 0
  %copy = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %copy, align 4
  call void @"operator="(%Tag* %copy, %Tag* %attr)
  %copy2 = load %Tag, %Tag* %copy, align 4
  ret %Tag %copy2
}

define i32 @main() {
entry:
  %h = alloca %Holder, align 8
  store %Holder zeroinitializer, %Holder* %h, align 4
  %attr = getelementptr inbounds %Holder, %Holder* %h, i32 0, i32 0
  %attr1 = getelementptr inbounds %Tag, %Tag* %attr, i32 0, i32 0
  store i32 5, i32* %attr1, align 4
  %t = alloca %Tag, align 8
  %0 = call %Tag @inner(%Holder* %h)
  store %Tag %0, %Tag* %t, align 4
  %1 = alloca [8 x i8], align 1
  %2 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  store i8 103, i8* %2, align 1
  %3 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 1
  store i8 111, i8* %3, align 1
  %4 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 2
  store i8 116, i8* %4, align 1
  %5 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 3
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 4
  store i8 37, i8* %6, align 1
  %7 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 5
  store i8 100, i8* %7, align 1
  %8 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 6
  store i8 10, i8* %8, align 1
  %9 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 7
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  %attr2 = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %11 = call i32 (i8*, ...) @printf(i8* %10, i32 %attr3)
  call void @operator.drop(%Tag* %t)
  %attr4 = getelementptr inbounds %Holder, %Holder* %h, i32 0, i32 0
  call void @operator.drop(%Tag* %attr4)
  ret i32 0
}
```

## 069 — copy: a plain struct is copied bit by bit

```llvm
%Vec = type { i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %b = alloca %Vec, align 8
  %a1 = load %Vec, %Vec* %a, align 4
  store %Vec %a1, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 4, i32* %attr2, align 4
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
  %attr3 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %attr5 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %9 = call i32 (i8*, ...) @printf(i8* %8, i32 %attr4, i32 %attr6)
  ret i32 0
}
```

## 070 — static: a pub fn has no self, is called with ::, and statics compose

```llvm
%Room = type { i32 }
%Tower = type { i32 }

declare i32 @printf(i8*, ...)

define %Room @Room.create(i32 %0) {
entry:
  %f = alloca i32, align 4
  store i32 %0, i32* %f, align 4
  %r = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %r, align 4
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %f1 = load i32, i32* %f, align 4
  store i32 %f1, i32* %attr, align 4
  %r2 = load %Room, %Room* %r, align 4
  ret %Room %r2
}

define %Room @Room.zero() {
entry:
  %0 = call %Room @Room.create(i32 0)
  ret %Room %0
}

define i32 @Room.level(i32 %0) {
entry:
  %f = alloca i32, align 4
  store i32 %0, i32* %f, align 4
  %f1 = load i32, i32* %f, align 4
  %1 = mul i32 %f1, 10
  ret i32 %1
}

define i32 @Room.depth(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define %Tower @Tower.create(i32 %0) {
entry:
  %h = alloca i32, align 4
  store i32 %0, i32* %h, align 4
  %t = alloca %Tower, align 8
  store %Tower zeroinitializer, %Tower* %t, align 4
  %attr = getelementptr inbounds %Tower, %Tower* %t, i32 0, i32 0
  %h1 = load i32, i32* %h, align 4
  store i32 %h1, i32* %attr, align 4
  %t2 = load %Tower, %Tower* %t, align 4
  ret %Tower %t2
}

define i32 @main() {
entry:
  %a = alloca %Room, align 8
  %0 = call %Room @Room.create(i32 3)
  store %Room %0, %Room* %a, align 4
  %b = alloca %Tower, align 8
  %1 = call %Tower @Tower.create(i32 9)
  store %Tower %1, %Tower* %b, align 4
  %2 = alloca [18 x i8], align 1
  %3 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 0
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 1
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 2
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 3
  store i8 109, i8* %6, align 1
  %7 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 4
  store i8 32, i8* %7, align 1
  %8 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 5
  store i8 37, i8* %8, align 1
  %9 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 6
  store i8 100, i8* %9, align 1
  %10 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 7
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 8
  store i8 116, i8* %11, align 1
  %12 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 9
  store i8 111, i8* %12, align 1
  %13 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 10
  store i8 119, i8* %13, align 1
  %14 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 11
  store i8 101, i8* %14, align 1
  %15 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 12
  store i8 114, i8* %15, align 1
  %16 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 13
  store i8 32, i8* %16, align 1
  %17 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 14
  store i8 37, i8* %17, align 1
  %18 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 15
  store i8 100, i8* %18, align 1
  %19 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 16
  store i8 10, i8* %19, align 1
  %20 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 17
  store i8 0, i8* %20, align 1
  %21 = getelementptr inbounds [18 x i8], [18 x i8]* %2, i32 0, i32 0
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Tower, %Tower* %b, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %22 = call i32 (i8*, ...) @printf(i8* %21, i32 %attr1, i32 %attr3)
  %23 = alloca [9 x i8], align 1
  %24 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 0
  store i8 122, i8* %24, align 1
  %25 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 1
  store i8 101, i8* %25, align 1
  %26 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 2
  store i8 114, i8* %26, align 1
  %27 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 3
  store i8 111, i8* %27, align 1
  %28 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 4
  store i8 32, i8* %28, align 1
  %29 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 5
  store i8 37, i8* %29, align 1
  %30 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 6
  store i8 100, i8* %30, align 1
  %31 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 7
  store i8 10, i8* %31, align 1
  %32 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 8
  store i8 0, i8* %32, align 1
  %33 = getelementptr inbounds [9 x i8], [9 x i8]* %23, i32 0, i32 0
  %34 = call %Room @Room.zero()
  %zero.value = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %zero.value, align 4
  store %Room %34, %Room* %zero.value, align 4
  %attr4 = getelementptr inbounds %Room, %Room* %zero.value, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %35 = call i32 (i8*, ...) @printf(i8* %33, i32 %attr5)
  %36 = alloca [10 x i8], align 1
  %37 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 0
  store i8 108, i8* %37, align 1
  %38 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 1
  store i8 101, i8* %38, align 1
  %39 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 2
  store i8 118, i8* %39, align 1
  %40 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 3
  store i8 101, i8* %40, align 1
  %41 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 4
  store i8 108, i8* %41, align 1
  %42 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 5
  store i8 32, i8* %42, align 1
  %43 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 6
  store i8 37, i8* %43, align 1
  %44 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 7
  store i8 100, i8* %44, align 1
  %45 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 8
  store i8 10, i8* %45, align 1
  %46 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 9
  store i8 0, i8* %46, align 1
  %47 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 0
  %48 = call i32 @Room.level(i32 4)
  %49 = call i32 (i8*, ...) @printf(i8* %47, i32 %48)
  %50 = alloca [11 x i8], align 1
  %51 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 0
  store i8 109, i8* %51, align 1
  %52 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 1
  store i8 101, i8* %52, align 1
  %53 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 2
  store i8 116, i8* %53, align 1
  %54 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 3
  store i8 104, i8* %54, align 1
  %55 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 4
  store i8 111, i8* %55, align 1
  %56 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 5
  store i8 100, i8* %56, align 1
  %57 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 6
  store i8 32, i8* %57, align 1
  %58 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 7
  store i8 37, i8* %58, align 1
  %59 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 8
  store i8 100, i8* %59, align 1
  %60 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 9
  store i8 10, i8* %60, align 1
  %61 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 10
  store i8 0, i8* %61, align 1
  %62 = getelementptr inbounds [11 x i8], [11 x i8]* %50, i32 0, i32 0
  %63 = call %Room @Room.create(i32 5)
  %create.value = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %create.value, align 4
  store %Room %63, %Room* %create.value, align 4
  %64 = call i32 @Room.depth(%Room* %create.value)
  %65 = call i32 (i8*, ...) @printf(i8* %62, i32 %64)
  %n = alloca i32, align 4
  %66 = call %Room @Room.create(i32 2)
  %create.value6 = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %create.value6, align 4
  store %Room %66, %Room* %create.value6, align 4
  %67 = call i32 @Room.depth(%Room* %create.value6)
  %68 = call %Tower @Tower.create(i32 1)
  %create.value7 = alloca %Tower, align 8
  store %Tower zeroinitializer, %Tower* %create.value7, align 4
  store %Tower %68, %Tower* %create.value7, align 4
  %attr8 = getelementptr inbounds %Tower, %Tower* %create.value7, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %69 = add i32 %67, %attr9
  store i32 %69, i32* %n, align 4
  %70 = alloca [10 x i8], align 1
  %71 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 0
  store i8 109, i8* %71, align 1
  %72 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 1
  store i8 105, i8* %72, align 1
  %73 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 2
  store i8 120, i8* %73, align 1
  %74 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 3
  store i8 101, i8* %74, align 1
  %75 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 4
  store i8 100, i8* %75, align 1
  %76 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 5
  store i8 32, i8* %76, align 1
  %77 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 6
  store i8 37, i8* %77, align 1
  %78 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 7
  store i8 100, i8* %78, align 1
  %79 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 8
  store i8 10, i8* %79, align 1
  %80 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 9
  store i8 0, i8* %80, align 1
  %81 = getelementptr inbounds [10 x i8], [10 x i8]* %70, i32 0, i32 0
  %n10 = load i32, i32* %n, align 4
  %82 = call i32 (i8*, ...) @printf(i8* %81, i32 %n10)
  ret i32 0
}
```

## 071 — static: calling a non-pub method with ::

```llvm
```

## 072 — static: :: on a name that does not exist

```llvm
```

## 073 — static: :: on a struct needs a call

```llvm
```

## 074 — static: pub inside a struct must be followed by fn

```llvm
```

## 075 — static: an instance method called with :: instead of .

```llvm
```

## 076 — static: a pub fn called with . instead of ::

```llvm
```

## 077 — static: pub may only be used inside a struct

```llvm
```

## 078 — drop: globals and mod globals are dropped when main ends

```llvm
%Tag = type { i32 }

@app.t = global %Tag zeroinitializer
@a = global %Tag zeroinitializer
@b = global %Tag zeroinitializer

declare i32 @printf(i8*, ...)

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @make(i32 %0) {
entry:
  %id = alloca i32, align 4
  store i32 %0, i32* %id, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %id1 = load i32, i32* %id, align 4
  store i32 %id1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  store i32 1, i32* getelementptr inbounds (%Tag, %Tag* @a, i32 0, i32 0), align 4
  store i32 2, i32* getelementptr inbounds (%Tag, %Tag* @b, i32 0, i32 0), align 4
  store i32 3, i32* getelementptr inbounds (%Tag, %Tag* @app.t, i32 0, i32 0), align 4
  %local = alloca %Tag, align 8
  %0 = call %Tag @make(i32 9)
  store %Tag %0, %Tag* %local, align 4
  %1 = alloca [5 x i8], align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  store i8 114, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 1
  store i8 117, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 2
  store i8 110, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 3
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 4
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  %8 = call i32 (i8*, ...) @printf(i8* %7)
  call void @operator.drop(%Tag* %local)
  call void @operator.drop(%Tag* @b)
  call void @operator.drop(%Tag* @a)
  call void @operator.drop(%Tag* @app.t)
  ret i32 0
}
```

## 079 — drop: globals are dropped on an early return from main

```llvm
%Tag = type { i32 }

@app.t = global %Tag zeroinitializer
@g = global %Tag zeroinitializer

declare i32 @printf(i8*, ...)

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define void @stop(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %local = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %local, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %local, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 116, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %n2)
  call void @operator.drop(%Tag* %local)
  ret void
}

define i32 @main() {
entry:
  store i32 1, i32* getelementptr inbounds (%Tag, %Tag* @g, i32 0, i32 0), align 4
  store i32 2, i32* getelementptr inbounds (%Tag, %Tag* @app.t, i32 0, i32 0), align 4
  call void @stop(i32 7)
  %attr = load i32, i32* getelementptr inbounds (%Tag, %Tag* @g, i32 0, i32 0), align 4
  %0 = icmp eq i32 %attr, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 114, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 108, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 121, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %10 = call i32 (i8*, ...) @printf(i8* %9)
  call void @operator.drop(%Tag* @g)
  call void @operator.drop(%Tag* @app.t)
  ret i32 1

end:                                              ; preds = %entry
  call void @operator.drop(%Tag* @g)
  call void @operator.drop(%Tag* @app.t)
  ret i32 0
}
```

## 080 — drop: globals are dropped when main falls off its end

```llvm
%Tag = type { i32 }

@g = global %Tag zeroinitializer

declare i32 @printf(i8*, ...)

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  store i32 5, i32* getelementptr inbounds (%Tag, %Tag* @g, i32 0, i32 0), align 4
  %0 = alloca [5 x i8], align 1
  %1 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  store i8 101, i8* %1, align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 1
  store i8 110, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 2
  store i8 100, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 3
  store i8 10, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 4
  store i8 0, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  %7 = call i32 (i8*, ...) @printf(i8* %6)
  call void @operator.drop(%Tag* @g)
  ret i32 0
}
```

## 081 — string: a String on malloc, copied, passed by ref and returned

```llvm
%String = type { i8*, i64 }

declare i32 @printf(i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  %right = alloca i8*, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left1, i32 0, i32 1
  %right2 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right2)
  store i64 %2, i64* %attr, align 8
  %left3 = load %String*, %String** %left, align 8
  %attr4 = getelementptr inbounds %String, %String* %left3, i32 0, i32 0
  %left5 = load %String*, %String** %left, align 8
  %attr6 = getelementptr inbounds %String, %String* %left5, i32 0, i32 1
  %attr7 = load i64, i64* %attr6, align 8
  %3 = add i64 %attr7, 1
  %4 = call i8* @malloc(i64 %3)
  store i8* %4, i8** %attr4, align 8
  %left8 = load %String*, %String** %left, align 8
  %attr9 = getelementptr inbounds %String, %String* %left8, i32 0, i32 0
  %attr10 = load i8*, i8** %attr9, align 8
  %right11 = load i8*, i8** %right, align 8
  %left12 = load %String*, %String** %left, align 8
  %attr13 = getelementptr inbounds %String, %String* %left12, i32 0, i32 1
  %attr14 = load i64, i64* %attr13, align 8
  %5 = add i64 %attr14, 1
  %6 = call i8* @memcpy(i8* %attr10, i8* %right11, i64 %5)
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  %right = alloca %String*, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %attr3)
  %copy4 = load %String, %String* %copy, align 8
  call void @operator.drop(%String* %left1)
  store %String %copy4, %String* %left1, align 8
  ret void
}

define void @operator.drop(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr2)
  ret void
}

define %String @greet(%String* %0) {
entry:
  %name = alloca %String*, align 8
  store %String* %0, %String** %name, align 8
  %hello = alloca %String, align 8
  %1 = alloca [6 x i8], align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  store i8 104, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 1
  store i8 101, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 2
  store i8 108, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 3
  store i8 108, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 4
  store i8 111, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 5
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %1, i32 0, i32 0
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %8)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %hello, align 8
  %9 = alloca [7 x i8], align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 0
  store i8 37, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 1
  store i8 115, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 2
  store i8 32, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 3
  store i8 37, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 4
  store i8 115, i8* %14, align 1
  %15 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 5
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 6
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [7 x i8], [7 x i8]* %9, i32 0, i32 0
  %attr = getelementptr inbounds %String, %String* %hello, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %name3 = load %String*, %String** %name, align 8
  %attr4 = getelementptr inbounds %String, %String* %name3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  %18 = call i32 (i8*, ...) @printf(i8* %17, i8* %attr2, i8* %attr5)
  %hello6 = load %String, %String* %hello, align 8
  ret %String %hello6
}

define i32 @main() {
entry:
  %name = alloca %String, align 8
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 117, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 114, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %5)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  %copy2 = alloca %String, align 8
  %copy3 = alloca %String, align 8
  store %String zeroinitializer, %String* %copy3, align 8
  call void @"operator=.1"(%String* %copy3, %String* %name)
  %copy4 = load %String, %String* %copy3, align 8
  store %String %copy4, %String* %copy2, align 8
  %attr = getelementptr inbounds %String, %String* %copy2, i32 0, i32 0
  %attr5 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr5, i32 0
  store i8 85, i8* %access, align 1
  %6 = alloca [10 x i8], align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 0
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 1
  store i8 115, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 2
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 3
  store i8 37, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 4
  store i8 115, i8* %11, align 1
  %12 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 5
  store i8 32, i8* %12, align 1
  %13 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 6
  store i8 37, i8* %13, align 1
  %14 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 7
  store i8 100, i8* %14, align 1
  %15 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 8
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 9
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [10 x i8], [10 x i8]* %6, i32 0, i32 0
  %attr6 = getelementptr inbounds %String, %String* %name, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %attr8 = getelementptr inbounds %String, %String* %copy2, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %attr10 = getelementptr inbounds %String, %String* %copy2, i32 0, i32 1
  %attr11 = load i64, i64* %attr10, align 8
  %18 = call i32 (i8*, ...) @printf(i8* %17, i8* %attr7, i8* %attr9, i64 %attr11)
  %back = alloca %String, align 8
  %19 = call %String @greet(%String* %name)
  store %String %19, %String* %back, align 8
  %20 = alloca [4 x i8], align 1
  %21 = getelementptr inbounds [4 x i8], [4 x i8]* %20, i32 0, i32 0
  store i8 37, i8* %21, align 1
  %22 = getelementptr inbounds [4 x i8], [4 x i8]* %20, i32 0, i32 1
  store i8 115, i8* %22, align 1
  %23 = getelementptr inbounds [4 x i8], [4 x i8]* %20, i32 0, i32 2
  store i8 10, i8* %23, align 1
  %24 = getelementptr inbounds [4 x i8], [4 x i8]* %20, i32 0, i32 3
  store i8 0, i8* %24, align 1
  %25 = getelementptr inbounds [4 x i8], [4 x i8]* %20, i32 0, i32 0
  %attr12 = getelementptr inbounds %String, %String* %back, i32 0, i32 0
  %attr13 = load i8*, i8** %attr12, align 8
  %26 = call i32 (i8*, ...) @printf(i8* %25, i8* %attr13)
  call void @operator.drop(%String* %back)
  call void @operator.drop(%String* %copy2)
  call void @operator.drop(%String* %name)
  ret i32 0
}
```

## 082 — drop: the old value is dropped when a variable is reassigned

```llvm
%Tag = type { i32 }

declare i32 @printf(i8*, ...)

define void @operator.drop(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %1 = alloca [9 x i8], align 1
  %2 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 1
  store i8 114, i8* %3, align 1
  %4 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 2
  store i8 111, i8* %4, align 1
  %5 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 3
  store i8 112, i8* %5, align 1
  %6 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 4
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 5
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 6
  store i8 100, i8* %8, align 1
  %9 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 7
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 8
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [9 x i8], [9 x i8]* %1, i32 0, i32 0
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 %attr2)
  ret void
}

define %Tag @make(i32 %0) {
entry:
  %id = alloca i32, align 4
  store i32 %0, i32* %id, align 4
  %t = alloca %Tag, align 8
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %id1 = load i32, i32* %id, align 4
  store i32 %id1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %tag = alloca %Tag, align 8
  %0 = call %Tag @make(i32 1)
  store %Tag %0, %Tag* %tag, align 4
  %1 = call %Tag @make(i32 2)
  call void @operator.drop(%Tag* %tag)
  store %Tag %1, %Tag* %tag, align 4
  %2 = alloca [5 x i8], align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  store i8 101, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 1
  store i8 110, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 2
  store i8 100, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 3
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 4
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  %9 = call i32 (i8*, ...) @printf(i8* %8)
  call void @operator.drop(%Tag* %tag)
  ret i32 0
}
```

## 083 — operator $: a struct turns into text, through another struct too

```llvm
%String = type { i8*, i64 }
%Point = type { i32 }

@0 = private unnamed_addr constant [3 x i8] c"%d\00", align 1

declare i32 @printf(i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  %right = alloca i8*, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %2 = icmp ne i8* %attr2, null
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %left3 = load %String*, %String** %left, align 8
  %attr4 = getelementptr inbounds %String, %String* %left3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  call void @free(i8* %attr5)
  %left6 = load %String*, %String** %left, align 8
  %attr7 = getelementptr inbounds %String, %String* %left6, i32 0, i32 1
  store i64 0, i64* %attr7, align 8
  br label %end

end:                                              ; preds = %then, %entry
  %left8 = load %String*, %String** %left, align 8
  %attr9 = getelementptr inbounds %String, %String* %left8, i32 0, i32 1
  %right10 = load i8*, i8** %right, align 8
  %3 = call i64 @strlen(i8* %right10)
  store i64 %3, i64* %attr9, align 8
  %left11 = load %String*, %String** %left, align 8
  %attr12 = getelementptr inbounds %String, %String* %left11, i32 0, i32 0
  %left13 = load %String*, %String** %left, align 8
  %attr14 = getelementptr inbounds %String, %String* %left13, i32 0, i32 1
  %attr15 = load i64, i64* %attr14, align 8
  %4 = add i64 %attr15, 1
  %5 = call i8* @malloc(i64 %4)
  store i8* %5, i8** %attr12, align 8
  %left16 = load %String*, %String** %left, align 8
  %attr17 = getelementptr inbounds %String, %String* %left16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %right19 = load i8*, i8** %right, align 8
  %left20 = load %String*, %String** %left, align 8
  %attr21 = getelementptr inbounds %String, %String* %left20, i32 0, i32 1
  %attr22 = load i64, i64* %attr21, align 8
  %6 = add i64 %attr22, 1
  %7 = call i8* @memcpy(i8* %attr18, i8* %right19, i64 %6)
  ret void
}

define void @"operator=.1"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  %right = alloca %String*, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %attr3)
  %copy4 = load %String, %String* %copy, align 8
  call void @operator.drop(%String* %left1)
  store %String %copy4, %String* %left1, align 8
  ret void
}

define void @operator.drop(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  call void @free(i8* %attr2)
  ret void
}

define i8* @"operator$"(%String* %0) {
entry:
  %value = alloca %String*, align 8
  store %String* %0, %String** %value, align 8
  %value1 = load %String*, %String** %value, align 8
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define %String @"operator$.2"(%Point* %0) {
entry:
  %value = alloca %Point*, align 8
  store %Point* %0, %Point** %value, align 8
  %text = alloca %String, align 8
  %1 = alloca [8 x i8], align 1
  %2 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  store i8 97, i8* %2, align 1
  %3 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 1
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 2
  store i8 112, i8* %4, align 1
  %5 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 3
  store i8 111, i8* %5, align 1
  %6 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 4
  store i8 105, i8* %6, align 1
  %7 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 5
  store i8 110, i8* %7, align 1
  %8 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 6
  store i8 116, i8* %8, align 1
  %9 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 7
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [8 x i8], [8 x i8]* %1, i32 0, i32 0
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %10)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %text, align 8
  %text2 = load %String, %String* %text, align 8
  ret %String %text2
}

define i32 @main() {
entry:
  %name = alloca %String, align 8
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 117, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 114, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %5)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  %6 = alloca [6 x i8], align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 0
  store i8 97, i8* %7, align 1
  %8 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 1
  store i8 103, i8* %8, align 1
  %9 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 2
  store i8 97, i8* %9, align 1
  %10 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 3
  store i8 105, i8* %10, align 1
  %11 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 4
  store i8 110, i8* %11, align 1
  %12 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 5
  store i8 0, i8* %12, align 1
  %13 = getelementptr inbounds [6 x i8], [6 x i8]* %6, i32 0, i32 0
  %copy2 = alloca %String, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator="(%String* %copy2, i8* %13)
  %copy3 = load %String, %String* %copy2, align 8
  call void @operator.drop(%String* %name)
  store %String %copy3, %String* %name, align 8
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %14 = alloca [4 x i8], align 1
  %15 = getelementptr inbounds [4 x i8], [4 x i8]* %14, i32 0, i32 0
  store i8 37, i8* %15, align 1
  %16 = getelementptr inbounds [4 x i8], [4 x i8]* %14, i32 0, i32 1
  store i8 115, i8* %16, align 1
  %17 = getelementptr inbounds [4 x i8], [4 x i8]* %14, i32 0, i32 2
  store i8 10, i8* %17, align 1
  %18 = getelementptr inbounds [4 x i8], [4 x i8]* %14, i32 0, i32 3
  store i8 0, i8* %18, align 1
  %19 = getelementptr inbounds [4 x i8], [4 x i8]* %14, i32 0, i32 0
  %20 = call i8* @"operator$"(%String* %name)
  %21 = call i32 (i8*, ...) @printf(i8* %19, i8* %20)
  %22 = alloca [4 x i8], align 1
  %23 = getelementptr inbounds [4 x i8], [4 x i8]* %22, i32 0, i32 0
  store i8 37, i8* %23, align 1
  %24 = getelementptr inbounds [4 x i8], [4 x i8]* %22, i32 0, i32 1
  store i8 115, i8* %24, align 1
  %25 = getelementptr inbounds [4 x i8], [4 x i8]* %22, i32 0, i32 2
  store i8 10, i8* %25, align 1
  %26 = getelementptr inbounds [4 x i8], [4 x i8]* %22, i32 0, i32 3
  store i8 0, i8* %26, align 1
  %27 = getelementptr inbounds [4 x i8], [4 x i8]* %22, i32 0, i32 0
  %28 = call %String @"operator$.2"(%Point* %p)
  %"operator$.value" = alloca %String, align 8
  store %String zeroinitializer, %String* %"operator$.value", align 8
  store %String %28, %String* %"operator$.value", align 8
  %29 = call i8* @"operator$"(%String* %"operator$.value")
  %30 = call i32 (i8*, ...) @printf(i8* %27, i8* %29)
  call void @operator.drop(%String* %"operator$.value")
  %31 = alloca [11 x i8], align 1
  %32 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 0
  store i8 37, i8* %32, align 1
  %33 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 1
  store i8 115, i8* %33, align 1
  %34 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 2
  store i8 32, i8* %34, align 1
  %35 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 3
  store i8 97, i8* %35, align 1
  %36 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 4
  store i8 110, i8* %36, align 1
  %37 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 5
  store i8 100, i8* %37, align 1
  %38 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 6
  store i8 32, i8* %38, align 1
  %39 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 7
  store i8 37, i8* %39, align 1
  %40 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 8
  store i8 115, i8* %40, align 1
  %41 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 9
  store i8 10, i8* %41, align 1
  %42 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 10
  store i8 0, i8* %42, align 1
  %43 = getelementptr inbounds [11 x i8], [11 x i8]* %31, i32 0, i32 0
  %44 = call i8* @"operator$"(%String* %name)
  %45 = call %String @"operator$.2"(%Point* %p)
  %"operator$.value4" = alloca %String, align 8
  store %String zeroinitializer, %String* %"operator$.value4", align 8
  store %String %45, %String* %"operator$.value4", align 8
  %46 = call i8* @"operator$"(%String* %"operator$.value4")
  %47 = call i32 (i8*, ...) @printf(i8* %43, i8* %44, i8* %46)
  call void @operator.drop(%String* %"operator$.value4")
  %48 = alloca [4 x i8], align 1
  %49 = getelementptr inbounds [4 x i8], [4 x i8]* %48, i32 0, i32 0
  store i8 37, i8* %49, align 1
  %50 = getelementptr inbounds [4 x i8], [4 x i8]* %48, i32 0, i32 1
  store i8 115, i8* %50, align 1
  %51 = getelementptr inbounds [4 x i8], [4 x i8]* %48, i32 0, i32 2
  store i8 10, i8* %51, align 1
  %52 = getelementptr inbounds [4 x i8], [4 x i8]* %48, i32 0, i32 3
  store i8 0, i8* %52, align 1
  %53 = getelementptr inbounds [4 x i8], [4 x i8]* %48, i32 0, i32 0
  %54 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %55 = add i32 %54, 1
  %56 = sext i32 %55 to i64
  %57 = call i8* @malloc(i64 %56)
  %58 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %57, i64 %56, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %59 = call i32 (i8*, ...) @printf(i8* %53, i8* %57)
  call void @free(i8* %57)
  call void @operator.drop(%String* %name)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)
```

## 084 — operator $: a struct without it can't be turned into text

```llvm
```

## 085 — operator $: two that call each other never end

```llvm
```

## 086 — format string: built-in types, char as a letter, structs through operator $

```llvm
%Point = type { i8* }

@0 = private unnamed_addr constant [19 x i8] c"%s%c%s%d%s%s%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@5 = private unnamed_addr constant [13 x i8] c"%s%f%s%llu%s\00", align 1
@6 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1

declare i32 @printf(i8*, ...)

define i8* @"operator$"(%Point* %0) {
entry:
  %value = alloca %Point*, align 8
  store %Point* %0, %Point** %value, align 8
  %value1 = load %Point*, %Point** %value, align 8
  %attr = getelementptr inbounds %Point, %Point* %value1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define i32 @main() {
entry:
  %letter = alloca i8, align 1
  store i8 65, i8* %letter, align 1
  %number = alloca i8, align 1
  store i8 65, i8* %number, align 1
  %ok = alloca i1, align 1
  store i1 true, i1* %ok, align 1
  %ratio = alloca float, align 4
  store float 1.500000e+00, float* %ratio, align 4
  %large = alloca i64, align 8
  store i64 -446744073709551616, i64* %large, align 8
  %name = alloca i8*, align 8
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 117, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 114, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 97, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8* %5, i8** %name, align 8
  %point = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %point, align 8
  %attr = getelementptr inbounds %Point, %Point* %point, i32 0, i32 0
  %6 = alloca [7 x i8], align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 0
  store i8 40, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 1
  store i8 51, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 2
  store i8 44, i8* %9, align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 3
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 4
  store i8 52, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 5
  store i8 41, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 6
  store i8 0, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 0
  store i8* %14, i8** %attr, align 8
  %15 = alloca [6 x i8], align 1
  %16 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 0
  store i8 99, i8* %16, align 1
  %17 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 1
  store i8 104, i8* %17, align 1
  %18 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 2
  store i8 97, i8* %18, align 1
  %19 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 3
  store i8 114, i8* %19, align 1
  %20 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 4
  store i8 32, i8* %20, align 1
  %21 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 5
  store i8 0, i8* %21, align 1
  %22 = getelementptr inbounds [6 x i8], [6 x i8]* %15, i32 0, i32 0
  %letter1 = load i8, i8* %letter, align 1
  %23 = sext i8 %letter1 to i32
  %24 = alloca [6 x i8], align 1
  %25 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 0
  store i8 44, i8* %25, align 1
  %26 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 1
  store i8 32, i8* %26, align 1
  %27 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 2
  store i8 105, i8* %27, align 1
  %28 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 3
  store i8 56, i8* %28, align 1
  %29 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 4
  store i8 32, i8* %29, align 1
  %30 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 5
  store i8 0, i8* %30, align 1
  %31 = getelementptr inbounds [6 x i8], [6 x i8]* %24, i32 0, i32 0
  %number2 = load i8, i8* %number, align 1
  %32 = sext i8 %number2 to i32
  %33 = alloca [8 x i8], align 1
  %34 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 0
  store i8 44, i8* %34, align 1
  %35 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 1
  store i8 32, i8* %35, align 1
  %36 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 2
  store i8 98, i8* %36, align 1
  %37 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 3
  store i8 111, i8* %37, align 1
  %38 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 4
  store i8 111, i8* %38, align 1
  %39 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 5
  store i8 108, i8* %39, align 1
  %40 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 6
  store i8 32, i8* %40, align 1
  %41 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 7
  store i8 0, i8* %41, align 1
  %42 = getelementptr inbounds [8 x i8], [8 x i8]* %33, i32 0, i32 0
  %ok3 = load i1, i1* %ok, align 1
  %43 = alloca [2 x i8], align 1
  %44 = getelementptr inbounds [2 x i8], [2 x i8]* %43, i32 0, i32 0
  store i8 32, i8* %44, align 1
  %45 = getelementptr inbounds [2 x i8], [2 x i8]* %43, i32 0, i32 1
  store i8 0, i8* %45, align 1
  %46 = getelementptr inbounds [2 x i8], [2 x i8]* %43, i32 0, i32 0
  %ok4 = load i1, i1* %ok, align 1
  %47 = xor i1 %ok4, true
  %48 = alloca [2 x i8], align 1
  %49 = getelementptr inbounds [2 x i8], [2 x i8]* %48, i32 0, i32 0
  store i8 10, i8* %49, align 1
  %50 = getelementptr inbounds [2 x i8], [2 x i8]* %48, i32 0, i32 1
  store i8 0, i8* %50, align 1
  %51 = getelementptr inbounds [2 x i8], [2 x i8]* %48, i32 0, i32 0
  %52 = select i1 %ok3, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %53 = select i1 %47, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %54 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* %22, i32 %23, i8* %31, i32 %32, i8* %42, i8* %52, i8* %46, i8* %53, i8* %51)
  %55 = add i32 %54, 1
  %56 = sext i32 %55 to i64
  %57 = call i8* @malloc(i64 %56)
  %58 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %57, i64 %56, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* %22, i32 %23, i8* %31, i32 %32, i8* %42, i8* %52, i8* %46, i8* %53, i8* %51)
  %59 = call i32 (i8*, ...) @printf(i8* %57)
  call void @free(i8* %57)
  %60 = alloca [7 x i8], align 1
  %61 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 0
  store i8 102, i8* %61, align 1
  %62 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 1
  store i8 108, i8* %62, align 1
  %63 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 2
  store i8 111, i8* %63, align 1
  %64 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 3
  store i8 97, i8* %64, align 1
  %65 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 4
  store i8 116, i8* %65, align 1
  %66 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 5
  store i8 32, i8* %66, align 1
  %67 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 6
  store i8 0, i8* %67, align 1
  %68 = getelementptr inbounds [7 x i8], [7 x i8]* %60, i32 0, i32 0
  %ratio5 = load float, float* %ratio, align 4
  %69 = fpext float %ratio5 to double
  %70 = alloca [7 x i8], align 1
  %71 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 0
  store i8 44, i8* %71, align 1
  %72 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 1
  store i8 32, i8* %72, align 1
  %73 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 2
  store i8 117, i8* %73, align 1
  %74 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 3
  store i8 54, i8* %74, align 1
  %75 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 4
  store i8 52, i8* %75, align 1
  %76 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 5
  store i8 32, i8* %76, align 1
  %77 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 6
  store i8 0, i8* %77, align 1
  %78 = getelementptr inbounds [7 x i8], [7 x i8]* %70, i32 0, i32 0
  %large6 = load i64, i64* %large, align 8
  %79 = alloca [11 x i8], align 1
  %80 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 0
  store i8 44, i8* %80, align 1
  %81 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 1
  store i8 32, i8* %81, align 1
  %82 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 2
  store i8 123, i8* %82, align 1
  %83 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 3
  store i8 98, i8* %83, align 1
  %84 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 4
  store i8 114, i8* %84, align 1
  %85 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 5
  store i8 97, i8* %85, align 1
  %86 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 6
  store i8 99, i8* %86, align 1
  %87 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 7
  store i8 101, i8* %87, align 1
  %88 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 8
  store i8 125, i8* %88, align 1
  %89 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 9
  store i8 10, i8* %89, align 1
  %90 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 10
  store i8 0, i8* %90, align 1
  %91 = getelementptr inbounds [11 x i8], [11 x i8]* %79, i32 0, i32 0
  %92 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @5, i32 0, i32 0), i8* %68, double %69, i8* %78, i64 %large6, i8* %91)
  %93 = add i32 %92, 1
  %94 = sext i32 %93 to i64
  %95 = call i8* @malloc(i64 %94)
  %96 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %95, i64 %94, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @5, i32 0, i32 0), i8* %68, double %69, i8* %78, i64 %large6, i8* %91)
  %97 = call i32 (i8*, ...) @printf(i8* %95)
  call void @free(i8* %95)
  %98 = alloca [7 x i8], align 1
  %99 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 0
  store i8 112, i8* %99, align 1
  %100 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 1
  store i8 111, i8* %100, align 1
  %101 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 2
  store i8 105, i8* %101, align 1
  %102 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 3
  store i8 110, i8* %102, align 1
  %103 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 4
  store i8 116, i8* %103, align 1
  %104 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 5
  store i8 32, i8* %104, align 1
  %105 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 6
  store i8 0, i8* %105, align 1
  %106 = getelementptr inbounds [7 x i8], [7 x i8]* %98, i32 0, i32 0
  %107 = call i8* @"operator$"(%Point* %point)
  %108 = alloca [8 x i8], align 1
  %109 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 0
  store i8 44, i8* %109, align 1
  %110 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 1
  store i8 32, i8* %110, align 1
  %111 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 2
  store i8 109, i8* %111, align 1
  %112 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 3
  store i8 97, i8* %112, align 1
  %113 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 4
  store i8 116, i8* %113, align 1
  %114 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 5
  store i8 104, i8* %114, align 1
  %115 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 6
  store i8 32, i8* %115, align 1
  %116 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 7
  store i8 0, i8* %116, align 1
  %117 = getelementptr inbounds [8 x i8], [8 x i8]* %108, i32 0, i32 0
  %118 = alloca [8 x i8], align 1
  %119 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 0
  store i8 44, i8* %119, align 1
  %120 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 1
  store i8 32, i8* %120, align 1
  %121 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 2
  store i8 116, i8* %121, align 1
  %122 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 3
  store i8 101, i8* %122, align 1
  %123 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 4
  store i8 120, i8* %123, align 1
  %124 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 5
  store i8 116, i8* %124, align 1
  %125 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 6
  store i8 32, i8* %125, align 1
  %126 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 7
  store i8 0, i8* %126, align 1
  %127 = getelementptr inbounds [8 x i8], [8 x i8]* %118, i32 0, i32 0
  %name7 = load i8*, i8** %name, align 8
  %128 = alloca [2 x i8], align 1
  %129 = getelementptr inbounds [2 x i8], [2 x i8]* %128, i32 0, i32 0
  store i8 10, i8* %129, align 1
  %130 = getelementptr inbounds [2 x i8], [2 x i8]* %128, i32 0, i32 1
  store i8 0, i8* %130, align 1
  %131 = getelementptr inbounds [2 x i8], [2 x i8]* %128, i32 0, i32 0
  %132 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* %106, i8* %107, i8* %117, i32 7, i8* %127, i8* %name7, i8* %131)
  %133 = add i32 %132, 1
  %134 = sext i32 %133 to i64
  %135 = call i8* @malloc(i64 %134)
  %136 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %135, i64 %134, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* %106, i8* %107, i8* %117, i32 7, i8* %127, i8* %name7, i8* %131)
  %137 = call i32 (i8*, ...) @printf(i8* %135)
  call void @free(i8* %135)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

