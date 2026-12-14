# basics llvm

## 001 — variables: declare with a value

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  ret i32 %a1
}
```

## 002 — variables: reassign

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  store i32 20, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  ret i32 %a1
}
```

## 003 — variables: use another variable

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  %b = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = mul i32 %a1, 2
  store i32 %0, i32* %b, align 4
  %a2 = load i32, i32* %a, align 4
  %b3 = load i32, i32* %b, align 4
  %1 = add i32 %a2, %b3
  store i32 %1, i32* %a, align 4
  %a4 = load i32, i32* %a, align 4
  ret i32 %a4
}
```

## 004 — variables: compound assignment

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  %b = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = mul i32 %a1, 2
  store i32 %0, i32* %b, align 4
  %a2 = load i32, i32* %a, align 4
  %b3 = load i32, i32* %b, align 4
  %1 = add i32 %a2, %b3
  store i32 %1, i32* %a, align 4
  %a4 = load i32, i32* %a, align 4
  %2 = add i32 %a4, 5
  store i32 %2, i32* %a, align 4
  %a5 = load i32, i32* %a, align 4
  %3 = sub i32 %a5, 3
  store i32 %3, i32* %a, align 4
  %a6 = load i32, i32* %a, align 4
  %4 = mul i32 %a6, 2
  store i32 %4, i32* %a, align 4
  %a7 = load i32, i32* %a, align 4
  %5 = sdiv i32 %a7, 4
  store i32 %5, i32* %a, align 4
  %a8 = load i32, i32* %a, align 4
  %6 = srem i32 %a8, 5
  store i32 %6, i32* %a, align 4
  %a9 = load i32, i32* %a, align 4
  %b10 = load i32, i32* %b, align 4
  %7 = add i32 %a9, %b10
  ret i32 %7
}
```

## 005 — variables: declare variable

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  store i32 20, i32* %a, align 4
  ret i32 0
}
```

## 006 — array: declarations without a value start at zero

```llvm
define i32 @main() {
entry:
  %x = alloca i32, align 4
  store i32 0, i32* %x, align 4
  %b = alloca i1, align 1
  store i1 false, i1* %b, align 1
  %c = alloca i8, align 1
  store i8 0, i8* %c, align 1
  %b1 = load i1, i1* %b, align 1
  %c2 = load i8, i8* %c, align 1
  %0 = icmp ne i8 %c2, 0
  %1 = or i1 %b1, %0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  %x3 = load i32, i32* %x, align 4
  ret i32 %x3
}
```

## 007 — bool: a bool variable

```llvm
define i32 @main() {
entry:
  %flag = alloca i1, align 1
  store i1 true, i1* %flag, align 1
  %flag1 = load i1, i1* %flag, align 1
  br i1 %flag1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 008 — bool: False skips the branch

```llvm
define i32 @main() {
entry:
  %flag = alloca i1, align 1
  store i1 false, i1* %flag, align 1
  %flag1 = load i1, i1* %flag, align 1
  br i1 %flag1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 009 — bool: a comparison stored in a bool, reassigned

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %big = alloca i1, align 1
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 3
  store i1 %0, i1* %big, align 1
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %big2 = load i1, i1* %big, align 1
  br i1 %big2, label %then, label %end

then:                                             ; preds = %entry
  %n3 = load i32, i32* %n, align 4
  %1 = add i32 %n3, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a4 = load i32, i32* %a, align 4
  %2 = icmp sgt i32 %a4, 9
  store i1 %2, i1* %big, align 1
  %big6 = load i1, i1* %big, align 1
  br i1 %big6, label %then7, label %end5

then7:                                            ; preds = %end
  %n8 = load i32, i32* %n, align 4
  %3 = add i32 %n8, 10
  store i32 %3, i32* %n, align 4
  br label %end5

end5:                                             ; preds = %then7, %end
  store i1 false, i1* %big, align 1
  %big10 = load i1, i1* %big, align 1
  br i1 %big10, label %then11, label %end9

then11:                                           ; preds = %end5
  %n12 = load i32, i32* %n, align 4
  %4 = add i32 %n12, 100
  store i32 %4, i32* %n, align 4
  br label %end9

end9:                                             ; preds = %then11, %end5
  %big14 = load i1, i1* %big, align 1
  %5 = icmp eq i1 %big14, false
  br i1 %5, label %then15, label %end13

then15:                                           ; preds = %end9
  %n16 = load i32, i32* %n, align 4
  %6 = add i32 %n16, 1
  store i32 %6, i32* %n, align 4
  br label %end13

end13:                                            ; preds = %then15, %end9
  %n17 = load i32, i32* %n, align 4
  ret i32 %n17
}
```

## 010 — bool: bool parameters and return values

```llvm
define i1 @is_even(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = srem i32 %n1, 2
  %2 = icmp eq i32 %1, 0
  ret i1 %2
}

define i1 @both(i1 %0, i1 %1) {
entry:
  %a = alloca i1, align 1
  store i1 %0, i1* %a, align 1
  %b = alloca i1, align 1
  store i1 %1, i1* %b, align 1
  %a1 = load i1, i1* %a, align 1
  %b2 = load i1, i1* %b, align 1
  %2 = and i1 %a1, %b2
  ret i1 %2
}

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %0 = call i1 @is_even(i32 4)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n1 = load i32, i32* %n, align 4
  %1 = add i32 %n1, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %2 = call i1 @is_even(i32 2)
  %3 = call i1 @is_even(i32 6)
  %4 = call i1 @both(i1 %2, i1 %3)
  br i1 %4, label %then3, label %end2

then3:                                            ; preds = %end
  %n4 = load i32, i32* %n, align 4
  %5 = add i32 %n4, 2
  store i32 %5, i32* %n, align 4
  br label %end2

end2:                                             ; preds = %then3, %end
  %6 = call i1 @is_even(i32 2)
  %7 = call i1 @is_even(i32 7)
  %8 = call i1 @both(i1 %6, i1 %7)
  br i1 %8, label %then6, label %end5

then6:                                            ; preds = %end2
  %n7 = load i32, i32* %n, align 4
  %9 = add i32 %n7, 10
  store i32 %9, i32* %n, align 4
  br label %end5

end5:                                             ; preds = %then6, %end2
  %n8 = load i32, i32* %n, align 4
  ret i32 %n8
}
```

## 011 — bool: or between bool variables

```llvm
define i32 @main() {
entry:
  %a = alloca i1, align 1
  store i1 false, i1* %a, align 1
  %b = alloca i1, align 1
  store i1 true, i1* %b, align 1
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %a1 = load i1, i1* %a, align 1
  %b2 = load i1, i1* %b, align 1
  %0 = or i1 %a1, %b2
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n3 = load i32, i32* %n, align 4
  %1 = add i32 %n3, 5
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a5 = load i1, i1* %a, align 1
  %b6 = load i1, i1* %b, align 1
  %2 = and i1 %a5, %b6
  br i1 %2, label %then7, label %end4

then7:                                            ; preds = %end
  %n8 = load i32, i32* %n, align 4
  %3 = add i32 %n8, 50
  store i32 %3, i32* %n, align 4
  br label %end4

end4:                                             ; preds = %then7, %end
  %n9 = load i32, i32* %n, align 4
  ret i32 %n9
}
```

## 012 — bool: a bool as a while condition

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %going = alloca i1, align 1
  store i1 true, i1* %going, align 1
  br label %loop

loop:                                             ; preds = %then, %entry
  %going1 = load i1, i1* %going, align 1
  br i1 %going1, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %0 = add i32 %i2, 1
  store i32 %0, i32* %i, align 4
  %i3 = load i32, i32* %i, align 4
  %1 = icmp slt i32 %i3, 4
  store i1 %1, i1* %going, align 1
  br label %loop

end:                                              ; preds = %loop
  %i4 = load i32, i32* %i, align 4
  ret i32 %i4
}
```

## 013 — bool: a bool default value is False

```llvm
define i32 @main() {
entry:
  %flag = alloca i1, align 1
  store i1 false, i1* %flag, align 1
  %flag1 = load i1, i1* %flag, align 1
  br i1 %flag1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 7
}
```

## 015 — char: print chars

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %c1 = alloca i8, align 1
  store i8 97, i8* %c1, align 1
  %c2 = alloca i8, align 1
  store i8 98, i8* %c2, align 1
  %0 = alloca [7 x i8], align 1
  %1 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 1
  store i8 99, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 3
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 4
  store i8 99, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 5
  store i8 10, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 6
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %0, i32 0, i32 0
  %c11 = load i8, i8* %c1, align 1
  %9 = sext i8 %c11 to i32
  %c22 = load i8, i8* %c2, align 1
  %10 = sext i8 %c22 to i32
  %11 = call i32 (i8*, ...) @printf(i8* %8, i32 %9, i32 %10)
  ret i32 0
}
```

## 016 — char: compare chars

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 120, i8* %c, align 1
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %c1 = load i8, i8* %c, align 1
  %0 = icmp eq i8 %c1, 120
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %c4 = load i8, i8* %c, align 1
  %2 = icmp ne i8 %c4, 121
  br i1 %2, label %then5, label %end3

then5:                                            ; preds = %end
  %n6 = load i32, i32* %n, align 4
  %3 = add i32 %n6, 1
  store i32 %3, i32* %n, align 4
  br label %end3

end3:                                             ; preds = %then5, %end
  %c8 = load i8, i8* %c, align 1
  %4 = icmp eq i8 %c8, 122
  br i1 %4, label %then9, label %end7

then9:                                            ; preds = %end3
  %n10 = load i32, i32* %n, align 4
  %5 = add i32 %n10, 10
  store i32 %5, i32* %n, align 4
  br label %end7

end7:                                             ; preds = %then9, %end3
  %n11 = load i32, i32* %n, align 4
  ret i32 %n11
}
```

## 017 — char: order of chars

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 109, i8* %c, align 1
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %c1 = load i8, i8* %c, align 1
  %0 = icmp sgt i8 %c1, 97
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %c4 = load i8, i8* %c, align 1
  %2 = icmp slt i8 %c4, 122
  br i1 %2, label %then5, label %end3

then5:                                            ; preds = %end
  %n6 = load i32, i32* %n, align 4
  %3 = add i32 %n6, 1
  store i32 %3, i32* %n, align 4
  br label %end3

end3:                                             ; preds = %then5, %end
  %c8 = load i8, i8* %c, align 1
  %4 = icmp sge i8 %c8, 109
  %c9 = load i8, i8* %c, align 1
  %5 = icmp sle i8 %c9, 109
  %6 = and i1 %4, %5
  br i1 %6, label %then10, label %end7

then10:                                           ; preds = %end3
  %n11 = load i32, i32* %n, align 4
  %7 = add i32 %n11, 1
  store i32 %7, i32* %n, align 4
  br label %end7

end7:                                             ; preds = %then10, %end3
  %n12 = load i32, i32* %n, align 4
  ret i32 %n12
}
```

