# language llvm

## 001 — enum: auto values start at 0 and count up

```llvm
@str = private global [10 x i8] c"%d %d %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 0, i32 1, i32 2)
  ret i32 0
}
```

## 002 — enum: variants on one line, comma-separated

```llvm
@str = private global [8 x i8] c"%d%d%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0), i32 0, i32 1, i32 2)
  ret i32 0
}
```

## 003 — enum: an explicit value resets the running counter

```llvm
@str = private global [10 x i8] c"%d%d%d%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 1, i32 2, i32 3, i32 4)
  ret i32 0
}
```

## 004 — enum: an enum-typed variable compared to a variant

```llvm
@str = private global [7 x i8] c"green\0A\00"
@str.1 = private global [7 x i8] c"other\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %c = alloca i32, align 4
  store i32 1, i32* %c, align 4
  %c1 = load i32, i32* %c, align 4
  %0 = icmp eq i32 %c1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 005 — enum: an enum used as a struct field type

```llvm
%Hero = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %h = alloca %Hero, align 8
  store %Hero zeroinitializer, %Hero* %h, align 4
  %attr = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 1
  store i32 30, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Hero, %Hero* %h, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 006 — enum: a variant used before the enum is declared

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @first() {
entry:
  ret i32 0
}

define i32 @main() {
entry:
  %0 = call i32 @first()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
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
@str = private global [7 x i8] c"%d %d\0A\00"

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
  %0 = call i32 @describe(i32 1)
  %1 = call i32 @describe(i32 2)
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %0, i32 %1)
  ret i32 0
}
```

## 014 — match: a single-value case matches

```llvm
@str = private global [5 x i8] c"one\0A\00"
@str.1 = private global [7 x i8] c"other\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 015 — match: a case with several values

```llvm
@str = private global [7 x i8] c"small\0A\00"
@str.1 = private global [5 x i8] c"big\0A\00"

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
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 016 — match: default runs when nothing matches

```llvm
@str = private global [5 x i8] c"one\0A\00"
@str.1 = private global [10 x i8] c"fallback\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 99, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 017 — match: break leaves the match early

```llvm
@str = private global [8 x i8] c"before\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 1, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = icmp eq i32 %a1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
  ret i32 0
}
```

## 018 — match: break exits the match, not the enclosing loop

```llvm
@str = private global [4 x i8] c"%d\0A\00"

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
  %i6 = load i32, i32* %i, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %i6)
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```llvm
@str = private global [4 x i8] c"%d\0A\00"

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
  %i6 = load i32, i32* %i, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %i6)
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
@str = private global [6 x i8] c"next\0A\00"
@str.1 = private global [5 x i8] c"one\0A\00"
@str.2 = private global [5 x i8] c"two\0A\00"
@str.3 = private global [7 x i8] c"other\0A\00"

declare i32 @printf(i8*, ...)

define i32 @next() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  ret i32 2
}

define i32 @main() {
entry:
  %0 = call i32 @next()
  %1 = icmp eq i32 %0, 1
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %0, 2
  br i1 %3, label %then1, label %else

then1:                                            ; preds = %elif
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0))
  br label %end

else:                                             ; preds = %elif
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then1, %then
  ret i32 0
}
```

## 027 — operator: + on two structs through &T params

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store %Vec* %1, %Vec** %right, align 8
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
  %b = alloca %Vec, align 8
  %c = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  store %Vec %0, %Vec* %c, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr5, i32 %attr7)
  ret i32 0
}
```

## 028 — operator: a chain of + uses the result as a temporary

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store %Vec* %1, %Vec** %right, align 8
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
  %b = alloca %Vec, align 8
  %c = alloca %Vec, align 8
  %"operator+.value" = alloca %Vec, align 8
  %"operator+.value4" = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  store %Vec zeroinitializer, %Vec* %"operator+.value", align 4
  store %Vec %0, %Vec* %"operator+.value", align 4
  %1 = call %Vec @"operator+"(%Vec* %"operator+.value", %Vec* %a)
  store %Vec zeroinitializer, %Vec* %"operator+.value4", align 4
  store %Vec %1, %Vec* %"operator+.value4", align 4
  %2 = call %Vec @"operator+"(%Vec* %"operator+.value4", %Vec* %b)
  store %Vec %2, %Vec* %c, align 4
  %attr5 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr6, i32 %attr8)
  ret i32 0
}
```

## 029 — operator: == and != return bool

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"equal\0A\00"
@str.1 = private global [11 x i8] c"different\0A\00"

declare i32 @printf(i8*, ...)

define i1 @"operator=="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %0 = call i1 @"operator=="(%Vec* %a, %Vec* %b)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 5, i32* %attr2, align 4
  %2 = call i1 @"operator!="(%Vec* %a, %Vec* %b)
  br i1 %2, label %then4, label %end3

then4:                                            ; preds = %end
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0))
  br label %end3

end3:                                             ; preds = %then4, %end
  ret i32 0
}
```

## 030 — operator: += changes the left struct

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator+="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  call void @"operator+="(%Vec* %a, %Vec* %b)
  call void @"operator+="(%Vec* %a, %Vec* %b)
  %attr4 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr5, i32 %attr7)
  ret i32 0
}
```

## 031 — operator: the right operand may be another type

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define %Vec @"operator*"(%Vec* %0, i32 %1) {
entry:
  %left = alloca %Vec*, align 8
  %n = alloca i32, align 4
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store i32 %1, i32* %n, align 4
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
  %c = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 4, i32* %attr1, align 4
  %0 = call %Vec @"operator*"(%Vec* %a, i32 5)
  store %Vec %0, %Vec* %c, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 032 — operator: overloads are picked by the right operand type

```llvm
%Vec = type { i32, i32 }

@str = private global [15 x i8] c"%d %d | %d %d\0A\00"

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store %Vec* %1, %Vec** %right, align 8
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
  %n = alloca i32, align 4
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store i32 %1, i32* %n, align 4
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
  %b = alloca %Vec, align 8
  %c = alloca %Vec, align 8
  %d = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %0 = call %Vec @"operator+"(%Vec* %a, %Vec* %b)
  store %Vec %0, %Vec* %c, align 4
  %1 = call %Vec @"operator+.1"(%Vec* %a, i32 100)
  store %Vec %1, %Vec* %d, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Vec, %Vec* %d, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %attr10 = getelementptr inbounds %Vec, %Vec* %d, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str, i32 0, i32 0), i32 %attr5, i32 %attr7, i32 %attr9, i32 %attr11)
  ret i32 0
}
```

## 033 — operator: < and >= on structs

```llvm
%Vec = type { i32, i32 }

@str = private global [6 x i8] c"less\0A\00"
@str.1 = private global [13 x i8] c"not reached\0A\00"

declare i32 @printf(i8*, ...)

define i1 @"operator<"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %0 = call i1 @"operator<"(%Vec* %a, %Vec* %b)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
  %2 = call i1 @"operator>="(%Vec* %a, %Vec* %b)
  br i1 %2, label %then3, label %end2

then3:                                            ; preds = %end
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.1, i32 0, i32 0))
  br label %end2

end2:                                             ; preds = %then3, %end
  ret i32 0
}
```

## 034 — operator: used on ref parameters

```llvm
%Vec = type { i32, i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define %Vec @"operator+"(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  %r = alloca %Vec, align 8
  store %Vec* %0, %Vec** %left, align 8
  store %Vec* %1, %Vec** %right, align 8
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
  %b = alloca %Vec*, align 8
  %c = alloca %Vec, align 8
  store %Vec* %0, %Vec** %a, align 8
  store %Vec* %1, %Vec** %b, align 8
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
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Vec zeroinitializer, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 10, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  store i32 20, i32* %attr3, align 4
  %0 = call i32 @sum(%Vec* %a, %Vec* %b)
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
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

@str = private global [4 x i8] c"%d \00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %end = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %end, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  store %Range* %0, %Range** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %a.index = alloca i32, align 4
  %a = alloca i32, align 4
  %0 = call %Range @create(i32 0, i32 5)
  store %Range %0, %Range* %r, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %r, i32* %a.index, i32* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %a1 = load i32, i32* %a, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %a1)
  br label %loop

end:                                              ; preds = %loop
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  ret i32 0
}
```

## 041 — for: over the result of a call

```llvm
%Range = type { i32, i32 }

@str = private global [4 x i8] c"%d \00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %end = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %end, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  store %Range* %0, %Range** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %create.value = alloca %Range, align 8
  %a.index = alloca i32, align 4
  %a = alloca i32, align 4
  %0 = call %Range @create(i32 3, i32 6)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %a.index, i32* %a)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %a1 = load i32, i32* %a, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %a1)
  br label %loop

end:                                              ; preds = %loop
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  ret i32 0
}
```

## 042 — for: break and continue

```llvm
%Range = type { i32, i32 }

@str = private global [4 x i8] c"%d \00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %end = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %end, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  store %Range* %0, %Range** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %create.value = alloca %Range, align 8
  %a.index = alloca i32, align 4
  %a = alloca i32, align 4
  %0 = call %Range @create(i32 0, i32 10)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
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
  %a7 = load i32, i32* %a, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %a7)
  br label %loop

end:                                              ; preds = %then6, %loop
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  ret i32 0
}
```

## 043 — for: nested loops

```llvm
%Range = type { i32, i32 }

@str = private global [6 x i8] c"%d%d \00"
@str.1 = private global [2 x i8] c"\0A\00"

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %end = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %end, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  store %Range* %0, %Range** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %create.value1 = alloca %Range, align 8
  %j.index = alloca i32, align 4
  %j = alloca i32, align 4
  %0 = call %Range @create(i32 0, i32 2)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %2 = call %Range @create(i32 0, i32 3)
  store %Range zeroinitializer, %Range* %create.value1, align 4
  store %Range %2, %Range* %create.value1, align 4
  store i32 0, i32* %j.index, align 4
  store i32 0, i32* %j.index, align 4
  store i32 0, i32* %j, align 4
  br label %loop2

loop2:                                            ; preds = %then4, %then
  %3 = call i1 @operator.in(%Range* %create.value1, i32* %j.index, i32* %j)
  br i1 %3, label %then4, label %end3

then4:                                            ; preds = %loop2
  %i5 = load i32, i32* %i, align 4
  %j6 = load i32, i32* %j, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0), i32 %i5, i32 %j6)
  br label %loop2

end3:                                             ; preds = %loop2
  br label %loop

end:                                              ; preds = %loop
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  ret i32 0
}
```

## 044 — for: the loop variable takes the type of the operator's x

```llvm
%Range = type { i32, i32 }