## 018 — char: escaped chars

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %nl = alloca i8, align 1
  store i8 10, i8* %nl, align 1
  %tab = alloca i8, align 1
  store i8 9, i8* %tab, align 1
  %0 = alloca [6 x i8], align 1
  %1 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  store i8 91, i8* %1, align 1
  %2 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 1
  store i8 37, i8* %2, align 1
  %3 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 2
  store i8 99, i8* %3, align 1
  %4 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 3
  store i8 93, i8* %4, align 1
  %5 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 4
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 5
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [6 x i8], [6 x i8]* %0, i32 0, i32 0
  %nl1 = load i8, i8* %nl, align 1
  %8 = sext i8 %nl1 to i32
  %9 = call i32 (i8*, ...) @printf(i8* %7, i32 %8)
  %10 = alloca [6 x i8], align 1
  %11 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 0
  store i8 91, i8* %11, align 1
  %12 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 1
  store i8 37, i8* %12, align 1
  %13 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 2
  store i8 99, i8* %13, align 1
  %14 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 3
  store i8 93, i8* %14, align 1
  %15 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 4
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 5
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [6 x i8], [6 x i8]* %10, i32 0, i32 0
  %tab2 = load i8, i8* %tab, align 1
  %18 = sext i8 %tab2 to i32
  %19 = call i32 (i8*, ...) @printf(i8* %17, i32 %18)
  %20 = alloca [11 x i8], align 1
  %21 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 0
  store i8 91, i8* %21, align 1
  %22 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 1
  store i8 37, i8* %22, align 1
  %23 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 2
  store i8 99, i8* %23, align 1
  %24 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 3
  store i8 93, i8* %24, align 1
  %25 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 4
  store i8 32, i8* %25, align 1
  %26 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 5
  store i8 91, i8* %26, align 1
  %27 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 6
  store i8 37, i8* %27, align 1
  %28 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 7
  store i8 99, i8* %28, align 1
  %29 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 8
  store i8 93, i8* %29, align 1
  %30 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 9
  store i8 10, i8* %30, align 1
  %31 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 10
  store i8 0, i8* %31, align 1
  %32 = getelementptr inbounds [11 x i8], [11 x i8]* %20, i32 0, i32 0
  %33 = call i32 (i8*, ...) @printf(i8* %32, i32 39, i32 92)
  ret i32 0
}
```

## 019 — char: reassign a char

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 112, i8* %c, align 1
  store i8 113, i8* %c, align 1
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 99, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 10, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %c1 = load i8, i8* %c, align 1
  %6 = sext i8 %c1 to i32
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret i32 0
}
```

## 020 — char: char parameter and return value

```llvm
declare i32 @printf(i8*, ...)

define i8 @answer(i1 %0) {
entry:
  %yes = alloca i1, align 1
  store i1 %0, i1* %yes, align 1
  %yes1 = load i1, i1* %yes, align 1
  br i1 %yes1, label %then, label %end

then:                                             ; preds = %entry
  ret i8 89

end:                                              ; preds = %entry
  ret i8 78
}

define void @show(i8 %0) {
entry:
  %c = alloca i8, align 1
  store i8 %0, i8* %c, align 1
  %1 = alloca [3 x i8], align 1
  %2 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  store i8 37, i8* %2, align 1
  %3 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 1
  store i8 99, i8* %3, align 1
  %4 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 2
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  %c1 = load i8, i8* %c, align 1
  %6 = sext i8 %c1 to i32
  %7 = call i32 (i8*, ...) @printf(i8* %5, i32 %6)
  ret void
}

define i32 @main() {
entry:
  %0 = call i8 @answer(i1 true)
  call void @show(i8 %0)
  %1 = alloca [2 x i8], align 1
  %2 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 0
  store i8 32, i8* %2, align 1
  %3 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 1
  store i8 0, i8* %3, align 1
  %4 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 0
  %5 = call i32 (i8*, ...) @printf(i8* %4)
  %6 = call i8 @answer(i1 false)
  call void @show(i8 %6)
  %7 = alloca [2 x i8], align 1
  %8 = getelementptr inbounds [2 x i8], [2 x i8]* %7, i32 0, i32 0
  store i8 10, i8* %8, align 1
  %9 = getelementptr inbounds [2 x i8], [2 x i8]* %7, i32 0, i32 1
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [2 x i8], [2 x i8]* %7, i32 0, i32 0
  %11 = call i32 (i8*, ...) @printf(i8* %10)
  ret i32 0
}
```

## 021 — char: a char decides a loop

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 97, i8* %c, align 1
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %c1 = load i8, i8* %c, align 1
  %0 = icmp ne i8 %c1, 101
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  %n4 = load i32, i32* %n, align 4
  %2 = icmp eq i32 %n4, 1
  br i1 %2, label %then5, label %elif

then5:                                            ; preds = %then
  store i8 98, i8* %c, align 1
  br label %end3

elif:                                             ; preds = %then
  %n6 = load i32, i32* %n, align 4
  %3 = icmp eq i32 %n6, 2
  br i1 %3, label %then7, label %elif8

then7:                                            ; preds = %elif
  store i8 99, i8* %c, align 1
  br label %end3

elif8:                                            ; preds = %elif
  %n9 = load i32, i32* %n, align 4
  %4 = icmp eq i32 %n9, 3
  br i1 %4, label %then10, label %else

then10:                                           ; preds = %elif8
  store i8 100, i8* %c, align 1
  br label %end3

else:                                             ; preds = %elif8
  store i8 101, i8* %c, align 1
  br label %end3

end3:                                             ; preds = %else, %then10, %then7, %then5
  br label %loop

end:                                              ; preds = %loop
  %n11 = load i32, i32* %n, align 4
  ret i32 %n11
}
```

## 022 — char: default value of a char is '\0'

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %0 = icmp eq i8 %c1, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 023 — char: declaring char/i8 variable

```llvm
declare void @exit(i32)

define i32 @main() {
entry:
  %c1 = alloca i8, align 1
  store i8 97, i8* %c1, align 1
  %c2 = alloca i8, align 1
  store i8 98, i8* %c2, align 1
  ret i32 0
}
```

## 024 — if: if / elif / else chain

```llvm
define i32 @grade(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp slt i32 %n1, 10
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  ret i32 1

elif:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %n2, 20
  br i1 %2, label %then3, label %else

then3:                                            ; preds = %elif
  ret i32 2

else:                                             ; preds = %elif
  ret i32 3

end:                                              ; No predecessors!
  ret i32 0
}

define i32 @main() {
entry:
  %0 = call i32 @grade(i32 5)
  %1 = mul i32 %0, 100
  %2 = call i32 @grade(i32 15)
  %3 = mul i32 %2, 10
  %4 = add i32 %1, %3
  %5 = call i32 @grade(i32 25)
  %6 = add i32 %4, %5
  ret i32 %6
}
```

## 025 — if: every comparison

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a4 = load i32, i32* %a, align 4
  %2 = icmp ne i32 %a4, 4
  br i1 %2, label %then5, label %end3

then5:                                            ; preds = %end
  %n6 = load i32, i32* %n, align 4
  %3 = add i32 %n6, 1
  store i32 %3, i32* %n, align 4
  br label %end3

end3:                                             ; preds = %then5, %end
  %a8 = load i32, i32* %a, align 4
  %4 = icmp slt i32 %a8, 6
  br i1 %4, label %then9, label %end7

then9:                                            ; preds = %end3
  %n10 = load i32, i32* %n, align 4
  %5 = add i32 %n10, 1
  store i32 %5, i32* %n, align 4
  br label %end7

end7:                                             ; preds = %then9, %end3
  %a12 = load i32, i32* %a, align 4
  %6 = icmp sle i32 %a12, 5
  br i1 %6, label %then13, label %end11

then13:                                           ; preds = %end7
  %n14 = load i32, i32* %n, align 4
  %7 = add i32 %n14, 1
  store i32 %7, i32* %n, align 4
  br label %end11

end11:                                            ; preds = %then13, %end7
  %a16 = load i32, i32* %a, align 4
  %8 = icmp sgt i32 %a16, 4
  br i1 %8, label %then17, label %end15

then17:                                           ; preds = %end11
  %n18 = load i32, i32* %n, align 4
  %9 = add i32 %n18, 1
  store i32 %9, i32* %n, align 4
  br label %end15

end15:                                            ; preds = %then17, %end11
  %a20 = load i32, i32* %a, align 4
  %10 = icmp sge i32 %a20, 5
  br i1 %10, label %then21, label %end19

then21:                                           ; preds = %end15
  %n22 = load i32, i32* %n, align 4
  %11 = add i32 %n22, 1
  store i32 %11, i32* %n, align 4
  br label %end19

end19:                                            ; preds = %then21, %end15
  %a24 = load i32, i32* %a, align 4
  %12 = icmp sgt i32 %a24, 5
  br i1 %12, label %then25, label %end23

then25:                                           ; preds = %end19
  %n26 = load i32, i32* %n, align 4
  %13 = add i32 %n26, 100
  store i32 %13, i32* %n, align 4
  br label %end23

end23:                                            ; preds = %then25, %end19
  %n27 = load i32, i32* %n, align 4
  ret i32 %n27
}
```

## 026 — if: and / or

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 1
  %a2 = load i32, i32* %a, align 4
  %1 = icmp slt i32 %a2, 10
  %2 = and i1 %0, %1
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %n3 = load i32, i32* %n, align 4
  %3 = add i32 %n3, 1
  store i32 %3, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a5 = load i32, i32* %a, align 4
  %4 = icmp slt i32 %a5, 1
  %a6 = load i32, i32* %a, align 4
  %5 = icmp eq i32 %a6, 5
  %6 = or i1 %4, %5
  br i1 %6, label %then7, label %end4

then7:                                            ; preds = %end
  %n8 = load i32, i32* %n, align 4
  %7 = add i32 %n8, 10
  store i32 %7, i32* %n, align 4
  br label %end4

end4:                                             ; preds = %then7, %end
  %a10 = load i32, i32* %a, align 4
  %8 = icmp slt i32 %a10, 1
  %a11 = load i32, i32* %a, align 4
  %9 = icmp eq i32 %a11, 5
  %10 = and i1 %8, %9
  br i1 %10, label %then12, label %end9

then12:                                           ; preds = %end4
  %n13 = load i32, i32* %n, align 4
  %11 = add i32 %n13, 100
  store i32 %11, i32* %n, align 4
  br label %end9

end9:                                             ; preds = %then12, %end4
  %n14 = load i32, i32* %n, align 4
  ret i32 %n14
}
```

## 027 — if: body on the same line

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a4 = load i32, i32* %a, align 4
  %2 = icmp sgt i32 %a4, 9
  br i1 %2, label %then5, label %end3

then5:                                            ; preds = %end
  %n6 = load i32, i32* %n, align 4
  %3 = add i32 %n6, 10
  store i32 %3, i32* %n, align 4
  br label %end3

end3:                                             ; preds = %then5, %end
  %a8 = load i32, i32* %a, align 4
  %4 = icmp eq i32 %a8, 5
  br i1 %4, label %then9, label %end7

then9:                                            ; preds = %end3
  %n10 = load i32, i32* %n, align 4
  %5 = add i32 %n10, 2
  store i32 %5, i32* %n, align 4
  br label %end7

end7:                                             ; preds = %then9, %end3
  %n11 = load i32, i32* %n, align 4
  ret i32 %n11
}
```

## 028 — if: nested ifs

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 7, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %b3 = load i32, i32* %b, align 4
  %1 = icmp eq i32 %b3, 7
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  ret i32 1

end2:                                             ; preds = %then
  ret i32 2

end:                                              ; preds = %entry
  ret i32 3
}
```

## 029 — if: no branch taken: code after the if runs

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 2
  br i1 %0, label %then, label %elif

then:                                             ; preds = %entry
  store i32 100, i32* %a, align 4
  br label %end

elif:                                             ; preds = %entry
  %a2 = load i32, i32* %a, align 4
  %1 = icmp eq i32 %a2, 3
  br i1 %1, label %then3, label %end

then3:                                            ; preds = %elif
  store i32 200, i32* %a, align 4
  br label %end

end:                                              ; preds = %then3, %elif, %then
  %a4 = load i32, i32* %a, align 4
  %2 = add i32 %a4, 8
  ret i32 %2
}
```

## 030 — if: recursion

```llvm
define i32 @fact(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp sle i32 %n1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %n3 = load i32, i32* %n, align 4
  %2 = sub i32 %n3, 1
  %3 = call i32 @fact(i32 %2)
  %4 = mul i32 %n2, %3
  ret i32 %4
}

define i32 @main() {
entry:
  %0 = call i32 @fact(i32 5)
  ret i32 %0
}
```

## 031 — if: a variable declared in a block

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %b = alloca i32, align 4
  store i32 2, i32* %b, align 4
  %a2 = load i32, i32* %a, align 4
  %b3 = load i32, i32* %b, align 4
  %1 = add i32 %a2, %b3
  store i32 %1, i32* %a, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a4 = load i32, i32* %a, align 4
  ret i32 %a4
}
```

## 032 — if: basic if

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 2
}
```

## 033 — if: basic if/elif/else chain

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 1
  br i1 %0, label %then, label %elif

then:                                             ; preds = %entry
  ret i32 1

elif:                                             ; preds = %entry
  %a2 = load i32, i32* %a, align 4
  %1 = icmp slt i32 %a2, 2
  br i1 %1, label %then3, label %else

then3:                                            ; preds = %elif
  ret i32 2

else:                                             ; preds = %elif
  ret i32 3

end:                                              ; No predecessors!
  %a4 = load i32, i32* %a, align 4
  ret i32 %a4
}
```

## 034 — if: ifs with comparision operators

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a4 = load i32, i32* %a, align 4
  %2 = icmp sgt i32 %a4, 5
  br i1 %2, label %then5, label %end3

then5:                                            ; preds = %end
  %n6 = load i32, i32* %n, align 4
  %3 = add i32 %n6, 10
  store i32 %3, i32* %n, align 4
  br label %end3

end3:                                             ; preds = %then5, %end
  %a8 = load i32, i32* %a, align 4
  %4 = icmp slt i32 %a8, 6
  br i1 %4, label %then9, label %end7

then9:                                            ; preds = %end3
  %n10 = load i32, i32* %n, align 4
  %5 = add i32 %n10, 1
  store i32 %5, i32* %n, align 4
  br label %end7

end7:                                             ; preds = %then9, %end3
  %a12 = load i32, i32* %a, align 4
  %6 = icmp slt i32 %a12, 5
  br i1 %6, label %then13, label %end11

then13:                                           ; preds = %end7
  %n14 = load i32, i32* %n, align 4
  %7 = add i32 %n14, 10
  store i32 %7, i32* %n, align 4
  br label %end11

end11:                                            ; preds = %then13, %end7
  %a16 = load i32, i32* %a, align 4
  %8 = icmp sge i32 %a16, 5
  br i1 %8, label %then17, label %end15

then17:                                           ; preds = %end11
  %n18 = load i32, i32* %n, align 4
  %9 = add i32 %n18, 1
  store i32 %9, i32* %n, align 4
  br label %end15

end15:                                            ; preds = %then17, %end11
  %a20 = load i32, i32* %a, align 4
  %10 = icmp sge i32 %a20, 6
  br i1 %10, label %then21, label %end19

then21:                                           ; preds = %end15
  %n22 = load i32, i32* %n, align 4
  %11 = add i32 %n22, 10
  store i32 %11, i32* %n, align 4
  br label %end19

end19:                                            ; preds = %then21, %end15
  %a24 = load i32, i32* %a, align 4
  %12 = icmp sle i32 %a24, 5
  br i1 %12, label %then25, label %end23

then25:                                           ; preds = %end19
  %n26 = load i32, i32* %n, align 4
  %13 = add i32 %n26, 1
  store i32 %13, i32* %n, align 4
  br label %end23

end23:                                            ; preds = %then25, %end19
  %a28 = load i32, i32* %a, align 4
  %14 = icmp sle i32 %a28, 4
  br i1 %14, label %then29, label %end27

then29:                                           ; preds = %end23
  %n30 = load i32, i32* %n, align 4
  %15 = add i32 %n30, 10
  store i32 %15, i32* %n, align 4
  br label %end27

end27:                                            ; preds = %then29, %end23
  %a32 = load i32, i32* %a, align 4
  %16 = icmp eq i32 %a32, 5
  br i1 %16, label %then33, label %end31

then33:                                           ; preds = %end27
  %n34 = load i32, i32* %n, align 4
  %17 = add i32 %n34, 1
  store i32 %17, i32* %n, align 4
  br label %end31

end31:                                            ; preds = %then33, %end27
  %a36 = load i32, i32* %a, align 4
  %18 = icmp eq i32 %a36, 4
  br i1 %18, label %then37, label %end35

then37:                                           ; preds = %end31
  %n38 = load i32, i32* %n, align 4
  %19 = add i32 %n38, 10
  store i32 %19, i32* %n, align 4
  br label %end35

end35:                                            ; preds = %then37, %end31
  %a40 = load i32, i32* %a, align 4
  %20 = icmp ne i32 %a40, 4
  br i1 %20, label %then41, label %end39

then41:                                           ; preds = %end35
  %n42 = load i32, i32* %n, align 4
  %21 = add i32 %n42, 1
  store i32 %21, i32* %n, align 4
  br label %end39

end39:                                            ; preds = %then41, %end35
  %a44 = load i32, i32* %a, align 4
  %22 = icmp ne i32 %a44, 5
  br i1 %22, label %then45, label %end43

then45:                                           ; preds = %end39
  %n46 = load i32, i32* %n, align 4
  %23 = add i32 %n46, 10
  store i32 %23, i32* %n, align 4
  br label %end43

end43:                                            ; preds = %then45, %end39
  %n47 = load i32, i32* %n, align 4
  ret i32 %n47
}
```

## 035 — if: nested ifs

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 7, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %b3 = load i32, i32* %b, align 4
  %1 = icmp eq i32 %b3, 7
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  ret i32 1

end2:                                             ; preds = %then
  ret i32 2

end:                                              ; preds = %entry
  ret i32 3
}
```

## 036 — if: logic operators and/or

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 1
  %a2 = load i32, i32* %a, align 4
  %1 = icmp slt i32 %a2, 10
  %2 = and i1 %0, %1
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 037 — while: count to 10

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %a2 = load i32, i32* %a, align 4
  %1 = add i32 %a2, 1
  store i32 %1, i32* %a, align 4
  br label %loop

end:                                              ; preds = %loop
  %a3 = load i32, i32* %a, align 4
  ret i32 %a3
}
```

## 038 — while: break

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load i32, i32* %a, align 4
  %1 = icmp eq i32 %a3, 3
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  br label %end

end2:                                             ; preds = %then
  %a5 = load i32, i32* %a, align 4
  %2 = add i32 %a5, 1
  store i32 %2, i32* %a, align 4
  br label %loop

end:                                              ; preds = %then4, %loop
  %a6 = load i32, i32* %a, align 4
  ret i32 %a6
}
```

## 039 — while: continue

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %sum = alloca i32, align 4
  store i32 0, i32* %sum, align 4
  br label %loop

loop:                                             ; preds = %end3, %then5, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  %i4 = load i32, i32* %i, align 4
  %2 = srem i32 %i4, 2
  %3 = icmp eq i32 %2, 0
  br i1 %3, label %then5, label %end3

then5:                                            ; preds = %then
  br label %loop

end3:                                             ; preds = %then
  %i6 = load i32, i32* %i, align 4
  %sum7 = load i32, i32* %sum, align 4
  %4 = add i32 %sum7, %i6
  store i32 %4, i32* %sum, align 4
  br label %loop

end:                                              ; preds = %loop
  %sum8 = load i32, i32* %sum, align 4
  ret i32 %sum8
}
```

## 040 — while: nested loops

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop2

loop2:                                            ; preds = %then5, %then
  %j4 = load i32, i32* %j, align 4
  %1 = icmp slt i32 %j4, 4
  br i1 %1, label %then5, label %end3

then5:                                            ; preds = %loop2
  %c6 = load i32, i32* %c, align 4
  %2 = add i32 %c6, 1
  store i32 %2, i32* %c, align 4
  %j7 = load i32, i32* %j, align 4
  %3 = add i32 %j7, 1
  store i32 %3, i32* %j, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %i8 = load i32, i32* %i, align 4
  %4 = add i32 %i8, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c9 = load i32, i32* %c, align 4
  ret i32 %c9
}
```

## 041 — while: break leaves only the inner loop

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  br label %loop2

loop2:                                            ; preds = %then
  %c4 = load i32, i32* %c, align 4
  %1 = icmp slt i32 %c4, 100
  br i1 %1, label %then5, label %end3

then5:                                            ; preds = %loop2
  %c6 = load i32, i32* %c, align 4
  %2 = add i32 %c6, 1
  store i32 %2, i32* %c, align 4
  br label %end3

end3:                                             ; preds = %then5, %loop2
  %i7 = load i32, i32* %i, align 4
  %3 = add i32 %i7, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c8 = load i32, i32* %c, align 4
  ret i32 %c8
}
```

## 042 — while: continue in the inner loop

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop2

loop2:                                            ; preds = %end7, %then9, %then
  %j4 = load i32, i32* %j, align 4
  %1 = icmp slt i32 %j4, 4
  br i1 %1, label %then5, label %end3

then5:                                            ; preds = %loop2
  %j6 = load i32, i32* %j, align 4
  %2 = add i32 %j6, 1
  store i32 %2, i32* %j, align 4
  %j8 = load i32, i32* %j, align 4
  %3 = srem i32 %j8, 2
  %4 = icmp eq i32 %3, 0
  br i1 %4, label %then9, label %end7

then9:                                            ; preds = %then5
  br label %loop2

end7:                                             ; preds = %then5
  %c10 = load i32, i32* %c, align 4
  %5 = add i32 %c10, 1
  store i32 %5, i32* %c, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %i11 = load i32, i32* %i, align 4
  %6 = add i32 %i11, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c12 = load i32, i32* %c, align 4
  ret i32 %c12
}
```

## 043 — while: return from inside a loop

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 100
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i3 = load i32, i32* %i, align 4
  %1 = icmp eq i32 %i3, 7
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  %i5 = load i32, i32* %i, align 4
  ret i32 %i5

end2:                                             ; preds = %then
  %i6 = load i32, i32* %i, align 4
  %2 = add i32 %i6, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}
```

## 044 — while: loop that never runs

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  store i32 100, i32* %a, align 4
  br label %loop