@str = private global [5 x i8] c"%ld\0A\00"

declare i32 @printf(i8*, ...)

define %Range @create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %end = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %end, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i64*, align 8
  store %Range* %0, %Range** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %create.value = alloca %Range, align 8
  %a.index = alloca i32, align 4
  %a = alloca i64, align 8
  store i64 0, i64* %big, align 8
  %0 = call %Range @create(i32 0, i32 4)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %a.index, align 4
  store i32 0, i32* %a.index, align 4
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
  %big3 = load i64, i64* %big, align 8
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0), i64 %big3)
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

## 051 — clean: locals are cleaned at the end of the block, in reverse

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [6 x i8] c"body\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %b = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %b, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  call void @operator.clean(%Tag* %b)
  call void @operator.clean(%Tag* %a)
  ret i32 0
}
```

## 052 — clean: return unwinds every scope and keeps the returned local

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [10 x i8] c"early %d\0A\00"
@str.3 = private global [6 x i8] c"g %d\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %b = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  br i1 true, label %then, label %end

then:                                             ; preds = %entry
  %1 = call %Tag @create(i32 10)
  store %Tag %1, %Tag* %b, align 4
  call void @operator.clean(%Tag* %b)
  call void @operator.clean(%Tag* %a)
  ret i32 7

end:                                              ; preds = %entry
  call void @operator.clean(%Tag* %a)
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
  %g = alloca %Tag, align 8
  %0 = call i32 @early()
  store i32 %0, i32* %r, align 4
  %r1 = load i32, i32* %r, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %r1)
  %2 = call %Tag @giveback()
  store %Tag %2, %Tag* %g, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %g, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0), i32 %attr2)
  call void @operator.clean(%Tag* %g)
  ret i32 0
}
```

## 053 — clean: continue and break clean the loop body locals

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [9 x i8] c"loop %d\0A\00"
@str.3 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %h = alloca %Tag, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end7, %then6, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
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
  call void @operator.clean(%Tag* %h)
  br label %loop

end4:                                             ; preds = %then
  %i8 = load i32, i32* %i, align 4
  %5 = icmp eq i32 %i8, 3
  br i1 %5, label %then9, label %end7

then9:                                            ; preds = %end4
  call void @operator.clean(%Tag* %h)
  br label %end

end7:                                             ; preds = %end4
  %i10 = load i32, i32* %i, align 4
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i32 %i10)
  call void @operator.clean(%Tag* %h)
  br label %loop

end:                                              ; preds = %then9, %loop
  %7 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0))
  ret i32 0
}
```

## 054 — clean: a call result that is not stored is cleaned at once

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [7 x i8] c"after\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %create.value = alloca %Tag, align 8
  %0 = call %Tag @create(i32 5)
  store %Tag zeroinitializer, %Tag* %create.value, align 4
  store %Tag %0, %Tag* %create.value, align 4
  call void @operator.clean(%Tag* %create.value)
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0))
  ret i32 0
}
```

## 055 — clean: temporaries of operators die at the end of the statement

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [4 x i8] c"--\0A\00"
@str.3 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %right = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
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
  %b = alloca %Tag, align 8
  %"operator+.value" = alloca %Tag, align 8
  %"operator+.value1" = alloca %Tag, align 8
  %"operator+.value2" = alloca %Tag, align 8
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %b, align 4
  %2 = call %Tag @"operator+"(%Tag* %a, %Tag* %b)
  store %Tag zeroinitializer, %Tag* %"operator+.value", align 4
  store %Tag %2, %Tag* %"operator+.value", align 4
  call void @Tag.show(%Tag* %"operator+.value")
  call void @operator.clean(%Tag* %"operator+.value")
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0))
  %4 = call %Tag @"operator+"(%Tag* %a, %Tag* %b)
  store %Tag zeroinitializer, %Tag* %"operator+.value1", align 4
  store %Tag %4, %Tag* %"operator+.value1", align 4
  %5 = call %Tag @"operator+"(%Tag* %"operator+.value1", %Tag* %a)
  store %Tag zeroinitializer, %Tag* %"operator+.value2", align 4
  store %Tag %5, %Tag* %"operator+.value2", align 4
  call void @Tag.show(%Tag* %"operator+.value2")
  call void @operator.clean(%Tag* %"operator+.value2")
  call void @operator.clean(%Tag* %"operator+.value1")
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0))
  call void @operator.clean(%Tag* %b)
  call void @operator.clean(%Tag* %a)
  ret i32 0
}
```

## 056 — clean: attributes are cleaned after the struct, in reverse

```llvm
%Tag = type { i32 }
%Pair = type { %Tag, %Tag, i32 }

@str = private global [13 x i8] c"drop tag %d\0A\00"
@str.2 = private global [14 x i8] c"drop pair %d\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean.1(%Pair* %0) {
entry:
  %value = alloca %Pair*, align 8
  store %Pair* %0, %Pair** %value, align 8
  %value1 = load %Pair*, %Pair** %value, align 8
  %attr = getelementptr inbounds %Pair, %Pair* %value1, i32 0, i32 2
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.2, i32 0, i32 0), i32 %attr2)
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
  call void @operator.clean.1(%Pair* %p)
  %attr5 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  call void @operator.clean(%Tag* %attr5)
  %attr6 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  call void @operator.clean(%Tag* %attr6)
  ret i32 0
}
```

## 057 — clean: a struct without operator clean calls nothing

```llvm
%Plain = type { i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %p = alloca %Plain, align 8
  store %Plain zeroinitializer, %Plain* %p, align 4
  %attr = getelementptr inbounds %Plain, %Plain* %p, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Plain, %Plain* %p, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret i32 0
}
```

## 058 — clean: locals of a match branch

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [6 x i8] c"case\0A\00"
@str.3 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %a = alloca %Tag, align 8
  %b = alloca %Tag, align 8
  store i32 2, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = icmp eq i32 %n1, 2
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  %1 = call %Tag @create(i32 2)
  store %Tag %1, %Tag* %a, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  call void @operator.clean(%Tag* %a)
  br label %end

else:                                             ; preds = %entry
  %3 = call %Tag @create(i32 3)
  store %Tag %3, %Tag* %b, align 4
  call void @operator.clean(%Tag* %b)
  br label %end

end:                                              ; preds = %else, %then
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0))
  ret i32 0
}
```

## 059 — clean: locals of a for body, and the iterated temporary after the loop

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"show %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @Tag.show(%Tag* %0) {
entry:
  %self = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %self, align 8
  %self1 = load %Tag*, %Tag** %self, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  store %Tag* %0, %Tag** %value, align 8
  store i32* %1, i32** %i, align 8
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
  %create.value = alloca %Tag, align 8
  %n.index = alloca i32, align 4
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  %0 = call %Tag @create(i32 4)
  store %Tag zeroinitializer, %Tag* %create.value, align 4
  store %Tag %0, %Tag* %create.value, align 4
  store i32 0, i32* %n.index, align 4
  store i32 0, i32* %n.index, align 4
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %1 = call i1 @operator.in(%Tag* %create.value, i32* %n.index, i32* %n)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %n1 = load i32, i32* %n, align 4
  %2 = add i32 %n1, 100
  %3 = call %Tag @create(i32 %2)
  store %Tag %3, %Tag* %t, align 4
  %n3 = load i32, i32* %n, align 4
  %4 = icmp eq i32 %n3, 2
  br i1 %4, label %then4, label %end2

then4:                                            ; preds = %then
  call void @operator.clean(%Tag* %t)
  br label %end

end2:                                             ; preds = %then
  call void @operator.clean(%Tag* %t)
  br label %loop

end:                                              ; preds = %then4, %loop
  call void @operator.clean(%Tag* %create.value)
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0))
  ret i32 0
}
```

## 060 — clean: operator clean takes one &Struct

```llvm
```

## 061 — copy: operator = builds a declared struct from another

```llvm
%Vec = type { i32, i32 }

@str = private global [12 x i8] c"decl %d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %b = alloca %Vec, align 8
  %copy = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, %Vec* %a)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str, i32 0, i32 0), i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 062 — copy: operator = is used on reassignment

```llvm
%Vec = type { i32, i32 }

@str = private global [14 x i8] c"assign %d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, %Vec* %1) {
entry:
  %left = alloca %Vec*, align 8
  %right = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %left, align 8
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
  %c = alloca %Vec, align 8
  %copy = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  store %Vec zeroinitializer, %Vec* %c, align 4
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, %Vec* %a)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %c, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str, i32 0, i32 0), i32 %attr3, i32 %attr5)
  ret i32 0
}
```

## 063 — copy: operator = from another type, on declaration and assignment

```llvm
%Vec = type { i32, i32 }

@str = private global [7 x i8] c"%d %d\0A\00"
@str.1 = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Vec* %0, i32 %1) {
entry:
  %left = alloca %Vec*, align 8
  %n = alloca i32, align 4
  store %Vec* %0, %Vec** %left, align 8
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
  %copy5 = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %copy, align 4
  call void @"operator="(%Vec* %copy, i32 4)
  %copy1 = load %Vec, %Vec* %copy, align 4
  store %Vec %copy1, %Vec* %v, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 1
  %attr4 = load i32, i32* %attr3, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr2, i32 %attr4)
  store %Vec zeroinitializer, %Vec* %copy5, align 4
  call void @"operator="(%Vec* %copy5, i32 7)
  %copy6 = load %Vec, %Vec* %copy5, align 4
  store %Vec %copy6, %Vec* %v, align 4
  %attr7 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %attr9 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %attr8, i32 %attr10)
  ret i32 0
}
```

## 064 — copy: a call result is moved, not copied

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"copy %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [6 x i8] c"b %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr7)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %attr = getelementptr inbounds %Tag, %Tag* %b, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %attr1)
  call void @operator.clean(%Tag* %b)
  ret i32 0
}
```

## 065 — copy: a by-value argument is copied and cleaned by the callee

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"copy %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [9 x i8] c"take %d\0A\00"
@str.3 = private global [10 x i8] c"after %d\0A\00"
@str.4 = private global [8 x i8] c"end %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr7)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i32 %attr1)
  %attr2 = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  call void @operator.clean(%Tag* %t)
  ret i32 %attr3
}

define i32 @main() {
entry:
  %a = alloca %Tag, align 8
  %n = alloca i32, align 4
  %copy = alloca %Tag, align 8
  %m = alloca i32, align 4
  %0 = call %Tag @create(i32 1)
  store %Tag %0, %Tag* %a, align 4
  store %Tag zeroinitializer, %Tag* %copy, align 4
  call void @"operator="(%Tag* %copy, %Tag* %a)
  %copy1 = load %Tag, %Tag* %copy, align 4
  %1 = call i32 @take(%Tag %copy1)
  store i32 %1, i32* %n, align 4
  %n2 = load i32, i32* %n, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.3, i32 0, i32 0), i32 %n2)
  %3 = call %Tag @create(i32 2)
  %4 = call i32 @take(%Tag %3)
  store i32 %4, i32* %m, align 4
  %m3 = load i32, i32* %m, align 4
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i32 %m3)
  call void @operator.clean(%Tag* %a)
  ret i32 0
}
```