end:                                              ; preds = %loop
  %a2 = load i32, i32* %a, align 4
  ret i32 %a2
}
```

## 045 — while: loop in a function, called from main

```llvm
define i32 @sum_to(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %total = alloca i32, align 4
  store i32 0, i32* %total, align 4
  %i = alloca i32, align 4
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %n2 = load i32, i32* %n, align 4
  %1 = icmp sle i32 %i1, %n2
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %i3 = load i32, i32* %i, align 4
  %total4 = load i32, i32* %total, align 4
  %2 = add i32 %total4, %i3
  store i32 %2, i32* %total, align 4
  %i5 = load i32, i32* %i, align 4
  %3 = add i32 %i5, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %total6 = load i32, i32* %total, align 4
  ret i32 %total6
}

define i32 @main() {
entry:
  %0 = call i32 @sum_to(i32 10)
  ret i32 %0
}
```

## 046 — while: basic while loop

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %a2 = load i32, i32* %a, align 4
  %1 = add i32 %a2, 1
  store i32 %1, i32* %a, align 4
  br label %loop

end:                                              ; preds = %loop
  %a3 = load i32, i32* %a, align 4
  ret i32 %a3
}
```

## 047 — while: break

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load i32, i32* %a, align 4
  %1 = icmp eq i32 %a3, 3
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  br label %end

end2:                                             ; preds = %then
  %a5 = load i32, i32* %a, align 4
  %2 = add i32 %a5, 1
  store i32 %2, i32* %a, align 4
  br label %loop

end:                                              ; preds = %then4, %loop
  %a6 = load i32, i32* %a, align 4
  ret i32 %a6
}
```

## 048 — while: continue

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %end2, %then4, %entry
  %a1 = load i32, i32* %a, align 4
  %0 = icmp slt i32 %a1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load i32, i32* %a, align 4
  %1 = icmp eq i32 %a3, 3
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  %a5 = load i32, i32* %a, align 4
  %2 = add i32 %a5, 2
  store i32 %2, i32* %a, align 4
  br label %loop

end2:                                             ; preds = %then
  %a6 = load i32, i32* %a, align 4
  %3 = add i32 %a6, 1
  store i32 %3, i32* %a, align 4
  br label %loop

end:                                              ; preds = %loop
  %a7 = load i32, i32* %a, align 4
  ret i32 %a7
}
```

## 049 — while: nested whiles

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  br label %loop2

loop2:                                            ; preds = %then
  br i1 true, label %then4, label %end3

then4:                                            ; preds = %loop2
  %c5 = load i32, i32* %c, align 4
  %1 = add i32 %c5, 1
  store i32 %1, i32* %c, align 4
  br label %end3

end3:                                             ; preds = %then4, %loop2
  %i6 = load i32, i32* %i, align 4
  %2 = add i32 %i6, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c7 = load i32, i32* %c, align 4
  ret i32 %c7
}
```

## 050 — while: get crazy

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop2

loop2:                                            ; preds = %then5, %then
  %j4 = load i32, i32* %j, align 4
  %1 = icmp slt i32 %j4, 4
  br i1 %1, label %then5, label %end3

then5:                                            ; preds = %loop2
  %c6 = load i32, i32* %c, align 4
  %2 = add i32 %c6, 1
  store i32 %2, i32* %c, align 4
  %j7 = load i32, i32* %j, align 4
  %3 = add i32 %j7, 1
  store i32 %3, i32* %j, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %i8 = load i32, i32* %i, align 4
  %4 = add i32 %i8, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c9 = load i32, i32* %c, align 4
  ret i32 %c9
}
```

## 051 — function: parameters and calls

```llvm
define i32 @square(i32 %0) {
entry:
  %x = alloca i32, align 4
  store i32 %0, i32* %x, align 4
  %x1 = load i32, i32* %x, align 4
  %x2 = load i32, i32* %x, align 4
  %1 = mul i32 %x1, %x2
  ret i32 %1
}

define i32 @add(i32 %0, i32 %1) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 %1, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %2 = add i32 %a1, %b2
  ret i32 %2
}

define i32 @main() {
entry:
  %0 = call i32 @square(i32 3)
  %1 = call i32 @square(i32 4)
  %2 = call i32 @add(i32 %0, i32 %1)
  ret i32 %2
}
```

## 052 — function: call before the definition

```llvm
define i32 @main() {
entry:
  %0 = call i32 @later(i32 2)
  ret i32 %0
}

define i32 @later(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = mul i32 %n1, 9
  ret i32 %1
}
```

## 053 — function: nested calls

```llvm
define i32 @inc(i32 %0) {
entry:
  %x = alloca i32, align 4
  store i32 %0, i32* %x, align 4
  %x1 = load i32, i32* %x, align 4
  %1 = add i32 %x1, 1
  ret i32 %1
}

define i32 @main() {
entry:
  %0 = call i32 @inc(i32 0)
  %1 = call i32 @inc(i32 %0)
  %2 = call i32 @inc(i32 %1)
  ret i32 %2
}
```

## 054 — function: a parameter is a copy

```llvm
define i32 @bump(i32 %0) {
entry:
  %x = alloca i32, align 4
  store i32 %0, i32* %x, align 4
  %x1 = load i32, i32* %x, align 4
  %1 = add i32 %x1, 1
  store i32 %1, i32* %x, align 4
  %x2 = load i32, i32* %x, align 4
  ret i32 %x2
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = call i32 @bump(i32 %a1)
  store i32 %0, i32* %b, align 4
  %a2 = load i32, i32* %a, align 4
  %1 = mul i32 %a2, 10
  %b3 = load i32, i32* %b, align 4
  %2 = add i32 %1, %b3
  ret i32 %2
}
```

## 055 — function: call result in a variable

```llvm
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
  %a = alloca i32, align 4
  %0 = call i32 @twice(i32 3)
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %1 = call i32 @twice(i32 %a1)
  %2 = add i32 %1, 2
  store i32 %2, i32* %b, align 4
  %b2 = load i32, i32* %b, align 4
  ret i32 %b2
}
```

## 056 — function: void function and bare return

```llvm
define void @nothing() {
entry:
  ret void
}

define i32 @main() {
entry:
  call void @nothing()
  ret i32 4
}
```

## 057 — function: function inside a function

```llvm
```

## 058 — function: calling function before declaration

```llvm
define i32 @main() {
entry:
  %0 = call i32 @later()
  ret i32 %0
}

define i32 @later() {
entry:
  ret i32 9
}
```

## 059 — function: math op on functions

```llvm
define i32 @square(i32 %0) {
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
  %0 = call i32 @square(i32 3)
  %1 = call i32 @square(i32 4)
  %2 = add i32 %0, %1
  ret i32 %2
}
```

## 060 — function: bare return in a void function

```llvm
define void @foo(i32 %0) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  ret void
}

define void @foo.1(i1 %0) {
entry:
  %a = alloca i1, align 1
  store i1 %0, i1* %a, align 1
  ret void
}

define i32 @main() {
entry:
  call void @foo(i32 1)
  call void @foo.1(i1 true)
  ret i32 7
}
```

## 061 — proto: printf with a number

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [10 x i8], align 1
  %1 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  store i8 104, i8* %1, align 1
  %2 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 1
  store i8 101, i8* %2, align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 2
  store i8 108, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 3
  store i8 108, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 4
  store i8 111, i8* %5, align 1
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
  %12 = call i32 (i8*, ...) @printf(i8* %11, i32 42)
  ret i32 0
}
```

## 062 — proto: several extra arguments

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 2, i32* %b, align 4
  %0 = alloca [14 x i8], align 1
  %1 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 1
  store i8 100, i8* %2, align 1
  %3 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 3
  store i8 43, i8* %4, align 1
  %5 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 4
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 5
  store i8 37, i8* %6, align 1
  %7 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 6
  store i8 100, i8* %7, align 1
  %8 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 7
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [14 x i8], [14 x i8]* %0, i32 0, i32 8
  store i8 61, i8* %9, align 1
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
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %a3 = load i32, i32* %a, align 4
  %b4 = load i32, i32* %b, align 4
  %16 = add i32 %a3, %b4
  %17 = call i32 (i8*, ...) @printf(i8* %15, i32 %a1, i32 %b2, i32 %16)
  ret i32 0
}
```

## 063 — proto: exit from C

```llvm
declare void @exit(i32)

define i32 @main() {
entry:
  call void @exit(i32 10)
  ret i32 0
}
```

## 064 — proto: escapes

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [5 x i8], align 1
  %1 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  store i8 97, i8* %1, align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 1
  store i8 9, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 2
  store i8 98, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 3
  store i8 10, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 4
  store i8 0, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  %7 = call i32 (i8*, ...) @printf(i8* %6)
  %8 = alloca [17 x i8], align 1
  %9 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 0
  store i8 34, i8* %9, align 1
  %10 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 1
  store i8 113, i8* %10, align 1
  %11 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 2
  store i8 117, i8* %11, align 1
  %12 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 3
  store i8 111, i8* %12, align 1
  %13 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 4
  store i8 116, i8* %13, align 1
  %14 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 5
  store i8 101, i8* %14, align 1
  %15 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 6
  store i8 100, i8* %15, align 1
  %16 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 7
  store i8 34, i8* %16, align 1
  %17 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 8
  store i8 32, i8* %17, align 1
  %18 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 9
  store i8 92, i8* %18, align 1
  %19 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 10
  store i8 32, i8* %19, align 1
  %20 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 11
  store i8 100, i8* %20, align 1
  %21 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 12
  store i8 111, i8* %21, align 1
  %22 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 13
  store i8 110, i8* %22, align 1
  %23 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 14
  store i8 101, i8* %23, align 1
  %24 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 15
  store i8 10, i8* %24, align 1
  %25 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 16
  store i8 0, i8* %25, align 1
  %26 = getelementptr inbounds [17 x i8], [17 x i8]* %8, i32 0, i32 0
  %27 = call i32 (i8*, ...) @printf(i8* %26)
  ret i32 0
}
```

## 065 — proto: printf returns how many chars it wrote

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 97, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 98, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 99, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  %6 = call i32 (i8*, ...) @printf(i8* %5)
  ret i32 %6
}
```

## 066 — proto: printf in a loop

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %1 = alloca [3 x i8], align 1
  %2 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  store i8 37, i8* %2, align 1
  %3 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 1
  store i8 100, i8* %3, align 1
  %4 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 2
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [3 x i8], [3 x i8]* %1, i32 0, i32 0
  %i2 = load i32, i32* %i, align 4
  %6 = call i32 (i8*, ...) @printf(i8* %5, i32 %i2)
  %i4 = load i32, i32* %i, align 4
  %7 = icmp slt i32 %i4, 2
  br i1 %7, label %then5, label %end3

then5:                                            ; preds = %then
  %8 = alloca [2 x i8], align 1
  %9 = getelementptr inbounds [2 x i8], [2 x i8]* %8, i32 0, i32 0
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [2 x i8], [2 x i8]* %8, i32 0, i32 1
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [2 x i8], [2 x i8]* %8, i32 0, i32 0
  %12 = call i32 (i8*, ...) @printf(i8* %11)
  br label %end3