## 066 — copy: a struct with clean and no operator = can't be copied

```llvm
```

## 067 — copy: a struct with clean and no operator = can't be passed by value

```llvm
```

## 068 — copy: returning an attribute copies it

```llvm
%Tag = type { i32 }
%Holder = type { %Tag }

@str = private global [9 x i8] c"copy %d\0A\00"
@str.1 = private global [9 x i8] c"drop %d\0A\00"
@str.2 = private global [8 x i8] c"got %d\0A\00"

declare i32 @printf(i8*, ...)

define void @"operator="(%Tag* %0, %Tag* %1) {
entry:
  %left = alloca %Tag*, align 8
  %right = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %left, align 8
  store %Tag* %1, %Tag** %right, align 8
  %left1 = load %Tag*, %Tag** %left, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %left1, i32 0, i32 0
  %right2 = load %Tag*, %Tag** %right, align 8
  %attr3 = getelementptr inbounds %Tag, %Tag* %right2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %attr4, 1000
  store i32 %2, i32* %attr, align 4
  %right5 = load %Tag*, %Tag** %right, align 8
  %attr6 = getelementptr inbounds %Tag, %Tag* %right5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr7)
  ret void
}

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @create(i32 %0) {
entry:
  %n = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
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
  %copy = alloca %Tag, align 8
  store %Holder* %0, %Holder** %h, align 8
  %h1 = load %Holder*, %Holder** %h, align 8
  %attr = getelementptr inbounds %Holder, %Holder* %h1, i32 0, i32 0
  store %Tag zeroinitializer, %Tag* %copy, align 4
  call void @"operator="(%Tag* %copy, %Tag* %attr)
  %copy2 = load %Tag, %Tag* %copy, align 4
  ret %Tag %copy2
}

define i32 @main() {
entry:
  %h = alloca %Holder, align 8
  %t = alloca %Tag, align 8
  store %Holder zeroinitializer, %Holder* %h, align 4
  %attr = getelementptr inbounds %Holder, %Holder* %h, i32 0, i32 0
  %attr1 = getelementptr inbounds %Tag, %Tag* %attr, i32 0, i32 0
  store i32 5, i32* %attr1, align 4
  %0 = call %Tag @inner(%Holder* %h)
  store %Tag %0, %Tag* %t, align 4
  %attr2 = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0), i32 %attr3)
  call void @operator.clean(%Tag* %t)
  %attr4 = getelementptr inbounds %Holder, %Holder* %h, i32 0, i32 0
  call void @operator.clean(%Tag* %attr4)
  ret i32 0
}
```

## 069 — copy: a plain struct is copied bit by bit

```llvm
%Vec = type { i32 }

@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  %b = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %a, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %a1 = load %Vec, %Vec* %a, align 4
  store %Vec %a1, %Vec* %b, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  store i32 4, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %a, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %attr5 = getelementptr inbounds %Vec, %Vec* %b, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %attr4, i32 %attr6)
  ret i32 0
}
```

## 070 — static: a pub fn has no self, is called with ::, and statics compose

```llvm
%Room = type { i32 }
%Tower = type { i32 }

@str = private global [18 x i8] c"room %d tower %d\0A\00"
@str.1 = private global [9 x i8] c"zero %d\0A\00"
@str.2 = private global [10 x i8] c"level %d\0A\00"
@str.3 = private global [11 x i8] c"method %d\0A\00"
@str.4 = private global [10 x i8] c"mixed %d\0A\00"

declare i32 @printf(i8*, ...)

define %Room @Room.create(i32 %0) {
entry:
  %f = alloca i32, align 4
  %r = alloca %Room, align 8
  store i32 %0, i32* %f, align 4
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
  %t = alloca %Tower, align 8
  store i32 %0, i32* %h, align 4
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
  %b = alloca %Tower, align 8
  %zero.value = alloca %Room, align 8
  %create.value = alloca %Room, align 8
  %n = alloca i32, align 4
  %create.value6 = alloca %Room, align 8
  %create.value7 = alloca %Tower, align 8
  %0 = call %Room @Room.create(i32 3)
  store %Room %0, %Room* %a, align 4
  %1 = call %Tower @Tower.create(i32 9)
  store %Tower %1, %Tower* %b, align 4
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Tower, %Tower* %b, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([18 x i8], [18 x i8]* @str, i32 0, i32 0), i32 %attr1, i32 %attr3)
  %3 = call %Room @Room.zero()
  store %Room zeroinitializer, %Room* %zero.value, align 4
  store %Room %3, %Room* %zero.value, align 4
  %attr4 = getelementptr inbounds %Room, %Room* %zero.value, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %attr5)
  %5 = call i32 @Room.level(i32 4)
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %5)
  %7 = call %Room @Room.create(i32 5)
  store %Room zeroinitializer, %Room* %create.value, align 4
  store %Room %7, %Room* %create.value, align 4
  %8 = call i32 @Room.depth(%Room* %create.value)
  %9 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0), i32 %8)
  %10 = call %Room @Room.create(i32 2)
  store %Room zeroinitializer, %Room* %create.value6, align 4
  store %Room %10, %Room* %create.value6, align 4
  %11 = call i32 @Room.depth(%Room* %create.value6)
  %12 = call %Tower @Tower.create(i32 1)
  store %Tower zeroinitializer, %Tower* %create.value7, align 4
  store %Tower %12, %Tower* %create.value7, align 4
  %attr8 = getelementptr inbounds %Tower, %Tower* %create.value7, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %13 = add i32 %11, %attr9
  store i32 %13, i32* %n, align 4
  %n10 = load i32, i32* %n, align 4
  %14 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.4, i32 0, i32 0), i32 %n10)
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

## 078 — clean: globals and mod globals are cleaned when main ends

```llvm
%Tag = type { i32 }

@app.t = global %Tag zeroinitializer
@a = global %Tag zeroinitializer
@b = global %Tag zeroinitializer
@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [5 x i8] c"run\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @make(i32 %0) {
entry:
  %id = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %id, align 4
  store %Tag zeroinitializer, %Tag* %t, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %t, i32 0, i32 0
  %id1 = load i32, i32* %id, align 4
  store i32 %id1, i32* %attr, align 4
  %t2 = load %Tag, %Tag* %t, align 4
  ret %Tag %t2
}

define i32 @main() {
entry:
  %local = alloca %Tag, align 8
  store i32 1, i32* getelementptr inbounds (%Tag, %Tag* @a, i32 0, i32 0), align 4
  store i32 2, i32* getelementptr inbounds (%Tag, %Tag* @b, i32 0, i32 0), align 4
  store i32 3, i32* getelementptr inbounds (%Tag, %Tag* @app.t, i32 0, i32 0), align 4
  %0 = call %Tag @make(i32 9)
  store %Tag %0, %Tag* %local, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
  call void @operator.clean(%Tag* %local)
  call void @operator.clean(%Tag* @b)
  call void @operator.clean(%Tag* @a)
  call void @operator.clean(%Tag* @app.t)
  ret i32 0
}
```

## 079 — clean: globals are cleaned on an early return from main

```llvm
%Tag = type { i32 }

@app.t = global %Tag zeroinitializer
@g = global %Tag zeroinitializer
@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [9 x i8] c"stop %d\0A\00"
@str.2 = private global [7 x i8] c"early\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @stop(i32 %0) {
entry:
  %n = alloca i32, align 4
  %local = alloca %Tag, align 8
  store i32 %0, i32* %n, align 4
  store %Tag zeroinitializer, %Tag* %local, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %local, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  store i32 %n1, i32* %attr, align 4
  %n2 = load i32, i32* %n, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %n2)
  call void @operator.clean(%Tag* %local)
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
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0))
  call void @operator.clean(%Tag* @g)
  call void @operator.clean(%Tag* @app.t)
  ret i32 1

end:                                              ; preds = %entry
  call void @operator.clean(%Tag* @g)
  call void @operator.clean(%Tag* @app.t)
  ret i32 0
}
```

## 080 — clean: globals are cleaned when main falls off its end

```llvm
%Tag = type { i32 }

@g = global %Tag zeroinitializer
@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  store i32 5, i32* getelementptr inbounds (%Tag, %Tag* @g, i32 0, i32 0), align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
  call void @operator.clean(%Tag* @g)
  ret i32 0
}
```

## 081 — string: a String on malloc, copied, passed by ref and returned

```llvm
%String = type { i8*, i64 }

@str = private global [6 x i8] c"hello\00"
@str.2 = private global [7 x i8] c"%s %s\0A\00"
@str.3 = private global [4 x i8] c"ura\00"
@str.4 = private global [10 x i8] c"%s %s %d\0A\00"
@str.5 = private global [4 x i8] c"%s\0A\00"

declare i32 @printf(i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  store %String* %0, %String** %left, align 8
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
  %right = alloca %String*, align 8
  %copy = alloca %String, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %attr3)
  %copy4 = load %String, %String* %copy, align 8
  call void @operator.clean(%String* %left1)
  store %String %copy4, %String* %left1, align 8
  ret void
}

define void @operator.clean(%String* %0) {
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
  %hello = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String* %0, %String** %name, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %hello, align 8
  %attr = getelementptr inbounds %String, %String* %hello, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %name3 = load %String*, %String** %name, align 8
  %attr4 = getelementptr inbounds %String, %String* %name3, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i8* %attr2, i8* %attr5)
  %hello6 = load %String, %String* %hello, align 8
  ret %String %hello6
}

define i32 @main() {
entry:
  %name = alloca %String, align 8
  %copy = alloca %String, align 8
  %copy2 = alloca %String, align 8
  %copy3 = alloca %String, align 8
  %back = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  store %String zeroinitializer, %String* %copy3, align 8
  call void @"operator=.1"(%String* %copy3, %String* %name)
  %copy4 = load %String, %String* %copy3, align 8
  store %String %copy4, %String* %copy2, align 8
  %attr = getelementptr inbounds %String, %String* %copy2, i32 0, i32 0
  %attr5 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr5, i32 0
  store i8 85, i8* %access, align 1
  %attr6 = getelementptr inbounds %String, %String* %name, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %attr8 = getelementptr inbounds %String, %String* %copy2, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %attr10 = getelementptr inbounds %String, %String* %copy2, i32 0, i32 1
  %attr11 = load i64, i64* %attr10, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.4, i32 0, i32 0), i8* %attr7, i8* %attr9, i64 %attr11)
  %1 = call %String @greet(%String* %name)
  store %String %1, %String* %back, align 8
  %attr12 = getelementptr inbounds %String, %String* %back, i32 0, i32 0
  %attr13 = load i8*, i8** %attr12, align 8
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i8* %attr13)
  call void @operator.clean(%String* %back)
  call void @operator.clean(%String* %copy2)
  call void @operator.clean(%String* %name)
  ret i32 0
}
```

## 082 — clean: the old value is cleaned when a variable is reassigned

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [5 x i8] c"end\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define %Tag @make(i32 %0) {
entry:
  %id = alloca i32, align 4
  %t = alloca %Tag, align 8
  store i32 %0, i32* %id, align 4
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
  call void @operator.clean(%Tag* %tag)
  store %Tag %1, %Tag* %tag, align 4
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
  call void @operator.clean(%Tag* %tag)
  ret i32 0
}
```

## 083 — operator $: a struct turns into text, through another struct too

```llvm
%String = type { i8*, i64 }
%Point = type { i32 }

@str = private global [8 x i8] c"a point\00"
@str.3 = private global [4 x i8] c"ura\00"
@str.4 = private global [6 x i8] c"again\00"
@str.5 = private global [4 x i8] c"%s\0A\00"
@str.6 = private global [4 x i8] c"%s\0A\00"
@str.7 = private global [11 x i8] c"%s and %s\0A\00"
@str.8 = private global [4 x i8] c"%s\0A\00"
@0 = private unnamed_addr constant [3 x i8] c"%d\00", align 1

declare i32 @printf(i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @"operator="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  store %String* %0, %String** %left, align 8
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
  %right = alloca %String*, align 8
  %copy = alloca %String, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 0
  %attr3 = load i8*, i8** %attr, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %attr3)
  %copy4 = load %String, %String* %copy, align 8
  call void @operator.clean(%String* %left1)
  store %String %copy4, %String* %left1, align 8
  ret void
}

define void @operator.clean(%String* %0) {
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
  %text = alloca %String, align 8
  %copy = alloca %String, align 8
  store %Point* %0, %Point** %value, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %text, align 8
  %text2 = load %String, %String* %text, align 8
  ret %String %text2
}

define i32 @main() {
entry:
  %name = alloca %String, align 8
  %copy = alloca %String, align 8
  %copy2 = alloca %String, align 8
  %p = alloca %Point, align 8
  %"operator$.value" = alloca %String, align 8
  %"operator$.value4" = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator="(%String* %copy2, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.4, i32 0, i32 0))
  %copy3 = load %String, %String* %copy2, align 8
  call void @operator.clean(%String* %name)
  store %String %copy3, %String* %name, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %0 = call i8* @"operator$"(%String* %name)
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i8* %0)
  %2 = call %String @"operator$.2"(%Point* %p)
  store %String zeroinitializer, %String* %"operator$.value", align 8
  store %String %2, %String* %"operator$.value", align 8
  %3 = call i8* @"operator$"(%String* %"operator$.value")
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.6, i32 0, i32 0), i8* %3)
  call void @operator.clean(%String* %"operator$.value")
  %5 = call i8* @"operator$"(%String* %name)
  %6 = call %String @"operator$.2"(%Point* %p)
  store %String zeroinitializer, %String* %"operator$.value4", align 8
  store %String %6, %String* %"operator$.value4", align 8
  %7 = call i8* @"operator$"(%String* %"operator$.value4")
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.7, i32 0, i32 0), i8* %5, i8* %7)
  call void @operator.clean(%String* %"operator$.value4")
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %14 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0), i8* %12)
  call void @free(i8* %12)
  call void @operator.clean(%String* %name)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)
```

## 084 — operator $: a struct without it prints its attributes, a returned literal stays alive

```llvm
%Tag = type { i32 }
%Line = type { %Point, %Point }
%Point = type { i32, i32 }
%User = type { i8*, i8, i1, i32*, %Point* }
%Node = type { i32, %Node* }
%Box = type { %Tag, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [7 x i8] c"my tag\00"
@str.2 = private global [16 x i8] c"make runs once\0A\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [7 x i8] c"Point{\00"
@str.5 = private global [4 x i8] c"x: \00"
@str.6 = private global [6 x i8] c", y: \00"
@str.7 = private global [2 x i8] c"}\00"
@str.8 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [17 x i8] c"%s%s%s%d%s%d%s%s\00", align 1
@str.9 = private global [4 x i8] c"abc\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [6 x i8] c"User{\00"
@str.12 = private global [7 x i8] c"name: \00"
@str.13 = private global [10 x i8] c", grade: \00"
@str.14 = private global [11 x i8] c", active: \00"
@str.15 = private global [11 x i8] c", scores: \00"
@str.16 = private global [5 x i8] c"[..]\00"
@str.17 = private global [9 x i8] c", home: \00"
@str.18 = private global [7 x i8] c"&Point\00"
@str.19 = private global [2 x i8] c"}\00"
@str.20 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [29 x i8] c"%s%s%s%s%s%c%s%s%s%s%s%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.21 = private global [1 x i8] zeroinitializer
@str.22 = private global [6 x i8] c"Node{\00"
@str.23 = private global [8 x i8] c"value: \00"
@str.24 = private global [9 x i8] c", next: \00"
@str.25 = private global [6 x i8] c"&Node\00"
@str.26 = private global [2 x i8] c"}\00"
@str.27 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [17 x i8] c"%s%s%s%d%s%s%s%s\00", align 1
@str.28 = private global [1 x i8] zeroinitializer
@str.29 = private global [5 x i8] c"Box{\00"
@str.30 = private global [6 x i8] c"tag: \00"
@str.31 = private global [7 x i8] c", id: \00"
@str.32 = private global [2 x i8] c"}\00"
@str.33 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [17 x i8] c"%s%s%s%s%s%d%s%s\00", align 1
@str.34 = private global [1 x i8] zeroinitializer
@str.35 = private global [6 x i8] c"Line{\00"
@str.36 = private global [8 x i8] c"start: \00"
@str.37 = private global [7 x i8] c"Point{\00"
@str.38 = private global [4 x i8] c"x: \00"
@str.39 = private global [6 x i8] c", y: \00"
@str.40 = private global [2 x i8] c"}\00"
@str.41 = private global [11 x i8] c", end_at: \00"
@str.42 = private global [7 x i8] c"Point{\00"
@str.43 = private global [4 x i8] c"x: \00"
@str.44 = private global [6 x i8] c", y: \00"
@str.45 = private global [2 x i8] c"}\00"
@str.46 = private global [2 x i8] c"}\00"
@str.47 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [37 x i8] c"%s%s%s%s%s%d%s%d%s%s%s%s%d%s%d%s%s%s\00", align 1

declare i32 @printf(i8*, ...)

define void @text(i8* %0) {
entry:
  %line = alloca i8*, align 8
  store i8* %0, i8** %line, align 8
  %line1 = load i8*, i8** %line, align 8
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %line1)
  ret void
}

define i8* @"operator$"(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  ret i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0)
}

define %Line @make() {
entry:
  %line = alloca %Line, align 8
  call void @text(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.2, i32 0, i32 0))
  store %Line zeroinitializer, %Line* %line, align 4
  %attr = getelementptr inbounds %Line, %Line* %line, i32 0, i32 1
  %attr1 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  store i32 3, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Line, %Line* %line, i32 0, i32 1
  %attr3 = getelementptr inbounds %Point, %Point* %attr2, i32 0, i32 1
  store i32 4, i32* %attr3, align 4
  %line4 = load %Line, %Line* %line, align 4
  ret %Line %line4
}

define i32 @main() {
entry:
  %point = alloca %Point, align 8
  %user = alloca %User, align 8
  %node = alloca %Node, align 8
  %box = alloca %Box, align 8
  %make.value = alloca %Line, align 8
  store %Point zeroinitializer, %Point* %point, align 4
  %attr = getelementptr inbounds %Point, %Point* %point, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %point, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Point, %Point* %point, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Point, %Point* %point, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @text(i8* %3)
  call void @free(i8* %3)
  store %User zeroinitializer, %User* %user, align 8
  %attr6 = getelementptr inbounds %User, %User* %user, i32 0, i32 0
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.9, i32 0, i32 0), i8** %attr6, align 8
  %attr7 = getelementptr inbounds %User, %User* %user, i32 0, i32 1
  store i8 65, i8* %attr7, align 1
  %attr8 = getelementptr inbounds %User, %User* %user, i32 0, i32 2
  store i1 true, i1* %attr8, align 1
  %attr9 = getelementptr inbounds %User, %User* %user, i32 0, i32 4
  store %Point* %point, %Point** %attr9, align 8
  %attr10 = getelementptr inbounds %User, %User* %user, i32 0, i32 0
  %attr11 = load i8*, i8** %attr10, align 8
  %attr12 = getelementptr inbounds %User, %User* %user, i32 0, i32 1
  %attr13 = load i8, i8* %attr12, align 1
  %5 = sext i8 %attr13 to i32
  %attr14 = getelementptr inbounds %User, %User* %user, i32 0, i32 2
  %attr15 = load i1, i1* %attr14, align 1
  %6 = select i1 %attr15, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([29 x i8], [29 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.11, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.12, i32 0, i32 0), i8* %attr11, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.13, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.14, i32 0, i32 0), i8* %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.15, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.16, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.17, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.18, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([29 x i8], [29 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.11, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.12, i32 0, i32 0), i8* %attr11, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.13, i32 0, i32 0), i32 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.14, i32 0, i32 0), i8* %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.15, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.16, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.17, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.18, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  call void @text(i8* %10)
  call void @free(i8* %10)
  store %Node zeroinitializer, %Node* %node, align 8
  %attr16 = getelementptr inbounds %Node, %Node* %node, i32 0, i32 0
  store i32 5, i32* %attr16, align 4
  %attr17 = getelementptr inbounds %Node, %Node* %node, i32 0, i32 0
  %attr18 = load i32, i32* %attr17, align 4
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.22, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.23, i32 0, i32 0), i32 %attr18, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.24, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.25, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.22, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.23, i32 0, i32 0), i32 %attr18, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.24, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.25, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0))
  call void @text(i8* %15)
  call void @free(i8* %15)
  store %Box zeroinitializer, %Box* %box, align 4
  %attr19 = getelementptr inbounds %Box, %Box* %box, i32 0, i32 1
  store i32 7, i32* %attr19, align 4
  %attr20 = getelementptr inbounds %Box, %Box* %box, i32 0, i32 0
  %17 = call i8* @"operator$"(%Tag* %attr20)
  %attr21 = getelementptr inbounds %Box, %Box* %box, i32 0, i32 1
  %attr22 = load i32, i32* %attr21, align 4
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.29, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.30, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.31, i32 0, i32 0), i32 %attr22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  %19 = add i32 %18, 1
  %20 = sext i32 %19 to i64
  %21 = call i8* @malloc(i64 %20)
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %21, i64 %20, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.29, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.30, i32 0, i32 0), i8* %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.31, i32 0, i32 0), i32 %attr22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  call void @text(i8* %21)
  call void @free(i8* %21)
  %23 = call %Line @make()
  store %Line zeroinitializer, %Line* %make.value, align 4
  store %Line %23, %Line* %make.value, align 4
  %attr23 = getelementptr inbounds %Line, %Line* %make.value, i32 0, i32 0
  %attr24 = getelementptr inbounds %Point, %Point* %attr23, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %attr26 = getelementptr inbounds %Line, %Line* %make.value, i32 0, i32 0
  %attr27 = getelementptr inbounds %Point, %Point* %attr26, i32 0, i32 1
  %attr28 = load i32, i32* %attr27, align 4
  %attr29 = getelementptr inbounds %Line, %Line* %make.value, i32 0, i32 1
  %attr30 = getelementptr inbounds %Point, %Point* %attr29, i32 0, i32 0
  %attr31 = load i32, i32* %attr30, align 4
  %attr32 = getelementptr inbounds %Line, %Line* %make.value, i32 0, i32 1
  %attr33 = getelementptr inbounds %Point, %Point* %attr32, i32 0, i32 1
  %attr34 = load i32, i32* %attr33, align 4
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([37 x i8], [37 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.34, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.35, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.36, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.37, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.38, i32 0, i32 0), i32 %attr25, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.39, i32 0, i32 0), i32 %attr28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.41, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.42, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.43, i32 0, i32 0), i32 %attr31, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.44, i32 0, i32 0), i32 %attr34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  %25 = add i32 %24, 1
  %26 = sext i32 %25 to i64
  %27 = call i8* @malloc(i64 %26)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %27, i64 %26, i8* getelementptr inbounds ([37 x i8], [37 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.34, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.35, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.36, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.37, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.38, i32 0, i32 0), i32 %attr25, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.39, i32 0, i32 0), i32 %attr28, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.41, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.42, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.43, i32 0, i32 0), i32 %attr31, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.44, i32 0, i32 0), i32 %attr34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  call void @text(i8* %27)
  call void @free(i8* %27)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 085 — operator $: two that call each other never end

```llvm
```

## 086 — format string: built-in types, char as a letter, structs through operator $

```llvm
%Point = type { i8* }