end3:                                             ; preds = %then5, %then
  %i6 = load i32, i32* %i, align 4
  %13 = add i32 %i6, 1
  store i32 %13, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %14 = alloca [2 x i8], align 1
  %15 = getelementptr inbounds [2 x i8], [2 x i8]* %14, i32 0, i32 0
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [2 x i8], [2 x i8]* %14, i32 0, i32 1
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [2 x i8], [2 x i8]* %14, i32 0, i32 0
  %18 = call i32 (i8*, ...) @printf(i8* %17)
  ret i32 0
}
```

## 067 — proto: proto function

```llvm
declare void @exit(i32)

define i32 @main() {
entry:
  call void @exit(i32 10)
  ret i32 0
}
```

## 068 — proto: escaped characters

```llvm
declare void @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = alloca [10 x i8], align 1
  %1 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  store i8 116, i8* %1, align 1
  %2 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 1
  store i8 97, i8* %2, align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 2
  store i8 98, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 3
  store i8 9, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 4
  store i8 104, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 5
  store i8 101, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 6
  store i8 114, i8* %7, align 1
  %8 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 7
  store i8 101, i8* %8, align 1
  %9 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 8
  store i8 10, i8* %9, align 1
  %10 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 9
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [10 x i8], [10 x i8]* %0, i32 0, i32 0
  call void (i8*, ...) @printf(i8* %11)
  ret i32 0
}
```

## 069 — global scope: a global variable changed by a function

```llvm
@count = global i32 0

define void @tick() {
entry:
  %count = load i32, i32* @count, align 4
  %0 = add i32 %count, 1
  store i32 %0, i32* @count, align 4
  ret void
}

define i32 @main() {
entry:
  store i32 0, i32* @count, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 4
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  call void @tick()
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %count = load i32, i32* @count, align 4
  ret i32 %count
}
```

## 070 — crazy: mutual recursion, used before it's declared

```llvm
define i1 @is_even(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp eq i32 %n1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i1 true

end:                                              ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = sub i32 %n2, 1
  %3 = call i1 @is_odd(i32 %2)
  ret i1 %3
}

define i1 @is_odd(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp eq i32 %n1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %2 = sub i32 %n2, 1
  %3 = call i1 @is_even(i32 %2)
  ret i1 %3
}

define i32 @main() {
entry:
  %r = alloca i32, align 4
  store i32 0, i32* %r, align 4
  %0 = call i1 @is_even(i32 10)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %r1 = load i32, i32* %r, align 4
  %1 = add i32 %r1, 1
  store i32 %1, i32* %r, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %2 = call i1 @is_odd(i32 7)
  br i1 %2, label %then3, label %end2

then3:                                            ; preds = %end
  %r4 = load i32, i32* %r, align 4
  %3 = add i32 %r4, 2
  store i32 %3, i32* %r, align 4
  br label %end2

end2:                                             ; preds = %then3, %end
  %4 = call i1 @is_even(i32 3)
  br i1 %4, label %then6, label %end5

then6:                                            ; preds = %end2
  %r7 = load i32, i32* %r, align 4
  %5 = add i32 %r7, 4
  store i32 %5, i32* %r, align 4
  br label %end5

end5:                                             ; preds = %then6, %end2
  %r8 = load i32, i32* %r, align 4
  ret i32 %r8
}
```

## 071 — crazy: gcd, printf with many arguments

```llvm
declare i32 @printf(i8*, ...)

define i32 @gcd(i32 %0, i32 %1) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 %1, i32* %b, align 4
  %b1 = load i32, i32* %b, align 4
  %2 = icmp eq i32 %b1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %a2 = load i32, i32* %a, align 4
  ret i32 %a2

end:                                              ; preds = %entry
  %b3 = load i32, i32* %b, align 4
  %a4 = load i32, i32* %a, align 4
  %b5 = load i32, i32* %b, align 4
  %3 = srem i32 %a4, %b5
  %4 = call i32 @gcd(i32 %b3, i32 %3)
  ret i32 %4
}

define i32 @main() {
entry:
  %x = alloca i32, align 4
  %0 = call i32 @gcd(i32 84, i32 36)
  store i32 %0, i32* %x, align 4
  %y = alloca i32, align 4
  %1 = call i32 @gcd(i32 17, i32 5)
  store i32 %1, i32* %y, align 4
  %2 = alloca [10 x i8], align 1
  %3 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 0
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 1
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 2
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 3
  store i8 37, i8* %6, align 1
  %7 = getelementptr inbounds [10 x i8], [10 x i8]* %2, i32 0, i32 4
  store i8 100, i8* %7, align 1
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
  %x1 = load i32, i32* %x, align 4
  %y2 = load i32, i32* %y, align 4
  %x3 = load i32, i32* %x, align 4
  %14 = call i32 @gcd(i32 %x3, i32 4)
  %15 = call i32 (i8*, ...) @printf(i8* %13, i32 %x1, i32 %y2, i32 %14)
  %x4 = load i32, i32* %x, align 4
  %y5 = load i32, i32* %y, align 4
  %16 = add i32 %x4, %y5
  ret i32 %16
}
```

## 072 — crazy: collatz: a parameter changed in a loop

```llvm
define i32 @steps(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %n1 = load i32, i32* %n, align 4
  %1 = icmp ne i32 %n1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %n3 = load i32, i32* %n, align 4
  %2 = srem i32 %n3, 2
  %3 = icmp eq i32 %2, 0
  br i1 %3, label %then4, label %else

then4:                                            ; preds = %then
  %n5 = load i32, i32* %n, align 4
  %4 = sdiv i32 %n5, 2
  store i32 %4, i32* %n, align 4
  br label %end2

else:                                             ; preds = %then
  %n6 = load i32, i32* %n, align 4
  %5 = mul i32 %n6, 3
  %6 = add i32 %5, 1
  store i32 %6, i32* %n, align 4
  br label %end2

end2:                                             ; preds = %else, %then4
  %c7 = load i32, i32* %c, align 4
  %7 = add i32 %c7, 1
  store i32 %7, i32* %c, align 4
  br label %loop

end:                                              ; preds = %loop
  %c8 = load i32, i32* %c, align 4
  ret i32 %c8
}

define i32 @main() {
entry:
  %0 = call i32 @steps(i32 27)
  ret i32 %0
}
```

## 073 — crazy: the 20th prime: continue, break, a bool function

```llvm
define i1 @is_prime(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp slt i32 %n1, 2
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %d = alloca i32, align 4
  store i32 2, i32* %d, align 4
  br label %loop

loop:                                             ; preds = %end7, %end
  %d3 = load i32, i32* %d, align 4
  %d4 = load i32, i32* %d, align 4
  %2 = mul i32 %d3, %d4
  %n5 = load i32, i32* %n, align 4
  %3 = icmp sle i32 %2, %n5
  br i1 %3, label %then6, label %end2

then6:                                            ; preds = %loop
  %n8 = load i32, i32* %n, align 4
  %d9 = load i32, i32* %d, align 4
  %4 = srem i32 %n8, %d9
  %5 = icmp eq i32 %4, 0
  br i1 %5, label %then10, label %end7

then10:                                           ; preds = %then6
  ret i1 false

end7:                                             ; preds = %then6
  %d11 = load i32, i32* %d, align 4
  %6 = add i32 %d11, 1
  store i32 %6, i32* %d, align 4
  br label %loop

end2:                                             ; preds = %loop
  ret i1 true
}

define i32 @main() {
entry:
  %count = alloca i32, align 4
  store i32 0, i32* %count, align 4
  %n = alloca i32, align 4
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end7, %then5, %entry
  %n1 = load i32, i32* %n, align 4
  %0 = icmp slt i32 %n1, 100
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n2, 1
  store i32 %1, i32* %n, align 4
  %n4 = load i32, i32* %n, align 4
  %2 = call i1 @is_prime(i32 %n4)
  %3 = icmp eq i1 %2, false
  br i1 %3, label %then5, label %end3

then5:                                            ; preds = %then
  br label %loop

end3:                                             ; preds = %then
  %count6 = load i32, i32* %count, align 4
  %4 = add i32 %count6, 1
  store i32 %4, i32* %count, align 4
  %count8 = load i32, i32* %count, align 4
  %5 = icmp eq i32 %count8, 20
  br i1 %5, label %then9, label %end7

then9:                                            ; preds = %end3
  br label %end

end7:                                             ; preds = %end3
  br label %loop

end:                                              ; preds = %then9, %loop
  %n10 = load i32, i32* %n, align 4
  ret i32 %n10
}
```

## 074 — crazy: return from two nested loops

```llvm
define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 20
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  %i2 = load i32, i32* %i, align 4
  store i32 %i2, i32* %j, align 4
  br label %loop3

loop3:                                            ; preds = %end7, %then
  %j5 = load i32, i32* %j, align 4
  %1 = icmp slt i32 %j5, 20
  br i1 %1, label %then6, label %end4

then6:                                            ; preds = %loop3
  %i8 = load i32, i32* %i, align 4
  %j9 = load i32, i32* %j, align 4
  %2 = mul i32 %i8, %j9
  %3 = icmp eq i32 %2, 42
  %i10 = load i32, i32* %i, align 4
  %j11 = load i32, i32* %j, align 4
  %4 = add i32 %i10, %j11
  %5 = icmp eq i32 %4, 13
  %6 = and i1 %3, %5
  br i1 %6, label %then12, label %end7

then12:                                           ; preds = %then6
  %i13 = load i32, i32* %i, align 4
  %7 = mul i32 %i13, 10
  %j14 = load i32, i32* %j, align 4
  %8 = add i32 %7, %j14
  ret i32 %8

end7:                                             ; preds = %then6
  %j15 = load i32, i32* %j, align 4
  %9 = add i32 %j15, 1
  store i32 %9, i32* %j, align 4
  br label %loop3

end4:                                             ; preds = %loop3
  %i16 = load i32, i32* %i, align 4
  %10 = add i32 %i16, 1
  store i32 %10, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}
```

## 075 — crazy: operator precedence soup

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 0, i32* %b, align 4
  %c = alloca i32, align 4
  store i32 5, i32* %c, align 4
  %d = alloca i32, align 4
  store i32 2, i32* %d, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = mul i32 %a1, 40
  %b2 = load i32, i32* %b, align 4
  %1 = mul i32 %b2, 7
  %2 = add i32 %0, %1
  %c3 = load i32, i32* %c, align 4
  %3 = mul i32 %c3, 3
  %4 = add i32 %2, %3
  %d4 = load i32, i32* %d, align 4
  %5 = add i32 %4, %d4
  ret i32 %5
}
```