@str = private global [4 x i8] c"ura\00"
@str.1 = private global [7 x i8] c"(3, 4)\00"
@str.2 = private global [6 x i8] c"char \00"
@str.3 = private global [6 x i8] c", i8 \00"
@str.4 = private global [8 x i8] c", bool \00"
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [19 x i8] c"%s%c%s%d%s%s%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.7 = private global [7 x i8] c"float \00"
@str.8 = private global [7 x i8] c", u64 \00"
@str.9 = private global [11 x i8] c", {brace}\0A\00"
@5 = private unnamed_addr constant [13 x i8] c"%s%f%s%llu%s\00", align 1
@str.10 = private global [7 x i8] c"point \00"
@str.11 = private global [8 x i8] c", math \00"
@str.12 = private global [8 x i8] c", text \00"
@str.13 = private global [2 x i8] c"\0A\00"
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
  %number = alloca i8, align 1
  %ok = alloca i1, align 1
  %ratio = alloca float, align 4
  %large = alloca i64, align 8
  %name = alloca i8*, align 8
  %point = alloca %Point, align 8
  store i8 65, i8* %letter, align 1
  store i8 65, i8* %number, align 1
  store i1 true, i1* %ok, align 1
  store float 1.500000e+00, float* %ratio, align 4
  store i64 -446744073709551616, i64* %large, align 8
  store i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i8** %name, align 8
  store %Point zeroinitializer, %Point* %point, align 8
  %attr = getelementptr inbounds %Point, %Point* %point, i32 0, i32 0
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i8** %attr, align 8
  %letter1 = load i8, i8* %letter, align 1
  %0 = sext i8 %letter1 to i32
  %number2 = load i8, i8* %number, align 1
  %1 = sext i8 %number2 to i32
  %ok3 = load i1, i1* %ok, align 1
  %ok4 = load i1, i1* %ok, align 1
  %2 = xor i1 %ok4, true
  %3 = select i1 %ok3, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %4 = select i1 %2, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %6 = add i32 %5, 1
  %7 = sext i32 %6 to i64
  %8 = call i8* @malloc(i64 %7)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %8, i64 %7, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %10 = call i32 (i8*, ...) @printf(i8* %8)
  call void @free(i8* %8)
  %ratio5 = load float, float* %ratio, align 4
  %11 = fpext float %ratio5 to double
  %large6 = load i64, i64* %large, align 8
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.7, i32 0, i32 0), double %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i64 %large6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.9, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.7, i32 0, i32 0), double %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i64 %large6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.9, i32 0, i32 0))
  %17 = call i32 (i8*, ...) @printf(i8* %15)
  call void @free(i8* %15)
  %18 = call i8* @"operator$"(%Point* %point)
  %name7 = load i8*, i8** %name, align 8
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.11, i32 0, i32 0), i32 7, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.12, i32 0, i32 0), i8* %name7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.11, i32 0, i32 0), i32 7, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.12, i32 0, i32 0), i8* %name7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %24 = call i32 (i8*, ...) @printf(i8* %22)
  call void @free(i8* %22)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 087 — operator []: returns an address, so an item is read and written through it

```llvm
%Bag = type { i32* }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [2 x i8] c" \00"
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1

declare i32 @printf(i8*, ...)

declare i32* @calloc(i64, i64)

declare void @free(i32*)

define i32* @"operator[]"(%Bag* %0, i32 %1) {
entry:
  %list = alloca %Bag*, align 8
  %index = alloca i32, align 4
  store %Bag* %0, %Bag** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %Bag*, %Bag** %list, align 8
  %attr = getelementptr inbounds %Bag, %Bag* %list1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %index3
  ret i32* %access
}

define i32 @main() {
entry:
  %bag = alloca %Bag, align 8
  %first = alloca i32*, align 8
  store %Bag zeroinitializer, %Bag* %bag, align 8
  %attr = getelementptr inbounds %Bag, %Bag* %bag, i32 0, i32 0
  %0 = call i32* @calloc(i64 10, i64 4)
  store i32* %0, i32** %attr, align 8
  %1 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  store i32 5, i32* %1, align 4
  %2 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %3 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  %4 = load i32, i32* %3, align 4
  %5 = add i32 %4, 2
  store i32 %5, i32* %2, align 4
  %6 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %7 = load i32, i32* %6, align 4
  %8 = add i32 %7, 1
  store i32 %8, i32* %6, align 4
  %9 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  store i32* %9, i32** %first, align 8
  %10 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  %11 = load i32, i32* %10, align 4
  %12 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %13 = load i32, i32* %12, align 4
  %first1 = load i32*, i32** %first, align 8
  %first2 = load i32, i32* %first1, align 4
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %first2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %first2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %19 = call i32 (i8*, ...) @printf(i8* %17)
  call void bitcast (void (i32*)* @free to void (i8*)*)(i8* %17)
  %attr3 = getelementptr inbounds %Bag, %Bag* %bag, i32 0, i32 0
  %attr4 = load i32*, i32** %attr3, align 8
  call void @free(i32* %attr4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 088 — operator []: a struct without it can't be indexed

```llvm
```

## 089 — operator []: it must return an address

```llvm
```

## 090 — template: operators on Array<T> inside the template, and a cast between arrays

```llvm
%"Array<i32>" = type { i32*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.2 = private global [7 x i8] c"\0Asize \00"
@str.3 = private global [8 x i8] c", room \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @printf(i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @main() {
entry:
  %list = alloca %"Array<i32>", align 8
  %i = alloca i32, align 4
  %x.index = alloca i32, align 4
  %x = alloca i32, align 4
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 %i2)
  %i3 = load i32, i32* %i, align 4
  %1 = add i32 %i3, 1
  store i32 %1, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %2 = call i32* @"operator[]"(%"Array<i32>"* %list, i32 0)
  %3 = load i32, i32* %2, align 4
  %4 = add i32 %3, 100
  store i32 %4, i32* %2, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x, align 4
  br label %loop4

loop4:                                            ; preds = %then6, %end
  %5 = call i1 @operator.in(%"Array<i32>"* %list, i32* %x.index, i32* %x)
  br i1 %5, label %then6, label %end5

then6:                                            ; preds = %loop4
  %x7 = load i32, i32* %x, align 4
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %11 = call i32 (i8*, ...) @printf(i8* %9)
  call void @free(i8* %9)
  br label %loop4

end5:                                             ; preds = %loop4
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list, i32 0, i32 1
  %attr8 = load i32, i32* %attr, align 4
  %attr9 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %attr8, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %attr8, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %17 = call i32 (i8*, ...) @printf(i8* %15)
  call void @free(i8* %15)
  call void @operator.clean(%"Array<i32>"* %list)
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
  call void @"Array<i32>.grow"(%"Array<i32>"* %self6)
  br label %end

end:                                              ; preds = %then, %entry
  %self7 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self7, i32 0, i32 0
  %attr9 = load i32*, i32** %attr8, align 8
  %self10 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %access = getelementptr inbounds i32, i32* %attr9, i32 %attr12
  %value13 = load i32, i32* %value, align 4
  store i32 %value13, i32* %access, align 4
  %self14 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self14, i32 0, i32 1
  %attr16 = load i32, i32* %attr15, align 4
  %3 = add i32 %attr16, 1
  store i32 %3, i32* %attr15, align 4
  ret void
}