## 076 — crazy: negative numbers: signed / and %

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 -3, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 -1, i32* %b, align 4
  %c = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %0 = mul i32 %a1, %b2
  %1 = sub i32 0, %0
  store i32 %1, i32* %c, align 4
  %d = alloca i32, align 4
  store i32 5, i32* %d, align 4
  %a3 = load i32, i32* %a, align 4
  %b4 = load i32, i32* %b, align 4
  %2 = add i32 %a3, %b4
  %c5 = load i32, i32* %c, align 4
  %3 = add i32 %2, %c5
  %d6 = load i32, i32* %d, align 4
  %4 = add i32 %3, %d6
  %5 = add i32 %4, 100
  ret i32 %5
}
```

## 077 — crazy: ackermann: deep recursion, a call as an argument

```llvm
define i32 @ack(i32 %0, i32 %1) {
entry:
  %m = alloca i32, align 4
  store i32 %0, i32* %m, align 4
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %m1 = load i32, i32* %m, align 4
  %2 = icmp eq i32 %m1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %3 = add i32 %n2, 1
  ret i32 %3

end:                                              ; preds = %entry
  %n4 = load i32, i32* %n, align 4
  %4 = icmp eq i32 %n4, 0
  br i1 %4, label %then5, label %end3

then5:                                            ; preds = %end
  %m6 = load i32, i32* %m, align 4
  %5 = sub i32 %m6, 1
  %6 = call i32 @ack(i32 %5, i32 1)
  ret i32 %6

end3:                                             ; preds = %end
  %m7 = load i32, i32* %m, align 4
  %7 = sub i32 %m7, 1
  %m8 = load i32, i32* %m, align 4
  %n9 = load i32, i32* %n, align 4
  %8 = sub i32 %n9, 1
  %9 = call i32 @ack(i32 %m8, i32 %8)
  %10 = call i32 @ack(i32 %7, i32 %9)
  ret i32 %10
}

define i32 @main() {
entry:
  %0 = call i32 @ack(i32 3, i32 3)
  ret i32 %0
}
```

## 078 — crazy: one name declared in sibling blocks

```llvm
define i32 @main() {
entry:
  %x = alloca i32, align 4
  store i32 1, i32* %x, align 4
  %r = alloca i32, align 4
  store i32 0, i32* %r, align 4
  %x1 = load i32, i32* %x, align 4
  %0 = icmp eq i32 %x1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %y = alloca i32, align 4
  store i32 10, i32* %y, align 4
  %y2 = load i32, i32* %y, align 4
  %r3 = load i32, i32* %r, align 4
  %1 = add i32 %r3, %y2
  store i32 %1, i32* %r, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %x5 = load i32, i32* %x, align 4
  %2 = icmp eq i32 %x5, 1
  br i1 %2, label %then6, label %end4

then6:                                            ; preds = %end
  %y7 = alloca i32, align 4
  store i32 20, i32* %y7, align 4
  %y8 = load i32, i32* %y7, align 4
  %r9 = load i32, i32* %r, align 4
  %3 = add i32 %r9, %y8
  store i32 %3, i32* %r, align 4
  br label %end4

end4:                                             ; preds = %then6, %end
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then12, %end4
  %i11 = load i32, i32* %i, align 4
  %4 = icmp slt i32 %i11, 2
  br i1 %4, label %then12, label %end10

then12:                                           ; preds = %loop
  %z = alloca i32, align 4
  %i13 = load i32, i32* %i, align 4
  %5 = mul i32 %i13, 100
  store i32 %5, i32* %z, align 4
  %z14 = load i32, i32* %z, align 4
  %r15 = load i32, i32* %r, align 4
  %6 = add i32 %r15, %z14
  store i32 %6, i32* %r, align 4
  %i16 = load i32, i32* %i, align 4
  %7 = add i32 %i16, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end10:                                            ; preds = %loop
  %r17 = load i32, i32* %r, align 4
  ret i32 %r17
}
```

## 079 — crazy: script: a global counts recursive calls

```llvm
@calls = global i32 0
@r = global i32 0

declare i32 @printf(i8*, ...)

define i32 @fib(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %calls = load i32, i32* @calls, align 4
  %1 = add i32 %calls, 1
  store i32 %1, i32* @calls, align 4
  %n1 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %n1, 2
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  ret i32 %n2

end:                                              ; preds = %entry
  %n3 = load i32, i32* %n, align 4
  %3 = sub i32 %n3, 1
  %4 = call i32 @fib(i32 %3)
  %n4 = load i32, i32* %n, align 4
  %5 = sub i32 %n4, 2
  %6 = call i32 @fib(i32 %5)
  %7 = add i32 %4, %6
  ret i32 %7
}

define i32 @main() {
entry:
  store i32 0, i32* @calls, align 4
  %0 = call i32 @fib(i32 10)
  store i32 %0, i32* @r, align 4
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
  %r = load i32, i32* @r, align 4
  %calls = load i32, i32* @calls, align 4
  %10 = call i32 (i8*, ...) @printf(i8* %9, i32 %r, i32 %calls)
  %calls1 = load i32, i32* @calls, align 4
  ret i32 %calls1
}
```

## 080 — crazy: script: nested loops with continue and break at file level

```llvm
@found = global i32 0
@i = global i32 0

define i32 @main() {
entry:
  store i32 -1, i32* @found, align 4
  store i32 0, i32* @i, align 4
  br label %loop

loop:                                             ; preds = %end16, %then4, %entry
  %i = load i32, i32* @i, align 4
  %0 = icmp slt i32 %i, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i1 = load i32, i32* @i, align 4
  %1 = add i32 %i1, 1
  store i32 %1, i32* @i, align 4
  %i3 = load i32, i32* @i, align 4
  %2 = srem i32 %i3, 2
  %3 = icmp eq i32 %2, 0
  br i1 %3, label %then4, label %end2

then4:                                            ; preds = %then
  br label %loop

end2:                                             ; preds = %then
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop5

loop5:                                            ; preds = %end9, %end2
  %j7 = load i32, i32* %j, align 4
  %4 = icmp slt i32 %j7, 10
  br i1 %4, label %then8, label %end6

then8:                                            ; preds = %loop5
  %i10 = load i32, i32* @i, align 4
  %j11 = load i32, i32* %j, align 4
  %5 = mul i32 %i10, %j11
  %6 = icmp eq i32 %5, 21
  br i1 %6, label %then12, label %end9

then12:                                           ; preds = %then8
  %i13 = load i32, i32* @i, align 4
  %7 = mul i32 %i13, 10
  %j14 = load i32, i32* %j, align 4
  %8 = add i32 %7, %j14
  store i32 %8, i32* @found, align 4
  br label %end6

end9:                                             ; preds = %then8
  %j15 = load i32, i32* %j, align 4
  %9 = add i32 %j15, 1
  store i32 %9, i32* %j, align 4
  br label %loop5

end6:                                             ; preds = %then12, %loop5
  %found = load i32, i32* @found, align 4
  %10 = icmp ne i32 %found, -1
  br i1 %10, label %then17, label %end16

then17:                                           ; preds = %end6
  br label %end

end16:                                            ; preds = %end6
  br label %loop

end:                                              ; preds = %then17, %loop
  %found18 = load i32, i32* @found, align 4
  ret i32 %found18
}
```

## 081 — if: inline statement, else on the same line

```llvm
define i32 @main() {
entry:
  %x = alloca i32, align 4
  store i32 5, i32* %x, align 4
  %y = alloca i32, align 4
  store i32 0, i32* %y, align 4
  %x1 = load i32, i32* %x, align 4
  %0 = icmp eq i32 %x1, 30
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  store i32 0, i32* %y, align 4
  br label %end

else:                                             ; preds = %entry
  store i32 100, i32* %y, align 4
  br label %end

end:                                              ; preds = %else, %then
  %y2 = load i32, i32* %y, align 4
  ret i32 %y2
}
```

## 082 — if: an if as the returned value

```llvm
define i32 @main() {
entry:
  %b = alloca i32, align 4
  store i32 10, i32* %b, align 4
  %if.3 = alloca i32, align 4
  store i32 0, i32* %if.3, align 4
  %b1 = load i32, i32* %b, align 4
  %0 = icmp eq i32 %b1, 10
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  store i32 12, i32* %if.3, align 4
  br label %end

else:                                             ; preds = %entry
  store i32 15, i32* %if.3, align 4
  br label %end

end:                                              ; preds = %else, %then
  %if.32 = load i32, i32* %if.3, align 4
  ret i32 %if.32
}
```

## 083 — if: an if value with elif

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 1, i32* %b, align 4
  %x = alloca i32, align 4
  %if.6 = alloca i32, align 4
  store i32 0, i32* %if.6, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %elif

then:                                             ; preds = %entry
  store i32 1, i32* %if.6, align 4
  br label %end

elif:                                             ; preds = %entry
  %b2 = load i32, i32* %b, align 4
  %1 = icmp eq i32 %b2, 1
  br i1 %1, label %then3, label %else

then3:                                            ; preds = %elif
  store i32 2, i32* %if.6, align 4
  br label %end

else:                                             ; preds = %elif
  store i32 3, i32* %if.6, align 4
  br label %end

end:                                              ; preds = %else, %then3, %then
  %if.64 = load i32, i32* %if.6, align 4
  store i32 %if.64, i32* %x, align 4
  %x5 = load i32, i32* %x, align 4
  ret i32 %x5
}
```

## 084 — if: an if used as a value needs an else

```llvm
```

## 085 — while: inline loop body

```llvm
define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 5, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %n1 = load i32, i32* %n, align 4
  %0 = icmp sgt i32 %n1, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %n2 = load i32, i32* %n, align 4
  %1 = sub i32 %n2, 1
  store i32 %1, i32* %n, align 4
  br label %loop

end:                                              ; preds = %loop
  %n3 = load i32, i32* %n, align 4
  %2 = add i32 %n3, 7
  ret i32 %2
}
```

## 086 — operator: arithmetic with precedence (2*3 + 20/4 - 1)

```llvm
define i32 @main() {
entry:
  ret i32 10
}
```

## 087 — operator: reassign an existing variable (2*10 + 3)

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 2, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = mul i32 %a1, 10
  %1 = add i32 %0, 3
  store i32 %1, i32* %a, align 4
  %a2 = load i32, i32* %a, align 4
  ret i32 %a2
}
```

## 088 — operator: modulo

```llvm
define i32 @main() {
entry:
  ret i32 2
}
```

## 089 — operator: comparisons produce bools (with precedence)

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 9, i32* %b, align 4
  %t = alloca i1, align 1
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %0 = icmp slt i32 %a1, %b2
  store i1 %0, i1* %t, align 1
  %u = alloca i1, align 1
  %a3 = load i32, i32* %a, align 4
  %1 = icmp eq i32 %a3, 5
  store i1 %1, i1* %u, align 1
  %v = alloca i1, align 1
  %b4 = load i32, i32* %b, align 4
  %a5 = load i32, i32* %a, align 4
  %2 = icmp ne i32 %b4, %a5
  store i1 %2, i1* %v, align 1
  %w = alloca i1, align 1
  %b6 = load i32, i32* %b, align 4
  %3 = icmp sge i32 %b6, 9
  store i1 %3, i1* %w, align 1
  %x = alloca i1, align 1
  %a7 = load i32, i32* %a, align 4
  %4 = icmp sle i32 %a7, 4
  store i1 %4, i1* %x, align 1
  %y = alloca i1, align 1
  %a8 = load i32, i32* %a, align 4
  %b9 = load i32, i32* %b, align 4
  %5 = icmp sgt i32 %a8, %b9
  store i1 %5, i1* %y, align 1
  %z = alloca i1, align 1
  %a10 = load i32, i32* %a, align 4
  %6 = icmp eq i32 %a10, 5
  store i1 %6, i1* %z, align 1
  %m = alloca i1, align 1
  %a11 = load i32, i32* %a, align 4
  %7 = add i32 %a11, 1
  %b12 = load i32, i32* %b, align 4
  %8 = mul i32 %b12, 2
  %9 = icmp slt i32 %7, %8
  store i1 %9, i1* %m, align 1
  ret i32 3
}
```