define void @"Array<i32>.grow"(%"Array<i32>"* %0) {
entry:
  %self = alloca %"Array<i32>"*, align 8
  %grown = alloca i32*, align 8
  %used = alloca i64, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %self, align 8
  %self1 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self1, i32 0, i32 2
  %self2 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr3 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self2, i32 0, i32 2
  %attr4 = load i32, i32* %attr3, align 4
  %1 = mul i32 %attr4, 2
  %2 = add i32 %1, 4
  store i32 %2, i32* %attr, align 4
  %self5 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self5, i32 0, i32 2
  %attr7 = load i32, i32* %attr6, align 4
  %3 = sext i32 %attr7 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %5 = bitcast i8* %4 to i32*
  store i32* %5, i32** %grown, align 8
  %self8 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %6 = sext i32 %attr10 to i64
  %7 = mul i64 %6, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %used11 = load i64, i64* %used, align 8
  %8 = icmp ugt i64 %used11, 0
  br i1 %8, label %then, label %end

then:                                             ; preds = %entry
  %grown12 = load i32*, i32** %grown, align 8
  %9 = bitcast i32* %grown12 to i8*
  %self13 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %10 = bitcast i32* %attr15 to i8*
  %used16 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used16)
  br label %end

end:                                              ; preds = %then, %entry
  %self17 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self17, i32 0, i32 0
  %attr19 = load i32*, i32** %attr18, align 8
  %12 = bitcast i32* %attr19 to i8*
  call void @free(i8* %12)
  %self20 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr21 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self20, i32 0, i32 0
  %grown22 = load i32*, i32** %grown, align 8
  store i32* %grown22, i32** %attr21, align 8
  ret void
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

define i1 @operator.in(%"Array<i32>"* %0, i32* %1, i32* %2) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  %i = alloca i32*, align 8
  %item = alloca i32*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %item, align 8
  %i1 = load i32*, i32** %i, align 8
  %i2 = load i32, i32* %i1, align 4
  %list3 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %i2, %attr4
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %item5 = load i32*, i32** %item, align 8
  %list6 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr7 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list6, i32 0, i32 0
  %attr8 = load i32*, i32** %attr7, align 8
  %i9 = load i32*, i32** %i, align 8
  %i10 = load i32, i32* %i9, align 4
  %access = getelementptr inbounds i32, i32* %attr8, i32 %i10
  %access11 = load i32, i32* %access, align 4
  store i32 %access11, i32* %item5, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32*, i32** %i, align 8
  %i14 = load i32, i32* %i13, align 4
  %4 = add i32 %i14, 1
  store i32 %4, i32* %i12, align 4
  ret i1 true
}

define void @operator.clean(%"Array<i32>"* %0) {
entry:
  %list = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %list, align 8
  %list1 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr2 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 091 — clean(x): cleans one value now and clears it, does nothing for plain types

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [9 x i8] c"dropped\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Tag* %0) {
entry:
  %value = alloca %Tag*, align 8
  store %Tag* %0, %Tag** %value, align 8
  %value1 = load %Tag*, %Tag** %value, align 8
  %attr = getelementptr inbounds %Tag, %Tag* %value1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  %tag = alloca %Tag, align 8
  %number = alloca i32, align 4
  store %Tag zeroinitializer, %Tag* %tag, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %tag, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  call void @operator.clean(%Tag* %tag)
  store %Tag zeroinitializer, %Tag* %tag, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0))
  store i32 5, i32* %number, align 4
  call void @operator.clean(%Tag* %tag)
  ret i32 0
}
```

## 092 — clean(x): needs a variable, an attribute or an item

```llvm
```

## 093 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```llvm
%Named = type { i8* }
%Text = type { i8, i8, i8*, i32 }
%Title = type { i8, i8, i8*, i32, i32 }
%"Pair<char>" = type { i8, i8 }

@str = private global [6 x i8] c"plain\00"
@str.1 = private global [6 x i8] c"plain\00"
@str.2 = private global [6 x i8] c"title\00"
@str.3 = private global [9 x i8] c"greeting\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.9 = private global [6 x i8] c"title\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%d%s\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c" \00"
@str.17 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [15 x i8] c"%s%c%s%c%s%c%s\00", align 1

declare i32 @printf(i8*, ...)

define i8* @Named.name(%Named* %0) {
entry:
  %self = alloca %Named*, align 8
  store %Named* %0, %Named** %self, align 8
  %self1 = load %Named*, %Named** %self, align 8
  %attr = getelementptr inbounds %Named, %Named* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define i8* @Named.kind(%Named* %0) {
entry:
  %self = alloca %Named*, align 8
  store %Named* %0, %Named** %self, align 8
  ret i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0)
}

define i8* @Text.name(%Text* %0) {
entry:
  %self = alloca %Text*, align 8
  store %Text* %0, %Text** %self, align 8
  %self1 = load %Text*, %Text** %self, align 8
  %attr = getelementptr inbounds %Text, %Text* %self1, i32 0, i32 2
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define i8* @Text.kind(%Text* %0) {
entry:
  %self = alloca %Text*, align 8
  store %Text* %0, %Text** %self, align 8
  ret i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0)
}

define void @Text.set(%Text* %0, i8 %1, i8 %2) {
entry:
  %self = alloca %Text*, align 8
  %a = alloca i8, align 1
  %b = alloca i8, align 1
  store %Text* %0, %Text** %self, align 8
  store i8 %1, i8* %a, align 1
  store i8 %2, i8* %b, align 1
  %self1 = load %Text*, %Text** %self, align 8
  %attr = getelementptr inbounds %Text, %Text* %self1, i32 0, i32 0
  %a2 = load i8, i8* %a, align 1
  store i8 %a2, i8* %attr, align 1
  %self3 = load %Text*, %Text** %self, align 8
  %attr4 = getelementptr inbounds %Text, %Text* %self3, i32 0, i32 1
  %b5 = load i8, i8* %b, align 1
  store i8 %b5, i8* %attr4, align 1
  %self6 = load %Text*, %Text** %self, align 8
  %attr7 = getelementptr inbounds %Text, %Text* %self6, i32 0, i32 3
  %attr8 = load i32, i32* %attr7, align 4
  %3 = add i32 %attr8, 2
  store i32 %3, i32* %attr7, align 4
  ret void
}

define i8* @Title.name(%Title* %0) {
entry:
  %self = alloca %Title*, align 8
  store %Title* %0, %Title** %self, align 8
  %self1 = load %Title*, %Title** %self, align 8
  %attr = getelementptr inbounds %Title, %Title* %self1, i32 0, i32 2
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define void @Title.set(%Title* %0, i8 %1, i8 %2) {
entry:
  %self = alloca %Title*, align 8
  %a = alloca i8, align 1
  %b = alloca i8, align 1
  store %Title* %0, %Title** %self, align 8
  store i8 %1, i8* %a, align 1
  store i8 %2, i8* %b, align 1
  %self1 = load %Title*, %Title** %self, align 8
  %attr = getelementptr inbounds %Title, %Title* %self1, i32 0, i32 0
  %a2 = load i8, i8* %a, align 1
  store i8 %a2, i8* %attr, align 1
  %self3 = load %Title*, %Title** %self, align 8
  %attr4 = getelementptr inbounds %Title, %Title* %self3, i32 0, i32 1
  %b5 = load i8, i8* %b, align 1
  store i8 %b5, i8* %attr4, align 1
  %self6 = load %Title*, %Title** %self, align 8
  %attr7 = getelementptr inbounds %Title, %Title* %self6, i32 0, i32 3
  %attr8 = load i32, i32* %attr7, align 4
  %3 = add i32 %attr8, 2
  store i32 %3, i32* %attr7, align 4
  ret void
}

define i8* @Title.kind(%Title* %0) {
entry:
  %self = alloca %Title*, align 8
  store %Title* %0, %Title** %self, align 8
  ret i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0)
}

define i32 @main() {
entry:
  %text = alloca %Text, align 8
  %title = alloca %Title, align 8
  store %Text zeroinitializer, %Text* %text, align 8
  %attr = getelementptr inbounds %Text, %Text* %text, i32 0, i32 2
  store i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i8** %attr, align 8
  %0 = call i8* @Text.name(%Text* %text)
  %attr1 = getelementptr inbounds %Text, %Text* %text, i32 0, i32 3
  %attr2 = load i32, i32* %attr1, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %6 = call i32 (i8*, ...) @printf(i8* %4)
  call void @free(i8* %4)
  call void @Text.set(%Text* %text, i8 104, i8 105)
  %attr3 = getelementptr inbounds %Text, %Text* %text, i32 0, i32 3
  %attr4 = load i32, i32* %attr3, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %12 = call i32 (i8*, ...) @printf(i8* %10)
  call void @free(i8* %10)
  store %Title zeroinitializer, %Title* %title, align 8
  %attr5 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 2
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.9, i32 0, i32 0), i8** %attr5, align 8
  call void @Title.set(%Title* %title, i8 104, i8 105)
  %13 = call i8* @Title.kind(%Title* %title)
  %attr6 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 3
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 3
  %attr9 = load i32, i32* %attr8, align 4
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %19 = call i32 (i8*, ...) @printf(i8* %17)
  call void @free(i8* %17)
  %attr10 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 0
  %attr11 = load i8, i8* %attr10, align 1
  %20 = sext i8 %attr11 to i32
  %attr12 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 1
  %attr13 = load i8, i8* %attr12, align 1
  %21 = sext i8 %attr13 to i32
  %attr14 = getelementptr inbounds %Text, %Text* %text, i32 0, i32 1
  %attr15 = load i8, i8* %attr14, align 1
  %22 = sext i8 %attr15 to i32
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %28 = call i32 (i8*, ...) @printf(i8* %26)
  call void @free(i8* %26)
  ret i32 0
}

define void @"Pair<char>.set"(%"Pair<char>"* %0, i8 %1, i8 %2) {
entry:
  %self = alloca %"Pair<char>"*, align 8
  %a = alloca i8, align 1
  %b = alloca i8, align 1
  store %"Pair<char>"* %0, %"Pair<char>"** %self, align 8
  store i8 %1, i8* %a, align 1
  store i8 %2, i8* %b, align 1
  %self1 = load %"Pair<char>"*, %"Pair<char>"** %self, align 8
  %attr = getelementptr inbounds %"Pair<char>", %"Pair<char>"* %self1, i32 0, i32 0
  %a2 = load i8, i8* %a, align 1
  store i8 %a2, i8* %attr, align 1
  %self3 = load %"Pair<char>"*, %"Pair<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Pair<char>", %"Pair<char>"* %self3, i32 0, i32 1
  %b5 = load i8, i8* %b, align 1
  store i8 %b5, i8* %attr4, align 1
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 094 — struct: from a struct that doesn't exist

```llvm
```

## 095 — struct: can't inherit itself

```llvm
```

## 096 — struct: two structs that take from each other

```llvm
```

## 097 — struct: dropping a child also cleans its parents, child first

```llvm
%Base = type { i32 }
%Kid = type { i32, i32 }
%Baby = type { i32, i32, i32 }
%Plain = type { i32, i32 }

@str = private global [15 x i8] c"clean Base %d\0A\00"
@str.2 = private global [14 x i8] c"clean Kid %d\0A\00"

declare i32 @printf(i8*, ...)

define void @operator.clean(%Base* %0) {
entry:
  %self = alloca %Base*, align 8
  store %Base* %0, %Base** %self, align 8
  %self1 = load %Base*, %Base** %self, align 8
  %attr = getelementptr inbounds %Base, %Base* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret void
}

define void @operator.clean.1(%Kid* %0) {
entry:
  %self = alloca %Kid*, align 8
  store %Kid* %0, %Kid** %self, align 8
  %self1 = load %Kid*, %Kid** %self, align 8
  %attr = getelementptr inbounds %Kid, %Kid* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.2, i32 0, i32 0), i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  %k = alloca %Baby, align 8
  %p = alloca %Plain, align 8
  store %Baby zeroinitializer, %Baby* %k, align 4
  %attr = getelementptr inbounds %Baby, %Baby* %k, i32 0, i32 0
  store i32 7, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Baby, %Baby* %k, i32 0, i32 1
  store i32 8, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Baby, %Baby* %k, i32 0, i32 2
  store i32 9, i32* %attr2, align 4
  store %Plain zeroinitializer, %Plain* %p, align 4
  %attr3 = getelementptr inbounds %Plain, %Plain* %p, i32 0, i32 0
  store i32 1, i32* %attr3, align 4
  %0 = bitcast %Plain* %p to %Base*
  call void @operator.clean(%Base* %0)
  %1 = bitcast %Baby* %k to %Kid*
  call void @operator.clean.1(%Kid* %1)
  %2 = bitcast %Baby* %k to %Base*
  call void @operator.clean(%Base* %2)
  ret i32 0
}
```

## 098 — enum: match over an enum inside a function

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

declare i32 @printf(i8*, ...)

declare i32 @dprintf(i32, i8*, ...)

declare i8* @malloc(i64)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %room = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %room, align 4
  %room1 = load i32, i32* %room, align 4
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %room1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %room4 = load i32, i32* %room, align 4
  %3 = sext i32 %room4 to i64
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
  %room26 = load i32, i32* %room, align 4
  store i32 %room26, i32* %attr25, align 4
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
  call void @String.pop(%String* %self3)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8 @String.front(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  %access3 = load i8, i8* %access, align 1
  ret i8 %access3
}

define i8 @String.back(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = sub i32 %attr5, 1
  %access = getelementptr inbounds i8, i8* %attr2, i32 %1
  %access6 = load i8, i8* %access, align 1
  ret i8 %access6
}

define i32 @String.size(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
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

define void @String.pop(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %attr11
  store i8 0, i8* %access, align 1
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
  %attr = getelementptr inbounds %String, %String* %value1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.6, i32 0, i32 0), i8* %text1)
  ret void
}

define %String @reversed(i8* %0, i32 %1, i1 %2) {
entry:
  %digits = alloca i8*, align 8
  %count = alloca i32, align 4
  %negative = alloca i1, align 1
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  %text = alloca %String, align 8
  %copy = alloca %String, align 8
  store i8* %0, i8** %digits, align 8
  store i32 %1, i32* %count, align 4
  store i1 %2, i1* %negative, align 1
  %3 = call i8* @malloc(i64 90)
  store i8* %3, i8** %data, align 8
  store i32 0, i32* %size, align 4
  %negative1 = load i1, i1* %negative, align 1
  br i1 %negative1, label %then, label %end

then:                                             ; preds = %entry
  %data2 = load i8*, i8** %data, align 8
  %size3 = load i32, i32* %size, align 4
  %access = getelementptr inbounds i8, i8* %data2, i32 %size3
  store i8 45, i8* %access, align 1
  %size4 = load i32, i32* %size, align 4
  %4 = add i32 %size4, 1
  store i32 %4, i32* %size, align 4
  br label %end

end:                                              ; preds = %then, %entry
  br label %loop

loop:                                             ; preds = %then7, %end
  %count6 = load i32, i32* %count, align 4
  %5 = icmp sgt i32 %count6, 0
  br i1 %5, label %then7, label %end5

then7:                                            ; preds = %loop
  %count8 = load i32, i32* %count, align 4
  %6 = sub i32 %count8, 1
  store i32 %6, i32* %count, align 4
  %data9 = load i8*, i8** %data, align 8
  %size10 = load i32, i32* %size, align 4
  %access11 = getelementptr inbounds i8, i8* %data9, i32 %size10
  %digits12 = load i8*, i8** %digits, align 8
  %count13 = load i32, i32* %count, align 4
  %access14 = getelementptr inbounds i8, i8* %digits12, i32 %count13
  %access15 = load i8, i8* %access14, align 1
  store i8 %access15, i8* %access11, align 1
  %size16 = load i32, i32* %size, align 4
  %7 = add i32 %size16, 1
  store i32 %7, i32* %size, align 4
  br label %loop

end5:                                             ; preds = %loop
  %data17 = load i8*, i8** %data, align 8
  %size18 = load i32, i32* %size, align 4
  %access19 = getelementptr inbounds i8, i8* %data17, i32 %size18
  store i8 0, i8* %access19, align 1
  %data20 = load i8*, i8** %data, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %data20)
  %copy21 = load %String, %String* %copy, align 8
  store %String %copy21, %String* %text, align 8
  %data22 = load i8*, i8** %data, align 8
  call void @free(i8* %data22)
  %digits23 = load i8*, i8** %digits, align 8
  call void @free(i8* %digits23)
  %text24 = load %String, %String* %text, align 8
  ret %String %text24
}

define %String @"operator$.2"(i128* %0) {
entry:
  %value = alloca i128*, align 8
  %rest = alloca i128, align 8
  %digits = alloca i8*, align 8
  %count = alloca i32, align 4
  %digit = alloca i32, align 4
  store i128* %0, i128** %value, align 8
  %value1 = load i128*, i128** %value, align 8
  %value2 = load i128, i128* %value1, align 8
  store i128 %value2, i128* %rest, align 8
  %1 = call i8* @malloc(i64 80)
  store i8* %1, i8** %digits, align 8
  store i32 0, i32* %count, align 4
  br label %loop

loop:                                             ; preds = %end13, %entry
  br i1 true, label %then, label %end

then:                                             ; preds = %loop
  %rest3 = load i128, i128* %rest, align 8
  %2 = srem i128 %rest3, 10
  %3 = trunc i128 %2 to i32
  store i32 %3, i32* %digit, align 4
  %digit5 = load i32, i32* %digit, align 4
  %4 = icmp slt i32 %digit5, 0
  br i1 %4, label %then6, label %end4

then6:                                            ; preds = %then
  %digit7 = load i32, i32* %digit, align 4
  %5 = sub i32 0, %digit7
  store i32 %5, i32* %digit, align 4
  br label %end4

end4:                                             ; preds = %then6, %then
  %digits8 = load i8*, i8** %digits, align 8
  %count9 = load i32, i32* %count, align 4
  %access = getelementptr inbounds i8, i8* %digits8, i32 %count9
  %digit10 = load i32, i32* %digit, align 4
  %6 = add i32 48, %digit10
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access, align 1
  %count11 = load i32, i32* %count, align 4
  %8 = add i32 %count11, 1
  store i32 %8, i32* %count, align 4
  %rest12 = load i128, i128* %rest, align 8
  %9 = sdiv i128 %rest12, 10
  store i128 %9, i128* %rest, align 8
  %rest14 = load i128, i128* %rest, align 8
  %10 = icmp eq i128 %rest14, 0
  br i1 %10, label %then15, label %end13

then15:                                           ; preds = %end4
  br label %end

end13:                                            ; preds = %end4
  br label %loop

end:                                              ; preds = %then15, %loop
  %digits16 = load i8*, i8** %digits, align 8
  %count17 = load i32, i32* %count, align 4
  %value18 = load i128*, i128** %value, align 8
  %value19 = load i128, i128* %value18, align 8
  %11 = icmp slt i128 %value19, 0
  %12 = call %String @reversed(i8* %digits16, i32 %count17, i1 %11)
  ret %String %12
}

define %String @pieces(i32* %0, i1 %1) {
entry:
  %words = alloca i32*, align 8
  %negative = alloca i1, align 1
  %digits = alloca i8*, align 8
  %count = alloca i32, align 4
  %more = alloca i1, align 1
  %left = alloca i64, align 8
  %at = alloca i32, align 4
  %current = alloca i64, align 8
  store i32* %0, i32** %words, align 8
  store i1 %1, i1* %negative, align 1
  %2 = call i8* @malloc(i64 80)
  store i8* %2, i8** %digits, align 8
  store i32 0, i32* %count, align 4
  store i1 true, i1* %more, align 1
  br label %loop

loop:                                             ; preds = %end3, %entry
  %more1 = load i1, i1* %more, align 1
  br i1 %more1, label %then, label %end

then:                                             ; preds = %loop
  store i64 0, i64* %left, align 8
  store i1 false, i1* %more, align 1
  store i32 7, i32* %at, align 4
  br label %loop2

loop2:                                            ; preds = %end15, %then
  %at4 = load i32, i32* %at, align 4
  %3 = icmp sge i32 %at4, 0
  br i1 %3, label %then5, label %end3

then5:                                            ; preds = %loop2
  %left6 = load i64, i64* %left, align 8
  %4 = shl i64 %left6, 32
  %words7 = load i32*, i32** %words, align 8
  %at8 = load i32, i32* %at, align 4
  %access = getelementptr inbounds i32, i32* %words7, i32 %at8
  %access9 = load i32, i32* %access, align 4
  %5 = zext i32 %access9 to i64
  %6 = or i64 %4, %5
  store i64 %6, i64* %current, align 8
  %words10 = load i32*, i32** %words, align 8
  %at11 = load i32, i32* %at, align 4
  %access12 = getelementptr inbounds i32, i32* %words10, i32 %at11
  %current13 = load i64, i64* %current, align 8
  %7 = udiv i64 %current13, 10
  %8 = trunc i64 %7 to i32
  store i32 %8, i32* %access12, align 4
  %current14 = load i64, i64* %current, align 8
  %9 = urem i64 %current14, 10
  store i64 %9, i64* %left, align 8
  %words16 = load i32*, i32** %words, align 8
  %at17 = load i32, i32* %at, align 4
  %access18 = getelementptr inbounds i32, i32* %words16, i32 %at17
  %access19 = load i32, i32* %access18, align 4
  %10 = icmp ne i32 %access19, 0
  br i1 %10, label %then20, label %end15

then20:                                           ; preds = %then5
  store i1 true, i1* %more, align 1
  br label %end15

end15:                                            ; preds = %then20, %then5
  %at21 = load i32, i32* %at, align 4
  %11 = sub i32 %at21, 1
  store i32 %11, i32* %at, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %digits22 = load i8*, i8** %digits, align 8
  %count23 = load i32, i32* %count, align 4
  %access24 = getelementptr inbounds i8, i8* %digits22, i32 %count23
  %left25 = load i64, i64* %left, align 8
  %12 = trunc i64 %left25 to i32
  %13 = add i32 48, %12
  %14 = trunc i32 %13 to i8
  store i8 %14, i8* %access24, align 1
  %count26 = load i32, i32* %count, align 4
  %15 = add i32 %count26, 1
  store i32 %15, i32* %count, align 4
  br label %loop

end:                                              ; preds = %loop
  %digits27 = load i8*, i8** %digits, align 8
  %count28 = load i32, i32* %count, align 4
  %negative29 = load i1, i1* %negative, align 1
  %16 = call %String @reversed(i8* %digits27, i32 %count28, i1 %negative29)
  ret %String %16
}