## 090 — proto: a string passed to a fn with an i8[] param

```llvm
declare i32 @printf(i8*, ...)

define void @greet(i8* %0) {
entry:
  %name = alloca i8*, align 8
  store i8* %0, i8** %name, align 8
  %1 = alloca [7 x i8], align 1
  %2 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  store i8 104, i8* %2, align 1
  %3 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 1
  store i8 105, i8* %3, align 1
  %4 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 2
  store i8 32, i8* %4, align 1
  %5 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 3
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 4
  store i8 115, i8* %6, align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 5
  store i8 10, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 6
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %1, i32 0, i32 0
  %name1 = load i8*, i8** %name, align 8
  %10 = call i32 (i8*, ...) @printf(i8* %9, i8* %name1)
  ret void
}

define i32 @main() {
entry:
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
  call void @greet(i8* %5)
  ret i32 0
}
```

## 091 — variables: unary minus on a variable and a parameter

```llvm
define i32 @neg(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = sub i32 0, %n1
  ret i32 %1
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 5, i32* %a, align 4
  %b = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = sub i32 0, %a1
  store i32 %0, i32* %b, align 4
  %b2 = load i32, i32* %b, align 4
  %1 = call i32 @neg(i32 %b2)
  %2 = add i32 %1, 7
  ret i32 %2
}
```

## 092 — global scope: a top-level statement runs before main

```llvm
@count = global i32 0

define i32 @main() {
entry:
  store i32 10, i32* @count, align 4
  %count = load i32, i32* @count, align 4
  %0 = add i32 %count, 5
  store i32 %0, i32* @count, align 4
  %count1 = load i32, i32* @count, align 4
  ret i32 %count1
}
```

## 093 — function: early bare return in a void function

```llvm
@total = global i32 0

define void @add_small(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp sgt i32 %n1, 2
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %n2 = load i32, i32* %n, align 4
  %total = load i32, i32* @total, align 4
  %2 = add i32 %total, %n2
  store i32 %2, i32* @total, align 4
  ret void
}

define i32 @main() {
entry:
  store i32 0, i32* @total, align 4
  call void @add_small(i32 1)
  call void @add_small(i32 5)
  call void @add_small(i32 2)
  %total = load i32, i32* @total, align 4
  ret i32 %total
}
```

## 094 — tokenizer: a block comment over two lines, /*/ does not close it

```llvm
define i32 @main() {
entry:
  ret i32 5
}
```

## 095 — calls: arguments over several lines

```llvm
define i32 @add(i32 %0, i32 %1, i32 %2) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 %1, i32* %b, align 4
  %c = alloca i32, align 4
  store i32 %2, i32* %c, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %3 = add i32 %a1, %b2
  %c3 = load i32, i32* %c, align 4
  %4 = add i32 %3, %c3
  ret i32 %4
}

define i32 @main() {
entry:
  %0 = call i32 @add(i32 1, i32 2, i32 3)
  ret i32 %0
}
```

## 096 — variables: a number literal takes the type of its i8 target

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 5, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %0 = icmp eq i8 %c1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 097 — variables: a variable first set inside an if still starts at zero

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 0, i32* %b, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp sgt i32 %a1, 50
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  store i32 7, i32* %c, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a3 = load i32, i32* %a, align 4
  %1 = icmp sgt i32 %a3, 5
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %end
  store i32 3, i32* %b, align 4
  br label %end2

end2:                                             ; preds = %then4, %end
  %a5 = load i32, i32* %a, align 4
  %b6 = load i32, i32* %b, align 4
  %2 = add i32 %a5, %b6
  %c7 = load i32, i32* %c, align 4
  %3 = add i32 %2, %c7
  ret i32 %3
}
```

## 098 — unsigned: a number that doesn't fit in u8

```llvm
```

## 099 — bool: not on an i32

```llvm
```

## 100 — tokenizer error: unknown character

```llvm
```

## 101 — tokenizer error: unclosed string

```llvm
```

## 102 — tokenizer error: unclosed character

```llvm
```

## 103 — tokenizer error: unknown escape

```llvm
```

## 104 — tokenizer error: unclosed comment

```llvm
```

## 105 — tokenizer error: number too big for i32

```llvm
```

## 106 — tokenizer: indentation that is not a multiple of 4 works

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 7, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 7
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %a2 = load i32, i32* %a, align 4
  ret i32 %a2

end:                                              ; preds = %entry
  ret i32 0
}
```

## 107 — tokenizer error: two errors in one file: both are shown

```llvm
```

## 108 — parser error: missing : after a function header

```llvm
```

## 109 — parser error: missing ( after a function name

```llvm
```

## 110 — parser error: missing ) after the parameters

```llvm
```

## 111 — parser error: a parameter with no type

```llvm
```

## 112 — parser error: missing : after an if condition

```llvm
```

## 113 — parser error: missing : after a while condition

```llvm
```

## 114 — parser error: else with a condition

```llvm
```

## 115 — parser error: elif without an if

```llvm
```

## 116 — parser error: unclosed (

```llvm
```

## 117 — parser error: unclosed ( in a call

```llvm
```

## 118 — name error: undeclared variable

```llvm
```

## 119 — name error: a typo in a variable name

```llvm
```

## 120 — name error: undeclared function

```llvm
```

## 121 — name error: a typo in a function name

```llvm
```

## 122 — name error: wrong number of arguments

```llvm
```

## 123 — name error: break outside a loop

```llvm
```

## 124 — name error: continue outside a loop

```llvm
```

## 125 — name error: calling a variable

```llvm
```

## 126 — tokenizer: unexpected character

```llvm
```

## 127 — tokenizer: unterminated character

```llvm
```

## 128 — tokenizer: empty character

```llvm
define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %0 = icmp eq i8 %c1, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  ret i32 1
}
```

## 129 — tokenizer: integer too big for i32

```llvm
```

## 130 — functions: unclosed parameters

```llvm
```

## 131 — functions: parameter without a type

```llvm
```

## 132 — functions: missing comma between parameters

```llvm
```

## 133 — structs: dot on a non-struct

```llvm
```

## 134 — variables: used outside its block

```llvm
```

## 135 — variables: assigned without a declaration

```llvm
```

## 136 — expressions: unclosed parenthesis

```llvm
```

## 137 — expressions: unexpected parenthesis

```llvm
```

## 138 — expressions: add a number and a string

```llvm
```

## 139 — expressions: and on numbers

```llvm
```

## 140 — calls: unknown function

```llvm
```

## 141 — calls: too many arguments

```llvm
```

## 142 — calls: wrong argument type

```llvm
```

## 143 — calls: missing comma between arguments

```llvm
```

## 144 — calls: unclosed call

```llvm
```

## 145 — calls: call a variable

```llvm
```

## 146 — types: string into i8

```llvm
```

## 147 — types: number too big for i8

```llvm
```

## 148 — types: wrong return type

```llvm
```

## 149 — types: value returned from a void fn

```llvm
```

## 150 — types: bare return in a fn with a type

```llvm
```

## 151 — types: number as an if condition

```llvm
```

## 152 — types: number as a while condition

```llvm
```

## 153 — control flow: continue outside a loop

```llvm
```

## 154 — control flow: elif without if

```llvm
```

## 155 — control flow: else without if

```llvm
```

## 156 — control flow: missing colon after if

```llvm
```

## 157 — control flow: missing colon after elif

```llvm
```

## 158 — control flow: missing colon after else

```llvm
```

## 159 — control flow: missing colon after while

```llvm
```

## 160 — control flow: else with a condition

```llvm
```

## 161 — recovery: three analysis errors

```llvm
```

## 162 — recovery: two syntax errors in two functions

```llvm
```

## 163 — diagnostics: error past line 9

```llvm
```

## 164 — function: bare return in a void function

```llvm
define void @foo(i32 %0) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  ret void
}

define void @foo.1(i1 %0) {
entry:
  %a = alloca i1, align 1
  store i1 %0, i1* %a, align 1
  ret void
}

define i32 @main() {
entry:
  call void @foo(i32 1)
  call void @foo.1(i1 true)
  ret i32 7
}
```

## 165 — type: boolean type

```llvm
define i32 @main() {
entry:
  %flag = alloca i1, align 1
  store i1 true, i1* %flag, align 1
  %flag1 = load i1, i1* %flag, align 1
  br i1 %flag1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 166 — builtin: puts: simple messages, char comparison on hero grade

```llvm
declare i32 @puts(i8*)

define i1 @is_s_rank(i8 %0) {
entry:
  %grade = alloca i8, align 1
  store i8 %0, i8* %grade, align 1
  %grade1 = load i8, i8* %grade, align 1
  %1 = icmp eq i8 %grade1, 83
  ret i1 %1
}

define i32 @main() {
entry:
  %grade = alloca i8, align 1
  store i8 83, i8* %grade, align 1
  %grade1 = load i8, i8* %grade, align 1
  %0 = call i1 @is_s_rank(i8 %grade1)
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = alloca [28 x i8], align 1
  %2 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 0
  store i8 83, i8* %2, align 1
  %3 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 1
  store i8 45, i8* %3, align 1
  %4 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 2
  store i8 114, i8* %4, align 1
  %5 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 3
  store i8 97, i8* %5, align 1
  %6 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 4
  store i8 110, i8* %6, align 1
  %7 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 5
  store i8 107, i8* %7, align 1
  %8 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 6
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 7
  store i8 104, i8* %9, align 1
  %10 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 8
  store i8 101, i8* %10, align 1
  %11 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 9
  store i8 114, i8* %11, align 1
  %12 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 10
  store i8 111, i8* %12, align 1
  %13 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 11
  store i8 32, i8* %13, align 1
  %14 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 12
  store i8 -30, i8* %14, align 1
  %15 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 13
  store i8 -128, i8* %15, align 1
  %16 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 14
  store i8 -108, i8* %16, align 1
  %17 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 15
  store i8 32, i8* %17, align 1
  %18 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 16
  store i8 117, i8* %18, align 1
  %19 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 17
  store i8 110, i8* %19, align 1
  %20 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 18
  store i8 115, i8* %20, align 1
  %21 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 19
  store i8 116, i8* %21, align 1
  %22 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 20
  store i8 111, i8* %22, align 1
  %23 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 21
  store i8 112, i8* %23, align 1
  %24 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 22
  store i8 112, i8* %24, align 1
  %25 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 23
  store i8 97, i8* %25, align 1
  %26 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 24
  store i8 98, i8* %26, align 1
  %27 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 25
  store i8 108, i8* %27, align 1
  %28 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 26
  store i8 101, i8* %28, align 1
  %29 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 27
  store i8 0, i8* %29, align 1
  %30 = getelementptr inbounds [28 x i8], [28 x i8]* %1, i32 0, i32 0
  %31 = call i32 @puts(i8* %30)
  br label %end

else:                                             ; preds = %entry
  %32 = alloca [14 x i8], align 1
  %33 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 0
  store i8 107, i8* %33, align 1
  %34 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 1
  store i8 101, i8* %34, align 1
  %35 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 2
  store i8 101, i8* %35, align 1
  %36 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 3
  store i8 112, i8* %36, align 1
  %37 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 4
  store i8 32, i8* %37, align 1
  %38 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 5
  store i8 116, i8* %38, align 1
  %39 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 6
  store i8 114, i8* %39, align 1
  %40 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 7
  store i8 97, i8* %40, align 1
  %41 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 8
  store i8 105, i8* %41, align 1
  %42 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 9
  store i8 110, i8* %42, align 1
  %43 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 10
  store i8 105, i8* %43, align 1
  %44 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 11
  store i8 110, i8* %44, align 1
  %45 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 12
  store i8 103, i8* %45, align 1
  %46 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 13
  store i8 0, i8* %46, align 1
  %47 = getelementptr inbounds [14 x i8], [14 x i8]* %32, i32 0, i32 0
  %48 = call i32 @puts(i8* %47)
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 167 — builtin: proto printf: hello world with a format string

```llvm
declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %s = alloca i8*, align 8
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
  store i8* %5, i8** %s, align 8
  %6 = alloca [13 x i8], align 1
  %7 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 0
  store i8 104, i8* %7, align 1
  %8 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 1
  store i8 101, i8* %8, align 1
  %9 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 2
  store i8 108, i8* %9, align 1
  %10 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 3
  store i8 108, i8* %10, align 1
  %11 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 4
  store i8 111, i8* %11, align 1
  %12 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 5
  store i8 32, i8* %12, align 1
  %13 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 6
  store i8 37, i8* %13, align 1
  %14 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 7
  store i8 115, i8* %14, align 1
  %15 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 8
  store i8 32, i8* %15, align 1
  %16 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 9
  store i8 37, i8* %16, align 1
  %17 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 10
  store i8 100, i8* %17, align 1
  %18 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 11
  store i8 10, i8* %18, align 1
  %19 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 12
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [13 x i8], [13 x i8]* %6, i32 0, i32 0
  %s1 = load i8*, i8** %s, align 8
  %21 = call i32 (i8*, ...) @printf(i8* %20, i8* %s1, i32 42)
  ret i32 0
}
```

## 168 — function: return an integer literal

```llvm
define i32 @main() {
entry:
  ret i32 42
}
```

## 169 — function: declare a variable and return it

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 7, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  ret i32 %a1
}
```

## 170 — function: function parameters and a direct call

```llvm
define i32 @add(i32 %0, i32 %1) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 %1, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %2 = add i32 %a1, %b2
  ret i32 %2
}