define %String @"operator$.3"(i256* %0) {
entry:
  %value = alloca i256*, align 8
  %rest = alloca i256, align 8
  %words = alloca i32*, align 8
  %1 = alloca [8 x i32], align 4
  %i = alloca i32, align 4
  store i256* %0, i256** %value, align 8
  %value1 = load i256*, i256** %value, align 8
  %value2 = load i256, i256* %value1, align 8
  store i256 %value2, i256* %rest, align 8
  %2 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 0
  store i32 0, i32* %2, align 4
  %3 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 1
  store i32 0, i32* %3, align 4
  %4 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 2
  store i32 0, i32* %4, align 4
  %5 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 3
  store i32 0, i32* %5, align 4
  %6 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 4
  store i32 0, i32* %6, align 4
  %7 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 5
  store i32 0, i32* %7, align 4
  %8 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 6
  store i32 0, i32* %8, align 4
  %9 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 7
  store i32 0, i32* %9, align 4
  %10 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 0
  store i32* %10, i32** %words, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %11 = icmp slt i32 %i3, 8
  br i1 %11, label %then, label %end

then:                                             ; preds = %loop
  %words4 = load i32*, i32** %words, align 8
  %i5 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %words4, i32 %i5
  %rest6 = load i256, i256* %rest, align 8
  %12 = trunc i256 %rest6 to i32
  store i32 %12, i32* %access, align 4
  %rest7 = load i256, i256* %rest, align 8
  %13 = lshr i256 %rest7, 32
  store i256 %13, i256* %rest, align 8
  %i8 = load i32, i32* %i, align 4
  %14 = add i32 %i8, 1
  store i32 %14, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %words9 = load i32*, i32** %words, align 8
  %15 = call %String @pieces(i32* %words9, i1 false)
  ret %String %15
}

define %String @"operator$.4"(i256* %0) {
entry:
  %value = alloca i256*, align 8
  %rest = alloca i256, align 8
  %words = alloca i32*, align 8
  %1 = alloca [8 x i32], align 4
  %i = alloca i32, align 4
  store i256* %0, i256** %value, align 8
  %value1 = load i256*, i256** %value, align 8
  %value2 = load i256, i256* %value1, align 8
  store i256 %value2, i256* %rest, align 8
  %rest3 = load i256, i256* %rest, align 8
  %2 = icmp slt i256 %rest3, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %rest4 = load i256, i256* %rest, align 8
  %3 = sub i256 0, %rest4
  store i256 %3, i256* %rest, align 8
  br label %end

end:                                              ; preds = %then, %entry
  %4 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 0
  store i32 0, i32* %4, align 4
  %5 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 1
  store i32 0, i32* %5, align 4
  %6 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 2
  store i32 0, i32* %6, align 4
  %7 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 3
  store i32 0, i32* %7, align 4
  %8 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 4
  store i32 0, i32* %8, align 4
  %9 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 5
  store i32 0, i32* %9, align 4
  %10 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 6
  store i32 0, i32* %10, align 4
  %11 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 7
  store i32 0, i32* %11, align 4
  %12 = getelementptr inbounds [8 x i32], [8 x i32]* %1, i32 0, i32 0
  store i32* %12, i32** %words, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then7, %end
  %i6 = load i32, i32* %i, align 4
  %13 = icmp slt i32 %i6, 8
  br i1 %13, label %then7, label %end5

then7:                                            ; preds = %loop
  %words8 = load i32*, i32** %words, align 8
  %i9 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %words8, i32 %i9
  %rest10 = load i256, i256* %rest, align 8
  %14 = trunc i256 %rest10 to i32
  store i32 %14, i32* %access, align 4
  %rest11 = load i256, i256* %rest, align 8
  %15 = ashr i256 %rest11, 32
  store i256 %15, i256* %rest, align 8
  %i12 = load i32, i32* %i, align 4
  %16 = add i32 %i12, 1
  store i32 %16, i32* %i, align 4
  br label %loop

end5:                                             ; preds = %loop
  %words13 = load i32*, i32** %words, align 8
  %value14 = load i256*, i256** %value, align 8
  %value15 = load i256, i256* %value14, align 8
  %17 = icmp slt i256 %value15, 0
  %18 = call %String @pieces(i32* %words13, i1 %17)
  ret %String %18
}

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
  %0 = call i32 @describe(i32 1)
  %1 = call i32 @describe(i32 2)
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
  %more = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i8 %1, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 2
  %attr8 = load i32, i32* %attr7, align 4
  %3 = mul i32 %attr8, 2
  store i32 %3, i32* %more, align 4
  %more10 = load i32, i32* %more, align 4
  %4 = icmp eq i32 %more10, 0
  br i1 %4, label %then11, label %end9

then11:                                           ; preds = %then
  store i32 2, i32* %more, align 4
  br label %end9

end9:                                             ; preds = %then11, %then
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %more13 = load i32, i32* %more, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self12, i32 %more13)
  br label %end

end:                                              ; preds = %end9, %entry
  %self14 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %access = getelementptr inbounds i8, i8* %attr16, i32 %attr19
  %value20 = load i8, i8* %value, align 1
  store i8 %value20, i8* %access, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %5 = add i32 %attr23, 1
  store i32 %5, i32* %attr22, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %room = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %room, align 4
  %room1 = load i32, i32* %room, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %room1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %room4 = load i32, i32* %room, align 4
  %3 = sext i32 %room4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64))
  store i8* %4, i8** %grown, align 8
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = icmp sgt i32 %attr8, 0
  br i1 %5, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %6 = sext i32 %attr12 to i64
  %7 = mul i64 %6, ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64)
  store i64 %7, i64* %used, align 8
  %grown13 = load i8*, i8** %grown, align 8
  %self14 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %used17 = load i64, i64* %used, align 8
  %8 = call i8* @memcpy(i8* %grown13, i8* %attr16, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  call void @free(i8* %attr20)
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %grown23 = load i8*, i8** %grown, align 8
  store i8* %grown23, i8** %attr22, align 8
  %self24 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self24, i32 0, i32 2
  %room26 = load i32, i32* %room, align 4
  store i32 %room26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.pop"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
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
  call void @"Array<char>.pop"(%"Array<char>"* %self3)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8 @"Array<char>.front"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  %access3 = load i8, i8* %access, align 1
  ret i8 %access3
}

define i8 @"Array<char>.back"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = sub i32 %attr5, 1
  %access = getelementptr inbounds i8, i8* %attr2, i32 %1
  %access6 = load i8, i8* %access, align 1
  ret i8 %access6
}

define i32 @"Array<char>.size"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define void @"operator=.5"(%"Array<char>"* %0, %"Array<char>"* %1) {
entry:
  %left = alloca %"Array<char>"*, align 8
  %right = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %left, align 8
  store %"Array<char>"* %1, %"Array<char>"** %right, align 8
  %left1 = load %"Array<char>"*, %"Array<char>"** %left, align 8
  %right2 = load %"Array<char>"*, %"Array<char>"** %right, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %left1, i32 %attr3)
  br label %loop

loop:                                             ; preds = %then, %entry
  %left4 = load %"Array<char>"*, %"Array<char>"** %left, align 8
  %attr5 = getelementptr inbounds %"Array<char>", %"Array<char>"* %left4, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %right7 = load %"Array<char>"*, %"Array<char>"** %right, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %right7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %2 = icmp slt i32 %attr6, %attr9
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %left10 = load %"Array<char>"*, %"Array<char>"** %left, align 8
  %right11 = load %"Array<char>"*, %"Array<char>"** %right, align 8
  %attr12 = getelementptr inbounds %"Array<char>", %"Array<char>"* %right11, i32 0, i32 0
  %attr13 = load i8*, i8** %attr12, align 8
  %left14 = load %"Array<char>"*, %"Array<char>"** %left, align 8
  %attr15 = getelementptr inbounds %"Array<char>", %"Array<char>"* %left14, i32 0, i32 1
  %attr16 = load i32, i32* %attr15, align 4
  %access = getelementptr inbounds i8, i8* %attr13, i32 %attr16
  %access17 = load i8, i8* %access, align 1
  call void @"Array<char>.push"(%"Array<char>"* %left10, i8 %access17)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i8* @"operator[]"(%"Array<char>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr2, i32 %index3
  ret i8* %access
}

define i1 @operator.in(%"Array<char>"* %0, i32* %1, i8* %2) {
entry:
  %list = alloca %"Array<char>"*, align 8
  %i = alloca i32*, align 8
  %item = alloca i8*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %list, align 8
  store i32* %1, i32** %i, align 8
  store i8* %2, i8** %item, align 8
  %i1 = load i32*, i32** %i, align 8
  %i2 = load i32, i32* %i1, align 4
  %list3 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %list3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %i2, %attr4
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %item5 = load i8*, i8** %item, align 8
  %list6 = load %"Array<char>"*, %"Array<char>"** %list, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %list6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %i9 = load i32*, i32** %i, align 8
  %i10 = load i32, i32* %i9, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %i10
  %access11 = load i8, i8* %access, align 1
  store i8 %access11, i8* %item5, align 1
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32*, i32** %i, align 8
  %i14 = load i32, i32* %i13, align 4
  %4 = add i32 %i14, 1
  store i32 %4, i32* %i12, align 4
  ret i1 true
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
```

## 099 — loop: for without a loop variable

```llvm
```

## 100 — loop: for over a non-iterable

```llvm
```