define i32 @main() {
entry:
  %0 = call i32 @add(i32 40, i32 2)
  ret i32 %0
}
```

## 171 — function: forward reference: call a function declared later

```llvm
define i32 @main() {
entry:
  %0 = call i32 @dbl(i32 21)
  ret i32 %0
}

define i32 @dbl(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %n2 = load i32, i32* %n, align 4
  %1 = add i32 %n1, %n2
  ret i32 %1
}
```

## 172 — function: a call used as an argument to another call

```llvm
define i32 @square(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %n2 = load i32, i32* %n, align 4
  %1 = mul i32 %n1, %n2
  ret i32 %1
}

define i32 @add(i32 %0, i32 %1) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 %1, i32* %b, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %2 = add i32 %a1, %b2
  ret i32 %2
}

define i32 @main() {
entry:
  %0 = call i32 @square(i32 5)
  %1 = call i32 @add(i32 %0, i32 3)
  ret i32 %1
}
```

## 173 — function: a by-value parameter does not change the caller

```llvm
define i32 @inc(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = add i32 %n1, 1
  store i32 %1, i32* %n, align 4
  %n2 = load i32, i32* %n, align 4
  ret i32 %n2
}

define i32 @main() {
entry:
  %n = alloca i32, align 4
  store i32 5, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = call i32 @inc(i32 %n1)
  %n2 = load i32, i32* %n, align 4
  ret i32 %n2
}
```

## 174 — function: calling a function that does not exist

```llvm
```

## 175 — function: a variadic call missing its required arguments

```llvm
```

## 176 — lexer: unterminated string literal

```llvm
```

## 177 — lexer: unterminated character literal

```llvm
```

## 178 — lexer: an unexpected character

```llvm
```

## 179 — lexer: as with no type after it

```llvm
```

## 180 — lexer: a call with no closing parenthesis

```llvm
```

## 181 — lexer: an unexpected token in an expression

```llvm
```

## 182 — literal: bool literals: declare, zero-init, bool function, reassign

```llvm
define i1 @flag() {
entry:
  ret i1 true
}

define i32 @main() {
entry:
  %b = alloca i1, align 1
  %0 = call i1 @flag()
  store i1 %0, i1* %b, align 1
  %c = alloca i1, align 1
  store i1 false, i1* %c, align 1
  %d = alloca i1, align 1
  store i1 false, i1* %d, align 1
  store i1 true, i1* %c, align 1
  ret i32 9
}
```

## 183 — float: a compound bitwise operator is rejected

```llvm
```

## 184 — functions: return at top level

```llvm
```

## 185 — operator: & between two values is bit and, alone it is an address

```llvm
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i32 @printf(i8*, ...)

define i32 @read(i32* %0) {
entry:
  %n = alloca i32*, align 8
  store i32* %0, i32** %n, align 8
  %n1 = load i32*, i32** %n, align 8
  %n2 = load i32, i32* %n1, align 4
  ret i32 %n2
}

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 17, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 5, i32* %b, align 4
  %c = alloca i32, align 4
  %a1 = load i32, i32* %a, align 4
  %b2 = load i32, i32* %b, align 4
  %0 = and i32 %a1, %b2
  store i32 %0, i32* %c, align 4
  %1 = alloca [5 x i8], align 1
  %2 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  store i8 97, i8* %2, align 1
  %3 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 1
  store i8 110, i8* %3, align 1
  %4 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 2
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 3
  store i8 32, i8* %5, align 1
  %6 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 4
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  %c3 = load i32, i32* %c, align 4
  %8 = alloca [6 x i8], align 1
  %9 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 0
  store i8 44, i8* %9, align 1
  %10 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 1
  store i8 32, i8* %10, align 1
  %11 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 2
  store i8 111, i8* %11, align 1
  %12 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 3
  store i8 114, i8* %12, align 1
  %13 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 4
  store i8 32, i8* %13, align 1
  %14 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 5
  store i8 0, i8* %14, align 1
  %15 = getelementptr inbounds [6 x i8], [6 x i8]* %8, i32 0, i32 0
  %a4 = load i32, i32* %a, align 4
  %b5 = load i32, i32* %b, align 4
  %16 = or i32 %a4, %b5
  %17 = alloca [7 x i8], align 1
  %18 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 0
  store i8 44, i8* %18, align 1
  %19 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 1
  store i8 32, i8* %19, align 1
  %20 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 2
  store i8 120, i8* %20, align 1
  %21 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 3
  store i8 111, i8* %21, align 1
  %22 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 4
  store i8 114, i8* %22, align 1
  %23 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 5
  store i8 32, i8* %23, align 1
  %24 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 6
  store i8 0, i8* %24, align 1
  %25 = getelementptr inbounds [7 x i8], [7 x i8]* %17, i32 0, i32 0
  %a6 = load i32, i32* %a, align 4
  %b7 = load i32, i32* %b, align 4
  %26 = xor i32 %a6, %b7
  %27 = alloca [2 x i8], align 1
  %28 = getelementptr inbounds [2 x i8], [2 x i8]* %27, i32 0, i32 0
  store i8 10, i8* %28, align 1
  %29 = getelementptr inbounds [2 x i8], [2 x i8]* %27, i32 0, i32 1
  store i8 0, i8* %29, align 1
  %30 = getelementptr inbounds [2 x i8], [2 x i8]* %27, i32 0, i32 0
  %31 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* %7, i32 %c3, i8* %15, i32 %16, i8* %25, i32 %26, i8* %30)
  %32 = add i32 %31, 1
  %33 = sext i32 %32 to i64
  %34 = call i8* @malloc(i64 %33)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %34, i64 %33, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* %7, i32 %c3, i8* %15, i32 %16, i8* %25, i32 %26, i8* %30)
  %36 = call i32 (i8*, ...) @printf(i8* %34)
  call void @free(i8* %34)
  %37 = alloca [6 x i8], align 1
  %38 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 0
  store i8 97, i8* %38, align 1
  %39 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 1
  store i8 100, i8* %39, align 1
  %40 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 2
  store i8 100, i8* %40, align 1
  %41 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 3
  store i8 114, i8* %41, align 1
  %42 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 4
  store i8 32, i8* %42, align 1
  %43 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 5
  store i8 0, i8* %43, align 1
  %44 = getelementptr inbounds [6 x i8], [6 x i8]* %37, i32 0, i32 0
  %45 = call i32 @read(i32* %b)
  %46 = and i32 %45, 3
  %47 = alloca [2 x i8], align 1
  %48 = getelementptr inbounds [2 x i8], [2 x i8]* %47, i32 0, i32 0
  store i8 10, i8* %48, align 1
  %49 = getelementptr inbounds [2 x i8], [2 x i8]* %47, i32 0, i32 1
  store i8 0, i8* %49, align 1
  %50 = getelementptr inbounds [2 x i8], [2 x i8]* %47, i32 0, i32 0
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* %44, i32 %46, i8* %50)
  %52 = add i32 %51, 1
  %53 = sext i32 %52 to i64
  %54 = call i8* @malloc(i64 %53)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %54, i64 %53, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* %44, i32 %46, i8* %50)
  %56 = call i32 (i8*, ...) @printf(i8* %54)
  call void @free(i8* %54)
  %57 = alloca [8 x i8], align 1
  %58 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 0
  store i8 110, i8* %58, align 1
  %59 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 1
  store i8 101, i8* %59, align 1
  %60 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 2
  store i8 115, i8* %60, align 1
  %61 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 3
  store i8 116, i8* %61, align 1
  %62 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 4
  store i8 101, i8* %62, align 1
  %63 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 5
  store i8 100, i8* %63, align 1
  %64 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 6
  store i8 32, i8* %64, align 1
  %65 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 7
  store i8 0, i8* %65, align 1
  %66 = getelementptr inbounds [8 x i8], [8 x i8]* %57, i32 0, i32 0
  %a8 = load i32, i32* %a, align 4
  %b9 = load i32, i32* %b, align 4
  %67 = and i32 %a8, %b9
  %68 = and i32 %67, 3
  %69 = alloca [2 x i8], align 1
  %70 = getelementptr inbounds [2 x i8], [2 x i8]* %69, i32 0, i32 0
  store i8 10, i8* %70, align 1
  %71 = getelementptr inbounds [2 x i8], [2 x i8]* %69, i32 0, i32 1
  store i8 0, i8* %71, align 1
  %72 = getelementptr inbounds [2 x i8], [2 x i8]* %69, i32 0, i32 0
  %73 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* %66, i32 %68, i8* %72)
  %74 = add i32 %73, 1
  %75 = sext i32 %74 to i64
  %76 = call i8* @malloc(i64 %75)
  %77 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %76, i64 %75, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* %66, i32 %68, i8* %72)
  %78 = call i32 (i8*, ...) @printf(i8* %76)
  call void @free(i8* %76)
  %a10 = load i32, i32* %a, align 4
  %b11 = load i32, i32* %b, align 4
  %79 = and i32 %a10, %b11
  ret i32 %79
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

