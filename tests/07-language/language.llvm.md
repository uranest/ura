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

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [6 x i8] c"body\0A\00"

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
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0))
  call void @operator.clean(%Tag* %b)
  call void @operator.clean(%Tag* %a)
  ret i32 0
}
```

## 052 — clean: return unwinds every scope and keeps the returned local

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [10 x i8] c"early %d\0A\00"
@str.2 = private global [6 x i8] c"g %d\0A\00"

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
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), i32 %r1)
  %2 = call %Tag @giveback()
  store %Tag %2, %Tag* %g, align 4
  %attr = getelementptr inbounds %Tag, %Tag* %g, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i32 %attr2)
  call void @operator.clean(%Tag* %g)
  ret i32 0
}
```

## 053 — clean: continue and break clean the loop body locals

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [9 x i8] c"loop %d\0A\00"
@str.2 = private global [5 x i8] c"end\0A\00"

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
  %6 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 %i10)
  call void @operator.clean(%Tag* %h)
  br label %loop

end:                                              ; preds = %then9, %loop
  %7 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0))
  ret i32 0
}
```

## 054 — clean: a call result that is not stored is cleaned at once

```llvm
%Tag = type { i32 }

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [7 x i8] c"after\0A\00"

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
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0))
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

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [6 x i8] c"case\0A\00"
@str.2 = private global [5 x i8] c"end\0A\00"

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
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0))
  call void @operator.clean(%Tag* %a)
  br label %end

else:                                             ; preds = %entry
  %3 = call %Tag @create(i32 3)
  store %Tag %3, %Tag* %b, align 4
  call void @operator.clean(%Tag* %b)
  br label %end

end:                                              ; preds = %else, %then
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.2, i32 0, i32 0))
  ret i32 0
}
```

## 059 — clean: locals of a for body, and the iterated temporary after the loop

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
  %5 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0))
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

@str = private global [9 x i8] c"drop %d\0A\00"
@str.1 = private global [6 x i8] c"b %d\0A\00"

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
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i32 %attr1)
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
@str.2 = private global [4 x i8] c"ura\00"
@str.3 = private global [6 x i8] c"again\00"
@str.4 = private global [4 x i8] c"%s\0A\00"
@str.5 = private global [4 x i8] c"%s\0A\00"
@str.6 = private global [11 x i8] c"%s and %s\0A\00"
@str.7 = private global [4 x i8] c"%s\0A\00"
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

define %String @"operator$.1"(%Point* %0) {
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
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator="(%String* %copy2, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0))
  %copy3 = load %String, %String* %copy2, align 8
  call void @operator.clean(%String* %name)
  store %String %copy3, %String* %name, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %0 = call i8* @"operator$"(%String* %name)
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0), i8* %0)
  %2 = call %String @"operator$.1"(%Point* %p)
  store %String zeroinitializer, %String* %"operator$.value", align 8
  store %String %2, %String* %"operator$.value", align 8
  %3 = call i8* @"operator$"(%String* %"operator$.value")
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i8* %3)
  call void @operator.clean(%String* %"operator$.value")
  %5 = call i8* @"operator$"(%String* %name)
  %6 = call %String @"operator$.1"(%Point* %p)
  store %String zeroinitializer, %String* %"operator$.value4", align 8
  store %String %6, %String* %"operator$.value4", align 8
  %7 = call i8* @"operator$"(%String* %"operator$.value4")
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.6, i32 0, i32 0), i8* %5, i8* %7)
  call void @operator.clean(%String* %"operator$.value4")
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @0, i32 0, i32 0), i32 5)
  %14 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.7, i32 0, i32 0), i8* %12)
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
  %2 = load i32, i32* %1, align 4
  store i32 5, i32* %1, align 4
  %3 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %4 = load i32, i32* %3, align 4
  %5 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  %6 = load i32, i32* %5, align 4
  %7 = load i32, i32* %5, align 4
  %8 = add i32 %7, 2
  store i32 %8, i32* %3, align 4
  %9 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %10 = load i32, i32* %9, align 4
  %11 = load i32, i32* %9, align 4
  %12 = add i32 %11, 1
  store i32 %12, i32* %9, align 4
  %13 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  %14 = load i32, i32* %13, align 4
  store i32* %13, i32** %first, align 8
  %15 = call i32* @"operator[]"(%Bag* %bag, i32 0)
  %16 = load i32, i32* %15, align 4
  %17 = load i32, i32* %15, align 4
  %18 = call i32* @"operator[]"(%Bag* %bag, i32 1)
  %19 = load i32, i32* %18, align 4
  %20 = load i32, i32* %18, align 4
  %first1 = load i32*, i32** %first, align 8
  %first2 = load i32, i32* %first1, align 4
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %first2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %22 = add i32 %21, 1
  %23 = sext i32 %22 to i64
  %24 = call i8* @malloc(i64 %23)
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %24, i64 %23, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %first2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %26 = call i32 (i8*, ...) @printf(i8* %24)
  call void bitcast (void (i32*)* @free to void (i8*)*)(i8* %24)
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
  %4 = load i32, i32* %2, align 4
  %5 = add i32 %4, 100
  store i32 %5, i32* %2, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x, align 4
  br label %loop4

loop4:                                            ; preds = %then6, %end
  %6 = call i1 @operator.in(%"Array<i32>"* %list, i32* %x.index, i32* %x)
  br i1 %6, label %then6, label %end5

then6:                                            ; preds = %loop4
  %x7 = load i32, i32* %x, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %12 = call i32 (i8*, ...) @printf(i8* %10)
  call void @free(i8* %10)
  br label %loop4

end5:                                             ; preds = %loop4
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list, i32 0, i32 1
  %attr8 = load i32, i32* %attr, align 4
  %attr9 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %attr8, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i32 %attr8, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %18 = call i32 (i8*, ...) @printf(i8* %16)
  call void @free(i8* %16)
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
%Text = type { i8, i8, i8*, i32 }
%Title = type { i8, i8, i8*, i32, i32 }

@str = private global [6 x i8] c"title\00"
@str.1 = private global [9 x i8] c"greeting\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [6 x i8] c"title\00"
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%d%s\00", align 1
@str.12 = private global [1 x i8] zeroinitializer
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c" \00"
@str.15 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [15 x i8] c"%s%c%s%c%s%c%s\00", align 1

declare i32 @printf(i8*, ...)

define i8* @Text.name(%Text* %0) {
entry:
  %self = alloca %Text*, align 8
  store %Text* %0, %Text** %self, align 8
  %self1 = load %Text*, %Text** %self, align 8
  %attr = getelementptr inbounds %Text, %Text* %self1, i32 0, i32 2
  %attr2 = load i8*, i8** %attr, align 8
  ret i8* %attr2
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
  ret i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0)
}

define i32 @main() {
entry:
  %text = alloca %Text, align 8
  %title = alloca %Title, align 8
  store %Text zeroinitializer, %Text* %text, align 8
  %attr = getelementptr inbounds %Text, %Text* %text, i32 0, i32 2
  store i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i8** %attr, align 8
  %0 = call i8* @Text.name(%Text* %text)
  %attr1 = getelementptr inbounds %Text, %Text* %text, i32 0, i32 3
  %attr2 = load i32, i32* %attr1, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %6 = call i32 (i8*, ...) @printf(i8* %4)
  call void @free(i8* %4)
  call void @Text.set(%Text* %text, i8 104, i8 105)
  %attr3 = getelementptr inbounds %Text, %Text* %text, i32 0, i32 3
  %attr4 = load i32, i32* %attr3, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %attr4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %12 = call i32 (i8*, ...) @printf(i8* %10)
  call void @free(i8* %10)
  store %Title zeroinitializer, %Title* %title, align 8
  %attr5 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 2
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.7, i32 0, i32 0), i8** %attr5, align 8
  call void @Title.set(%Title* %title, i8 104, i8 105)
  %13 = call i8* @Title.kind(%Title* %title)
  %attr6 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 3
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Title, %Title* %title, i32 0, i32 3
  %attr9 = load i32, i32* %attr8, align 4
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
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
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %28 = call i32 (i8*, ...) @printf(i8* %26)
  call void @free(i8* %26)
  ret i32 0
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
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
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
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 099 — loop: for without a loop variable

```llvm
```

## 100 — loop: for over a non-iterable

```llvm
```

## 101 — spec: build each case, pass and return one, sizeof is tag + room

```llvm
%Shape = type { i32, [2 x i32] }
%Shape.circle = type { float }
%Shape.rect = type { float, float }
%Shape.empty = type {}

define %Shape @keep(%Shape %0) {
entry:
  %s = alloca %Shape, align 8
  store %Shape %0, %Shape* %s, align 4
  %s1 = load %Shape, %Shape* %s, align 4
  ret %Shape %s1
}

define i32 @main() {
entry:
  %a = alloca %Shape, align 8
  %attr = alloca %Shape, align 8
  %b = alloca %Shape, align 8
  %attr5 = alloca %Shape, align 8
  %c = alloca %Shape, align 8
  %attr11 = alloca %Shape, align 8
  store %Shape zeroinitializer, %Shape* %attr, align 4
  %attr1 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 1
  %0 = bitcast [2 x i32]* %attr2 to %Shape.circle*
  %attr3 = getelementptr inbounds %Shape.circle, %Shape.circle* %0, i32 0, i32 0
  store float 2.000000e+00, float* %attr3, align 4
  %attr4 = load %Shape, %Shape* %attr, align 4
  store %Shape %attr4, %Shape* %a, align 4
  store %Shape zeroinitializer, %Shape* %attr5, align 4
  %attr6 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 0
  store i32 1, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 1
  %1 = bitcast [2 x i32]* %attr7 to %Shape.rect*
  %attr8 = getelementptr inbounds %Shape.rect, %Shape.rect* %1, i32 0, i32 0
  store float 3.000000e+00, float* %attr8, align 4
  %attr9 = getelementptr inbounds %Shape.rect, %Shape.rect* %1, i32 0, i32 1
  store float 4.000000e+00, float* %attr9, align 4
  %attr10 = load %Shape, %Shape* %attr5, align 4
  %2 = call %Shape @keep(%Shape %attr10)
  store %Shape %2, %Shape* %b, align 4
  store %Shape zeroinitializer, %Shape* %attr11, align 4
  %attr12 = getelementptr inbounds %Shape, %Shape* %attr11, i32 0, i32 0
  store i32 2, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Shape, %Shape* %attr11, i32 0, i32 1
  %3 = bitcast [2 x i32]* %attr13 to %Shape.empty*
  %attr14 = load %Shape, %Shape* %attr11, align 4
  store %Shape %attr14, %Shape* %c, align 4
  ret i32 ptrtoint (%Shape* getelementptr (%Shape, %Shape* null, i32 1) to i32)
}
```

## 102 — spec: a spec inside a spec, room sized and aligned by the biggest case

```llvm
%Outer = type { i32, [3 x i64] }
%Inner = type { i32, [1 x i64] }
%Outer.wrap = type { %Inner, i8 }
%Inner.num = type { i64 }

define i32 @main() {
entry:
  %o = alloca %Outer, align 8
  %attr = alloca %Outer, align 8
  %attr3 = alloca %Inner, align 8
  store %Outer zeroinitializer, %Outer* %attr, align 8
  %attr1 = getelementptr inbounds %Outer, %Outer* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Outer, %Outer* %attr, i32 0, i32 1
  %0 = bitcast [3 x i64]* %attr2 to %Outer.wrap*
  store %Inner zeroinitializer, %Inner* %attr3, align 8
  %attr4 = getelementptr inbounds %Inner, %Inner* %attr3, i32 0, i32 0
  store i32 0, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Inner, %Inner* %attr3, i32 0, i32 1
  %1 = bitcast [1 x i64]* %attr5 to %Inner.num*
  %attr6 = getelementptr inbounds %Inner.num, %Inner.num* %1, i32 0, i32 0
  store i64 5, i64* %attr6, align 8
  %attr7 = load %Inner, %Inner* %attr3, align 8
  %attr8 = getelementptr inbounds %Outer.wrap, %Outer.wrap* %0, i32 0, i32 0
  store %Inner %attr7, %Inner* %attr8, align 8
  %attr9 = getelementptr inbounds %Outer.wrap, %Outer.wrap* %0, i32 0, i32 1
  store i8 3, i8* %attr9, align 1
  %attr10 = load %Outer, %Outer* %attr, align 8
  store %Outer %attr10, %Outer* %o, align 8
  ret i32 ptrtoint (%Outer* getelementptr (%Outer, %Outer* null, i32 1) to i32)
}
```

## 103 — spec: a case with data built without its values

```llvm
```

## 104 — spec: a case that does not exist

```llvm
```

## 105 — spec: a case built with too few values

```llvm
```

## 106 — spec: match names the data of each case, area of three shapes

```llvm
%Shape = type { i32, [2 x i32] }
%Shape.circle = type { float }
%Shape.rect = type { float, float }
%Shape.empty = type {}

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%f%s%f%s%f%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define float @area(%Shape %0) {
entry:
  %s = alloca %Shape, align 8
  %r = alloca float*, align 8
  %w = alloca float*, align 8
  %h = alloca float*, align 8
  store %Shape %0, %Shape* %s, align 4
  %attr = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr2 to %Shape.circle*
  store float* null, float** %r, align 8
  %attr3 = getelementptr inbounds %Shape.circle, %Shape.circle* %2, i32 0, i32 0
  store float* %attr3, float** %r, align 8
  %r4 = load float*, float** %r, align 8
  %r5 = load float, float* %r4, align 4
  %3 = fmul float 0x40091EB860000000, %r5
  %r6 = load float*, float** %r, align 8
  %r7 = load float, float* %r6, align 4
  %4 = fmul float %3, %r7
  ret float %4

elif:                                             ; preds = %entry
  %5 = icmp eq i32 %attr1, 1
  br i1 %5, label %then8, label %elif9

then8:                                            ; preds = %elif
  %attr10 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 1
  %6 = bitcast [2 x i32]* %attr10 to %Shape.rect*
  store float* null, float** %w, align 8
  %attr11 = getelementptr inbounds %Shape.rect, %Shape.rect* %6, i32 0, i32 0
  store float* %attr11, float** %w, align 8
  store float* null, float** %h, align 8
  %attr12 = getelementptr inbounds %Shape.rect, %Shape.rect* %6, i32 0, i32 1
  store float* %attr12, float** %h, align 8
  %w13 = load float*, float** %w, align 8
  %w14 = load float, float* %w13, align 4
  %h15 = load float*, float** %h, align 8
  %h16 = load float, float* %h15, align 4
  %7 = fmul float %w14, %h16
  ret float %7

elif9:                                            ; preds = %elif
  %8 = icmp eq i32 %attr1, 2
  br i1 %8, label %then17, label %end

then17:                                           ; preds = %elif9
  ret float 0.000000e+00

end:                                              ; preds = %elif9
  ret float 0.000000e+00
}

define i32 @main() {
entry:
  %a = alloca %Shape, align 8
  %attr = alloca %Shape, align 8
  %b = alloca %Shape, align 8
  %attr5 = alloca %Shape, align 8
  %c = alloca %Shape, align 8
  %attr11 = alloca %Shape, align 8
  store %Shape zeroinitializer, %Shape* %attr, align 4
  %attr1 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 1
  %0 = bitcast [2 x i32]* %attr2 to %Shape.circle*
  %attr3 = getelementptr inbounds %Shape.circle, %Shape.circle* %0, i32 0, i32 0
  store float 2.000000e+00, float* %attr3, align 4
  %attr4 = load %Shape, %Shape* %attr, align 4
  store %Shape %attr4, %Shape* %a, align 4
  store %Shape zeroinitializer, %Shape* %attr5, align 4
  %attr6 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 0
  store i32 1, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 1
  %1 = bitcast [2 x i32]* %attr7 to %Shape.rect*
  %attr8 = getelementptr inbounds %Shape.rect, %Shape.rect* %1, i32 0, i32 0
  store float 3.000000e+00, float* %attr8, align 4
  %attr9 = getelementptr inbounds %Shape.rect, %Shape.rect* %1, i32 0, i32 1
  store float 4.000000e+00, float* %attr9, align 4
  %attr10 = load %Shape, %Shape* %attr5, align 4
  store %Shape %attr10, %Shape* %b, align 4
  store %Shape zeroinitializer, %Shape* %attr11, align 4
  %attr12 = getelementptr inbounds %Shape, %Shape* %attr11, i32 0, i32 0
  store i32 2, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Shape, %Shape* %attr11, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr13 to %Shape.empty*
  %attr14 = load %Shape, %Shape* %attr11, align 4
  store %Shape %attr14, %Shape* %c, align 4
  %a15 = load %Shape, %Shape* %a, align 4
  %3 = call float @area(%Shape %a15)
  %4 = fpext float %3 to double
  %b16 = load %Shape, %Shape* %b, align 4
  %5 = call float @area(%Shape %b16)
  %6 = fpext float %5 to double
  %c17 = load %Shape, %Shape* %c, align 4
  %7 = call float @area(%Shape %c17)
  %8 = fpext float %7 to double
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), double %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), double %4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), double %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), double %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 107 — spec: a name writes into the value, match on a call, default, cases with no names

```llvm
%Shape = type { i32, [2 x i32] }
%Shape.empty = type {}
%Shape.rect = type { float, float }
%Shape.circle = type { float }

@str = private global [14 x i8] c"not a circle\0A\00"
@str.1 = private global [10 x i8] c"grown %f\0A\00"
@str.2 = private global [7 x i8] c"other\0A\00"
@str.3 = private global [12 x i8] c"rect %f %f\0A\00"
@str.4 = private global [4 x i8] c"no\0A\00"

declare i32 @printf(i8*, ...)

define %Shape @make(i32 %0) {
entry:
  %n = alloca i32, align 4
  %attr = alloca %Shape, align 8
  %attr5 = alloca %Shape, align 8
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp eq i32 %n1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %Shape zeroinitializer, %Shape* %attr, align 4
  %attr2 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 0
  store i32 2, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr3 to %Shape.empty*
  %attr4 = load %Shape, %Shape* %attr, align 4
  ret %Shape %attr4

end:                                              ; preds = %entry
  store %Shape zeroinitializer, %Shape* %attr5, align 4
  %attr6 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 0
  store i32 1, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Shape, %Shape* %attr5, i32 0, i32 1
  %3 = bitcast [2 x i32]* %attr7 to %Shape.rect*
  %n8 = load i32, i32* %n, align 4
  %4 = sitofp i32 %n8 to float
  %attr9 = getelementptr inbounds %Shape.rect, %Shape.rect* %3, i32 0, i32 0
  store float %4, float* %attr9, align 4
  %attr10 = getelementptr inbounds %Shape.rect, %Shape.rect* %3, i32 0, i32 1
  store float 2.000000e+00, float* %attr10, align 4
  %attr11 = load %Shape, %Shape* %attr5, align 4
  ret %Shape %attr11
}

define void @grow(%Shape* %0) {
entry:
  %s = alloca %Shape*, align 8
  %r = alloca float*, align 8
  store %Shape* %0, %Shape** %s, align 8
  %s1 = load %Shape*, %Shape** %s, align 8
  %attr = getelementptr inbounds %Shape, %Shape* %s1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %else

then:                                             ; preds = %entry
  %attr3 = getelementptr inbounds %Shape, %Shape* %s1, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr3 to %Shape.circle*
  store float* null, float** %r, align 8
  %attr4 = getelementptr inbounds %Shape.circle, %Shape.circle* %2, i32 0, i32 0
  store float* %attr4, float** %r, align 8
  %r5 = load float*, float** %r, align 8
  %r6 = load float*, float** %r, align 8
  %r7 = load float, float* %r6, align 4
  %3 = fmul float %r7, 2.000000e+00
  store float %3, float* %r5, align 4
  br label %end

else:                                             ; preds = %entry
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Shape, align 8
  %attr = alloca %Shape, align 8
  %r = alloca float*, align 8
  %make.value = alloca %Shape, align 8
  %w = alloca float*, align 8
  %h = alloca float*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  %make.value29 = alloca %Shape, align 8
  store %Shape zeroinitializer, %Shape* %attr, align 4
  %attr1 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 1
  %0 = bitcast [2 x i32]* %attr2 to %Shape.circle*
  %attr3 = getelementptr inbounds %Shape.circle, %Shape.circle* %0, i32 0, i32 0
  store float 1.500000e+00, float* %attr3, align 4
  %attr4 = load %Shape, %Shape* %attr, align 4
  store %Shape %attr4, %Shape* %a, align 4
  call void @grow(%Shape* %a)
  %attr5 = getelementptr inbounds %Shape, %Shape* %a, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %1 = icmp eq i32 %attr6, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr7 = getelementptr inbounds %Shape, %Shape* %a, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr7 to %Shape.circle*
  store float* null, float** %r, align 8
  %attr8 = getelementptr inbounds %Shape.circle, %Shape.circle* %2, i32 0, i32 0
  store float* %attr8, float** %r, align 8
  %r9 = load float*, float** %r, align 8
  %r10 = load float, float* %r9, align 4
  %3 = fpext float %r10 to double
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), double %3)
  br label %end

elif:                                             ; preds = %entry
  %5 = icmp eq i32 %attr6, 1
  %6 = icmp eq i32 %attr6, 2
  %7 = or i1 %5, %6
  br i1 %7, label %then11, label %end

then11:                                           ; preds = %elif
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then11, %elif, %then
  %9 = call %Shape @make(i32 3)
  store %Shape zeroinitializer, %Shape* %make.value, align 4
  store %Shape %9, %Shape* %make.value, align 4
  %attr12 = getelementptr inbounds %Shape, %Shape* %make.value, i32 0, i32 0
  %attr13 = load i32, i32* %attr12, align 4
  %10 = icmp eq i32 %attr13, 1
  br i1 %10, label %then15, label %elif16

then15:                                           ; preds = %end
  %attr17 = getelementptr inbounds %Shape, %Shape* %make.value, i32 0, i32 1
  %11 = bitcast [2 x i32]* %attr17 to %Shape.rect*
  store float* null, float** %w, align 8
  %attr18 = getelementptr inbounds %Shape.rect, %Shape.rect* %11, i32 0, i32 0
  store float* %attr18, float** %w, align 8
  store float* null, float** %h, align 8
  %attr19 = getelementptr inbounds %Shape.rect, %Shape.rect* %11, i32 0, i32 1
  store float* %attr19, float** %h, align 8
  %w20 = load float*, float** %w, align 8
  %w21 = load float, float* %w20, align 4
  %12 = fpext float %w21 to double
  %h22 = load float*, float** %h, align 8
  %h23 = load float, float* %h22, align 4
  %13 = fpext float %h23 to double
  %14 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.3, i32 0, i32 0), double %12, double %13)
  br label %end14

elif16:                                           ; preds = %end
  %15 = icmp eq i32 %attr13, 0
  %16 = icmp eq i32 %attr13, 2
  %17 = or i1 %15, %16
  br i1 %17, label %then24, label %end14

then24:                                           ; preds = %elif16
  %18 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0))
  br label %end14

end14:                                            ; preds = %then24, %elif16, %then15
  store i32 0, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end32, %end14
  %i26 = load i32, i32* %i, align 4
  %19 = icmp slt i32 %i26, 4
  br i1 %19, label %then27, label %end25

then27:                                           ; preds = %loop
  %i28 = load i32, i32* %i, align 4
  %20 = call %Shape @make(i32 %i28)
  store %Shape zeroinitializer, %Shape* %make.value29, align 4
  store %Shape %20, %Shape* %make.value29, align 4
  %attr30 = getelementptr inbounds %Shape, %Shape* %make.value29, i32 0, i32 0
  %attr31 = load i32, i32* %attr30, align 4
  %21 = icmp eq i32 %attr31, 2
  br i1 %21, label %then33, label %else

then33:                                           ; preds = %then27
  %count34 = load i32, i32* %count, align 4
  %22 = add i32 %count34, 10
  store i32 %22, i32* %count, align 4
  br label %end32

else:                                             ; preds = %then27
  %count35 = load i32, i32* %count, align 4
  %23 = add i32 %count35, 1
  store i32 %23, i32* %count, align 4
  br label %end32

end32:                                            ; preds = %else, %then33
  %i36 = load i32, i32* %i, align 4
  %24 = add i32 %i36, 1
  store i32 %24, i32* %i, align 4
  br label %loop

end25:                                            ; preds = %loop
  %count37 = load i32, i32* %count, align 4
  ret i32 %count37
}
```

## 108 — spec: a match may leave cases out, they do nothing

```llvm
%Shape = type { i32, [2 x i32] }
%Shape.empty = type {}
%Shape.circle = type { float }
%Shape.rect = type { float, float }

define i32 @main() {
entry:
  %s = alloca %Shape, align 8
  %attr = alloca %Shape, align 8
  %r = alloca float*, align 8
  %w = alloca float*, align 8
  %h = alloca float*, align 8
  store %Shape zeroinitializer, %Shape* %attr, align 4
  %attr1 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Shape, %Shape* %attr, i32 0, i32 1
  %0 = bitcast [2 x i32]* %attr2 to %Shape.empty*
  %attr3 = load %Shape, %Shape* %attr, align 4
  store %Shape %attr3, %Shape* %s, align 4
  %attr4 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %1 = icmp eq i32 %attr5, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr6 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 1
  %2 = bitcast [2 x i32]* %attr6 to %Shape.circle*
  store float* null, float** %r, align 8
  %attr7 = getelementptr inbounds %Shape.circle, %Shape.circle* %2, i32 0, i32 0
  store float* %attr7, float** %r, align 8
  ret i32 1

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr5, 1
  br i1 %3, label %then8, label %end

then8:                                            ; preds = %elif
  %attr9 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 1
  %4 = bitcast [2 x i32]* %attr9 to %Shape.rect*
  store float* null, float** %w, align 8
  %attr10 = getelementptr inbounds %Shape.rect, %Shape.rect* %4, i32 0, i32 0
  store float* %attr10, float** %w, align 8
  store float* null, float** %h, align 8
  %attr11 = getelementptr inbounds %Shape.rect, %Shape.rect* %4, i32 0, i32 1
  store float* %attr11, float** %h, align 8
  ret i32 2

end:                                              ; preds = %elif
  ret i32 0
}
```

## 109 — spec: a match on a case that does not exist

```llvm
```

## 110 — spec: a match case with too few names

```llvm
```

## 111 — spec: a match case with a value where a name goes

```llvm
```

## 112 — spec: a find that returns some(at) or none instead of a null

```llvm
%MaybeIndex = type { i32, [1 x i32] }
%MaybeIndex.some = type { i32 }
%MaybeIndex.none = type {}

@str = private global [16 x i8] c"found %d at %d\0A\00"
@str.1 = private global [11 x i8] c"not there\0A\00"
@str.2 = private global [13 x i8] c"found at %d\0A\00"
@str.3 = private global [17 x i8] c"99 is not there\0A\00"

declare i32 @printf(i8*, ...)

define %MaybeIndex @find(i32* %0, i32 %1, i32 %2) {
entry:
  %list = alloca i32*, align 8
  %size = alloca i32, align 4
  %wanted = alloca i32, align 4
  %i = alloca i32, align 4
  %attr = alloca %MaybeIndex, align 8
  %attr15 = alloca %MaybeIndex, align 8
  store i32* %0, i32** %list, align 8
  store i32 %1, i32* %size, align 4
  store i32 %2, i32* %wanted, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %size2 = load i32, i32* %size, align 4
  %3 = icmp slt i32 %i1, %size2
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %list4 = load i32*, i32** %list, align 8
  %i5 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %list4, i32 %i5
  %access6 = load i32, i32* %access, align 4
  %wanted7 = load i32, i32* %wanted, align 4
  %4 = icmp eq i32 %access6, %wanted7
  br i1 %4, label %then8, label %end3

then8:                                            ; preds = %then
  store %MaybeIndex zeroinitializer, %MaybeIndex* %attr, align 4
  %attr9 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %attr, i32 0, i32 0
  store i32 0, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %attr, i32 0, i32 1
  %5 = bitcast [1 x i32]* %attr10 to %MaybeIndex.some*
  %i11 = load i32, i32* %i, align 4
  %attr12 = getelementptr inbounds %MaybeIndex.some, %MaybeIndex.some* %5, i32 0, i32 0
  store i32 %i11, i32* %attr12, align 4
  %attr13 = load %MaybeIndex, %MaybeIndex* %attr, align 4
  ret %MaybeIndex %attr13

end3:                                             ; preds = %then
  %i14 = load i32, i32* %i, align 4
  %6 = add i32 %i14, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  store %MaybeIndex zeroinitializer, %MaybeIndex* %attr15, align 4
  %attr16 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %attr15, i32 0, i32 0
  store i32 1, i32* %attr16, align 4
  %attr17 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %attr15, i32 0, i32 1
  %7 = bitcast [1 x i32]* %attr17 to %MaybeIndex.none*
  %attr18 = load %MaybeIndex, %MaybeIndex* %attr15, align 4
  ret %MaybeIndex %attr18
}

define i32 @main() {
entry:
  %list = alloca i32*, align 8
  %0 = alloca [4 x i32], align 4
  %find.value = alloca %MaybeIndex, align 8
  %at = alloca i32*, align 8
  %find.value13 = alloca %MaybeIndex, align 8
  %at20 = alloca i32*, align 8
  %1 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32 10, i32* %1, align 4
  %2 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 1
  store i32 20, i32* %2, align 4
  %3 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 2
  store i32 30, i32* %3, align 4
  %4 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 3
  store i32 40, i32* %4, align 4
  %5 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32* %5, i32** %list, align 8
  %list1 = load i32*, i32** %list, align 8
  %6 = call %MaybeIndex @find(i32* %list1, i32 4, i32 30)
  store %MaybeIndex zeroinitializer, %MaybeIndex* %find.value, align 4
  store %MaybeIndex %6, %MaybeIndex* %find.value, align 4
  %attr = getelementptr inbounds %MaybeIndex, %MaybeIndex* %find.value, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %7 = icmp eq i32 %attr2, 0
  br i1 %7, label %then, label %elif

then:                                             ; preds = %entry
  %attr3 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %find.value, i32 0, i32 1
  %8 = bitcast [1 x i32]* %attr3 to %MaybeIndex.some*
  store i32* null, i32** %at, align 8
  %attr4 = getelementptr inbounds %MaybeIndex.some, %MaybeIndex.some* %8, i32 0, i32 0
  store i32* %attr4, i32** %at, align 8
  %list5 = load i32*, i32** %list, align 8
  %at6 = load i32*, i32** %at, align 8
  %at7 = load i32, i32* %at6, align 4
  %access = getelementptr inbounds i32, i32* %list5, i32 %at7
  %access8 = load i32, i32* %access, align 4
  %at9 = load i32*, i32** %at, align 8
  %at10 = load i32, i32* %at9, align 4
  %9 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str, i32 0, i32 0), i32 %access8, i32 %at10)
  br label %end

elif:                                             ; preds = %entry
  %10 = icmp eq i32 %attr2, 1
  br i1 %10, label %then11, label %end

then11:                                           ; preds = %elif
  %11 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then11, %elif, %then
  %list12 = load i32*, i32** %list, align 8
  %12 = call %MaybeIndex @find(i32* %list12, i32 4, i32 99)
  store %MaybeIndex zeroinitializer, %MaybeIndex* %find.value13, align 4
  store %MaybeIndex %12, %MaybeIndex* %find.value13, align 4
  %attr14 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %find.value13, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %13 = icmp eq i32 %attr15, 0
  br i1 %13, label %then17, label %elif18

then17:                                           ; preds = %end
  %attr19 = getelementptr inbounds %MaybeIndex, %MaybeIndex* %find.value13, i32 0, i32 1
  %14 = bitcast [1 x i32]* %attr19 to %MaybeIndex.some*
  store i32* null, i32** %at20, align 8
  %attr21 = getelementptr inbounds %MaybeIndex.some, %MaybeIndex.some* %14, i32 0, i32 0
  store i32* %attr21, i32** %at20, align 8
  %at22 = load i32*, i32** %at20, align 8
  %at23 = load i32, i32* %at22, align 4
  %15 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.2, i32 0, i32 0), i32 %at23)
  br label %end16

elif18:                                           ; preds = %end
  %16 = icmp eq i32 %attr15, 1
  br i1 %16, label %then24, label %end16

then24:                                           ; preds = %elif18
  %17 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.3, i32 0, i32 0))
  br label %end16

end16:                                            ; preds = %then24, %elif18, %then17
  ret i32 0
}
```

## 113 — spec: a parse that returns ok(value) or error(text), the error passed up by hand

```llvm
%Parsed = type { i32, [1 x i64] }
%Parsed.error = type { i8* }
%Parsed.ok = type { i32 }

@str = private global [3 x i8] c"42\00"
@str.1 = private global [2 x i8] c"8\00"
@str.2 = private global [13 x i8] c"42 + 8 = %d\0A\00"
@str.3 = private global [29 x i8] c"error: '%s' is not a number\0A\00"
@str.4 = private global [2 x i8] c"1\00"
@str.5 = private global [3 x i8] c"4x\00"
@str.6 = private global [29 x i8] c"error: '%s' is not a number\0A\00"
@str.7 = private global [10 x i8] c"total %d\0A\00"

declare i32 @printf(i8*, ...)

define %Parsed @parse(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %value = alloca i32, align 4
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  %attr = alloca %Parsed, align 8
  %attr20 = alloca %Parsed, align 8
  store i8* %0, i8** %text, align 8
  store i32 0, i32* %value, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end8, %entry
  %text1 = load i8*, i8** %text, align 8
  %i2 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text1, i32 %i2
  %access3 = load i8, i8* %access, align 1
  %1 = icmp ne i8 %access3, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %text4 = load i8*, i8** %text, align 8
  %i5 = load i32, i32* %i, align 4
  %access6 = getelementptr inbounds i8, i8* %text4, i32 %i5
  %access7 = load i8, i8* %access6, align 1
  store i8 %access7, i8* %c, align 1
  %c9 = load i8, i8* %c, align 1
  %2 = icmp slt i8 %c9, 48
  %c10 = load i8, i8* %c, align 1
  %3 = icmp sgt i8 %c10, 57
  %4 = or i1 %2, %3
  br i1 %4, label %then11, label %end8

then11:                                           ; preds = %then
  store %Parsed zeroinitializer, %Parsed* %attr, align 8
  %attr12 = getelementptr inbounds %Parsed, %Parsed* %attr, i32 0, i32 0
  store i32 1, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Parsed, %Parsed* %attr, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr13 to %Parsed.error*
  %text14 = load i8*, i8** %text, align 8
  %attr15 = getelementptr inbounds %Parsed.error, %Parsed.error* %5, i32 0, i32 0
  store i8* %text14, i8** %attr15, align 8
  %attr16 = load %Parsed, %Parsed* %attr, align 8
  ret %Parsed %attr16

end8:                                             ; preds = %then
  %value17 = load i32, i32* %value, align 4
  %6 = mul i32 %value17, 10
  %c18 = load i8, i8* %c, align 1
  %7 = sub i8 %c18, 48
  %8 = sext i8 %7 to i32
  %9 = add i32 %6, %8
  store i32 %9, i32* %value, align 4
  %i19 = load i32, i32* %i, align 4
  %10 = add i32 %i19, 1
  store i32 %10, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  store %Parsed zeroinitializer, %Parsed* %attr20, align 8
  %attr21 = getelementptr inbounds %Parsed, %Parsed* %attr20, i32 0, i32 0
  store i32 0, i32* %attr21, align 4
  %attr22 = getelementptr inbounds %Parsed, %Parsed* %attr20, i32 0, i32 1
  %11 = bitcast [1 x i64]* %attr22 to %Parsed.ok*
  %value23 = load i32, i32* %value, align 4
  %attr24 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %11, i32 0, i32 0
  store i32 %value23, i32* %attr24, align 4
  %attr25 = load %Parsed, %Parsed* %attr20, align 8
  ret %Parsed %attr25
}

define %Parsed @add(i8* %0, i8* %1) {
entry:
  %a = alloca i8*, align 8
  %b = alloca i8*, align 8
  %left = alloca i32, align 4
  %parse.value = alloca %Parsed, align 8
  %value = alloca i32*, align 8
  %text = alloca i8**, align 8
  %attr10 = alloca %Parsed, align 8
  %parse.value18 = alloca %Parsed, align 8
  %value25 = alloca i32*, align 8
  %attr27 = alloca %Parsed, align 8
  %text37 = alloca i8**, align 8
  %attr39 = alloca %Parsed, align 8
  store i8* %0, i8** %a, align 8
  store i8* %1, i8** %b, align 8
  store i32 0, i32* %left, align 4
  %a1 = load i8*, i8** %a, align 8
  %2 = call %Parsed @parse(i8* %a1)
  store %Parsed zeroinitializer, %Parsed* %parse.value, align 8
  store %Parsed %2, %Parsed* %parse.value, align 8
  %attr = getelementptr inbounds %Parsed, %Parsed* %parse.value, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %3 = icmp eq i32 %attr2, 0
  br i1 %3, label %then, label %elif

then:                                             ; preds = %entry
  %attr3 = getelementptr inbounds %Parsed, %Parsed* %parse.value, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr3 to %Parsed.ok*
  store i32* null, i32** %value, align 8
  %attr4 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %4, i32 0, i32 0
  store i32* %attr4, i32** %value, align 8
  %value5 = load i32*, i32** %value, align 8
  %value6 = load i32, i32* %value5, align 4
  store i32 %value6, i32* %left, align 4
  br label %end

elif:                                             ; preds = %entry
  %5 = icmp eq i32 %attr2, 1
  br i1 %5, label %then7, label %end

then7:                                            ; preds = %elif
  %attr8 = getelementptr inbounds %Parsed, %Parsed* %parse.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr8 to %Parsed.error*
  store i8** null, i8*** %text, align 8
  %attr9 = getelementptr inbounds %Parsed.error, %Parsed.error* %6, i32 0, i32 0
  store i8** %attr9, i8*** %text, align 8
  store %Parsed zeroinitializer, %Parsed* %attr10, align 8
  %attr11 = getelementptr inbounds %Parsed, %Parsed* %attr10, i32 0, i32 0
  store i32 1, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %Parsed, %Parsed* %attr10, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr12 to %Parsed.error*
  %text13 = load i8**, i8*** %text, align 8
  %text14 = load i8*, i8** %text13, align 8
  %attr15 = getelementptr inbounds %Parsed.error, %Parsed.error* %7, i32 0, i32 0
  store i8* %text14, i8** %attr15, align 8
  %attr16 = load %Parsed, %Parsed* %attr10, align 8
  ret %Parsed %attr16

end:                                              ; preds = %elif, %then
  %b17 = load i8*, i8** %b, align 8
  %8 = call %Parsed @parse(i8* %b17)
  store %Parsed zeroinitializer, %Parsed* %parse.value18, align 8
  store %Parsed %8, %Parsed* %parse.value18, align 8
  %attr19 = getelementptr inbounds %Parsed, %Parsed* %parse.value18, i32 0, i32 0
  %attr20 = load i32, i32* %attr19, align 4
  %9 = icmp eq i32 %attr20, 0
  br i1 %9, label %then22, label %elif23

then22:                                           ; preds = %end
  %attr24 = getelementptr inbounds %Parsed, %Parsed* %parse.value18, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr24 to %Parsed.ok*
  store i32* null, i32** %value25, align 8
  %attr26 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %10, i32 0, i32 0
  store i32* %attr26, i32** %value25, align 8
  store %Parsed zeroinitializer, %Parsed* %attr27, align 8
  %attr28 = getelementptr inbounds %Parsed, %Parsed* %attr27, i32 0, i32 0
  store i32 0, i32* %attr28, align 4
  %attr29 = getelementptr inbounds %Parsed, %Parsed* %attr27, i32 0, i32 1
  %11 = bitcast [1 x i64]* %attr29 to %Parsed.ok*
  %left30 = load i32, i32* %left, align 4
  %value31 = load i32*, i32** %value25, align 8
  %value32 = load i32, i32* %value31, align 4
  %12 = add i32 %left30, %value32
  %attr33 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %11, i32 0, i32 0
  store i32 %12, i32* %attr33, align 4
  %attr34 = load %Parsed, %Parsed* %attr27, align 8
  ret %Parsed %attr34

elif23:                                           ; preds = %end
  %13 = icmp eq i32 %attr20, 1
  br i1 %13, label %then35, label %end21

then35:                                           ; preds = %elif23
  %attr36 = getelementptr inbounds %Parsed, %Parsed* %parse.value18, i32 0, i32 1
  %14 = bitcast [1 x i64]* %attr36 to %Parsed.error*
  store i8** null, i8*** %text37, align 8
  %attr38 = getelementptr inbounds %Parsed.error, %Parsed.error* %14, i32 0, i32 0
  store i8** %attr38, i8*** %text37, align 8
  store %Parsed zeroinitializer, %Parsed* %attr39, align 8
  %attr40 = getelementptr inbounds %Parsed, %Parsed* %attr39, i32 0, i32 0
  store i32 1, i32* %attr40, align 4
  %attr41 = getelementptr inbounds %Parsed, %Parsed* %attr39, i32 0, i32 1
  %15 = bitcast [1 x i64]* %attr41 to %Parsed.error*
  %text42 = load i8**, i8*** %text37, align 8
  %text43 = load i8*, i8** %text42, align 8
  %attr44 = getelementptr inbounds %Parsed.error, %Parsed.error* %15, i32 0, i32 0
  store i8* %text43, i8** %attr44, align 8
  %attr45 = load %Parsed, %Parsed* %attr39, align 8
  ret %Parsed %attr45

end21:                                            ; preds = %elif23
  ret %Parsed zeroinitializer
}

define i32 @main() {
entry:
  %total = alloca i32, align 4
  %add.value = alloca %Parsed, align 8
  %value = alloca i32*, align 8
  %text = alloca i8**, align 8
  %add.value14 = alloca %Parsed, align 8
  %value21 = alloca i32*, align 8
  %text28 = alloca i8**, align 8
  store i32 0, i32* %total, align 4
  %0 = call %Parsed @add(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  store %Parsed zeroinitializer, %Parsed* %add.value, align 8
  store %Parsed %0, %Parsed* %add.value, align 8
  %attr = getelementptr inbounds %Parsed, %Parsed* %add.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Parsed, %Parsed* %add.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Parsed.ok*
  store i32* null, i32** %value, align 8
  %attr3 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %2, i32 0, i32 0
  store i32* %attr3, i32** %value, align 8
  %value4 = load i32*, i32** %value, align 8
  %value5 = load i32, i32* %value4, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.2, i32 0, i32 0), i32 %value5)
  %value6 = load i32*, i32** %value, align 8
  %value7 = load i32, i32* %value6, align 4
  %total8 = load i32, i32* %total, align 4
  %4 = add i32 %total8, %value7
  store i32 %4, i32* %total, align 4
  br label %end

elif:                                             ; preds = %entry
  %5 = icmp eq i32 %attr1, 1
  br i1 %5, label %then9, label %end

then9:                                            ; preds = %elif
  %attr10 = getelementptr inbounds %Parsed, %Parsed* %add.value, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr10 to %Parsed.error*
  store i8** null, i8*** %text, align 8
  %attr11 = getelementptr inbounds %Parsed.error, %Parsed.error* %6, i32 0, i32 0
  store i8** %attr11, i8*** %text, align 8
  %text12 = load i8**, i8*** %text, align 8
  %text13 = load i8*, i8** %text12, align 8
  %7 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([29 x i8], [29 x i8]* @str.3, i32 0, i32 0), i8* %text13)
  br label %end

end:                                              ; preds = %then9, %elif, %then
  %8 = call %Parsed @add(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.5, i32 0, i32 0))
  store %Parsed zeroinitializer, %Parsed* %add.value14, align 8
  store %Parsed %8, %Parsed* %add.value14, align 8
  %attr15 = getelementptr inbounds %Parsed, %Parsed* %add.value14, i32 0, i32 0
  %attr16 = load i32, i32* %attr15, align 4
  %9 = icmp eq i32 %attr16, 0
  br i1 %9, label %then18, label %elif19

then18:                                           ; preds = %end
  %attr20 = getelementptr inbounds %Parsed, %Parsed* %add.value14, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr20 to %Parsed.ok*
  store i32* null, i32** %value21, align 8
  %attr22 = getelementptr inbounds %Parsed.ok, %Parsed.ok* %10, i32 0, i32 0
  store i32* %attr22, i32** %value21, align 8
  %value23 = load i32*, i32** %value21, align 8
  %value24 = load i32, i32* %value23, align 4
  %total25 = load i32, i32* %total, align 4
  %11 = add i32 %total25, %value24
  store i32 %11, i32* %total, align 4
  br label %end17

elif19:                                           ; preds = %end
  %12 = icmp eq i32 %attr16, 1
  br i1 %12, label %then26, label %end17

then26:                                           ; preds = %elif19
  %attr27 = getelementptr inbounds %Parsed, %Parsed* %add.value14, i32 0, i32 1
  %13 = bitcast [1 x i64]* %attr27 to %Parsed.error*
  store i8** null, i8*** %text28, align 8
  %attr29 = getelementptr inbounds %Parsed.error, %Parsed.error* %13, i32 0, i32 0
  store i8** %attr29, i8*** %text28, align 8
  %text30 = load i8**, i8*** %text28, align 8
  %text31 = load i8*, i8** %text30, align 8
  %14 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([29 x i8], [29 x i8]* @str.6, i32 0, i32 0), i8* %text31)
  br label %end17

end17:                                            ; preds = %then26, %elif19, %then18
  %total32 = load i32, i32* %total, align 4
  %15 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.7, i32 0, i32 0), i32 %total32)
  ret i32 0
}
```

## 114 — spec: two cases with names in one branch

```llvm
```

## 115 — spec: an Error with a String message in a case, cleaned when the value goes

```llvm
%String = type { i8*, i32, i32 }
%Age = type { i32, [3 x i64] }
%Error = type { i32, %String }
%Age.error = type { %Error }
%Age.ok = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [6 x i8] c"empty\00"
@str.3 = private global [13 x i8] c"not a number\00"
@str.4 = private global [8 x i8] c"too old\00"
@str.5 = private global [2 x i8] c"'\00"
@str.6 = private global [10 x i8] c"' -> age \00"
@str.7 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.8 = private global [2 x i8] c"'\00"
@str.9 = private global [12 x i8] c"' -> error \00"
@str.10 = private global [3 x i8] c": \00"
@str.11 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1
@str.12 = private global [3 x i8] c"42\00"
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [3 x i8] c"4x\00"
@str.15 = private global [4 x i8] c"200\00"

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

define %Age @parse_age(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %attr = alloca %Age, align 8
  %attr5 = alloca %Error, align 8
  %copy = alloca %String, align 8
  %value = alloca i32, align 4
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  %attr26 = alloca %Age, align 8
  %attr29 = alloca %Error, align 8
  %copy31 = alloca %String, align 8
  %attr43 = alloca %Age, align 8
  %attr46 = alloca %Error, align 8
  %copy48 = alloca %String, align 8
  %attr54 = alloca %Age, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %access = getelementptr inbounds i8, i8* %text1, i32 0
  %access2 = load i8, i8* %access, align 1
  %1 = icmp eq i8 %access2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %Age zeroinitializer, %Age* %attr, align 8
  %attr3 = getelementptr inbounds %Age, %Age* %attr, i32 0, i32 0
  store i32 1, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Age, %Age* %attr, i32 0, i32 1
  %2 = bitcast [3 x i64]* %attr4 to %Age.error*
  store %Error zeroinitializer, %Error* %attr5, align 8
  %attr6 = getelementptr inbounds %Error, %Error* %attr5, i32 0, i32 0
  store i32 1, i32* %attr6, align 4
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  %copy7 = load %String, %String* %copy, align 8
  %attr8 = getelementptr inbounds %Error, %Error* %attr5, i32 0, i32 1
  store %String %copy7, %String* %attr8, align 8
  %attr9 = load %Error, %Error* %attr5, align 8
  %attr10 = getelementptr inbounds %Age.error, %Age.error* %2, i32 0, i32 0
  store %Error %attr9, %Error* %attr10, align 8
  %attr11 = load %Age, %Age* %attr, align 8
  ret %Age %attr11

end:                                              ; preds = %entry
  store i32 0, i32* %value, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end22, %end
  %text13 = load i8*, i8** %text, align 8
  %i14 = load i32, i32* %i, align 4
  %access15 = getelementptr inbounds i8, i8* %text13, i32 %i14
  %access16 = load i8, i8* %access15, align 1
  %3 = icmp ne i8 %access16, 0
  br i1 %3, label %then17, label %end12

then17:                                           ; preds = %loop
  %text18 = load i8*, i8** %text, align 8
  %i19 = load i32, i32* %i, align 4
  %access20 = getelementptr inbounds i8, i8* %text18, i32 %i19
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %c, align 1
  %c23 = load i8, i8* %c, align 1
  %4 = icmp slt i8 %c23, 48
  %c24 = load i8, i8* %c, align 1
  %5 = icmp sgt i8 %c24, 57
  %6 = or i1 %4, %5
  br i1 %6, label %then25, label %end22

then25:                                           ; preds = %then17
  store %Age zeroinitializer, %Age* %attr26, align 8
  %attr27 = getelementptr inbounds %Age, %Age* %attr26, i32 0, i32 0
  store i32 1, i32* %attr27, align 4
  %attr28 = getelementptr inbounds %Age, %Age* %attr26, i32 0, i32 1
  %7 = bitcast [3 x i64]* %attr28 to %Age.error*
  store %Error zeroinitializer, %Error* %attr29, align 8
  %attr30 = getelementptr inbounds %Error, %Error* %attr29, i32 0, i32 0
  store i32 2, i32* %attr30, align 4
  store %String zeroinitializer, %String* %copy31, align 8
  call void @"operator="(%String* %copy31, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.3, i32 0, i32 0))
  %copy32 = load %String, %String* %copy31, align 8
  %attr33 = getelementptr inbounds %Error, %Error* %attr29, i32 0, i32 1
  store %String %copy32, %String* %attr33, align 8
  %attr34 = load %Error, %Error* %attr29, align 8
  %attr35 = getelementptr inbounds %Age.error, %Age.error* %7, i32 0, i32 0
  store %Error %attr34, %Error* %attr35, align 8
  %attr36 = load %Age, %Age* %attr26, align 8
  ret %Age %attr36

end22:                                            ; preds = %then17
  %value37 = load i32, i32* %value, align 4
  %8 = mul i32 %value37, 10
  %c38 = load i8, i8* %c, align 1
  %9 = sub i8 %c38, 48
  %10 = sext i8 %9 to i32
  %11 = add i32 %8, %10
  store i32 %11, i32* %value, align 4
  %i39 = load i32, i32* %i, align 4
  %12 = add i32 %i39, 1
  store i32 %12, i32* %i, align 4
  br label %loop

end12:                                            ; preds = %loop
  %value41 = load i32, i32* %value, align 4
  %13 = icmp sgt i32 %value41, 150
  br i1 %13, label %then42, label %end40

then42:                                           ; preds = %end12
  store %Age zeroinitializer, %Age* %attr43, align 8
  %attr44 = getelementptr inbounds %Age, %Age* %attr43, i32 0, i32 0
  store i32 1, i32* %attr44, align 4
  %attr45 = getelementptr inbounds %Age, %Age* %attr43, i32 0, i32 1
  %14 = bitcast [3 x i64]* %attr45 to %Age.error*
  store %Error zeroinitializer, %Error* %attr46, align 8
  %attr47 = getelementptr inbounds %Error, %Error* %attr46, i32 0, i32 0
  store i32 3, i32* %attr47, align 4
  store %String zeroinitializer, %String* %copy48, align 8
  call void @"operator="(%String* %copy48, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0))
  %copy49 = load %String, %String* %copy48, align 8
  %attr50 = getelementptr inbounds %Error, %Error* %attr46, i32 0, i32 1
  store %String %copy49, %String* %attr50, align 8
  %attr51 = load %Error, %Error* %attr46, align 8
  %attr52 = getelementptr inbounds %Age.error, %Age.error* %14, i32 0, i32 0
  store %Error %attr51, %Error* %attr52, align 8
  %attr53 = load %Age, %Age* %attr43, align 8
  ret %Age %attr53

end40:                                            ; preds = %end12
  store %Age zeroinitializer, %Age* %attr54, align 8
  %attr55 = getelementptr inbounds %Age, %Age* %attr54, i32 0, i32 0
  store i32 0, i32* %attr55, align 4
  %attr56 = getelementptr inbounds %Age, %Age* %attr54, i32 0, i32 1
  %15 = bitcast [3 x i64]* %attr56 to %Age.ok*
  %value57 = load i32, i32* %value, align 4
  %attr58 = getelementptr inbounds %Age.ok, %Age.ok* %15, i32 0, i32 0
  store i32 %value57, i32* %attr58, align 4
  %attr59 = load %Age, %Age* %attr54, align 8
  ret %Age %attr59
}

define void @show(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %parse_age.value = alloca %Age, align 8
  %value = alloca i32*, align 8
  %e = alloca %Error*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call %Age @parse_age(i8* %text1)
  store %Age zeroinitializer, %Age* %parse_age.value, align 8
  store %Age %1, %Age* %parse_age.value, align 8
  %attr = getelementptr inbounds %Age, %Age* %parse_age.value, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %2 = icmp eq i32 %attr2, 0
  br i1 %2, label %then, label %elif

then:                                             ; preds = %entry
  %attr3 = getelementptr inbounds %Age, %Age* %parse_age.value, i32 0, i32 1
  %3 = bitcast [3 x i64]* %attr3 to %Age.ok*
  store i32* null, i32** %value, align 8
  %attr4 = getelementptr inbounds %Age.ok, %Age.ok* %3, i32 0, i32 0
  store i32* %attr4, i32** %value, align 8
  %text5 = load i8*, i8** %text, align 8
  %value6 = load i32*, i32** %value, align 8
  %value7 = load i32, i32* %value6, align 4
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.6, i32 0, i32 0), i32 %value7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.6, i32 0, i32 0), i32 %value7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  br label %end

elif:                                             ; preds = %entry
  %9 = icmp eq i32 %attr2, 1
  br i1 %9, label %then8, label %end

then8:                                            ; preds = %elif
  %attr9 = getelementptr inbounds %Age, %Age* %parse_age.value, i32 0, i32 1
  %10 = bitcast [3 x i64]* %attr9 to %Age.error*
  store %Error* null, %Error** %e, align 8
  %attr10 = getelementptr inbounds %Age.error, %Age.error* %10, i32 0, i32 0
  store %Error* %attr10, %Error** %e, align 8
  %text11 = load i8*, i8** %text, align 8
  %e12 = load %Error*, %Error** %e, align 8
  %attr13 = getelementptr inbounds %Error, %Error* %e12, i32 0, i32 0
  %attr14 = load i32, i32* %attr13, align 4
  %e15 = load %Error*, %Error** %e, align 8
  %attr16 = getelementptr inbounds %Error, %Error* %e15, i32 0, i32 1
  %11 = call i8* @"operator$"(%String* %attr16)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %text11, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.9, i32 0, i32 0), i32 %attr14, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %text11, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.9, i32 0, i32 0), i32 %attr14, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  br label %end

end:                                              ; preds = %then8, %elif, %then
  %attr17 = getelementptr inbounds %Age, %Age* %parse_age.value, i32 0, i32 0
  %attr18 = load i32, i32* %attr17, align 4
  %17 = icmp eq i32 %attr18, 1
  br i1 %17, label %then20, label %end19

then20:                                           ; preds = %end
  %attr21 = getelementptr inbounds %Age, %Age* %parse_age.value, i32 0, i32 1
  %18 = bitcast [3 x i64]* %attr21 to %Age.error*
  %attr22 = getelementptr inbounds %Age.error, %Age.error* %18, i32 0, i32 0
  %attr23 = getelementptr inbounds %Error, %Error* %attr22, i32 0, i32 1
  %19 = bitcast %String* %attr23 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %19)
  br label %end19

end19:                                            ; preds = %then20, %end
  ret void
}

define i32 @main() {
entry:
  call void @show(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.12, i32 0, i32 0))
  call void @show(i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0))
  call void @show(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0))
  call void @show(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.15, i32 0, i32 0))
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

## 116 — spec: reassign cleans the old case, a spec inside a spec, temporaries in a match

```llvm
%String = type { i8*, i32, i32 }
%Age = type { i32, [3 x i64] }
%Error = type { i32, %String }
%Age.error = type { %Error }
%Age.ok = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }
%Twice = type { i32, [8 x i64] }
%Twice.two = type { %Age, %Age }
%Twice.one = type { %Age }

@str = private global [6 x i8] c"first\00"
@str.1 = private global [7 x i8] c"second\00"
@str.2 = private global [6 x i8] c"third\00"
@str.3 = private global [2 x i8] c"x\00"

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

define %Age @bad(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %attr = alloca %Age, align 8
  %attr3 = alloca %Error, align 8
  %copy = alloca %String, align 8
  store i8* %0, i8** %text, align 8
  store %Age zeroinitializer, %Age* %attr, align 8
  %attr1 = getelementptr inbounds %Age, %Age* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Age, %Age* %attr, i32 0, i32 1
  %1 = bitcast [3 x i64]* %attr2 to %Age.error*
  store %Error zeroinitializer, %Error* %attr3, align 8
  %attr4 = getelementptr inbounds %Error, %Error* %attr3, i32 0, i32 0
  store i32 7, i32* %attr4, align 4
  %text5 = load i8*, i8** %text, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %text5)
  %copy6 = load %String, %String* %copy, align 8
  %attr7 = getelementptr inbounds %Error, %Error* %attr3, i32 0, i32 1
  store %String %copy6, %String* %attr7, align 8
  %attr8 = load %Error, %Error* %attr3, align 8
  %attr9 = getelementptr inbounds %Age.error, %Age.error* %1, i32 0, i32 0
  store %Error %attr8, %Error* %attr9, align 8
  %attr10 = load %Age, %Age* %attr, align 8
  ret %Age %attr10
}

define i32 @keep(%Age %0) {
entry:
  %a = alloca %Age, align 8
  %v = alloca i32*, align 8
  %e = alloca %Error*, align 8
  store %Age %0, %Age* %a, align 8
  %attr = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %2 = bitcast [3 x i64]* %attr2 to %Age.ok*
  store i32* null, i32** %v, align 8
  %attr3 = getelementptr inbounds %Age.ok, %Age.ok* %2, i32 0, i32 0
  store i32* %attr3, i32** %v, align 8
  %v4 = load i32*, i32** %v, align 8
  %v5 = load i32, i32* %v4, align 4
  %attr6 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %3 = icmp eq i32 %attr7, 1
  br i1 %3, label %then9, label %end8

elif:                                             ; preds = %entry
  %4 = icmp eq i32 %attr1, 1
  br i1 %4, label %then13, label %end

then9:                                            ; preds = %then
  %attr10 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %5 = bitcast [3 x i64]* %attr10 to %Age.error*
  %attr11 = getelementptr inbounds %Age.error, %Age.error* %5, i32 0, i32 0
  %attr12 = getelementptr inbounds %Error, %Error* %attr11, i32 0, i32 1
  %6 = bitcast %String* %attr12 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
  br label %end8

end8:                                             ; preds = %then9, %then
  ret i32 %v5

then13:                                           ; preds = %elif
  %attr14 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %7 = bitcast [3 x i64]* %attr14 to %Age.error*
  store %Error* null, %Error** %e, align 8
  %attr15 = getelementptr inbounds %Age.error, %Age.error* %7, i32 0, i32 0
  store %Error* %attr15, %Error** %e, align 8
  %e16 = load %Error*, %Error** %e, align 8
  %attr17 = getelementptr inbounds %Error, %Error* %e16, i32 0, i32 0
  %attr18 = load i32, i32* %attr17, align 4
  %attr19 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr20 = load i32, i32* %attr19, align 4
  %8 = icmp eq i32 %attr20, 1
  br i1 %8, label %then22, label %end21

then22:                                           ; preds = %then13
  %attr23 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %9 = bitcast [3 x i64]* %attr23 to %Age.error*
  %attr24 = getelementptr inbounds %Age.error, %Age.error* %9, i32 0, i32 0
  %attr25 = getelementptr inbounds %Error, %Error* %attr24, i32 0, i32 1
  %10 = bitcast %String* %attr25 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %10)
  br label %end21

end21:                                            ; preds = %then22, %then13
  ret i32 %attr18

end:                                              ; preds = %elif
  %attr26 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr27 = load i32, i32* %attr26, align 4
  %11 = icmp eq i32 %attr27, 1
  br i1 %11, label %then29, label %end28

then29:                                           ; preds = %end
  %attr30 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %12 = bitcast [3 x i64]* %attr30 to %Age.error*
  %attr31 = getelementptr inbounds %Age.error, %Age.error* %12, i32 0, i32 0
  %attr32 = getelementptr inbounds %Error, %Error* %attr31, i32 0, i32 1
  %13 = bitcast %String* %attr32 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %13)
  br label %end28

end28:                                            ; preds = %then29, %end
  ret i32 0
}

define i32 @main() {
entry:
  %a = alloca %Age, align 8
  %attr5 = alloca %Age, align 8
  %total = alloca i32, align 4
  %t = alloca %Twice, align 8
  %attr17 = alloca %Twice, align 8
  %attr21 = alloca %Age, align 8
  %x = alloca %Age*, align 8
  %y = alloca %Age*, align 8
  %attr35 = alloca %Age, align 8
  %0 = call %Age @bad(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  store %Age %0, %Age* %a, align 8
  %1 = call %Age @bad(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0))
  %attr = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %2 = icmp eq i32 %attr1, 1
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %3 = bitcast [3 x i64]* %attr2 to %Age.error*
  %attr3 = getelementptr inbounds %Age.error, %Age.error* %3, i32 0, i32 0
  %attr4 = getelementptr inbounds %Error, %Error* %attr3, i32 0, i32 1
  %4 = bitcast %String* %attr4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %4)
  br label %end

end:                                              ; preds = %then, %entry
  store %Age %1, %Age* %a, align 8
  store %Age zeroinitializer, %Age* %attr5, align 8
  %attr6 = getelementptr inbounds %Age, %Age* %attr5, i32 0, i32 0
  store i32 0, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Age, %Age* %attr5, i32 0, i32 1
  %5 = bitcast [3 x i64]* %attr7 to %Age.ok*
  %attr8 = getelementptr inbounds %Age.ok, %Age.ok* %5, i32 0, i32 0
  store i32 3, i32* %attr8, align 4
  %attr9 = load %Age, %Age* %attr5, align 8
  %attr10 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %6 = icmp eq i32 %attr11, 1
  br i1 %6, label %then13, label %end12

then13:                                           ; preds = %end
  %attr14 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %7 = bitcast [3 x i64]* %attr14 to %Age.error*
  %attr15 = getelementptr inbounds %Age.error, %Age.error* %7, i32 0, i32 0
  %attr16 = getelementptr inbounds %Error, %Error* %attr15, i32 0, i32 1
  %8 = bitcast %String* %attr16 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %8)
  br label %end12

end12:                                            ; preds = %then13, %end
  store %Age %attr9, %Age* %a, align 8
  %9 = call %Age @bad(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  %10 = call i32 @keep(%Age %9)
  store i32 %10, i32* %total, align 4
  store %Twice zeroinitializer, %Twice* %attr17, align 8
  %attr18 = getelementptr inbounds %Twice, %Twice* %attr17, i32 0, i32 0
  store i32 1, i32* %attr18, align 4
  %attr19 = getelementptr inbounds %Twice, %Twice* %attr17, i32 0, i32 1
  %11 = bitcast [8 x i64]* %attr19 to %Twice.two*
  %12 = call %Age @bad(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %attr20 = getelementptr inbounds %Twice.two, %Twice.two* %11, i32 0, i32 0
  store %Age %12, %Age* %attr20, align 8
  store %Age zeroinitializer, %Age* %attr21, align 8
  %attr22 = getelementptr inbounds %Age, %Age* %attr21, i32 0, i32 0
  store i32 0, i32* %attr22, align 4
  %attr23 = getelementptr inbounds %Age, %Age* %attr21, i32 0, i32 1
  %13 = bitcast [3 x i64]* %attr23 to %Age.ok*
  %attr24 = getelementptr inbounds %Age.ok, %Age.ok* %13, i32 0, i32 0
  store i32 5, i32* %attr24, align 4
  %attr25 = load %Age, %Age* %attr21, align 8
  %attr26 = getelementptr inbounds %Twice.two, %Twice.two* %11, i32 0, i32 1
  store %Age %attr25, %Age* %attr26, align 8
  %attr27 = load %Twice, %Twice* %attr17, align 8
  store %Twice %attr27, %Twice* %t, align 8
  %attr28 = getelementptr inbounds %Twice, %Twice* %t, i32 0, i32 0
  %attr29 = load i32, i32* %attr28, align 4
  %14 = icmp eq i32 %attr29, 1
  br i1 %14, label %then31, label %else

then31:                                           ; preds = %end12
  %attr32 = getelementptr inbounds %Twice, %Twice* %t, i32 0, i32 1
  %15 = bitcast [8 x i64]* %attr32 to %Twice.two*
  store %Age* null, %Age** %x, align 8
  %attr33 = getelementptr inbounds %Twice.two, %Twice.two* %15, i32 0, i32 0
  store %Age* %attr33, %Age** %x, align 8
  store %Age* null, %Age** %y, align 8
  %attr34 = getelementptr inbounds %Twice.two, %Twice.two* %15, i32 0, i32 1
  store %Age* %attr34, %Age** %y, align 8
  store %Age zeroinitializer, %Age* %attr35, align 8
  %attr36 = getelementptr inbounds %Age, %Age* %attr35, i32 0, i32 0
  store i32 0, i32* %attr36, align 4
  %attr37 = getelementptr inbounds %Age, %Age* %attr35, i32 0, i32 1
  %16 = bitcast [3 x i64]* %attr37 to %Age.ok*
  %attr38 = getelementptr inbounds %Age.ok, %Age.ok* %16, i32 0, i32 0
  store i32 100, i32* %attr38, align 4
  %attr39 = load %Age, %Age* %attr35, align 8
  %17 = call i32 @keep(%Age %attr39)
  %total40 = load i32, i32* %total, align 4
  %18 = add i32 %total40, %17
  store i32 %18, i32* %total, align 4
  br label %end30

else:                                             ; preds = %end12
  %total41 = load i32, i32* %total, align 4
  %19 = add i32 %total41, 0
  store i32 %19, i32* %total, align 4
  br label %end30

end30:                                            ; preds = %else, %then31
  %total42 = load i32, i32* %total, align 4
  %attr43 = getelementptr inbounds %Twice, %Twice* %t, i32 0, i32 0
  %attr44 = load i32, i32* %attr43, align 4
  %20 = icmp eq i32 %attr44, 0
  br i1 %20, label %then46, label %elif

then46:                                           ; preds = %end30
  %attr47 = getelementptr inbounds %Twice, %Twice* %t, i32 0, i32 1
  %21 = bitcast [8 x i64]* %attr47 to %Twice.one*
  %attr48 = getelementptr inbounds %Twice.one, %Twice.one* %21, i32 0, i32 0
  %attr49 = getelementptr inbounds %Age, %Age* %attr48, i32 0, i32 0
  %attr50 = load i32, i32* %attr49, align 4
  %22 = icmp eq i32 %attr50, 1
  br i1 %22, label %then52, label %end51

elif:                                             ; preds = %end30
  %23 = icmp eq i32 %attr44, 1
  br i1 %23, label %then56, label %end45

then52:                                           ; preds = %then46
  %attr53 = getelementptr inbounds %Age, %Age* %attr48, i32 0, i32 1
  %24 = bitcast [3 x i64]* %attr53 to %Age.error*
  %attr54 = getelementptr inbounds %Age.error, %Age.error* %24, i32 0, i32 0
  %attr55 = getelementptr inbounds %Error, %Error* %attr54, i32 0, i32 1
  %25 = bitcast %String* %attr55 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %25)
  br label %end51

end51:                                            ; preds = %then52, %then46
  br label %end45

then56:                                           ; preds = %elif
  %attr57 = getelementptr inbounds %Twice, %Twice* %t, i32 0, i32 1
  %26 = bitcast [8 x i64]* %attr57 to %Twice.two*
  %attr58 = getelementptr inbounds %Twice.two, %Twice.two* %26, i32 0, i32 1
  %attr59 = getelementptr inbounds %Age, %Age* %attr58, i32 0, i32 0
  %attr60 = load i32, i32* %attr59, align 4
  %27 = icmp eq i32 %attr60, 1
  br i1 %27, label %then62, label %end61

then62:                                           ; preds = %then56
  %attr63 = getelementptr inbounds %Age, %Age* %attr58, i32 0, i32 1
  %28 = bitcast [3 x i64]* %attr63 to %Age.error*
  %attr64 = getelementptr inbounds %Age.error, %Age.error* %28, i32 0, i32 0
  %attr65 = getelementptr inbounds %Error, %Error* %attr64, i32 0, i32 1
  %29 = bitcast %String* %attr65 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %29)
  br label %end61

end61:                                            ; preds = %then62, %then56
  %attr66 = getelementptr inbounds %Twice.two, %Twice.two* %26, i32 0, i32 0
  %attr67 = getelementptr inbounds %Age, %Age* %attr66, i32 0, i32 0
  %attr68 = load i32, i32* %attr67, align 4
  %30 = icmp eq i32 %attr68, 1
  br i1 %30, label %then70, label %end69

then70:                                           ; preds = %end61
  %attr71 = getelementptr inbounds %Age, %Age* %attr66, i32 0, i32 1
  %31 = bitcast [3 x i64]* %attr71 to %Age.error*
  %attr72 = getelementptr inbounds %Age.error, %Age.error* %31, i32 0, i32 0
  %attr73 = getelementptr inbounds %Error, %Error* %attr72, i32 0, i32 1
  %32 = bitcast %String* %attr73 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %32)
  br label %end69

end69:                                            ; preds = %then70, %end61
  br label %end45

end45:                                            ; preds = %end69, %elif, %end51
  %attr74 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 0
  %attr75 = load i32, i32* %attr74, align 4
  %33 = icmp eq i32 %attr75, 1
  br i1 %33, label %then77, label %end76

then77:                                           ; preds = %end45
  %attr78 = getelementptr inbounds %Age, %Age* %a, i32 0, i32 1
  %34 = bitcast [3 x i64]* %attr78 to %Age.error*
  %attr79 = getelementptr inbounds %Age.error, %Age.error* %34, i32 0, i32 0
  %attr80 = getelementptr inbounds %Error, %Error* %attr79, i32 0, i32 1
  %35 = bitcast %String* %attr80 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %35)
  br label %end76

end76:                                            ; preds = %then77, %end45
  ret i32 %total42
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
```

## 117 — spec: copying a spec whose case needs a clean

```llvm
```

## 118 — spec: a case written without ()

```llvm
```

## 119 — spec: a case built without ()

```llvm
```

## 120 — spec: a return inside a match case leaves the function

```llvm
%Pick = type { i32, [1 x i64] }
%Pick.ok = type { i32 }
%Pick.error = type { i8* }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [7 x i8] c"ret = \00"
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

define %Pick @get() {
entry:
  %attr = alloca %Pick, align 8
  store %Pick zeroinitializer, %Pick* %attr, align 8
  %attr1 = getelementptr inbounds %Pick, %Pick* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Pick, %Pick* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Pick.ok*
  %attr3 = getelementptr inbounds %Pick.ok, %Pick.ok* %0, i32 0, i32 0
  store i32 5, i32* %attr3, align 4
  %attr4 = load %Pick, %Pick* %attr, align 8
  ret %Pick %attr4
}

define i32 @pick() {
entry:
  %get.value = alloca %Pick, align 8
  %value = alloca i32*, align 8
  %message = alloca i8**, align 8
  %0 = call %Pick @get()
  store %Pick zeroinitializer, %Pick* %get.value, align 8
  store %Pick %0, %Pick* %get.value, align 8
  %attr = getelementptr inbounds %Pick, %Pick* %get.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Pick, %Pick* %get.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Pick.ok*
  store i32* null, i32** %value, align 8
  %attr3 = getelementptr inbounds %Pick.ok, %Pick.ok* %2, i32 0, i32 0
  store i32* %attr3, i32** %value, align 8
  %value4 = load i32*, i32** %value, align 8
  %value5 = load i32, i32* %value4, align 4
  ret i32 %value5

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr1, 1
  br i1 %3, label %then6, label %end

then6:                                            ; preds = %elif
  %attr7 = getelementptr inbounds %Pick, %Pick* %get.value, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr7 to %Pick.error*
  store i8** null, i8*** %message, align 8
  %attr8 = getelementptr inbounds %Pick.error, %Pick.error* %4, i32 0, i32 0
  store i8** %attr8, i8*** %message, align 8
  ret i32 0

end:                                              ; preds = %elif
  ret i32 -1
}

define i32 @main() {
entry:
  %0 = call i32 @pick()
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 121 — spec: a return inside a match inside a loop stops the loop

```llvm
%Step = type { i32, [1 x i32] }
%Step.stop = type { i32 }
%Step.go = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [9 x i8] c"stop at \00"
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

define %Step @step(i32 %0) {
entry:
  %i = alloca i32, align 4
  %attr = alloca %Step, align 8
  %attr7 = alloca %Step, align 8
  store i32 %0, i32* %i, align 4
  %i1 = load i32, i32* %i, align 4
  %1 = icmp eq i32 %i1, 3
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %Step zeroinitializer, %Step* %attr, align 4
  %attr2 = getelementptr inbounds %Step, %Step* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Step, %Step* %attr, i32 0, i32 1
  %2 = bitcast [1 x i32]* %attr3 to %Step.stop*
  %i4 = load i32, i32* %i, align 4
  %attr5 = getelementptr inbounds %Step.stop, %Step.stop* %2, i32 0, i32 0
  store i32 %i4, i32* %attr5, align 4
  %attr6 = load %Step, %Step* %attr, align 4
  ret %Step %attr6

end:                                              ; preds = %entry
  store %Step zeroinitializer, %Step* %attr7, align 4
  %attr8 = getelementptr inbounds %Step, %Step* %attr7, i32 0, i32 0
  store i32 0, i32* %attr8, align 4
  %attr9 = getelementptr inbounds %Step, %Step* %attr7, i32 0, i32 1
  %3 = bitcast [1 x i32]* %attr9 to %Step.go*
  %i10 = load i32, i32* %i, align 4
  %attr11 = getelementptr inbounds %Step.go, %Step.go* %3, i32 0, i32 0
  store i32 %i10, i32* %attr11, align 4
  %attr12 = load %Step, %Step* %attr7, align 4
  ret %Step %attr12
}

define i32 @run() {
entry:
  %i = alloca i32, align 4
  %step.value = alloca %Step, align 8
  %value = alloca i32*, align 8
  %at = alloca i32*, align 8
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 10
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %1 = call %Step @step(i32 %i2)
  store %Step zeroinitializer, %Step* %step.value, align 4
  store %Step %1, %Step* %step.value, align 4
  %attr = getelementptr inbounds %Step, %Step* %step.value, i32 0, i32 0
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp eq i32 %attr3, 0
  br i1 %2, label %then5, label %elif

then5:                                            ; preds = %then
  %attr6 = getelementptr inbounds %Step, %Step* %step.value, i32 0, i32 1
  %3 = bitcast [1 x i32]* %attr6 to %Step.go*
  store i32* null, i32** %value, align 8
  %attr7 = getelementptr inbounds %Step.go, %Step.go* %3, i32 0, i32 0
  store i32* %attr7, i32** %value, align 8
  %value8 = load i32*, i32** %value, align 8
  %value9 = load i32, i32* %value8, align 4
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %value9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %value9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  br label %end4

elif:                                             ; preds = %then
  %9 = icmp eq i32 %attr3, 1
  br i1 %9, label %then10, label %end4

then10:                                           ; preds = %elif
  %attr11 = getelementptr inbounds %Step, %Step* %step.value, i32 0, i32 1
  %10 = bitcast [1 x i32]* %attr11 to %Step.stop*
  store i32* null, i32** %at, align 8
  %attr12 = getelementptr inbounds %Step.stop, %Step.stop* %10, i32 0, i32 0
  store i32* %attr12, i32** %at, align 8
  %at13 = load i32*, i32** %at, align 8
  %at14 = load i32, i32* %at13, align 4
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i32 %at14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i32 %at14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  %at15 = load i32*, i32** %at, align 8
  %at16 = load i32, i32* %at15, align 4
  ret i32 %at16

end4:                                             ; preds = %elif, %then5
  %i17 = load i32, i32* %i, align 4
  %16 = add i32 %i17, 1
  store i32 %16, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret i32 0
}

define i32 @main() {
entry:
  %0 = call i32 @run()
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 122 — spec: an error that reaches main is printed and main returns 1

```llvm
%Opened = type { i32, [1 x i64] }
%Opened.error = type { i8* }
%Opened.ok = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [9 x i8] c"no file\0A\00"
@str.3 = private global [6 x i8] c"a.txt\00"
@str.4 = private global [8 x i8] c"opened\0A\00"

declare i32 @dprintf(i32, i8*, ...)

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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.1, i32 0, i32 0), i8* %text1)
  ret void
}

define %Opened @open(i8* %0) {
entry:
  %path = alloca i8*, align 8
  %attr = alloca %Opened, align 8
  store i8* %0, i8** %path, align 8
  store %Opened zeroinitializer, %Opened* %attr, align 8
  %attr1 = getelementptr inbounds %Opened, %Opened* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Opened, %Opened* %attr, i32 0, i32 1
  %1 = bitcast [1 x i64]* %attr2 to %Opened.error*
  %attr3 = getelementptr inbounds %Opened.error, %Opened.error* %1, i32 0, i32 0
  store i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i8** %attr3, align 8
  %attr4 = load %Opened, %Opened* %attr, align 8
  ret %Opened %attr4
}

define i32 @main() {
entry:
  %open.value = alloca %Opened, align 8
  %fd = alloca i32*, align 8
  %message = alloca i8**, align 8
  %0 = call %Opened @open(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0))
  store %Opened zeroinitializer, %Opened* %open.value, align 8
  store %Opened %0, %Opened* %open.value, align 8
  %attr = getelementptr inbounds %Opened, %Opened* %open.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Opened, %Opened* %open.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Opened.ok*
  store i32* null, i32** %fd, align 8
  %attr3 = getelementptr inbounds %Opened.ok, %Opened.ok* %2, i32 0, i32 0
  store i32* %attr3, i32** %fd, align 8
  call void @io.out(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.4, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %3 = icmp eq i32 %attr1, 1
  br i1 %3, label %then4, label %end

then4:                                            ; preds = %elif
  %attr5 = getelementptr inbounds %Opened, %Opened* %open.value, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr5 to %Opened.error*
  store i8** null, i8*** %message, align 8
  %attr6 = getelementptr inbounds %Opened.error, %Opened.error* %4, i32 0, i32 0
  store i8** %attr6, i8*** %message, align 8
  %message7 = load i8**, i8*** %message, align 8
  %message8 = load i8*, i8** %message7, align 8
  call void @io.err(i8* %message8)
  ret i32 1

end:                                              ; preds = %elif, %then
  ret i32 0
}
```

## 123 — spec: one spec holds several kinds of error, match takes the one stored

```llvm
%Failed = type { i32, [1 x i64] }
%Failed.code = type { i32 }
%Failed.message = type { i8* }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [4 x i8] c"ok\0A\00"
@str.2 = private global [7 x i8] c"error \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.4 = private global [6 x i8] c"code \00"
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.6 = private global [7 x i8] c"after\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Failed @fail() {
entry:
  %attr = alloca %Failed, align 8
  store %Failed zeroinitializer, %Failed* %attr, align 8
  %attr1 = getelementptr inbounds %Failed, %Failed* %attr, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Failed, %Failed* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Failed.code*
  %attr3 = getelementptr inbounds %Failed.code, %Failed.code* %0, i32 0, i32 0
  store i32 42, i32* %attr3, align 4
  %attr4 = load %Failed, %Failed* %attr, align 8
  ret %Failed %attr4
}

define i32 @main() {
entry:
  %fail.value = alloca %Failed, align 8
  %text = alloca i8**, align 8
  %number = alloca i32*, align 8
  %0 = call %Failed @fail()
  store %Failed zeroinitializer, %Failed* %fail.value, align 8
  store %Failed %0, %Failed* %fail.value, align 8
  %attr = getelementptr inbounds %Failed, %Failed* %fail.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %2 = icmp eq i32 %attr1, 1
  br i1 %2, label %then2, label %elif3

then2:                                            ; preds = %elif
  %attr4 = getelementptr inbounds %Failed, %Failed* %fail.value, i32 0, i32 1
  %3 = bitcast [1 x i64]* %attr4 to %Failed.message*
  store i8** null, i8*** %text, align 8
  %attr5 = getelementptr inbounds %Failed.message, %Failed.message* %3, i32 0, i32 0
  store i8** %attr5, i8*** %text, align 8
  %text6 = load i8**, i8*** %text, align 8
  %text7 = load i8*, i8** %text6, align 8
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i8* %text7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.2, i32 0, i32 0), i8* %text7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  br label %end

elif3:                                            ; preds = %elif
  %9 = icmp eq i32 %attr1, 2
  br i1 %9, label %then8, label %end

then8:                                            ; preds = %elif3
  %attr9 = getelementptr inbounds %Failed, %Failed* %fail.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr9 to %Failed.code*
  store i32* null, i32** %number, align 8
  %attr10 = getelementptr inbounds %Failed.code, %Failed.code* %10, i32 0, i32 0
  store i32* %attr10, i32** %number, align 8
  %number11 = load i32*, i32** %number, align 8
  %number12 = load i32, i32* %number11, align 4
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.4, i32 0, i32 0), i32 %number12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.4, i32 0, i32 0), i32 %number12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  br label %end

end:                                              ; preds = %then8, %elif3, %then2, %then
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.6, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 124 — spec: a case without a matching match is an error

```llvm
```

## 125 — spec: code after a return does not run, the caller matches the error

```llvm
%Done = type { i32, [1 x i64] }
%Done.error = type { i8* }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"x\00"
@str.2 = private global [6 x i8] c"fine\0A\00"
@str.3 = private global [9 x i8] c"caught: \00"
@str.4 = private global [2 x i8] c"\0A\00"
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

define %Done @boom() {
entry:
  %attr = alloca %Done, align 8
  store %Done zeroinitializer, %Done* %attr, align 8
  %attr1 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Done.error*
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %0, i32 0, i32 0
  store i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i8** %attr3, align 8
  %attr4 = load %Done, %Done* %attr, align 8
  ret %Done %attr4
}

define i32 @main() {
entry:
  %boom.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %0 = call %Done @boom()
  store %Done zeroinitializer, %Done* %boom.value, align 8
  store %Done %0, %Done* %boom.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %boom.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %2 = icmp eq i32 %attr1, 1
  br i1 %2, label %then2, label %end

then2:                                            ; preds = %elif
  %attr3 = getelementptr inbounds %Done, %Done* %boom.value, i32 0, i32 1
  %3 = bitcast [1 x i64]* %attr3 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr4 = getelementptr inbounds %Done.error, %Done.error* %3, i32 0, i32 0
  store i8** %attr4, i8*** %text, align 8
  %text5 = load i8**, i8*** %text, align 8
  %text6 = load i8*, i8** %text5, align 8
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i8* %text6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i8* %text6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  br label %end

end:                                              ; preds = %then2, %elif, %then
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 126 — spec: a case in a match written without ()

```llvm
```

## 127 — spec: an error handled in the same function

```llvm
%Done = type { i32, [1 x i64] }
%Done.error = type { i8* }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [5 x i8] c"boom\00"
@str.2 = private global [6 x i8] c"fine\0A\00"
@str.3 = private global [9 x i8] c"caught: \00"
@str.4 = private global [2 x i8] c"\0A\00"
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

define %Done @boom() {
entry:
  %attr = alloca %Done, align 8
  store %Done zeroinitializer, %Done* %attr, align 8
  %attr1 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Done.error*
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %0, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i8** %attr3, align 8
  %attr4 = load %Done, %Done* %attr, align 8
  ret %Done %attr4
}

define i32 @main() {
entry:
  %boom.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %0 = call %Done @boom()
  store %Done zeroinitializer, %Done* %boom.value, align 8
  store %Done %0, %Done* %boom.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %boom.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 0
  br i1 %1, label %then, label %elif

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %2 = icmp eq i32 %attr1, 1
  br i1 %2, label %then2, label %end

then2:                                            ; preds = %elif
  %attr3 = getelementptr inbounds %Done, %Done* %boom.value, i32 0, i32 1
  %3 = bitcast [1 x i64]* %attr3 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr4 = getelementptr inbounds %Done.error, %Done.error* %3, i32 0, i32 0
  store i8** %attr4, i8*** %text, align 8
  %text5 = load i8**, i8*** %text, align 8
  %text6 = load i8*, i8** %text5, align 8
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i8* %text6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.3, i32 0, i32 0), i8* %text6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  br label %end

end:                                              ; preds = %then2, %elif, %then
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 128 — spec: an error passed up across two calls by hand

```llvm
%Done = type { i32, [1 x i64] }
%Done.error = type { i8* }
%Done.ok = type {}

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [10 x i8] c"from deep\00"
@str.2 = private global [9 x i8] c"caught: \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.4 = private global [7 x i8] c"after\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Done @deep() {
entry:
  %attr = alloca %Done, align 8
  store %Done zeroinitializer, %Done* %attr, align 8
  %attr1 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Done.error*
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %0, i32 0, i32 0
  store i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), i8** %attr3, align 8
  %attr4 = load %Done, %Done* %attr, align 8
  ret %Done %attr4
}

define %Done @middle() {
entry:
  %deep.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %attr4 = alloca %Done, align 8
  %attr11 = alloca %Done, align 8
  %0 = call %Done @deep()
  store %Done zeroinitializer, %Done* %deep.value, align 8
  store %Done %0, %Done* %deep.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %deep.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Done, %Done* %deep.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %2, i32 0, i32 0
  store i8** %attr3, i8*** %text, align 8
  store %Done zeroinitializer, %Done* %attr4, align 8
  %attr5 = getelementptr inbounds %Done, %Done* %attr4, i32 0, i32 0
  store i32 1, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Done, %Done* %attr4, i32 0, i32 1
  %3 = bitcast [1 x i64]* %attr6 to %Done.error*
  %text7 = load i8**, i8*** %text, align 8
  %text8 = load i8*, i8** %text7, align 8
  %attr9 = getelementptr inbounds %Done.error, %Done.error* %3, i32 0, i32 0
  store i8* %text8, i8** %attr9, align 8
  %attr10 = load %Done, %Done* %attr4, align 8
  ret %Done %attr10

end:                                              ; preds = %entry
  store %Done zeroinitializer, %Done* %attr11, align 8
  %attr12 = getelementptr inbounds %Done, %Done* %attr11, i32 0, i32 0
  store i32 0, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Done, %Done* %attr11, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr13 to %Done.ok*
  %attr14 = load %Done, %Done* %attr11, align 8
  ret %Done %attr14
}

define i32 @main() {
entry:
  %middle.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %0 = call %Done @middle()
  store %Done zeroinitializer, %Done* %middle.value, align 8
  store %Done %0, %Done* %middle.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %middle.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Done, %Done* %middle.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %2, i32 0, i32 0
  store i8** %attr3, i8*** %text, align 8
  %text4 = load i8**, i8*** %text, align 8
  %text5 = load i8*, i8** %text4, align 8
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  br label %end

end:                                              ; preds = %then, %entry
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 129 — spec: a function handles an error, then gives its caller a new one

```llvm
%Done = type { i32, [1 x i64] }
%Done.error = type { i8* }
%Done.ok = type {}

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"first\00"
@str.2 = private global [6 x i8] c"mid: \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.4 = private global [7 x i8] c"second\00"
@str.5 = private global [7 x i8] c"main: \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Done @first() {
entry:
  %attr = alloca %Done, align 8
  store %Done zeroinitializer, %Done* %attr, align 8
  %attr1 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 1
  %0 = bitcast [1 x i64]* %attr2 to %Done.error*
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %0, i32 0, i32 0
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0), i8** %attr3, align 8
  %attr4 = load %Done, %Done* %attr, align 8
  ret %Done %attr4
}

define %Done @middle() {
entry:
  %first.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %attr6 = alloca %Done, align 8
  %attr11 = alloca %Done, align 8
  %0 = call %Done @first()
  store %Done zeroinitializer, %Done* %first.value, align 8
  store %Done %0, %Done* %first.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %first.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Done, %Done* %first.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %2, i32 0, i32 0
  store i8** %attr3, i8*** %text, align 8
  %text4 = load i8**, i8*** %text, align 8
  %text5 = load i8*, i8** %text4, align 8
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store %Done zeroinitializer, %Done* %attr6, align 8
  %attr7 = getelementptr inbounds %Done, %Done* %attr6, i32 0, i32 0
  store i32 1, i32* %attr7, align 4
  %attr8 = getelementptr inbounds %Done, %Done* %attr6, i32 0, i32 1
  %8 = bitcast [1 x i64]* %attr8 to %Done.error*
  %attr9 = getelementptr inbounds %Done.error, %Done.error* %8, i32 0, i32 0
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0), i8** %attr9, align 8
  %attr10 = load %Done, %Done* %attr6, align 8
  ret %Done %attr10

end:                                              ; preds = %entry
  store %Done zeroinitializer, %Done* %attr11, align 8
  %attr12 = getelementptr inbounds %Done, %Done* %attr11, i32 0, i32 0
  store i32 0, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Done, %Done* %attr11, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr13 to %Done.ok*
  %attr14 = load %Done, %Done* %attr11, align 8
  ret %Done %attr14
}

define i32 @main() {
entry:
  %middle.value = alloca %Done, align 8
  %text = alloca i8**, align 8
  %0 = call %Done @middle()
  store %Done zeroinitializer, %Done* %middle.value, align 8
  store %Done %0, %Done* %middle.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %middle.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Done, %Done* %middle.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %2, i32 0, i32 0
  store i8** %attr3, i8*** %text, align 8
  %text4 = load i8**, i8*** %text, align 8
  %text5 = load i8*, i8** %text4, align 8
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i8* %text5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  br label %end

end:                                              ; preds = %then, %entry
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 130 — spec: a match inside a match, the inner one handles its error

```llvm
%Done = type { i32, [1 x i64] }
%Done.error = type { i8* }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"outer\00"
@str.2 = private global [6 x i8] c"inner\00"
@str.3 = private global [8 x i8] c"inner: \00"
@str.4 = private global [2 x i8] c"\0A\00"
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

define %Done @fail(i8* %0) {
entry:
  %text = alloca i8*, align 8
  %attr = alloca %Done, align 8
  store i8* %0, i8** %text, align 8
  store %Done zeroinitializer, %Done* %attr, align 8
  %attr1 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Done, %Done* %attr, i32 0, i32 1
  %1 = bitcast [1 x i64]* %attr2 to %Done.error*
  %text3 = load i8*, i8** %text, align 8
  %attr4 = getelementptr inbounds %Done.error, %Done.error* %1, i32 0, i32 0
  store i8* %text3, i8** %attr4, align 8
  %attr5 = load %Done, %Done* %attr, align 8
  ret %Done %attr5
}

define i32 @main() {
entry:
  %fail.value = alloca %Done, align 8
  %outer = alloca i8**, align 8
  %fail.value4 = alloca %Done, align 8
  %text = alloca i8**, align 8
  %0 = call %Done @fail(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0))
  store %Done zeroinitializer, %Done* %fail.value, align 8
  store %Done %0, %Done* %fail.value, align 8
  %attr = getelementptr inbounds %Done, %Done* %fail.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr1, 1
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %Done, %Done* %fail.value, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr2 to %Done.error*
  store i8** null, i8*** %outer, align 8
  %attr3 = getelementptr inbounds %Done.error, %Done.error* %2, i32 0, i32 0
  store i8** %attr3, i8*** %outer, align 8
  %3 = call %Done @fail(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  store %Done zeroinitializer, %Done* %fail.value4, align 8
  store %Done %3, %Done* %fail.value4, align 8
  %attr5 = getelementptr inbounds %Done, %Done* %fail.value4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 1
  br i1 %4, label %then8, label %end7

then8:                                            ; preds = %then
  %attr9 = getelementptr inbounds %Done, %Done* %fail.value4, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %Done.error*
  store i8** null, i8*** %text, align 8
  %attr10 = getelementptr inbounds %Done.error, %Done.error* %5, i32 0, i32 0
  store i8** %attr10, i8*** %text, align 8
  %text11 = load i8**, i8*** %text, align 8
  %text12 = load i8*, i8** %text11, align 8
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i8* %text12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.3, i32 0, i32 0), i8* %text12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  br label %end7

end7:                                             ; preds = %then8, %then
  br label %end

end:                                              ; preds = %end7, %entry
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 131 — loop: continue: skip wall tiles '#', count open spaces

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [11 x i8] c"#.#..#.@.#\00"
@str.2 = private global [13 x i8] c"Open tiles: \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %tiles = alloca %String, align 8
  %copy = alloca %String, align 8
  %open = alloca i32, align 4
  %i = alloca i32, align 4
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %tiles, align 8
  store i32 0, i32* %open, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %then6, %entry
  %i2 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %tiles, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %0 = icmp slt i32 %i2, %attr3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %1 = bitcast %String* %tiles to %"Array<char>"*
  %i5 = load i32, i32* %i, align 4
  %2 = call i8* @"operator[]"(%"Array<char>"* %1, i32 %i5)
  %3 = load i8, i8* %2, align 1
  %4 = load i8, i8* %2, align 1
  %5 = icmp eq i8 %4, 35
  br i1 %5, label %then6, label %end4

then6:                                            ; preds = %then
  %i7 = load i32, i32* %i, align 4
  %6 = add i32 %i7, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end4:                                             ; preds = %then
  %open8 = load i32, i32* %open, align 4
  %7 = add i32 %open8, 1
  store i32 %7, i32* %open, align 4
  %i9 = load i32, i32* %i, align 4
  %8 = add i32 %i9, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %open10 = load i32, i32* %open, align 4
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.2, i32 0, i32 0), i32 %open10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.2, i32 0, i32 0), i32 %open10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %14 = bitcast %String* %tiles to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %14)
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

## 132 — loop: loop (infinite) with break + continue

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [2 x i8] c"\0A\00"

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
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end5, %then4, %entry
  br i1 true, label %then, label %end

then:                                             ; preds = %loop
  %i1 = load i32, i32* %i, align 4
  %0 = add i32 %i1, 1
  store i32 %0, i32* %i, align 4
  %i3 = load i32, i32* %i, align 4
  %1 = icmp eq i32 %i3, 3
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  br label %loop

end2:                                             ; preds = %then
  %i6 = load i32, i32* %i, align 4
  %2 = icmp eq i32 %i6, 6
  br i1 %2, label %then7, label %end5

then7:                                            ; preds = %end2
  br label %end

end5:                                             ; preds = %end2
  %i8 = load i32, i32* %i, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  br label %loop

end:                                              ; preds = %then7, %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 133 — loop: for over Range::create in both directions

```llvm
%Range = type { i32, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [3 x i8] c"| \00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.6 = private global [2 x i8] c"\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Range @Range.create(i32 %0, i32 %1) {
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

define i32 @main() {
entry:
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %create.value2 = alloca %Range, align 8
  %i.index3 = alloca i32, align 4
  %i4 = alloca i32, align 4
  %0 = call %Range @Range.create(i32 0, i32 5)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %i1 = load i32, i32* %i, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  %7 = call %Range @Range.create(i32 5, i32 0)
  store %Range zeroinitializer, %Range* %create.value2, align 4
  store %Range %7, %Range* %create.value2, align 4
  store i32 0, i32* %i.index3, align 4
  store i32 0, i32* %i.index3, align 4
  store i32 0, i32* %i4, align 4
  br label %loop5

loop5:                                            ; preds = %then7, %end
  %8 = call i1 @operator.in(%Range* %create.value2, i32* %i.index3, i32* %i4)
  br i1 %8, label %then7, label %end6

then7:                                            ; preds = %loop5
  %i8 = load i32, i32* %i4, align 4
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  br label %loop5

end6:                                             ; preds = %loop5
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 134 — loop: Range::create with a step

```llvm
%Range = type { i32, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [2 x i8] c"\0A\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.6 = private global [2 x i8] c"\0A\00"
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c" \00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.9 = private global [2 x i8] c"\0A\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.12 = private global [2 x i8] c"\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Range @Range.create(i32 %0, i32 %1, i32 %2) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %step = alloca i32, align 4
  %r = alloca %Range, align 8
  %attr = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  store i32 %2, i32* %step, align 4
  store %Range zeroinitializer, %Range* %attr, align 4
  %start1 = load i32, i32* %start, align 4
  %attr2 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 0
  store i32 %start1, i32* %attr2, align 4
  %stop3 = load i32, i32* %stop, align 4
  %attr4 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 1
  store i32 %stop3, i32* %attr4, align 4
  %step5 = load i32, i32* %step, align 4
  %attr6 = getelementptr inbounds %Range, %Range* %attr, i32 0, i32 2
  store i32 %step5, i32* %attr6, align 4
  %attr7 = load %Range, %Range* %attr, align 4
  store %Range %attr7, %Range* %r, align 4
  %r8 = load %Range, %Range* %r, align 4
  ret %Range %r8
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

define i32 @main() {
entry:
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %create.value2 = alloca %Range, align 8
  %i.index3 = alloca i32, align 4
  %i4 = alloca i32, align 4
  %n = alloca i32, align 4
  %create.value10 = alloca %Range, align 8
  %i.index11 = alloca i32, align 4
  %i12 = alloca i32, align 4
  %create.value17 = alloca %Range, align 8
  %i.index18 = alloca i32, align 4
  %i19 = alloca i32, align 4
  %0 = call %Range @Range.create(i32 0, i32 10, i32 3)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %i1 = load i32, i32* %i, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %i1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %7 = call %Range @Range.create(i32 10, i32 0, i32 -3)
  store %Range zeroinitializer, %Range* %create.value2, align 4
  store %Range %7, %Range* %create.value2, align 4
  store i32 0, i32* %i.index3, align 4
  store i32 0, i32* %i.index3, align 4
  store i32 0, i32* %i4, align 4
  br label %loop5

loop5:                                            ; preds = %then7, %end
  %8 = call i1 @operator.in(%Range* %create.value2, i32* %i.index3, i32* %i4)
  br i1 %8, label %then7, label %end6

then7:                                            ; preds = %loop5
  %i8 = load i32, i32* %i4, align 4
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %i8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  br label %loop5

end6:                                             ; preds = %loop5
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  store i32 4, i32* %n, align 4
  %n9 = load i32, i32* %n, align 4
  %14 = call %Range @Range.create(i32 0, i32 20, i32 %n9)
  store %Range zeroinitializer, %Range* %create.value10, align 4
  store %Range %14, %Range* %create.value10, align 4
  store i32 0, i32* %i.index11, align 4
  store i32 0, i32* %i.index11, align 4
  store i32 0, i32* %i12, align 4
  br label %loop13

loop13:                                           ; preds = %then15, %end6
  %15 = call i1 @operator.in(%Range* %create.value10, i32* %i.index11, i32* %i12)
  br i1 %15, label %then15, label %end14

then15:                                           ; preds = %loop13
  %i16 = load i32, i32* %i12, align 4
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %i16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %i16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  br label %loop13

end14:                                            ; preds = %loop13
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %21 = call %Range @Range.create(i32 0, i32 3, i32 10)
  store %Range zeroinitializer, %Range* %create.value17, align 4
  store %Range %21, %Range* %create.value17, align 4
  store i32 0, i32* %i.index18, align 4
  store i32 0, i32* %i.index18, align 4
  store i32 0, i32* %i19, align 4
  br label %loop20

loop20:                                           ; preds = %then22, %end14
  %22 = call i1 @operator.in(%Range* %create.value17, i32* %i.index18, i32* %i19)
  br i1 %22, label %then22, label %end21

then22:                                           ; preds = %loop20
  %i23 = load i32, i32* %i19, align 4
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %i23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %i23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  br label %loop20

end21:                                            ; preds = %loop20
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 135 — loop: break and continue inside a for

```llvm
%Range = type { i32, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [11 x i8] c"break:    \00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.4 = private global [12 x i8] c"\0Acontinue: \00"
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c" \00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.7 = private global [12 x i8] c"\0Anested:   \00"
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@2 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.11 = private global [2 x i8] c"\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define %Range @Range.create(i32 %0, i32 %1) {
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

define i32 @main() {
entry:
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %create.value5 = alloca %Range, align 8
  %i.index6 = alloca i32, align 4
  %i7 = alloca i32, align 4
  %create.value15 = alloca %Range, align 8
  %i.index16 = alloca i32, align 4
  %i17 = alloca i32, align 4
  %create.value21 = alloca %Range, align 8
  %j.index = alloca i32, align 4
  %j = alloca i32, align 4
  call void @io.out(i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0))
  %0 = call %Range @Range.create(i32 0, i32 10)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end1, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %2 = icmp eq i32 %i2, 4
  br i1 %2, label %then3, label %end1

then3:                                            ; preds = %then
  br label %end

end1:                                             ; preds = %then
  %i4 = load i32, i32* %i, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %i4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %i4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  br label %loop

end:                                              ; preds = %then3, %loop
  call void @io.out(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.4, i32 0, i32 0))
  %8 = call %Range @Range.create(i32 0, i32 8)
  store %Range zeroinitializer, %Range* %create.value5, align 4
  store %Range %8, %Range* %create.value5, align 4
  store i32 0, i32* %i.index6, align 4
  store i32 0, i32* %i.index6, align 4
  store i32 0, i32* %i7, align 4
  br label %loop8

loop8:                                            ; preds = %end11, %then13, %end
  %9 = call i1 @operator.in(%Range* %create.value5, i32* %i.index6, i32* %i7)
  br i1 %9, label %then10, label %end9

then10:                                           ; preds = %loop8
  %i12 = load i32, i32* %i7, align 4
  %10 = srem i32 %i12, 2
  %11 = icmp eq i32 %10, 0
  br i1 %11, label %then13, label %end11

then13:                                           ; preds = %then10
  br label %loop8

end11:                                            ; preds = %then10
  %i14 = load i32, i32* %i7, align 4
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %i14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %i14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  br label %loop8

end9:                                             ; preds = %loop8
  call void @io.out(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.7, i32 0, i32 0))
  %17 = call %Range @Range.create(i32 0, i32 3)
  store %Range zeroinitializer, %Range* %create.value15, align 4
  store %Range %17, %Range* %create.value15, align 4
  store i32 0, i32* %i.index16, align 4
  store i32 0, i32* %i.index16, align 4
  store i32 0, i32* %i17, align 4
  br label %loop18

loop18:                                           ; preds = %end23, %end9
  %18 = call i1 @operator.in(%Range* %create.value15, i32* %i.index16, i32* %i17)
  br i1 %18, label %then20, label %end19

then20:                                           ; preds = %loop18
  %19 = call %Range @Range.create(i32 0, i32 3)
  store %Range zeroinitializer, %Range* %create.value21, align 4
  store %Range %19, %Range* %create.value21, align 4
  store i32 0, i32* %j.index, align 4
  store i32 0, i32* %j.index, align 4
  store i32 0, i32* %j, align 4
  br label %loop22

loop22:                                           ; preds = %end25, %then20
  %20 = call i1 @operator.in(%Range* %create.value21, i32* %j.index, i32* %j)
  br i1 %20, label %then24, label %end23

then24:                                           ; preds = %loop22
  %j26 = load i32, i32* %j, align 4
  %21 = icmp eq i32 %j26, 2
  br i1 %21, label %then27, label %end25

then27:                                           ; preds = %then24
  br label %end23

end25:                                            ; preds = %then24
  %i28 = load i32, i32* %i17, align 4
  %j29 = load i32, i32* %j, align 4
  %22 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %i28, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %j29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %23 = add i32 %22, 1
  %24 = sext i32 %23 to i64
  %25 = call i8* @malloc(i64 %24)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %25, i64 %24, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %i28, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %j29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %25)
  call void @free(i8* %25)
  br label %loop22

end23:                                            ; preds = %then27, %loop22
  br label %loop18

end19:                                            ; preds = %loop18
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 136 — loop: array-for iterates elements by value

```llvm
%"Array<i32>" = type { i32*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [7 x i8] c"sum = \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %nums = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  %total = alloca i32, align 4
  %x.index = alloca i32, align 4
  %x = alloca i32, align 4
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 10)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 20)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 30)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  store %"Array<i32>" %list1, %"Array<i32>"* %nums, align 8
  store i32 0, i32* %total, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %0 = call i1 @operator.in(%"Array<i32>"* %nums, i32* %x.index, i32* %x)
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %total2 = load i32, i32* %total, align 4
  %x3 = load i32, i32* %x, align 4
  %1 = add i32 %total2, %x3
  store i32 %1, i32* %total, align 4
  br label %loop

end:                                              ; preds = %loop
  %total4 = load i32, i32* %total, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %total4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %total4, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  call void @operator.clean(%"Array<i32>"* %nums)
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
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 0
  %attr3 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 137 — loop: change array elements through an index

```llvm
%Range = type { i32, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.4 = private global [2 x i8] c"\0A\00"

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

define %Range @Range.create(i32 %0, i32 %1) {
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

define i32 @main() {
entry:
  %nums = alloca %"Array<i32>", align 8
  %list = alloca %"Array<i32>", align 8
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %x.index = alloca i32, align 4
  %x = alloca i32, align 4
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 1)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 2)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 3)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 4)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  store %"Array<i32>" %list1, %"Array<i32>"* %nums, align 8
  %0 = call i32 @"Array<i32>.size"(%"Array<i32>"* %nums)
  %1 = call %Range @Range.create(i32 0, i32 %0)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %1, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %2 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %3 = call i32* @"operator[]"(%"Array<i32>"* %nums, i32 %i2)
  %4 = load i32, i32* %3, align 4
  %i3 = load i32, i32* %i, align 4
  %5 = call i32* @"operator[]"(%"Array<i32>"* %nums, i32 %i3)
  %6 = load i32, i32* %5, align 4
  %7 = load i32, i32* %5, align 4
  %8 = mul i32 %7, 2
  store i32 %8, i32* %3, align 4
  br label %loop

end:                                              ; preds = %loop
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x.index, align 4
  store i32 0, i32* %x, align 4
  br label %loop4

loop4:                                            ; preds = %then6, %end
  %9 = call i1 @operator.in.1(%"Array<i32>"* %nums, i32* %x.index, i32* %x)
  br i1 %9, label %then6, label %end5

then6:                                            ; preds = %loop4
  %x7 = load i32, i32* %x, align 4
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %x7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  br label %loop4

end5:                                             ; preds = %loop4
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @operator.clean(%"Array<i32>"* %nums)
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

define i1 @operator.in.1(%"Array<i32>"* %0, i32* %1, i32* %2) {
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
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 0
  %attr3 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 138 — loop: for over struct fields: an Array of rows and an Array of structs

```llvm
%Range = type { i32, i32, i32 }
%World = type { %"Array<Array<i32>>", %"Array<Room>" }
%"Array<Array<i32>>" = type { %"Array<i32>"*, i32, i32 }
%"Array<i32>" = type { i32*, i32, i32 }
%"Array<Room>" = type { %Room*, i32, i32 }
%Room = type { i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c" \00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.8 = private global [2 x i8] c"\0A\00"
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.11 = private global [2 x i8] c"\0A\00"
@str.12 = private global [1 x i8] zeroinitializer
@str.13 = private global [2 x i8] c" \00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.14 = private global [2 x i8] c"\0A\00"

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

define %Range @Range.create(i32 %0, i32 %1) {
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

define %World @World.create() {
entry:
  %w = alloca %World, align 8
  %list = alloca %"Array<i32>", align 8
  %list3 = alloca %"Array<i32>", align 8
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %r = alloca %Room, align 8
  store %World zeroinitializer, %World* %w, align 8
  %attr = getelementptr inbounds %World, %World* %w, i32 0, i32 0
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %list, i32 0)
  %list1 = load %"Array<i32>", %"Array<i32>"* %list, align 8
  call void @"Array<Array<i32>>.push"(%"Array<Array<i32>>"* %attr, %"Array<i32>" %list1)
  %attr2 = getelementptr inbounds %World, %World* %w, i32 0, i32 0
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %list3, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %list3, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %list3, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %list3, i32 9)
  %list4 = load %"Array<i32>", %"Array<i32>"* %list3, align 8
  call void @"Array<Array<i32>>.push"(%"Array<Array<i32>>"* %attr2, %"Array<i32>" %list4)
  %0 = call %Range @Range.create(i32 0, i32 3)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %0, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  store %Room zeroinitializer, %Room* %r, align 4
  %attr5 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %i6 = load i32, i32* %i, align 4
  store i32 %i6, i32* %attr5, align 4
  %attr7 = getelementptr inbounds %World, %World* %w, i32 0, i32 1
  %r8 = load %Room, %Room* %r, align 4
  call void @"Array<Room>.push"(%"Array<Room>"* %attr7, %Room %r8)
  br label %loop

end:                                              ; preds = %loop
  %w9 = load %World, %World* %w, align 8
  ret %World %w9
}

define void @World.show_grid(%World* %0) {
entry:
  %self = alloca %World*, align 8
  %row.index = alloca i32, align 4
  %row = alloca %"Array<i32>", align 8
  %v.index = alloca i32, align 4
  %v = alloca i32, align 4
  store %World* %0, %World** %self, align 8
  %self1 = load %World*, %World** %self, align 8
  %attr = getelementptr inbounds %World, %World* %self1, i32 0, i32 0
  store i32 0, i32* %row.index, align 4
  store i32 0, i32* %row.index, align 4
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %row, align 8
  br label %loop

loop:                                             ; preds = %end3, %entry
  %1 = call i1 @operator.in.2(%"Array<Array<i32>>"* %attr, i32* %row.index, %"Array<i32>"* %row)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  store i32 0, i32* %v.index, align 4
  store i32 0, i32* %v.index, align 4
  store i32 0, i32* %v, align 4
  br label %loop2

loop2:                                            ; preds = %then4, %then
  %2 = call i1 @operator.in.1(%"Array<i32>"* %row, i32* %v.index, i32* %v)
  br i1 %2, label %then4, label %end3

then4:                                            ; preds = %loop2
  %v5 = load i32, i32* %v, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %v5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %v5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  br label %loop2

end3:                                             ; preds = %loop2
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  br label %loop

end:                                              ; preds = %loop
  call void @operator.clean(%"Array<i32>"* %row)
  ret void
}

define void @World.bump(%World* %0) {
entry:
  %self = alloca %World*, align 8
  %r.index = alloca i32, align 4
  %r = alloca %Room, align 8
  %create.value = alloca %Range, align 8
  %i.index = alloca i32, align 4
  %i = alloca i32, align 4
  %r.index20 = alloca i32, align 4
  %r21 = alloca %Room, align 8
  store %World* %0, %World** %self, align 8
  %self1 = load %World*, %World** %self, align 8
  %attr = getelementptr inbounds %World, %World* %self1, i32 0, i32 1
  store i32 0, i32* %r.index, align 4
  store i32 0, i32* %r.index, align 4
  store %Room zeroinitializer, %Room* %r, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %1 = call i1 @operator.in.4(%"Array<Room>"* %attr, i32* %r.index, %Room* %r)
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr2 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %self4 = load %World*, %World** %self, align 8
  %attr5 = getelementptr inbounds %World, %World* %self4, i32 0, i32 1
  %7 = call i32 @"Array<Room>.size"(%"Array<Room>"* %attr5)
  %8 = call %Range @Range.create(i32 0, i32 %7)
  store %Range zeroinitializer, %Range* %create.value, align 4
  store %Range %8, %Range* %create.value, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i.index, align 4
  store i32 0, i32* %i, align 4
  br label %loop6

loop6:                                            ; preds = %then8, %end
  %9 = call i1 @operator.in(%Range* %create.value, i32* %i.index, i32* %i)
  br i1 %9, label %then8, label %end7

then8:                                            ; preds = %loop6
  %self9 = load %World*, %World** %self, align 8
  %attr10 = getelementptr inbounds %World, %World* %self9, i32 0, i32 1
  %i11 = load i32, i32* %i, align 4
  %10 = call %Room* @"operator[]"(%"Array<Room>"* %attr10, i32 %i11)
  %11 = load %Room, %Room* %10, align 4
  %attr12 = getelementptr inbounds %Room, %Room* %10, i32 0, i32 0
  %self13 = load %World*, %World** %self, align 8
  %attr14 = getelementptr inbounds %World, %World* %self13, i32 0, i32 1
  %i15 = load i32, i32* %i, align 4
  %12 = call %Room* @"operator[]"(%"Array<Room>"* %attr14, i32 %i15)
  %13 = load %Room, %Room* %12, align 4
  %attr16 = getelementptr inbounds %Room, %Room* %12, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  %14 = mul i32 %attr17, 10
  store i32 %14, i32* %attr12, align 4
  br label %loop6

end7:                                             ; preds = %loop6
  %self18 = load %World*, %World** %self, align 8
  %attr19 = getelementptr inbounds %World, %World* %self18, i32 0, i32 1
  store i32 0, i32* %r.index20, align 4
  store i32 0, i32* %r.index20, align 4
  store %Room zeroinitializer, %Room* %r21, align 4
  br label %loop22

loop22:                                           ; preds = %then24, %end7
  %15 = call i1 @operator.in.4(%"Array<Room>"* %attr19, i32* %r.index20, %Room* %r21)
  br i1 %15, label %then24, label %end23

then24:                                           ; preds = %loop22
  %attr25 = getelementptr inbounds %Room, %Room* %r21, i32 0, i32 0
  %attr26 = load i32, i32* %attr25, align 4
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i32 %attr26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i32 %attr26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  br label %loop22

end23:                                            ; preds = %loop22
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  ret void
}

define i32 @main() {
entry:
  %w = alloca %World, align 8
  %0 = call %World @World.create()
  store %World %0, %World* %w, align 8
  call void @World.show_grid(%World* %w)
  call void @World.bump(%World* %w)
  %attr = getelementptr inbounds %World, %World* %w, i32 0, i32 1
  call void @operator.clean.5(%"Array<Room>"* %attr)
  %attr1 = getelementptr inbounds %World, %World* %w, i32 0, i32 0
  call void @operator.clean.3(%"Array<Array<i32>>"* %attr1)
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

define void @"operator="(%"Array<i32>"* %0, %"Array<i32>"* %1) {
entry:
  %left = alloca %"Array<i32>"*, align 8
  %right = alloca %"Array<i32>"*, align 8
  store %"Array<i32>"* %0, %"Array<i32>"** %left, align 8
  store %"Array<i32>"* %1, %"Array<i32>"** %right, align 8
  %left1 = load %"Array<i32>"*, %"Array<i32>"** %left, align 8
  %right2 = load %"Array<i32>"*, %"Array<i32>"** %right, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  call void @"Array<i32>.reserve"(%"Array<i32>"* %left1, i32 %attr3)
  br label %loop

loop:                                             ; preds = %then, %entry
  %left4 = load %"Array<i32>"*, %"Array<i32>"** %left, align 8
  %attr5 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %left4, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %right7 = load %"Array<i32>"*, %"Array<i32>"** %right, align 8
  %attr8 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %right7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %2 = icmp slt i32 %attr6, %attr9
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %left10 = load %"Array<i32>"*, %"Array<i32>"** %left, align 8
  %right11 = load %"Array<i32>"*, %"Array<i32>"** %right, align 8
  %attr12 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %right11, i32 0, i32 0
  %attr13 = load i32*, i32** %attr12, align 8
  %left14 = load %"Array<i32>"*, %"Array<i32>"** %left, align 8
  %attr15 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %left14, i32 0, i32 1
  %attr16 = load i32, i32* %attr15, align 4
  %access = getelementptr inbounds i32, i32* %attr13, i32 %attr16
  %access17 = load i32, i32* %access, align 4
  call void @"Array<i32>.push"(%"Array<i32>"* %left10, i32 %access17)
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i1 @operator.in.1(%"Array<i32>"* %0, i32* %1, i32* %2) {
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
  call void @"Array<i32>.clear"(%"Array<i32>"* %list1)
  %list2 = load %"Array<i32>"*, %"Array<i32>"** %list, align 8
  %attr = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %list2, i32 0, i32 0
  %attr3 = load i32*, i32** %attr, align 8
  %1 = bitcast i32* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

define void @"Array<Array<i32>>.push"(%"Array<Array<i32>>"* %0, %"Array<i32>" %1) {
entry:
  %self = alloca %"Array<Array<i32>>"*, align 8
  %value = alloca %"Array<i32>", align 8
  %copy = alloca %"Array<i32>", align 8
  store %"Array<Array<i32>>"* %0, %"Array<Array<i32>>"** %self, align 8
  store %"Array<i32>" %1, %"Array<i32>"* %value, align 8
  %self1 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %self7 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Array<i32>>.reserve"(%"Array<Array<i32>>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self10, i32 0, i32 0
  %attr12 = load %"Array<i32>"*, %"Array<i32>"** %attr11, align 8
  %self13 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %attr12, i32 %attr15
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %copy, align 8
  call void @"operator="(%"Array<i32>"* %copy, %"Array<i32>"* %value)
  %copy16 = load %"Array<i32>", %"Array<i32>"* %copy, align 8
  call void @operator.clean(%"Array<i32>"* %access)
  store %"Array<i32>" %copy16, %"Array<i32>"* %access, align 8
  %self17 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  call void @operator.clean(%"Array<i32>"* %value)
  ret void
}

define void @"Array<Array<i32>>.reserve"(%"Array<Array<i32>>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Array<i32>>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %"Array<i32>"*, align 8
  %used = alloca i64, align 8
  store %"Array<Array<i32>>"* %0, %"Array<Array<i32>>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (%"Array<i32>"* getelementptr (%"Array<i32>", %"Array<i32>"* null, i32 1) to i64))
  %5 = bitcast i8* %4 to %"Array<i32>"*
  store %"Array<i32>"* %5, %"Array<i32>"** %grown, align 8
  %self6 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (%"Array<i32>"* getelementptr (%"Array<i32>", %"Array<i32>"* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load %"Array<i32>"*, %"Array<i32>"** %grown, align 8
  %9 = bitcast %"Array<i32>"* %grown13 to i8*
  %self14 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self14, i32 0, i32 0
  %attr16 = load %"Array<i32>"*, %"Array<i32>"** %attr15, align 8
  %10 = bitcast %"Array<i32>"* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self18, i32 0, i32 0
  %attr20 = load %"Array<i32>"*, %"Array<i32>"** %attr19, align 8
  %12 = bitcast %"Array<i32>"* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self21, i32 0, i32 0
  %grown23 = load %"Array<i32>"*, %"Array<i32>"** %grown, align 8
  store %"Array<i32>"* %grown23, %"Array<i32>"** %attr22, align 8
  %self24 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Array<i32>>.clear"(%"Array<Array<i32>>"* %0) {
entry:
  %self = alloca %"Array<Array<i32>>"*, align 8
  store %"Array<Array<i32>>"* %0, %"Array<Array<i32>>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  %self6 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self6, i32 0, i32 0
  %attr8 = load %"Array<i32>"*, %"Array<i32>"** %attr7, align 8
  %self9 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %self9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %access = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %attr8, i32 %attr11
  call void @operator.clean(%"Array<i32>"* %access)
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %access, align 8
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i1 @operator.in.2(%"Array<Array<i32>>"* %0, i32* %1, %"Array<i32>"* %2) {
entry:
  %list = alloca %"Array<Array<i32>>"*, align 8
  %i = alloca i32*, align 8
  %item = alloca %"Array<i32>"*, align 8
  %copy = alloca %"Array<i32>", align 8
  store %"Array<Array<i32>>"* %0, %"Array<Array<i32>>"** %list, align 8
  store i32* %1, i32** %i, align 8
  store %"Array<i32>"* %2, %"Array<i32>"** %item, align 8
  %i1 = load i32*, i32** %i, align 8
  %i2 = load i32, i32* %i1, align 4
  %list3 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %list3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %i2, %attr4
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %item5 = load %"Array<i32>"*, %"Array<i32>"** %item, align 8
  %list6 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %list, align 8
  %attr7 = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %list6, i32 0, i32 0
  %attr8 = load %"Array<i32>"*, %"Array<i32>"** %attr7, align 8
  %i9 = load i32*, i32** %i, align 8
  %i10 = load i32, i32* %i9, align 4
  %access = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %attr8, i32 %i10
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %copy, align 8
  call void @"operator="(%"Array<i32>"* %copy, %"Array<i32>"* %access)
  %copy11 = load %"Array<i32>", %"Array<i32>"* %copy, align 8
  call void @operator.clean(%"Array<i32>"* %item5)
  store %"Array<i32>" %copy11, %"Array<i32>"* %item5, align 8
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32*, i32** %i, align 8
  %i14 = load i32, i32* %i13, align 4
  %4 = add i32 %i14, 1
  store i32 %4, i32* %i12, align 4
  ret i1 true
}

define void @operator.clean.3(%"Array<Array<i32>>"* %0) {
entry:
  %list = alloca %"Array<Array<i32>>"*, align 8
  store %"Array<Array<i32>>"* %0, %"Array<Array<i32>>"** %list, align 8
  %list1 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %list, align 8
  call void @"Array<Array<i32>>.clear"(%"Array<Array<i32>>"* %list1)
  %list2 = load %"Array<Array<i32>>"*, %"Array<Array<i32>>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Array<i32>>", %"Array<Array<i32>>"* %list2, i32 0, i32 0
  %attr3 = load %"Array<i32>"*, %"Array<i32>"** %attr, align 8
  %1 = bitcast %"Array<i32>"* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

define void @"Array<Room>.push"(%"Array<Room>"* %0, %Room %1) {
entry:
  %self = alloca %"Array<Room>"*, align 8
  %value = alloca %Room, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %self, align 8
  store %Room %1, %Room* %value, align 4
  %self1 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %self7 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Room>.reserve"(%"Array<Room>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self10, i32 0, i32 0
  %attr12 = load %Room*, %Room** %attr11, align 8
  %self13 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Room, %Room* %attr12, i32 %attr15
  %value16 = load %Room, %Room* %value, align 4
  store %Room %value16, %Room* %access, align 4
  %self17 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Room>.reserve"(%"Array<Room>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Room>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Room*, align 8
  %used = alloca i64, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64))
  %5 = bitcast i8* %4 to %Room*
  store %Room* %5, %Room** %grown, align 8
  %self6 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Room*, %Room** %grown, align 8
  %9 = bitcast %Room* %grown13 to i8*
  %self14 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self14, i32 0, i32 0
  %attr16 = load %Room*, %Room** %attr15, align 8
  %10 = bitcast %Room* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self18, i32 0, i32 0
  %attr20 = load %Room*, %Room** %attr19, align 8
  %12 = bitcast %Room* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self21, i32 0, i32 0
  %grown23 = load %Room*, %Room** %grown, align 8
  store %Room* %grown23, %Room** %attr22, align 8
  %self24 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Room>.clear"(%"Array<Room>"* %0) {
entry:
  %self = alloca %"Array<Room>"*, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @"Array<Room>.size"(%"Array<Room>"* %0) {
entry:
  %self = alloca %"Array<Room>"*, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %self, align 8
  %self1 = load %"Array<Room>"*, %"Array<Room>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define %Room* @"operator[]"(%"Array<Room>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Room>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Room>"* %0, %"Array<Room>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Room>"*, %"Array<Room>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %list1, i32 0, i32 0
  %attr2 = load %Room*, %Room** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Room, %Room* %attr2, i32 %index3
  ret %Room* %access
}

define i1 @operator.in.4(%"Array<Room>"* %0, i32* %1, %Room* %2) {
entry:
  %list = alloca %"Array<Room>"*, align 8
  %i = alloca i32*, align 8
  %item = alloca %Room*, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %list, align 8
  store i32* %1, i32** %i, align 8
  store %Room* %2, %Room** %item, align 8
  %i1 = load i32*, i32** %i, align 8
  %i2 = load i32, i32* %i1, align 4
  %list3 = load %"Array<Room>"*, %"Array<Room>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %list3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %i2, %attr4
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %item5 = load %Room*, %Room** %item, align 8
  %list6 = load %"Array<Room>"*, %"Array<Room>"** %list, align 8
  %attr7 = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %list6, i32 0, i32 0
  %attr8 = load %Room*, %Room** %attr7, align 8
  %i9 = load i32*, i32** %i, align 8
  %i10 = load i32, i32* %i9, align 4
  %access = getelementptr inbounds %Room, %Room* %attr8, i32 %i10
  %access11 = load %Room, %Room* %access, align 4
  store %Room %access11, %Room* %item5, align 4
  %i12 = load i32*, i32** %i, align 8
  %i13 = load i32*, i32** %i, align 8
  %i14 = load i32, i32* %i13, align 4
  %4 = add i32 %i14, 1
  store i32 %4, i32* %i12, align 4
  ret i1 true
}

define void @operator.clean.5(%"Array<Room>"* %0) {
entry:
  %list = alloca %"Array<Room>"*, align 8
  store %"Array<Room>"* %0, %"Array<Room>"** %list, align 8
  %list1 = load %"Array<Room>"*, %"Array<Room>"** %list, align 8
  call void @"Array<Room>.clear"(%"Array<Room>"* %list1)
  %list2 = load %"Array<Room>"*, %"Array<Room>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Room>", %"Array<Room>"* %list2, i32 0, i32 0
  %attr3 = load %Room*, %Room** %attr, align 8
  %1 = bitcast %Room* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 139 — mod: an enum inside a module, read as mod::Enum::VARIANT

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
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
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 140 — mod: a pub static method on a struct inside a module

```llvm
%Point = type { i32 }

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

define %Point @Point.create(i32 %0) {
entry:
  %v = alloca i32, align 4
  %p = alloca %Point, align 8
  store i32 %0, i32* %v, align 4
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %v1 = load i32, i32* %v, align 4
  store i32 %v1, i32* %attr, align 4
  %p2 = load %Point, %Point* %p, align 4
  ret %Point %p2
}

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  %0 = call %Point @Point.create(i32 3)
  store %Point %0, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 141 — unic: utf-8 char literals, printed as utf-8

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [27 x i8] c"%s%s%s%s%s%s%s%s%s%s%s%s%s\00", align 1
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1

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
  %a = alloca i21, align 4
  %e = alloca i21, align 4
  %bay = alloca i21, align 4
  %wave = alloca i21, align 4
  %shell = alloca i21, align 4
  %octopus = alloca i21, align 4
  %0 = alloca [5 x i8], align 1
  %1 = alloca [5 x i8], align 1
  %2 = alloca [5 x i8], align 1
  %3 = alloca [5 x i8], align 1
  %4 = alloca [5 x i8], align 1
  %5 = alloca [5 x i8], align 1
  store i21 97, i21* %a, align 4
  store i21 233, i21* %e, align 4
  store i21 28006, i21* %bay, align 4
  store i21 127754, i21* %wave, align 4
  store i21 128026, i21* %shell, align 4
  store i21 128025, i21* %octopus, align 4
  %a1 = load i21, i21* %a, align 4
  %e2 = load i21, i21* %e, align 4
  %bay3 = load i21, i21* %bay, align 4
  %wave4 = load i21, i21* %wave, align 4
  %shell5 = load i21, i21* %shell, align 4
  %octopus6 = load i21, i21* %octopus, align 4
  %6 = sext i21 %a1 to i32
  %7 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  store i8 0, i8* %7, align 1
  %8 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 1
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 2
  store i8 0, i8* %9, align 1
  %10 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %10, align 1
  %11 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 4
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  %13 = icmp slt i32 %6, 128
  br i1 %13, label %then, label %elif

then:                                             ; preds = %entry
  %14 = sdiv i32 %6, 1
  %15 = add i32 %14, 0
  %letter = getelementptr inbounds i8, i8* %12, i32 0
  %16 = trunc i32 %15 to i8
  store i8 %16, i8* %letter, align 1
  br label %end

elif:                                             ; preds = %entry
  %17 = icmp slt i32 %6, 2048
  br i1 %17, label %then7, label %elif8

then7:                                            ; preds = %elif
  %18 = sdiv i32 %6, 1
  %19 = srem i32 %18, 64
  %20 = add i32 %19, 128
  %letter9 = getelementptr inbounds i8, i8* %12, i32 1
  %21 = trunc i32 %20 to i8
  store i8 %21, i8* %letter9, align 1
  %22 = sdiv i32 %6, 64
  %23 = add i32 %22, 192
  %letter10 = getelementptr inbounds i8, i8* %12, i32 0
  %24 = trunc i32 %23 to i8
  store i8 %24, i8* %letter10, align 1
  br label %end

elif8:                                            ; preds = %elif
  %25 = icmp slt i32 %6, 65536
  br i1 %25, label %then11, label %elif12

then11:                                           ; preds = %elif8
  %26 = sdiv i32 %6, 1
  %27 = srem i32 %26, 64
  %28 = add i32 %27, 128
  %letter13 = getelementptr inbounds i8, i8* %12, i32 2
  %29 = trunc i32 %28 to i8
  store i8 %29, i8* %letter13, align 1
  %30 = sdiv i32 %6, 64
  %31 = srem i32 %30, 64
  %32 = add i32 %31, 128
  %letter14 = getelementptr inbounds i8, i8* %12, i32 1
  %33 = trunc i32 %32 to i8
  store i8 %33, i8* %letter14, align 1
  %34 = sdiv i32 %6, 4096
  %35 = add i32 %34, 224
  %letter15 = getelementptr inbounds i8, i8* %12, i32 0
  %36 = trunc i32 %35 to i8
  store i8 %36, i8* %letter15, align 1
  br label %end

elif12:                                           ; preds = %elif8
  %37 = icmp slt i32 %6, 1114112
  br i1 %37, label %then16, label %end

then16:                                           ; preds = %elif12
  %38 = sdiv i32 %6, 1
  %39 = srem i32 %38, 64
  %40 = add i32 %39, 128
  %letter17 = getelementptr inbounds i8, i8* %12, i32 3
  %41 = trunc i32 %40 to i8
  store i8 %41, i8* %letter17, align 1
  %42 = sdiv i32 %6, 64
  %43 = srem i32 %42, 64
  %44 = add i32 %43, 128
  %letter18 = getelementptr inbounds i8, i8* %12, i32 2
  %45 = trunc i32 %44 to i8
  store i8 %45, i8* %letter18, align 1
  %46 = sdiv i32 %6, 4096
  %47 = srem i32 %46, 64
  %48 = add i32 %47, 128
  %letter19 = getelementptr inbounds i8, i8* %12, i32 1
  %49 = trunc i32 %48 to i8
  store i8 %49, i8* %letter19, align 1
  %50 = sdiv i32 %6, 262144
  %51 = add i32 %50, 240
  %letter20 = getelementptr inbounds i8, i8* %12, i32 0
  %52 = trunc i32 %51 to i8
  store i8 %52, i8* %letter20, align 1
  br label %end

end:                                              ; preds = %then16, %elif12, %then11, %then7, %then
  %53 = sext i21 %e2 to i32
  %54 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  store i8 0, i8* %54, align 1
  %55 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 1
  store i8 0, i8* %55, align 1
  %56 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 2
  store i8 0, i8* %56, align 1
  %57 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 3
  store i8 0, i8* %57, align 1
  %58 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 4
  store i8 0, i8* %58, align 1
  %59 = getelementptr inbounds [5 x i8], [5 x i8]* %1, i32 0, i32 0
  %60 = icmp slt i32 %53, 128
  br i1 %60, label %then22, label %elif23

then22:                                           ; preds = %end
  %61 = sdiv i32 %53, 1
  %62 = add i32 %61, 0
  %letter24 = getelementptr inbounds i8, i8* %59, i32 0
  %63 = trunc i32 %62 to i8
  store i8 %63, i8* %letter24, align 1
  br label %end21

elif23:                                           ; preds = %end
  %64 = icmp slt i32 %53, 2048
  br i1 %64, label %then25, label %elif26

then25:                                           ; preds = %elif23
  %65 = sdiv i32 %53, 1
  %66 = srem i32 %65, 64
  %67 = add i32 %66, 128
  %letter27 = getelementptr inbounds i8, i8* %59, i32 1
  %68 = trunc i32 %67 to i8
  store i8 %68, i8* %letter27, align 1
  %69 = sdiv i32 %53, 64
  %70 = add i32 %69, 192
  %letter28 = getelementptr inbounds i8, i8* %59, i32 0
  %71 = trunc i32 %70 to i8
  store i8 %71, i8* %letter28, align 1
  br label %end21

elif26:                                           ; preds = %elif23
  %72 = icmp slt i32 %53, 65536
  br i1 %72, label %then29, label %elif30

then29:                                           ; preds = %elif26
  %73 = sdiv i32 %53, 1
  %74 = srem i32 %73, 64
  %75 = add i32 %74, 128
  %letter31 = getelementptr inbounds i8, i8* %59, i32 2
  %76 = trunc i32 %75 to i8
  store i8 %76, i8* %letter31, align 1
  %77 = sdiv i32 %53, 64
  %78 = srem i32 %77, 64
  %79 = add i32 %78, 128
  %letter32 = getelementptr inbounds i8, i8* %59, i32 1
  %80 = trunc i32 %79 to i8
  store i8 %80, i8* %letter32, align 1
  %81 = sdiv i32 %53, 4096
  %82 = add i32 %81, 224
  %letter33 = getelementptr inbounds i8, i8* %59, i32 0
  %83 = trunc i32 %82 to i8
  store i8 %83, i8* %letter33, align 1
  br label %end21

elif30:                                           ; preds = %elif26
  %84 = icmp slt i32 %53, 1114112
  br i1 %84, label %then34, label %end21

then34:                                           ; preds = %elif30
  %85 = sdiv i32 %53, 1
  %86 = srem i32 %85, 64
  %87 = add i32 %86, 128
  %letter35 = getelementptr inbounds i8, i8* %59, i32 3
  %88 = trunc i32 %87 to i8
  store i8 %88, i8* %letter35, align 1
  %89 = sdiv i32 %53, 64
  %90 = srem i32 %89, 64
  %91 = add i32 %90, 128
  %letter36 = getelementptr inbounds i8, i8* %59, i32 2
  %92 = trunc i32 %91 to i8
  store i8 %92, i8* %letter36, align 1
  %93 = sdiv i32 %53, 4096
  %94 = srem i32 %93, 64
  %95 = add i32 %94, 128
  %letter37 = getelementptr inbounds i8, i8* %59, i32 1
  %96 = trunc i32 %95 to i8
  store i8 %96, i8* %letter37, align 1
  %97 = sdiv i32 %53, 262144
  %98 = add i32 %97, 240
  %letter38 = getelementptr inbounds i8, i8* %59, i32 0
  %99 = trunc i32 %98 to i8
  store i8 %99, i8* %letter38, align 1
  br label %end21

end21:                                            ; preds = %then34, %elif30, %then29, %then25, %then22
  %100 = sext i21 %bay3 to i32
  %101 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  store i8 0, i8* %101, align 1
  %102 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 1
  store i8 0, i8* %102, align 1
  %103 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 2
  store i8 0, i8* %103, align 1
  %104 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 3
  store i8 0, i8* %104, align 1
  %105 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 4
  store i8 0, i8* %105, align 1
  %106 = getelementptr inbounds [5 x i8], [5 x i8]* %2, i32 0, i32 0
  %107 = icmp slt i32 %100, 128
  br i1 %107, label %then40, label %elif41

then40:                                           ; preds = %end21
  %108 = sdiv i32 %100, 1
  %109 = add i32 %108, 0
  %letter42 = getelementptr inbounds i8, i8* %106, i32 0
  %110 = trunc i32 %109 to i8
  store i8 %110, i8* %letter42, align 1
  br label %end39

elif41:                                           ; preds = %end21
  %111 = icmp slt i32 %100, 2048
  br i1 %111, label %then43, label %elif44

then43:                                           ; preds = %elif41
  %112 = sdiv i32 %100, 1
  %113 = srem i32 %112, 64
  %114 = add i32 %113, 128
  %letter45 = getelementptr inbounds i8, i8* %106, i32 1
  %115 = trunc i32 %114 to i8
  store i8 %115, i8* %letter45, align 1
  %116 = sdiv i32 %100, 64
  %117 = add i32 %116, 192
  %letter46 = getelementptr inbounds i8, i8* %106, i32 0
  %118 = trunc i32 %117 to i8
  store i8 %118, i8* %letter46, align 1
  br label %end39

elif44:                                           ; preds = %elif41
  %119 = icmp slt i32 %100, 65536
  br i1 %119, label %then47, label %elif48

then47:                                           ; preds = %elif44
  %120 = sdiv i32 %100, 1
  %121 = srem i32 %120, 64
  %122 = add i32 %121, 128
  %letter49 = getelementptr inbounds i8, i8* %106, i32 2
  %123 = trunc i32 %122 to i8
  store i8 %123, i8* %letter49, align 1
  %124 = sdiv i32 %100, 64
  %125 = srem i32 %124, 64
  %126 = add i32 %125, 128
  %letter50 = getelementptr inbounds i8, i8* %106, i32 1
  %127 = trunc i32 %126 to i8
  store i8 %127, i8* %letter50, align 1
  %128 = sdiv i32 %100, 4096
  %129 = add i32 %128, 224
  %letter51 = getelementptr inbounds i8, i8* %106, i32 0
  %130 = trunc i32 %129 to i8
  store i8 %130, i8* %letter51, align 1
  br label %end39

elif48:                                           ; preds = %elif44
  %131 = icmp slt i32 %100, 1114112
  br i1 %131, label %then52, label %end39

then52:                                           ; preds = %elif48
  %132 = sdiv i32 %100, 1
  %133 = srem i32 %132, 64
  %134 = add i32 %133, 128
  %letter53 = getelementptr inbounds i8, i8* %106, i32 3
  %135 = trunc i32 %134 to i8
  store i8 %135, i8* %letter53, align 1
  %136 = sdiv i32 %100, 64
  %137 = srem i32 %136, 64
  %138 = add i32 %137, 128
  %letter54 = getelementptr inbounds i8, i8* %106, i32 2
  %139 = trunc i32 %138 to i8
  store i8 %139, i8* %letter54, align 1
  %140 = sdiv i32 %100, 4096
  %141 = srem i32 %140, 64
  %142 = add i32 %141, 128
  %letter55 = getelementptr inbounds i8, i8* %106, i32 1
  %143 = trunc i32 %142 to i8
  store i8 %143, i8* %letter55, align 1
  %144 = sdiv i32 %100, 262144
  %145 = add i32 %144, 240
  %letter56 = getelementptr inbounds i8, i8* %106, i32 0
  %146 = trunc i32 %145 to i8
  store i8 %146, i8* %letter56, align 1
  br label %end39

end39:                                            ; preds = %then52, %elif48, %then47, %then43, %then40
  %147 = sext i21 %wave4 to i32
  %148 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 0
  store i8 0, i8* %148, align 1
  %149 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 1
  store i8 0, i8* %149, align 1
  %150 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 2
  store i8 0, i8* %150, align 1
  %151 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 3
  store i8 0, i8* %151, align 1
  %152 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 4
  store i8 0, i8* %152, align 1
  %153 = getelementptr inbounds [5 x i8], [5 x i8]* %3, i32 0, i32 0
  %154 = icmp slt i32 %147, 128
  br i1 %154, label %then58, label %elif59

then58:                                           ; preds = %end39
  %155 = sdiv i32 %147, 1
  %156 = add i32 %155, 0
  %letter60 = getelementptr inbounds i8, i8* %153, i32 0
  %157 = trunc i32 %156 to i8
  store i8 %157, i8* %letter60, align 1
  br label %end57

elif59:                                           ; preds = %end39
  %158 = icmp slt i32 %147, 2048
  br i1 %158, label %then61, label %elif62

then61:                                           ; preds = %elif59
  %159 = sdiv i32 %147, 1
  %160 = srem i32 %159, 64
  %161 = add i32 %160, 128
  %letter63 = getelementptr inbounds i8, i8* %153, i32 1
  %162 = trunc i32 %161 to i8
  store i8 %162, i8* %letter63, align 1
  %163 = sdiv i32 %147, 64
  %164 = add i32 %163, 192
  %letter64 = getelementptr inbounds i8, i8* %153, i32 0
  %165 = trunc i32 %164 to i8
  store i8 %165, i8* %letter64, align 1
  br label %end57

elif62:                                           ; preds = %elif59
  %166 = icmp slt i32 %147, 65536
  br i1 %166, label %then65, label %elif66

then65:                                           ; preds = %elif62
  %167 = sdiv i32 %147, 1
  %168 = srem i32 %167, 64
  %169 = add i32 %168, 128
  %letter67 = getelementptr inbounds i8, i8* %153, i32 2
  %170 = trunc i32 %169 to i8
  store i8 %170, i8* %letter67, align 1
  %171 = sdiv i32 %147, 64
  %172 = srem i32 %171, 64
  %173 = add i32 %172, 128
  %letter68 = getelementptr inbounds i8, i8* %153, i32 1
  %174 = trunc i32 %173 to i8
  store i8 %174, i8* %letter68, align 1
  %175 = sdiv i32 %147, 4096
  %176 = add i32 %175, 224
  %letter69 = getelementptr inbounds i8, i8* %153, i32 0
  %177 = trunc i32 %176 to i8
  store i8 %177, i8* %letter69, align 1
  br label %end57

elif66:                                           ; preds = %elif62
  %178 = icmp slt i32 %147, 1114112
  br i1 %178, label %then70, label %end57

then70:                                           ; preds = %elif66
  %179 = sdiv i32 %147, 1
  %180 = srem i32 %179, 64
  %181 = add i32 %180, 128
  %letter71 = getelementptr inbounds i8, i8* %153, i32 3
  %182 = trunc i32 %181 to i8
  store i8 %182, i8* %letter71, align 1
  %183 = sdiv i32 %147, 64
  %184 = srem i32 %183, 64
  %185 = add i32 %184, 128
  %letter72 = getelementptr inbounds i8, i8* %153, i32 2
  %186 = trunc i32 %185 to i8
  store i8 %186, i8* %letter72, align 1
  %187 = sdiv i32 %147, 4096
  %188 = srem i32 %187, 64
  %189 = add i32 %188, 128
  %letter73 = getelementptr inbounds i8, i8* %153, i32 1
  %190 = trunc i32 %189 to i8
  store i8 %190, i8* %letter73, align 1
  %191 = sdiv i32 %147, 262144
  %192 = add i32 %191, 240
  %letter74 = getelementptr inbounds i8, i8* %153, i32 0
  %193 = trunc i32 %192 to i8
  store i8 %193, i8* %letter74, align 1
  br label %end57

end57:                                            ; preds = %then70, %elif66, %then65, %then61, %then58
  %194 = sext i21 %shell5 to i32
  %195 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 0
  store i8 0, i8* %195, align 1
  %196 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 1
  store i8 0, i8* %196, align 1
  %197 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 2
  store i8 0, i8* %197, align 1
  %198 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 3
  store i8 0, i8* %198, align 1
  %199 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 4
  store i8 0, i8* %199, align 1
  %200 = getelementptr inbounds [5 x i8], [5 x i8]* %4, i32 0, i32 0
  %201 = icmp slt i32 %194, 128
  br i1 %201, label %then76, label %elif77

then76:                                           ; preds = %end57
  %202 = sdiv i32 %194, 1
  %203 = add i32 %202, 0
  %letter78 = getelementptr inbounds i8, i8* %200, i32 0
  %204 = trunc i32 %203 to i8
  store i8 %204, i8* %letter78, align 1
  br label %end75

elif77:                                           ; preds = %end57
  %205 = icmp slt i32 %194, 2048
  br i1 %205, label %then79, label %elif80

then79:                                           ; preds = %elif77
  %206 = sdiv i32 %194, 1
  %207 = srem i32 %206, 64
  %208 = add i32 %207, 128
  %letter81 = getelementptr inbounds i8, i8* %200, i32 1
  %209 = trunc i32 %208 to i8
  store i8 %209, i8* %letter81, align 1
  %210 = sdiv i32 %194, 64
  %211 = add i32 %210, 192
  %letter82 = getelementptr inbounds i8, i8* %200, i32 0
  %212 = trunc i32 %211 to i8
  store i8 %212, i8* %letter82, align 1
  br label %end75

elif80:                                           ; preds = %elif77
  %213 = icmp slt i32 %194, 65536
  br i1 %213, label %then83, label %elif84

then83:                                           ; preds = %elif80
  %214 = sdiv i32 %194, 1
  %215 = srem i32 %214, 64
  %216 = add i32 %215, 128
  %letter85 = getelementptr inbounds i8, i8* %200, i32 2
  %217 = trunc i32 %216 to i8
  store i8 %217, i8* %letter85, align 1
  %218 = sdiv i32 %194, 64
  %219 = srem i32 %218, 64
  %220 = add i32 %219, 128
  %letter86 = getelementptr inbounds i8, i8* %200, i32 1
  %221 = trunc i32 %220 to i8
  store i8 %221, i8* %letter86, align 1
  %222 = sdiv i32 %194, 4096
  %223 = add i32 %222, 224
  %letter87 = getelementptr inbounds i8, i8* %200, i32 0
  %224 = trunc i32 %223 to i8
  store i8 %224, i8* %letter87, align 1
  br label %end75

elif84:                                           ; preds = %elif80
  %225 = icmp slt i32 %194, 1114112
  br i1 %225, label %then88, label %end75

then88:                                           ; preds = %elif84
  %226 = sdiv i32 %194, 1
  %227 = srem i32 %226, 64
  %228 = add i32 %227, 128
  %letter89 = getelementptr inbounds i8, i8* %200, i32 3
  %229 = trunc i32 %228 to i8
  store i8 %229, i8* %letter89, align 1
  %230 = sdiv i32 %194, 64
  %231 = srem i32 %230, 64
  %232 = add i32 %231, 128
  %letter90 = getelementptr inbounds i8, i8* %200, i32 2
  %233 = trunc i32 %232 to i8
  store i8 %233, i8* %letter90, align 1
  %234 = sdiv i32 %194, 4096
  %235 = srem i32 %234, 64
  %236 = add i32 %235, 128
  %letter91 = getelementptr inbounds i8, i8* %200, i32 1
  %237 = trunc i32 %236 to i8
  store i8 %237, i8* %letter91, align 1
  %238 = sdiv i32 %194, 262144
  %239 = add i32 %238, 240
  %letter92 = getelementptr inbounds i8, i8* %200, i32 0
  %240 = trunc i32 %239 to i8
  store i8 %240, i8* %letter92, align 1
  br label %end75

end75:                                            ; preds = %then88, %elif84, %then83, %then79, %then76
  %241 = sext i21 %octopus6 to i32
  %242 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 0
  store i8 0, i8* %242, align 1
  %243 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 1
  store i8 0, i8* %243, align 1
  %244 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 2
  store i8 0, i8* %244, align 1
  %245 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 3
  store i8 0, i8* %245, align 1
  %246 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 4
  store i8 0, i8* %246, align 1
  %247 = getelementptr inbounds [5 x i8], [5 x i8]* %5, i32 0, i32 0
  %248 = icmp slt i32 %241, 128
  br i1 %248, label %then94, label %elif95

then94:                                           ; preds = %end75
  %249 = sdiv i32 %241, 1
  %250 = add i32 %249, 0
  %letter96 = getelementptr inbounds i8, i8* %247, i32 0
  %251 = trunc i32 %250 to i8
  store i8 %251, i8* %letter96, align 1
  br label %end93

elif95:                                           ; preds = %end75
  %252 = icmp slt i32 %241, 2048
  br i1 %252, label %then97, label %elif98

then97:                                           ; preds = %elif95
  %253 = sdiv i32 %241, 1
  %254 = srem i32 %253, 64
  %255 = add i32 %254, 128
  %letter99 = getelementptr inbounds i8, i8* %247, i32 1
  %256 = trunc i32 %255 to i8
  store i8 %256, i8* %letter99, align 1
  %257 = sdiv i32 %241, 64
  %258 = add i32 %257, 192
  %letter100 = getelementptr inbounds i8, i8* %247, i32 0
  %259 = trunc i32 %258 to i8
  store i8 %259, i8* %letter100, align 1
  br label %end93

elif98:                                           ; preds = %elif95
  %260 = icmp slt i32 %241, 65536
  br i1 %260, label %then101, label %elif102

then101:                                          ; preds = %elif98
  %261 = sdiv i32 %241, 1
  %262 = srem i32 %261, 64
  %263 = add i32 %262, 128
  %letter103 = getelementptr inbounds i8, i8* %247, i32 2
  %264 = trunc i32 %263 to i8
  store i8 %264, i8* %letter103, align 1
  %265 = sdiv i32 %241, 64
  %266 = srem i32 %265, 64
  %267 = add i32 %266, 128
  %letter104 = getelementptr inbounds i8, i8* %247, i32 1
  %268 = trunc i32 %267 to i8
  store i8 %268, i8* %letter104, align 1
  %269 = sdiv i32 %241, 4096
  %270 = add i32 %269, 224
  %letter105 = getelementptr inbounds i8, i8* %247, i32 0
  %271 = trunc i32 %270 to i8
  store i8 %271, i8* %letter105, align 1
  br label %end93

elif102:                                          ; preds = %elif98
  %272 = icmp slt i32 %241, 1114112
  br i1 %272, label %then106, label %end93

then106:                                          ; preds = %elif102
  %273 = sdiv i32 %241, 1
  %274 = srem i32 %273, 64
  %275 = add i32 %274, 128
  %letter107 = getelementptr inbounds i8, i8* %247, i32 3
  %276 = trunc i32 %275 to i8
  store i8 %276, i8* %letter107, align 1
  %277 = sdiv i32 %241, 64
  %278 = srem i32 %277, 64
  %279 = add i32 %278, 128
  %letter108 = getelementptr inbounds i8, i8* %247, i32 2
  %280 = trunc i32 %279 to i8
  store i8 %280, i8* %letter108, align 1
  %281 = sdiv i32 %241, 4096
  %282 = srem i32 %281, 64
  %283 = add i32 %282, 128
  %letter109 = getelementptr inbounds i8, i8* %247, i32 1
  %284 = trunc i32 %283 to i8
  store i8 %284, i8* %letter109, align 1
  %285 = sdiv i32 %241, 262144
  %286 = add i32 %285, 240
  %letter110 = getelementptr inbounds i8, i8* %247, i32 0
  %287 = trunc i32 %286 to i8
  store i8 %287, i8* %letter110, align 1
  br label %end93

end93:                                            ; preds = %then106, %elif102, %then101, %then97, %then94
  %288 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %106, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %153, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %200, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %247, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %289 = add i32 %288, 1
  %290 = sext i32 %289 to i64
  %291 = call i8* @malloc(i64 %290)
  %292 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %291, i64 %290, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %106, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8* %153, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i8* %200, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %247, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %291)
  call void @free(i8* %291)
  %e111 = load i21, i21* %e, align 4
  %293 = sext i21 %e111 to i32
  %bay112 = load i21, i21* %bay, align 4
  %294 = sext i21 %bay112 to i32
  %wave113 = load i21, i21* %wave, align 4
  %295 = sext i21 %wave113 to i32
  %296 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %293, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %294, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %295, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %297 = add i32 %296, 1
  %298 = sext i32 %297 to i64
  %299 = call i8* @malloc(i64 %298)
  %300 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %299, i64 %298, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %293, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %294, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %295, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %299)
  call void @free(i8* %299)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 142 — spec: none() is the empty slot in a list of numbers and letters

```llvm
%Num = type { i32, [1 x i32] }
%Num.some = type { i32 }
%Letter = type { i32, [1 x i8] }
%Num.none = type {}
%Letter.some = type { i8 }
%Letter.none = type {}

define i32 @count_none(%Num* %0, i32 %1) {
entry:
  %a = alloca %Num*, align 8
  %n = alloca i32, align 4
  %c = alloca i32, align 4
  %i = alloca i32, align 4
  %n11 = alloca i32*, align 8
  store %Num* %0, %Num** %a, align 8
  store i32 %1, i32* %n, align 4
  store i32 0, i32* %c, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end6, %entry
  %i1 = load i32, i32* %i, align 4
  %n2 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %i1, %n2
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load %Num*, %Num** %a, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds %Num, %Num* %a3, i32 %i4
  %attr = getelementptr inbounds %Num, %Num* %access, i32 0, i32 0
  %attr5 = load i32, i32* %attr, align 4
  %3 = icmp eq i32 %attr5, 1
  br i1 %3, label %then7, label %elif

then7:                                            ; preds = %then
  %c8 = load i32, i32* %c, align 4
  %4 = add i32 %c8, 1
  store i32 %4, i32* %c, align 4
  br label %end6

elif:                                             ; preds = %then
  %5 = icmp eq i32 %attr5, 0
  br i1 %5, label %then9, label %end6

then9:                                            ; preds = %elif
  %attr10 = getelementptr inbounds %Num, %Num* %access, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr10 to %Num.some*
  store i32* null, i32** %n11, align 8
  %attr12 = getelementptr inbounds %Num.some, %Num.some* %6, i32 0, i32 0
  store i32* %attr12, i32** %n11, align 8
  br label %end6

end6:                                             ; preds = %then9, %elif, %then7
  %i13 = load i32, i32* %i, align 4
  %7 = add i32 %i13, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c14 = load i32, i32* %c, align 4
  ret i32 %c14
}

define i32 @main() {
entry:
  %a = alloca %Num*, align 8
  %attr = alloca %Num, align 8
  %attr4 = alloca %Num, align 8
  %attr9 = alloca %Num, align 8
  %attr13 = alloca %Num, align 8
  %attr17 = alloca %Num, align 8
  %0 = alloca [5 x %Num], align 8
  %s = alloca %Letter*, align 8
  %attr22 = alloca %Letter, align 8
  %attr27 = alloca %Letter, align 8
  %attr32 = alloca %Letter, align 8
  %1 = alloca [3 x %Letter], align 8
  %r = alloca i32, align 4
  %c = alloca i8*, align 8
  %c52 = alloca i8*, align 8
  store %Num zeroinitializer, %Num* %attr, align 4
  %attr1 = getelementptr inbounds %Num, %Num* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Num, %Num* %attr, i32 0, i32 1
  %2 = bitcast [1 x i32]* %attr2 to %Num.none*
  %attr3 = load %Num, %Num* %attr, align 4
  store %Num zeroinitializer, %Num* %attr4, align 4
  %attr5 = getelementptr inbounds %Num, %Num* %attr4, i32 0, i32 0
  store i32 0, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Num, %Num* %attr4, i32 0, i32 1
  %3 = bitcast [1 x i32]* %attr6 to %Num.some*
  %attr7 = getelementptr inbounds %Num.some, %Num.some* %3, i32 0, i32 0
  store i32 5, i32* %attr7, align 4
  %attr8 = load %Num, %Num* %attr4, align 4
  store %Num zeroinitializer, %Num* %attr9, align 4
  %attr10 = getelementptr inbounds %Num, %Num* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %Num, %Num* %attr9, i32 0, i32 1
  %4 = bitcast [1 x i32]* %attr11 to %Num.none*
  %attr12 = load %Num, %Num* %attr9, align 4
  store %Num zeroinitializer, %Num* %attr13, align 4
  %attr14 = getelementptr inbounds %Num, %Num* %attr13, i32 0, i32 0
  store i32 1, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %Num, %Num* %attr13, i32 0, i32 1
  %5 = bitcast [1 x i32]* %attr15 to %Num.none*
  %attr16 = load %Num, %Num* %attr13, align 4
  store %Num zeroinitializer, %Num* %attr17, align 4
  %attr18 = getelementptr inbounds %Num, %Num* %attr17, i32 0, i32 0
  store i32 0, i32* %attr18, align 4
  %attr19 = getelementptr inbounds %Num, %Num* %attr17, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr19 to %Num.some*
  %attr20 = getelementptr inbounds %Num.some, %Num.some* %6, i32 0, i32 0
  store i32 7, i32* %attr20, align 4
  %attr21 = load %Num, %Num* %attr17, align 4
  %7 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 0
  store %Num %attr3, %Num* %7, align 4
  %8 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 1
  store %Num %attr8, %Num* %8, align 4
  %9 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 2
  store %Num %attr12, %Num* %9, align 4
  %10 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 3
  store %Num %attr16, %Num* %10, align 4
  %11 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 4
  store %Num %attr21, %Num* %11, align 4
  %12 = getelementptr inbounds [5 x %Num], [5 x %Num]* %0, i32 0, i32 0
  store %Num* %12, %Num** %a, align 8
  store %Letter zeroinitializer, %Letter* %attr22, align 4
  %attr23 = getelementptr inbounds %Letter, %Letter* %attr22, i32 0, i32 0
  store i32 0, i32* %attr23, align 4
  %attr24 = getelementptr inbounds %Letter, %Letter* %attr22, i32 0, i32 1
  %13 = bitcast [1 x i8]* %attr24 to %Letter.some*
  %attr25 = getelementptr inbounds %Letter.some, %Letter.some* %13, i32 0, i32 0
  store i8 97, i8* %attr25, align 1
  %attr26 = load %Letter, %Letter* %attr22, align 4
  store %Letter zeroinitializer, %Letter* %attr27, align 4
  %attr28 = getelementptr inbounds %Letter, %Letter* %attr27, i32 0, i32 0
  store i32 0, i32* %attr28, align 4
  %attr29 = getelementptr inbounds %Letter, %Letter* %attr27, i32 0, i32 1
  %14 = bitcast [1 x i8]* %attr29 to %Letter.some*
  %attr30 = getelementptr inbounds %Letter.some, %Letter.some* %14, i32 0, i32 0
  store i8 98, i8* %attr30, align 1
  %attr31 = load %Letter, %Letter* %attr27, align 4
  store %Letter zeroinitializer, %Letter* %attr32, align 4
  %attr33 = getelementptr inbounds %Letter, %Letter* %attr32, i32 0, i32 0
  store i32 1, i32* %attr33, align 4
  %attr34 = getelementptr inbounds %Letter, %Letter* %attr32, i32 0, i32 1
  %15 = bitcast [1 x i8]* %attr34 to %Letter.none*
  %attr35 = load %Letter, %Letter* %attr32, align 4
  %16 = getelementptr inbounds [3 x %Letter], [3 x %Letter]* %1, i32 0, i32 0
  store %Letter %attr26, %Letter* %16, align 4
  %17 = getelementptr inbounds [3 x %Letter], [3 x %Letter]* %1, i32 0, i32 1
  store %Letter %attr31, %Letter* %17, align 4
  %18 = getelementptr inbounds [3 x %Letter], [3 x %Letter]* %1, i32 0, i32 2
  store %Letter %attr35, %Letter* %18, align 4
  %19 = getelementptr inbounds [3 x %Letter], [3 x %Letter]* %1, i32 0, i32 0
  store %Letter* %19, %Letter** %s, align 8
  %a36 = load %Num*, %Num** %a, align 8
  %20 = call i32 @count_none(%Num* %a36, i32 5)
  %21 = mul i32 %20, 10
  store i32 %21, i32* %r, align 4
  %s37 = load %Letter*, %Letter** %s, align 8
  %access = getelementptr inbounds %Letter, %Letter* %s37, i32 2
  %attr38 = getelementptr inbounds %Letter, %Letter* %access, i32 0, i32 0
  %attr39 = load i32, i32* %attr38, align 4
  %22 = icmp eq i32 %attr39, 1
  br i1 %22, label %then, label %elif

then:                                             ; preds = %entry
  %r40 = load i32, i32* %r, align 4
  %23 = add i32 %r40, 1
  store i32 %23, i32* %r, align 4
  br label %end

elif:                                             ; preds = %entry
  %24 = icmp eq i32 %attr39, 0
  br i1 %24, label %then41, label %end

then41:                                           ; preds = %elif
  %attr42 = getelementptr inbounds %Letter, %Letter* %access, i32 0, i32 1
  %25 = bitcast [1 x i8]* %attr42 to %Letter.some*
  store i8* null, i8** %c, align 8
  %attr43 = getelementptr inbounds %Letter.some, %Letter.some* %25, i32 0, i32 0
  store i8* %attr43, i8** %c, align 8
  br label %end

end:                                              ; preds = %then41, %elif, %then
  %s44 = load %Letter*, %Letter** %s, align 8
  %access45 = getelementptr inbounds %Letter, %Letter* %s44, i32 0
  %attr46 = getelementptr inbounds %Letter, %Letter* %access45, i32 0, i32 0
  %attr47 = load i32, i32* %attr46, align 4
  %26 = icmp eq i32 %attr47, 0
  br i1 %26, label %then49, label %elif50

then49:                                           ; preds = %end
  %attr51 = getelementptr inbounds %Letter, %Letter* %access45, i32 0, i32 1
  %27 = bitcast [1 x i8]* %attr51 to %Letter.some*
  store i8* null, i8** %c52, align 8
  %attr53 = getelementptr inbounds %Letter.some, %Letter.some* %27, i32 0, i32 0
  store i8* %attr53, i8** %c52, align 8
  %r54 = load i32, i32* %r, align 4
  %28 = add i32 %r54, 2
  store i32 %28, i32* %r, align 4
  br label %end48

elif50:                                           ; preds = %end
  %29 = icmp eq i32 %attr47, 1
  br i1 %29, label %then55, label %end48

then55:                                           ; preds = %elif50
  br label %end48

end48:                                            ; preds = %then55, %elif50, %then49
  %r56 = load i32, i32* %r, align 4
  ret i32 %r56
}
```

## 143 — spec: skip none(), count some() odds and evens

```llvm
%Num = type { i32, [1 x i32] }
%Num.some = type { i32 }
%Num.none = type {}

define i32 @count_if(%Num* %0, i32 %1, i1 %2) {
entry:
  %a = alloca %Num*, align 8
  %n = alloca i32, align 4
  %odd = alloca i1, align 1
  %c = alloca i32, align 4
  %i = alloca i32, align 4
  %n10 = alloca i32*, align 8
  %is_odd = alloca i1, align 1
  store %Num* %0, %Num** %a, align 8
  store i32 %1, i32* %n, align 4
  store i1 %2, i1* %odd, align 1
  store i32 0, i32* %c, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end6, %entry
  %i1 = load i32, i32* %i, align 4
  %n2 = load i32, i32* %n, align 4
  %3 = icmp slt i32 %i1, %n2
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %a3 = load %Num*, %Num** %a, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds %Num, %Num* %a3, i32 %i4
  %attr = getelementptr inbounds %Num, %Num* %access, i32 0, i32 0
  %attr5 = load i32, i32* %attr, align 4
  %4 = icmp eq i32 %attr5, 1
  br i1 %4, label %then7, label %elif

then7:                                            ; preds = %then
  br label %end6

elif:                                             ; preds = %then
  %5 = icmp eq i32 %attr5, 0
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %elif
  %attr9 = getelementptr inbounds %Num, %Num* %access, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr9 to %Num.some*
  store i32* null, i32** %n10, align 8
  %attr11 = getelementptr inbounds %Num.some, %Num.some* %6, i32 0, i32 0
  store i32* %attr11, i32** %n10, align 8
  %n12 = load i32*, i32** %n10, align 8
  %n13 = load i32, i32* %n12, align 4
  %7 = srem i32 %n13, 2
  %8 = icmp ne i32 %7, 0
  store i1 %8, i1* %is_odd, align 1
  %is_odd15 = load i1, i1* %is_odd, align 1
  %odd16 = load i1, i1* %odd, align 1
  %9 = icmp eq i1 %is_odd15, %odd16
  br i1 %9, label %then17, label %end14

then17:                                           ; preds = %then8
  %c18 = load i32, i32* %c, align 4
  %10 = add i32 %c18, 1
  store i32 %10, i32* %c, align 4
  br label %end14

end14:                                            ; preds = %then17, %then8
  br label %end6

end6:                                             ; preds = %end14, %elif, %then7
  %i19 = load i32, i32* %i, align 4
  %11 = add i32 %i19, 1
  store i32 %11, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %c20 = load i32, i32* %c, align 4
  ret i32 %c20
}

define i32 @main() {
entry:
  %a = alloca %Num*, align 8
  %attr = alloca %Num, align 8
  %attr4 = alloca %Num, align 8
  %attr9 = alloca %Num, align 8
  %attr14 = alloca %Num, align 8
  %attr19 = alloca %Num, align 8
  %attr24 = alloca %Num, align 8
  %attr29 = alloca %Num, align 8
  %attr34 = alloca %Num, align 8
  %0 = alloca [8 x %Num], align 8
  store %Num zeroinitializer, %Num* %attr, align 4
  %attr1 = getelementptr inbounds %Num, %Num* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Num, %Num* %attr, i32 0, i32 1
  %1 = bitcast [1 x i32]* %attr2 to %Num.none*
  %attr3 = load %Num, %Num* %attr, align 4
  store %Num zeroinitializer, %Num* %attr4, align 4
  %attr5 = getelementptr inbounds %Num, %Num* %attr4, i32 0, i32 0
  store i32 0, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Num, %Num* %attr4, i32 0, i32 1
  %2 = bitcast [1 x i32]* %attr6 to %Num.some*
  %attr7 = getelementptr inbounds %Num.some, %Num.some* %2, i32 0, i32 0
  store i32 1, i32* %attr7, align 4
  %attr8 = load %Num, %Num* %attr4, align 4
  store %Num zeroinitializer, %Num* %attr9, align 4
  %attr10 = getelementptr inbounds %Num, %Num* %attr9, i32 0, i32 0
  store i32 0, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %Num, %Num* %attr9, i32 0, i32 1
  %3 = bitcast [1 x i32]* %attr11 to %Num.some*
  %attr12 = getelementptr inbounds %Num.some, %Num.some* %3, i32 0, i32 0
  store i32 2, i32* %attr12, align 4
  %attr13 = load %Num, %Num* %attr9, align 4
  store %Num zeroinitializer, %Num* %attr14, align 4
  %attr15 = getelementptr inbounds %Num, %Num* %attr14, i32 0, i32 0
  store i32 0, i32* %attr15, align 4
  %attr16 = getelementptr inbounds %Num, %Num* %attr14, i32 0, i32 1
  %4 = bitcast [1 x i32]* %attr16 to %Num.some*
  %attr17 = getelementptr inbounds %Num.some, %Num.some* %4, i32 0, i32 0
  store i32 3, i32* %attr17, align 4
  %attr18 = load %Num, %Num* %attr14, align 4
  store %Num zeroinitializer, %Num* %attr19, align 4
  %attr20 = getelementptr inbounds %Num, %Num* %attr19, i32 0, i32 0
  store i32 0, i32* %attr20, align 4
  %attr21 = getelementptr inbounds %Num, %Num* %attr19, i32 0, i32 1
  %5 = bitcast [1 x i32]* %attr21 to %Num.some*
  %attr22 = getelementptr inbounds %Num.some, %Num.some* %5, i32 0, i32 0
  store i32 4, i32* %attr22, align 4
  %attr23 = load %Num, %Num* %attr19, align 4
  store %Num zeroinitializer, %Num* %attr24, align 4
  %attr25 = getelementptr inbounds %Num, %Num* %attr24, i32 0, i32 0
  store i32 0, i32* %attr25, align 4
  %attr26 = getelementptr inbounds %Num, %Num* %attr24, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr26 to %Num.some*
  %attr27 = getelementptr inbounds %Num.some, %Num.some* %6, i32 0, i32 0
  store i32 5, i32* %attr27, align 4
  %attr28 = load %Num, %Num* %attr24, align 4
  store %Num zeroinitializer, %Num* %attr29, align 4
  %attr30 = getelementptr inbounds %Num, %Num* %attr29, i32 0, i32 0
  store i32 0, i32* %attr30, align 4
  %attr31 = getelementptr inbounds %Num, %Num* %attr29, i32 0, i32 1
  %7 = bitcast [1 x i32]* %attr31 to %Num.some*
  %attr32 = getelementptr inbounds %Num.some, %Num.some* %7, i32 0, i32 0
  store i32 -3, i32* %attr32, align 4
  %attr33 = load %Num, %Num* %attr29, align 4
  store %Num zeroinitializer, %Num* %attr34, align 4
  %attr35 = getelementptr inbounds %Num, %Num* %attr34, i32 0, i32 0
  store i32 1, i32* %attr35, align 4
  %attr36 = getelementptr inbounds %Num, %Num* %attr34, i32 0, i32 1
  %8 = bitcast [1 x i32]* %attr36 to %Num.none*
  %attr37 = load %Num, %Num* %attr34, align 4
  %9 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 0
  store %Num %attr3, %Num* %9, align 4
  %10 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 1
  store %Num %attr8, %Num* %10, align 4
  %11 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 2
  store %Num %attr13, %Num* %11, align 4
  %12 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 3
  store %Num %attr18, %Num* %12, align 4
  %13 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 4
  store %Num %attr23, %Num* %13, align 4
  %14 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 5
  store %Num %attr28, %Num* %14, align 4
  %15 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 6
  store %Num %attr33, %Num* %15, align 4
  %16 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 7
  store %Num %attr37, %Num* %16, align 4
  %17 = getelementptr inbounds [8 x %Num], [8 x %Num]* %0, i32 0, i32 0
  store %Num* %17, %Num** %a, align 8
  %a38 = load %Num*, %Num** %a, align 8
  %18 = call i32 @count_if(%Num* %a38, i32 8, i1 true)
  %19 = mul i32 %18, 10
  %a39 = load %Num*, %Num** %a, align 8
  %20 = call i32 @count_if(%Num* %a39, i32 8, i1 false)
  %21 = add i32 %19, %20
  ret i32 %21
}
```

## 144 — format: values inside {} and ura::filename ura::line

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [4 x i8] c"ura\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [9 x i8] c"test.ura\00"
@str.5 = private global [2 x i8] c":\00"
@str.6 = private global [5 x i8] c" hp \00"
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [1 x i8] zeroinitializer
@0 = private unnamed_addr constant [27 x i8] c"%s%s%s%d%s%d%s%f%s%s%s%c%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.13 = private global [7 x i8] c"name: \00"
@str.14 = private global [3 x i8] c", \00"
@str.15 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1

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
  %hp = alloca i32, align 4
  %name = alloca %String, align 8
  %copy = alloca %String, align 8
  %s = alloca %String, align 8
  %copy4 = alloca %String, align 8
  %bay = alloca i21, align 4
  %0 = alloca [5 x i8], align 1
  store i32 10, i32* %hp, align 4
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.2, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %name, align 8
  %hp2 = load i32, i32* %hp, align 4
  %hp3 = load i32, i32* %hp, align 4
  %1 = icmp eq i32 %hp3, 10
  %2 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 8, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.6, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), double 2.500000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 99, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([27 x i8], [27 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.4, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 8, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.6, i32 0, i32 0), i32 %hp2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), double 2.500000e+00, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 99, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0))
  store %String zeroinitializer, %String* %copy4, align 8
  call void @"operator="(%String* %copy4, i8* %6)
  %copy5 = load %String, %String* %copy4, align 8
  store %String %copy5, %String* %s, align 8
  call void @free(i8* %6)
  %8 = call i8* @"operator$"(%String* %s)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  store i21 28006, i21* %bay, align 4
  %14 = call i8* @"operator$"(%String* %name)
  %bay6 = load i21, i21* %bay, align 4
  %15 = sext i21 %bay6 to i32
  %16 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 1
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 2
  store i8 0, i8* %18, align 1
  %19 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 4
  store i8 0, i8* %20, align 1
  %21 = getelementptr inbounds [5 x i8], [5 x i8]* %0, i32 0, i32 0
  %22 = icmp slt i32 %15, 128
  br i1 %22, label %then, label %elif

then:                                             ; preds = %entry
  %23 = sdiv i32 %15, 1
  %24 = add i32 %23, 0
  %letter = getelementptr inbounds i8, i8* %21, i32 0
  %25 = trunc i32 %24 to i8
  store i8 %25, i8* %letter, align 1
  br label %end

elif:                                             ; preds = %entry
  %26 = icmp slt i32 %15, 2048
  br i1 %26, label %then7, label %elif8

then7:                                            ; preds = %elif
  %27 = sdiv i32 %15, 1
  %28 = srem i32 %27, 64
  %29 = add i32 %28, 128
  %letter9 = getelementptr inbounds i8, i8* %21, i32 1
  %30 = trunc i32 %29 to i8
  store i8 %30, i8* %letter9, align 1
  %31 = sdiv i32 %15, 64
  %32 = add i32 %31, 192
  %letter10 = getelementptr inbounds i8, i8* %21, i32 0
  %33 = trunc i32 %32 to i8
  store i8 %33, i8* %letter10, align 1
  br label %end

elif8:                                            ; preds = %elif
  %34 = icmp slt i32 %15, 65536
  br i1 %34, label %then11, label %elif12

then11:                                           ; preds = %elif8
  %35 = sdiv i32 %15, 1
  %36 = srem i32 %35, 64
  %37 = add i32 %36, 128
  %letter13 = getelementptr inbounds i8, i8* %21, i32 2
  %38 = trunc i32 %37 to i8
  store i8 %38, i8* %letter13, align 1
  %39 = sdiv i32 %15, 64
  %40 = srem i32 %39, 64
  %41 = add i32 %40, 128
  %letter14 = getelementptr inbounds i8, i8* %21, i32 1
  %42 = trunc i32 %41 to i8
  store i8 %42, i8* %letter14, align 1
  %43 = sdiv i32 %15, 4096
  %44 = add i32 %43, 224
  %letter15 = getelementptr inbounds i8, i8* %21, i32 0
  %45 = trunc i32 %44 to i8
  store i8 %45, i8* %letter15, align 1
  br label %end

elif12:                                           ; preds = %elif8
  %46 = icmp slt i32 %15, 1114112
  br i1 %46, label %then16, label %end

then16:                                           ; preds = %elif12
  %47 = sdiv i32 %15, 1
  %48 = srem i32 %47, 64
  %49 = add i32 %48, 128
  %letter17 = getelementptr inbounds i8, i8* %21, i32 3
  %50 = trunc i32 %49 to i8
  store i8 %50, i8* %letter17, align 1
  %51 = sdiv i32 %15, 64
  %52 = srem i32 %51, 64
  %53 = add i32 %52, 128
  %letter18 = getelementptr inbounds i8, i8* %21, i32 2
  %54 = trunc i32 %53 to i8
  store i8 %54, i8* %letter18, align 1
  %55 = sdiv i32 %15, 4096
  %56 = srem i32 %55, 64
  %57 = add i32 %56, 128
  %letter19 = getelementptr inbounds i8, i8* %21, i32 1
  %58 = trunc i32 %57 to i8
  store i8 %58, i8* %letter19, align 1
  %59 = sdiv i32 %15, 262144
  %60 = add i32 %59, 240
  %letter20 = getelementptr inbounds i8, i8* %21, i32 0
  %61 = trunc i32 %60 to i8
  store i8 %61, i8* %letter20, align 1
  br label %end

end:                                              ; preds = %then16, %elif12, %then11, %then7, %then
  %62 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.13, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0), i8* %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %63 = add i32 %62, 1
  %64 = sext i32 %63 to i64
  %65 = call i8* @malloc(i64 %64)
  %66 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %65, i64 %64, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.13, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0), i8* %21, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %65)
  call void @free(i8* %65)
  %67 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %67)
  %68 = bitcast %String* %name to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %68)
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

## 145 — string: assign, size, push, pop and clear

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.5 = private global [6 x i8] c"hello\00"
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1
@4 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@5 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c" \00"
@str.15 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.16 = private global [1 x i8] zeroinitializer
@str.17 = private global [2 x i8] c" \00"
@str.18 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@9 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@10 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define i32 @String.size(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i1 @String.is_empty(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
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

define i8 @String.pop(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %letter = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i8 0, i8* %letter, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %letter3 = load i8, i8* %letter, align 1
  ret i8 %letter3

end:                                              ; preds = %entry
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %2 = sub i32 %attr6, 1
  store i32 %2, i32* %attr5, align 4
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %access = getelementptr inbounds i8, i8* %attr9, i32 %attr12
  %access13 = load i8, i8* %access, align 1
  store i8 %access13, i8* %letter, align 1
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %access20 = getelementptr inbounds i8, i8* %attr16, i32 %attr19
  store i8 0, i8* %access20, align 1
  %letter21 = load i8, i8* %letter, align 1
  ret i8 %letter21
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
  %s = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %s, align 8
  %0 = call i32 @String.size(%String* %s)
  %1 = call i1 @String.is_empty(%String* %s)
  %2 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.5, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  %8 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %8)
  store %String %copy1, %String* %s, align 8
  %9 = call i8* @"operator$"(%String* %s)
  %10 = call i32 @String.size(%String* %s)
  %11 = call i1 @String.is_empty(%String* %s)
  %12 = select i1 %11, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @5, i32 0, i32 0)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  call void @String.push(%String* %s, i8 33)
  %18 = call i8* @"operator$"(%String* %s)
  %19 = call i32 @String.size(%String* %s)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %21 = add i32 %20, 1
  %22 = sext i32 %21 to i64
  %23 = call i8* @malloc(i64 %22)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %23, i64 %22, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %19, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %23)
  call void @free(i8* %23)
  %25 = call i8 @String.pop(%String* %s)
  %26 = call i8* @"operator$"(%String* %s)
  %27 = call i32 @String.size(%String* %s)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %27, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %29 = add i32 %28, 1
  %30 = sext i32 %29 to i64
  %31 = call i8* @malloc(i64 %30)
  %32 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %31, i64 %30, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i8* %26, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %27, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %31)
  call void @free(i8* %31)
  call void @String.clear(%String* %s)
  %33 = call i32 @String.size(%String* %s)
  %34 = call i1 @String.is_empty(%String* %s)
  %35 = select i1 %34, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @10, i32 0, i32 0)
  %36 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.16, i32 0, i32 0), i32 %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %35, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %37 = add i32 %36, 1
  %38 = sext i32 %37 to i64
  %39 = call i8* @malloc(i64 %38)
  %40 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %39, i64 %38, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.16, i32 0, i32 0), i32 %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %35, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %39)
  call void @free(i8* %39)
  %41 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %41)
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

## 146 — crazy: linked list over Array with i32 next links

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [5 x i8] c"sum=\00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  %attr8 = alloca %Node, align 8
  %cur = alloca i32, align 4
  %sum = alloca i32, align 4
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 10, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 20, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  store %Node zeroinitializer, %Node* %attr8, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 0
  store i32 30, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Node, %Node* %attr8, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr11)
  store i32 0, i32* %cur, align 4
  store i32 0, i32* %sum, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %cur12 = load i32, i32* %cur, align 4
  %0 = icmp sge i32 %cur12, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %cur13 = load i32, i32* %cur, align 4
  %1 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %cur13)
  %2 = load %Node, %Node* %1, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %1, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %sum16 = load i32, i32* %sum, align 4
  %3 = add i32 %sum16, %attr15
  store i32 %3, i32* %sum, align 4
  %cur17 = load i32, i32* %cur, align 4
  %4 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %cur17)
  %5 = load %Node, %Node* %4, align 4
  %attr18 = getelementptr inbounds %Node, %Node* %4, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  store i32 %attr19, i32* %cur, align 4
  br label %loop

end:                                              ; preds = %loop
  %sum20 = load i32, i32* %sum, align 4
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %sum20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.1, i32 0, i32 0), i32 %sum20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 0
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 147 — enum: a variant as an array index and in arithmetic

```llvm
%"Array<i32>" = type { i32*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1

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
  %gear = alloca %"Array<i32>", align 8
  store %"Array<i32>" zeroinitializer, %"Array<i32>"* %gear, align 8
  call void @"Array<i32>.push"(%"Array<i32>"* %gear, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %gear, i32 0)
  call void @"Array<i32>.push"(%"Array<i32>"* %gear, i32 0)
  %0 = call i32* @"operator[]"(%"Array<i32>"* %gear, i32 0)
  %1 = load i32, i32* %0, align 4
  store i32 5, i32* %0, align 4
  %2 = call i32* @"operator[]"(%"Array<i32>"* %gear, i32 2)
  %3 = load i32, i32* %2, align 4
  store i32 9, i32* %2, align 4
  %4 = call i32* @"operator[]"(%"Array<i32>"* %gear, i32 0)
  %5 = load i32, i32* %4, align 4
  %6 = load i32, i32* %4, align 4
  %7 = call i32* @"operator[]"(%"Array<i32>"* %gear, i32 2)
  %8 = load i32, i32* %7, align 4
  %9 = load i32, i32* %7, align 4
  %10 = add i32 %6, %9
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  call void @operator.clean(%"Array<i32>"* %gear)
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

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 148 — crazy: binary tree recursion through i32 child links

```llvm
%"Array<Tree>" = type { %Tree*, i32, i32 }
%Tree = type { i32, i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @sum(%"Array<Tree>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %at = alloca i32, align 4
  %t = alloca %Tree*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at3 = load i32, i32* %at, align 4
  %3 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes2, i32 %at3)
  %4 = load %Tree, %Tree* %3, align 4
  store %Tree* %3, %Tree** %t, align 8
  %t4 = load %Tree*, %Tree** %t, align 8
  %attr = getelementptr inbounds %Tree, %Tree* %t4, i32 0, i32 0
  %attr5 = load i32, i32* %attr, align 4
  %nodes6 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t7 = load %Tree*, %Tree** %t, align 8
  %attr8 = getelementptr inbounds %Tree, %Tree* %t7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %5 = call i32 @sum(%"Array<Tree>"* %nodes6, i32 %attr9)
  %6 = add i32 %attr5, %5
  %nodes10 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t11 = load %Tree*, %Tree** %t, align 8
  %attr12 = getelementptr inbounds %Tree, %Tree* %t11, i32 0, i32 2
  %attr13 = load i32, i32* %attr12, align 4
  %7 = call i32 @sum(%"Array<Tree>"* %nodes10, i32 %attr13)
  %8 = add i32 %6, %7
  ret i32 %8
}

define i32 @depth(%"Array<Tree>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %at = alloca i32, align 4
  %t = alloca %Tree*, align 8
  %l = alloca i32, align 4
  %r = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at3 = load i32, i32* %at, align 4
  %3 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes2, i32 %at3)
  %4 = load %Tree, %Tree* %3, align 4
  store %Tree* %3, %Tree** %t, align 8
  %nodes4 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t5 = load %Tree*, %Tree** %t, align 8
  %attr = getelementptr inbounds %Tree, %Tree* %t5, i32 0, i32 1
  %attr6 = load i32, i32* %attr, align 4
  %5 = call i32 @depth(%"Array<Tree>"* %nodes4, i32 %attr6)
  store i32 %5, i32* %l, align 4
  %nodes7 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t8 = load %Tree*, %Tree** %t, align 8
  %attr9 = getelementptr inbounds %Tree, %Tree* %t8, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %6 = call i32 @depth(%"Array<Tree>"* %nodes7, i32 %attr10)
  store i32 %6, i32* %r, align 4
  %l12 = load i32, i32* %l, align 4
  %r13 = load i32, i32* %r, align 4
  %7 = icmp sgt i32 %l12, %r13
  br i1 %7, label %then14, label %end11

then14:                                           ; preds = %end
  %l15 = load i32, i32* %l, align 4
  %8 = add i32 %l15, 1
  ret i32 %8

end11:                                            ; preds = %end
  %r16 = load i32, i32* %r, align 4
  %9 = add i32 %r16, 1
  ret i32 %9
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Tree>", align 8
  %attr = alloca %Tree, align 8
  %attr5 = alloca %Tree, align 8
  %attr10 = alloca %Tree, align 8
  %attr15 = alloca %Tree, align 8
  store %"Array<Tree>" zeroinitializer, %"Array<Tree>"* %nodes, align 8
  store %Tree zeroinitializer, %Tree* %attr, align 4
  %attr1 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 2
  store i32 2, i32* %attr3, align 4
  %attr4 = load %Tree, %Tree* %attr, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr4)
  store %Tree zeroinitializer, %Tree* %attr5, align 4
  %attr6 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 0
  store i32 2, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 1
  store i32 3, i32* %attr7, align 4
  %attr8 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 2
  store i32 -1, i32* %attr8, align 4
  %attr9 = load %Tree, %Tree* %attr5, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr9)
  store %Tree zeroinitializer, %Tree* %attr10, align 4
  %attr11 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 0
  store i32 3, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 1
  store i32 -1, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 2
  store i32 -1, i32* %attr13, align 4
  %attr14 = load %Tree, %Tree* %attr10, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr14)
  store %Tree zeroinitializer, %Tree* %attr15, align 4
  %attr16 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 0
  store i32 4, i32* %attr16, align 4
  %attr17 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 1
  store i32 -1, i32* %attr17, align 4
  %attr18 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 2
  store i32 -1, i32* %attr18, align 4
  %attr19 = load %Tree, %Tree* %attr15, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr19)
  %0 = call i32 @sum(%"Array<Tree>"* %nodes, i32 0)
  %1 = mul i32 %0, 10
  %2 = call i32 @depth(%"Array<Tree>"* %nodes, i32 0)
  %3 = add i32 %1, %2
  call void @operator.clean(%"Array<Tree>"* %nodes)
  ret i32 %3
}

define void @"Array<Tree>.push"(%"Array<Tree>"* %0, %Tree %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %value = alloca %Tree, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store %Tree %1, %Tree* %value, align 4
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %self7 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Tree>.reserve"(%"Array<Tree>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 0
  %attr12 = load %Tree*, %Tree** %attr11, align 8
  %self13 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr12, i32 %attr15
  %value16 = load %Tree, %Tree* %value, align 4
  store %Tree %value16, %Tree* %access, align 4
  %self17 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Tree>.reserve"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Tree*, align 8
  %used = alloca i64, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3))
  %5 = bitcast i8* %4 to %Tree*
  store %Tree* %5, %Tree** %grown, align 8
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Tree*, %Tree** %grown, align 8
  %9 = bitcast %Tree* %grown13 to i8*
  %self14 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self14, i32 0, i32 0
  %attr16 = load %Tree*, %Tree** %attr15, align 8
  %10 = bitcast %Tree* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self18, i32 0, i32 0
  %attr20 = load %Tree*, %Tree** %attr19, align 8
  %12 = bitcast %Tree* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self21, i32 0, i32 0
  %grown23 = load %Tree*, %Tree** %grown, align 8
  store %Tree* %grown23, %Tree** %attr22, align 8
  %self24 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Tree>.clear"(%"Array<Tree>"* %0) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Tree* @"operator[]"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list1, i32 0, i32 0
  %attr2 = load %Tree*, %Tree** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr2, i32 %index3
  ret %Tree* %access
}

define void @operator.clean(%"Array<Tree>"* %0) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  call void @"Array<Tree>.clear"(%"Array<Tree>"* %list1)
  %list2 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list2, i32 0, i32 0
  %attr3 = load %Tree*, %Tree** %attr, align 8
  %1 = bitcast %Tree* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 149 — crazy: search a linked list, -1 when missing

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @find(%"Array<Node>"* %0, i32 %1, i32 %2) {
entry:
  %nodes = alloca %"Array<Node>"*, align 8
  %head = alloca i32, align 4
  %v = alloca i32, align 4
  %i = alloca i32, align 4
  %cur = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %nodes, align 8
  store i32 %1, i32* %head, align 4
  store i32 %2, i32* %v, align 4
  store i32 0, i32* %i, align 4
  %head1 = load i32, i32* %head, align 4
  store i32 %head1, i32* %cur, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %cur2 = load i32, i32* %cur, align 4
  %3 = icmp sge i32 %cur2, 0
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %nodes4 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %cur5 = load i32, i32* %cur, align 4
  %4 = call %Node* @"operator[]"(%"Array<Node>"* %nodes4, i32 %cur5)
  %5 = load %Node, %Node* %4, align 4
  %attr = getelementptr inbounds %Node, %Node* %4, i32 0, i32 0
  %attr6 = load i32, i32* %attr, align 4
  %v7 = load i32, i32* %v, align 4
  %6 = icmp eq i32 %attr6, %v7
  br i1 %6, label %then8, label %end3

then8:                                            ; preds = %then
  %i9 = load i32, i32* %i, align 4
  ret i32 %i9

end3:                                             ; preds = %then
  %nodes10 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %cur11 = load i32, i32* %cur, align 4
  %7 = call %Node* @"operator[]"(%"Array<Node>"* %nodes10, i32 %cur11)
  %8 = load %Node, %Node* %7, align 4
  %attr12 = getelementptr inbounds %Node, %Node* %7, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  store i32 %attr13, i32* %cur, align 4
  %i14 = load i32, i32* %i, align 4
  %9 = add i32 %i14, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret i32 -1
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  %attr8 = alloca %Node, align 8
  %r = alloca i32, align 4
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 5, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 8, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  store %Node zeroinitializer, %Node* %attr8, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 0
  store i32 13, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Node, %Node* %attr8, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr11)
  %0 = call i32 @find(%"Array<Node>"* %nodes, i32 0, i32 13)
  %1 = mul i32 %0, 10
  %2 = call i32 @find(%"Array<Node>"* %nodes, i32 0, i32 8)
  %3 = add i32 %1, %2
  store i32 %3, i32* %r, align 4
  %4 = call i32 @find(%"Array<Node>"* %nodes, i32 0, i32 99)
  %5 = icmp eq i32 %4, -1
  br i1 %5, label %then, label %end

then:                                             ; preds = %entry
  %r12 = load i32, i32* %r, align 4
  %6 = add i32 %r12, 100
  store i32 %6, i32* %r, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %r13 = load i32, i32* %r, align 4
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 %r13
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 150 — crazy: compound assignment through an i32 next link

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @main() {
entry:
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 0, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 -1, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  %0 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 0)
  %1 = load %Node, %Node* %0, align 4
  %attr8 = getelementptr inbounds %Node, %Node* %0, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %2 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %attr9)
  %3 = load %Node, %Node* %2, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %2, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %4 = add i32 %attr11, 5
  store i32 %4, i32* %attr10, align 4
  %5 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 0)
  %6 = load %Node, %Node* %5, align 4
  %attr12 = getelementptr inbounds %Node, %Node* %5, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %7 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %attr13)
  %8 = load %Node, %Node* %7, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %7, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %9 = mul i32 %attr15, 3
  store i32 %9, i32* %attr14, align 4
  %10 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 1)
  %11 = load %Node, %Node* %10, align 4
  %attr16 = getelementptr inbounds %Node, %Node* %10, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  %12 = sub i32 %attr17, 1
  store i32 %12, i32* %attr16, align 4
  %13 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 1)
  %14 = load %Node, %Node* %13, align 4
  %attr18 = getelementptr inbounds %Node, %Node* %13, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 %attr19
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 151 — crazy: method and field chain on Array items

```llvm
%Item = type { i32, i32 }
%"Array<Item>" = type { %Item*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [7 x i8] c"worth \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [15 x i8] c"chained field \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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

define void @Item.show(%Item* %0) {
entry:
  %self = alloca %Item*, align 8
  store %Item* %0, %Item** %self, align 8
  %self1 = load %Item*, %Item** %self, align 8
  %attr = getelementptr inbounds %Item, %Item* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.1, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  %items = alloca %"Array<Item>", align 8
  %attr = alloca %Item, align 8
  %attr4 = alloca %Item, align 8
  %attr8 = alloca %Item, align 8
  store %"Array<Item>" zeroinitializer, %"Array<Item>"* %items, align 8
  store %Item zeroinitializer, %Item* %attr, align 4
  %attr1 = getelementptr inbounds %Item, %Item* %attr, i32 0, i32 0
  store i32 5, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Item, %Item* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Item, %Item* %attr, align 4
  call void @"Array<Item>.push"(%"Array<Item>"* %items, %Item %attr3)
  store %Item zeroinitializer, %Item* %attr4, align 4
  %attr5 = getelementptr inbounds %Item, %Item* %attr4, i32 0, i32 0
  store i32 7, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Item, %Item* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Item, %Item* %attr4, align 4
  call void @"Array<Item>.push"(%"Array<Item>"* %items, %Item %attr7)
  store %Item zeroinitializer, %Item* %attr8, align 4
  %attr9 = getelementptr inbounds %Item, %Item* %attr8, i32 0, i32 0
  store i32 9, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Item, %Item* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Item, %Item* %attr8, align 4
  call void @"Array<Item>.push"(%"Array<Item>"* %items, %Item %attr11)
  %0 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 0)
  %1 = load %Item, %Item* %0, align 4
  call void @Item.show(%Item* %0)
  %2 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 0)
  %3 = load %Item, %Item* %2, align 4
  %attr12 = getelementptr inbounds %Item, %Item* %2, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %4 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 %attr13)
  %5 = load %Item, %Item* %4, align 4
  call void @Item.show(%Item* %4)
  %6 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 1)
  %7 = load %Item, %Item* %6, align 4
  %attr14 = getelementptr inbounds %Item, %Item* %6, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %8 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 %attr15)
  %9 = load %Item, %Item* %8, align 4
  call void @Item.show(%Item* %8)
  %10 = call %Item* @"operator[]"(%"Array<Item>"* %items, i32 2)
  %11 = load %Item, %Item* %10, align 4
  %attr16 = getelementptr inbounds %Item, %Item* %10, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.3, i32 0, i32 0), i32 %attr17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.3, i32 0, i32 0), i32 %attr17, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  call void @operator.clean(%"Array<Item>"* %items)
  ret i32 0
}

define void @"Array<Item>.push"(%"Array<Item>"* %0, %Item %1) {
entry:
  %self = alloca %"Array<Item>"*, align 8
  %value = alloca %Item, align 8
  store %"Array<Item>"* %0, %"Array<Item>"** %self, align 8
  store %Item %1, %Item* %value, align 4
  %self1 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %self7 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Item>.reserve"(%"Array<Item>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self10, i32 0, i32 0
  %attr12 = load %Item*, %Item** %attr11, align 8
  %self13 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Item, %Item* %attr12, i32 %attr15
  %value16 = load %Item, %Item* %value, align 4
  store %Item %value16, %Item* %access, align 4
  %self17 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Item>.reserve"(%"Array<Item>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Item>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Item*, align 8
  %used = alloca i64, align 8
  store %"Array<Item>"* %0, %"Array<Item>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Item*
  store %Item* %5, %Item** %grown, align 8
  %self6 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Item*, %Item** %grown, align 8
  %9 = bitcast %Item* %grown13 to i8*
  %self14 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self14, i32 0, i32 0
  %attr16 = load %Item*, %Item** %attr15, align 8
  %10 = bitcast %Item* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self18, i32 0, i32 0
  %attr20 = load %Item*, %Item** %attr19, align 8
  %12 = bitcast %Item* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self21, i32 0, i32 0
  %grown23 = load %Item*, %Item** %grown, align 8
  store %Item* %grown23, %Item** %attr22, align 8
  %self24 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Item>.clear"(%"Array<Item>"* %0) {
entry:
  %self = alloca %"Array<Item>"*, align 8
  store %"Array<Item>"* %0, %"Array<Item>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Item>"*, %"Array<Item>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Item* @"operator[]"(%"Array<Item>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Item>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Item>"* %0, %"Array<Item>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Item>"*, %"Array<Item>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %list1, i32 0, i32 0
  %attr2 = load %Item*, %Item** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Item, %Item* %attr2, i32 %index3
  ret %Item* %access
}

define void @operator.clean(%"Array<Item>"* %0) {
entry:
  %list = alloca %"Array<Item>"*, align 8
  store %"Array<Item>"* %0, %"Array<Item>"** %list, align 8
  %list1 = load %"Array<Item>"*, %"Array<Item>"** %list, align 8
  call void @"Array<Item>.clear"(%"Array<Item>"* %list1)
  %list2 = load %"Array<Item>"*, %"Array<Item>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Item>", %"Array<Item>"* %list2, i32 0, i32 0
  %attr3 = load %Item*, %Item** %attr, align 8
  %1 = bitcast %Item* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 152 — crazy: bind, read and write through an i32 next link

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c" \00"
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1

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
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  %attr8 = alloca %Node, align 8
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 2, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  store %Node zeroinitializer, %Node* %attr8, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 0
  store i32 3, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Node, %Node* %attr8, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr11)
  %0 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 0)
  %1 = load %Node, %Node* %0, align 4
  %attr12 = getelementptr inbounds %Node, %Node* %0, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %2 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %attr13)
  %3 = load %Node, %Node* %2, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %2, i32 0, i32 0
  store i32 20, i32* %attr14, align 4
  %4 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 1)
  %5 = load %Node, %Node* %4, align 4
  %attr15 = getelementptr inbounds %Node, %Node* %4, i32 0, i32 0
  %attr16 = load i32, i32* %attr15, align 4
  %6 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 2)
  %7 = load %Node, %Node* %6, align 4
  %attr17 = getelementptr inbounds %Node, %Node* %6, i32 0, i32 0
  %attr18 = load i32, i32* %attr17, align 4
  %8 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 1)
  %9 = load %Node, %Node* %8, align 4
  %attr19 = getelementptr inbounds %Node, %Node* %8, i32 0, i32 0
  %attr20 = load i32, i32* %attr19, align 4
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %attr18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %attr20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i32 %attr18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i32 %attr20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 0
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 153 — crazy: linked list walk returns sum plus last*10

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @main() {
entry:
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  %attr8 = alloca %Node, align 8
  %cur = alloca i32, align 4
  %sum = alloca i32, align 4
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 2, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  store %Node zeroinitializer, %Node* %attr8, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 0
  store i32 3, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Node, %Node* %attr8, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr11)
  store i32 0, i32* %cur, align 4
  store i32 0, i32* %sum, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %cur12 = load i32, i32* %cur, align 4
  %0 = icmp sge i32 %cur12, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %cur13 = load i32, i32* %cur, align 4
  %1 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %cur13)
  %2 = load %Node, %Node* %1, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %1, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %sum16 = load i32, i32* %sum, align 4
  %3 = add i32 %sum16, %attr15
  store i32 %3, i32* %sum, align 4
  %cur17 = load i32, i32* %cur, align 4
  %4 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %cur17)
  %5 = load %Node, %Node* %4, align 4
  %attr18 = getelementptr inbounds %Node, %Node* %4, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  store i32 %attr19, i32* %cur, align 4
  br label %loop

end:                                              ; preds = %loop
  %sum20 = load i32, i32* %sum, align 4
  %6 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 2)
  %7 = load %Node, %Node* %6, align 4
  %attr21 = getelementptr inbounds %Node, %Node* %6, i32 0, i32 0
  %attr22 = load i32, i32* %attr21, align 4
  %8 = mul i32 %attr22, 10
  %9 = add i32 %sum20, %8
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 %9
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 154 — crazy: push-front list with Array and i32 head

```llvm
%Lst = type { %"Array<Node>", i32 }
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c" \00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [1 x i8] zeroinitializer
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.4 = private global [2 x i8] c"\0A\00"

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

define void @push(%Lst* %0, i32 %1) {
entry:
  %lst = alloca %Lst*, align 8
  %content = alloca i32, align 4
  %node = alloca %Node, align 8
  %attr = alloca %Node, align 8
  store %Lst* %0, %Lst** %lst, align 8
  store i32 %1, i32* %content, align 4
  store %Node zeroinitializer, %Node* %attr, align 4
  %content1 = load i32, i32* %content, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 %content1, i32* %attr2, align 4
  %lst3 = load %Lst*, %Lst** %lst, align 8
  %attr4 = getelementptr inbounds %Lst, %Lst* %lst3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 %attr5, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr, align 4
  store %Node %attr7, %Node* %node, align 4
  %lst8 = load %Lst*, %Lst** %lst, align 8
  %attr9 = getelementptr inbounds %Lst, %Lst* %lst8, i32 0, i32 0
  %node10 = load %Node, %Node* %node, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %attr9, %Node %node10)
  %lst11 = load %Lst*, %Lst** %lst, align 8
  %attr12 = getelementptr inbounds %Lst, %Lst* %lst11, i32 0, i32 1
  %lst13 = load %Lst*, %Lst** %lst, align 8
  %attr14 = getelementptr inbounds %Lst, %Lst* %lst13, i32 0, i32 0
  %2 = call i32 @"Array<Node>.size"(%"Array<Node>"* %attr14)
  %3 = sub i32 %2, 1
  store i32 %3, i32* %attr12, align 4
  ret void
}

define i32 @main() {
entry:
  %lst = alloca %Lst, align 8
  %cur = alloca i32, align 4
  %first = alloca i1, align 1
  store %Lst zeroinitializer, %Lst* %lst, align 8
  %attr = getelementptr inbounds %Lst, %Lst* %lst, i32 0, i32 1
  store i32 -1, i32* %attr, align 4
  call void @push(%Lst* %lst, i32 1)
  call void @push(%Lst* %lst, i32 2)
  %attr1 = getelementptr inbounds %Lst, %Lst* %lst, i32 0, i32 1
  %attr2 = load i32, i32* %attr1, align 4
  store i32 %attr2, i32* %cur, align 4
  store i1 true, i1* %first, align 1
  br label %loop

loop:                                             ; preds = %end4, %entry
  %cur3 = load i32, i32* %cur, align 4
  %0 = icmp sge i32 %cur3, 0
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %first5 = load i1, i1* %first, align 1
  %1 = xor i1 %first5, true
  br i1 %1, label %then6, label %end4

then6:                                            ; preds = %then
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  br label %end4

end4:                                             ; preds = %then6, %then
  store i1 false, i1* %first, align 1
  %attr7 = getelementptr inbounds %Lst, %Lst* %lst, i32 0, i32 0
  %cur8 = load i32, i32* %cur, align 4
  %2 = call %Node* @"operator[]"(%"Array<Node>"* %attr7, i32 %cur8)
  %3 = load %Node, %Node* %2, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %2, i32 0, i32 0
  %attr10 = load i32, i32* %attr9, align 4
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  %attr11 = getelementptr inbounds %Lst, %Lst* %lst, i32 0, i32 0
  %cur12 = load i32, i32* %cur, align 4
  %9 = call %Node* @"operator[]"(%"Array<Node>"* %attr11, i32 %cur12)
  %10 = load %Node, %Node* %9, align 4
  %attr13 = getelementptr inbounds %Node, %Node* %9, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  store i32 %attr14, i32* %cur, align 4
  br label %loop

end:                                              ; preds = %loop
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %attr15 = getelementptr inbounds %Lst, %Lst* %lst, i32 0, i32 0
  call void @operator.clean(%"Array<Node>"* %attr15)
  ret i32 0
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @"Array<Node>.size"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 155 — crazy: tree walk with a ref out-parameter

```llvm
%"Array<Tree>" = type { %Tree*, i32, i32 }
%Tree = type { i32, i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @walk(%"Array<Tree>"* %0, i32 %1, i32* %2) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %at = alloca i32, align 4
  %count = alloca i32*, align 8
  %t = alloca %Tree*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  store i32* %2, i32** %count, align 8
  %at1 = load i32, i32* %at, align 4
  %3 = icmp slt i32 %at1, 0
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %count2 = load i32*, i32** %count, align 8
  %count3 = load i32, i32* %count2, align 4
  %4 = add i32 %count3, 1
  store i32 %4, i32* %count2, align 4
  %nodes4 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at5 = load i32, i32* %at, align 4
  %5 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes4, i32 %at5)
  %6 = load %Tree, %Tree* %5, align 4
  store %Tree* %5, %Tree** %t, align 8
  %t6 = load %Tree*, %Tree** %t, align 8
  %attr = getelementptr inbounds %Tree, %Tree* %t6, i32 0, i32 0
  %attr7 = load i32, i32* %attr, align 4
  %nodes8 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t9 = load %Tree*, %Tree** %t, align 8
  %attr10 = getelementptr inbounds %Tree, %Tree* %t9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %count12 = load i32*, i32** %count, align 8
  %7 = call i32 @walk(%"Array<Tree>"* %nodes8, i32 %attr11, i32* %count12)
  %8 = add i32 %attr7, %7
  %nodes13 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t14 = load %Tree*, %Tree** %t, align 8
  %attr15 = getelementptr inbounds %Tree, %Tree* %t14, i32 0, i32 2
  %attr16 = load i32, i32* %attr15, align 4
  %count17 = load i32*, i32** %count, align 8
  %9 = call i32 @walk(%"Array<Tree>"* %nodes13, i32 %attr16, i32* %count17)
  %10 = add i32 %8, %9
  ret i32 %10
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Tree>", align 8
  %attr = alloca %Tree, align 8
  %attr5 = alloca %Tree, align 8
  %attr10 = alloca %Tree, align 8
  %n = alloca i32, align 4
  %s = alloca i32, align 4
  store %"Array<Tree>" zeroinitializer, %"Array<Tree>"* %nodes, align 8
  store %Tree zeroinitializer, %Tree* %attr, align 4
  %attr1 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 0
  store i32 5, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 2
  store i32 -1, i32* %attr3, align 4
  %attr4 = load %Tree, %Tree* %attr, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr4)
  store %Tree zeroinitializer, %Tree* %attr5, align 4
  %attr6 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 0
  store i32 6, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 1
  store i32 -1, i32* %attr7, align 4
  %attr8 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 2
  store i32 2, i32* %attr8, align 4
  %attr9 = load %Tree, %Tree* %attr5, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr9)
  store %Tree zeroinitializer, %Tree* %attr10, align 4
  %attr11 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 0
  store i32 7, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 1
  store i32 -1, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 2
  store i32 -1, i32* %attr13, align 4
  %attr14 = load %Tree, %Tree* %attr10, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr14)
  store i32 0, i32* %n, align 4
  %0 = call i32 @walk(%"Array<Tree>"* %nodes, i32 0, i32* %n)
  store i32 %0, i32* %s, align 4
  %s15 = load i32, i32* %s, align 4
  %1 = mul i32 %s15, 10
  %n16 = load i32, i32* %n, align 4
  %2 = add i32 %1, %n16
  call void @operator.clean(%"Array<Tree>"* %nodes)
  ret i32 %2
}

define void @"Array<Tree>.push"(%"Array<Tree>"* %0, %Tree %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %value = alloca %Tree, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store %Tree %1, %Tree* %value, align 4
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %self7 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Tree>.reserve"(%"Array<Tree>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 0
  %attr12 = load %Tree*, %Tree** %attr11, align 8
  %self13 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr12, i32 %attr15
  %value16 = load %Tree, %Tree* %value, align 4
  store %Tree %value16, %Tree* %access, align 4
  %self17 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Tree>.reserve"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Tree*, align 8
  %used = alloca i64, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3))
  %5 = bitcast i8* %4 to %Tree*
  store %Tree* %5, %Tree** %grown, align 8
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Tree*, %Tree** %grown, align 8
  %9 = bitcast %Tree* %grown13 to i8*
  %self14 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self14, i32 0, i32 0
  %attr16 = load %Tree*, %Tree** %attr15, align 8
  %10 = bitcast %Tree* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self18, i32 0, i32 0
  %attr20 = load %Tree*, %Tree** %attr19, align 8
  %12 = bitcast %Tree* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self21, i32 0, i32 0
  %grown23 = load %Tree*, %Tree** %grown, align 8
  store %Tree* %grown23, %Tree** %attr22, align 8
  %self24 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Tree>.clear"(%"Array<Tree>"* %0) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Tree* @"operator[]"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list1, i32 0, i32 0
  %attr2 = load %Tree*, %Tree** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr2, i32 %index3
  ret %Tree* %access
}

define void @operator.clean(%"Array<Tree>"* %0) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  call void @"Array<Tree>.clear"(%"Array<Tree>"* %list1)
  %list2 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list2, i32 0, i32 0
  %attr3 = load %Tree*, %Tree** %attr, align 8
  %1 = bitcast %Tree* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 156 — crazy: print a linked list backwards with recursion

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [1 x i8] zeroinitializer
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [2 x i8] c"\0A\00"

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

define void @print_rev(%"Array<Node>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Node>"*, align 8
  %at = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %nodes3 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %at4 = load i32, i32* %at, align 4
  %3 = call %Node* @"operator[]"(%"Array<Node>"* %nodes3, i32 %at4)
  %4 = load %Node, %Node* %3, align 4
  %attr = getelementptr inbounds %Node, %Node* %3, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  call void @print_rev(%"Array<Node>"* %nodes2, i32 %attr5)
  %nodes6 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %at7 = load i32, i32* %at, align 4
  %5 = call %Node* @"operator[]"(%"Array<Node>"* %nodes6, i32 %at7)
  %6 = load %Node, %Node* %5, align 4
  %attr8 = getelementptr inbounds %Node, %Node* %5, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %attr9, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  ret void
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Node>", align 8
  %attr = alloca %Node, align 8
  %attr4 = alloca %Node, align 8
  %attr8 = alloca %Node, align 8
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store %Node zeroinitializer, %Node* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %attr3 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr3)
  store %Node zeroinitializer, %Node* %attr4, align 4
  %attr5 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 0
  store i32 2, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Node, %Node* %attr4, i32 0, i32 1
  store i32 2, i32* %attr6, align 4
  %attr7 = load %Node, %Node* %attr4, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr7)
  store %Node zeroinitializer, %Node* %attr8, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 0
  store i32 3, i32* %attr9, align 4
  %attr10 = getelementptr inbounds %Node, %Node* %attr8, i32 0, i32 1
  store i32 -1, i32* %attr10, align 4
  %attr11 = load %Node, %Node* %attr8, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr11)
  call void @print_rev(%"Array<Node>"* %nodes, i32 0)
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0))
  %0 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 0)
  %1 = load %Node, %Node* %0, align 4
  %attr12 = getelementptr inbounds %Node, %Node* %0, i32 0, i32 0
  %attr13 = load i32, i32* %attr12, align 4
  %2 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 1)
  %3 = load %Node, %Node* %2, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %2, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %4 = add i32 %attr13, %attr15
  %5 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 2)
  %6 = load %Node, %Node* %5, align 4
  %attr16 = getelementptr inbounds %Node, %Node* %5, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  %7 = add i32 %4, %attr17
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 %7
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)
```

## 157 — crazy: binary search tree with i32 child links

```llvm
%"Array<Tree>" = type { %Tree*, i32, i32 }
%Tree = type { i32, i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @insert(%"Array<Tree>"* %0, i32 %1, i32 %2) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %root = alloca i32, align 4
  %t = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %root, align 4
  store i32 %2, i32* %t, align 4
  %nodes1 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %t2 = load i32, i32* %t, align 4
  %3 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes1, i32 %t2)
  %4 = load %Tree, %Tree* %3, align 4
  %attr = getelementptr inbounds %Tree, %Tree* %3, i32 0, i32 0
  %attr3 = load i32, i32* %attr, align 4
  %nodes4 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root5 = load i32, i32* %root, align 4
  %5 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes4, i32 %root5)
  %6 = load %Tree, %Tree* %5, align 4
  %attr6 = getelementptr inbounds %Tree, %Tree* %5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %7 = icmp slt i32 %attr3, %attr7
  br i1 %7, label %then, label %else

then:                                             ; preds = %entry
  %nodes9 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root10 = load i32, i32* %root, align 4
  %8 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes9, i32 %root10)
  %9 = load %Tree, %Tree* %8, align 4
  %attr11 = getelementptr inbounds %Tree, %Tree* %8, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %10 = icmp slt i32 %attr12, 0
  br i1 %10, label %then13, label %else14

else:                                             ; preds = %entry
  %nodes26 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root27 = load i32, i32* %root, align 4
  %11 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes26, i32 %root27)
  %12 = load %Tree, %Tree* %11, align 4
  %attr28 = getelementptr inbounds %Tree, %Tree* %11, i32 0, i32 2
  %attr29 = load i32, i32* %attr28, align 4
  %13 = icmp slt i32 %attr29, 0
  br i1 %13, label %then30, label %else31

then13:                                           ; preds = %then
  %nodes15 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root16 = load i32, i32* %root, align 4
  %14 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes15, i32 %root16)
  %15 = load %Tree, %Tree* %14, align 4
  %attr17 = getelementptr inbounds %Tree, %Tree* %14, i32 0, i32 1
  %t18 = load i32, i32* %t, align 4
  store i32 %t18, i32* %attr17, align 4
  br label %end8

else14:                                           ; preds = %then
  %nodes19 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes20 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root21 = load i32, i32* %root, align 4
  %16 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes20, i32 %root21)
  %17 = load %Tree, %Tree* %16, align 4
  %attr22 = getelementptr inbounds %Tree, %Tree* %16, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %t24 = load i32, i32* %t, align 4
  call void @insert(%"Array<Tree>"* %nodes19, i32 %attr23, i32 %t24)
  br label %end8

end8:                                             ; preds = %else14, %then13
  br label %end

then30:                                           ; preds = %else
  %nodes32 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root33 = load i32, i32* %root, align 4
  %18 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes32, i32 %root33)
  %19 = load %Tree, %Tree* %18, align 4
  %attr34 = getelementptr inbounds %Tree, %Tree* %18, i32 0, i32 2
  %t35 = load i32, i32* %t, align 4
  store i32 %t35, i32* %attr34, align 4
  br label %end25

else31:                                           ; preds = %else
  %nodes36 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes37 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %root38 = load i32, i32* %root, align 4
  %20 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes37, i32 %root38)
  %21 = load %Tree, %Tree* %20, align 4
  %attr39 = getelementptr inbounds %Tree, %Tree* %20, i32 0, i32 2
  %attr40 = load i32, i32* %attr39, align 4
  %t41 = load i32, i32* %t, align 4
  call void @insert(%"Array<Tree>"* %nodes36, i32 %attr40, i32 %t41)
  br label %end25

end25:                                            ; preds = %else31, %then30
  br label %end

end:                                              ; preds = %end25, %end8
  ret void
}

define i32 @sum(%"Array<Tree>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %at = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at3 = load i32, i32* %at, align 4
  %3 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes2, i32 %at3)
  %4 = load %Tree, %Tree* %3, align 4
  %attr = getelementptr inbounds %Tree, %Tree* %3, i32 0, i32 0
  %attr4 = load i32, i32* %attr, align 4
  %nodes5 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes6 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at7 = load i32, i32* %at, align 4
  %5 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes6, i32 %at7)
  %6 = load %Tree, %Tree* %5, align 4
  %attr8 = getelementptr inbounds %Tree, %Tree* %5, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %7 = call i32 @sum(%"Array<Tree>"* %nodes5, i32 %attr9)
  %8 = add i32 %attr4, %7
  %nodes10 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes11 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at12 = load i32, i32* %at, align 4
  %9 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes11, i32 %at12)
  %10 = load %Tree, %Tree* %9, align 4
  %attr13 = getelementptr inbounds %Tree, %Tree* %9, i32 0, i32 2
  %attr14 = load i32, i32* %attr13, align 4
  %11 = call i32 @sum(%"Array<Tree>"* %nodes10, i32 %attr14)
  %12 = add i32 %8, %11
  ret i32 %12
}

define i32 @depth(%"Array<Tree>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Tree>"*, align 8
  %at = alloca i32, align 4
  %l = alloca i32, align 4
  %r = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes3 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at4 = load i32, i32* %at, align 4
  %3 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes3, i32 %at4)
  %4 = load %Tree, %Tree* %3, align 4
  %attr = getelementptr inbounds %Tree, %Tree* %3, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %5 = call i32 @depth(%"Array<Tree>"* %nodes2, i32 %attr5)
  store i32 %5, i32* %l, align 4
  %nodes6 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %nodes7 = load %"Array<Tree>"*, %"Array<Tree>"** %nodes, align 8
  %at8 = load i32, i32* %at, align 4
  %6 = call %Tree* @"operator[]"(%"Array<Tree>"* %nodes7, i32 %at8)
  %7 = load %Tree, %Tree* %6, align 4
  %attr9 = getelementptr inbounds %Tree, %Tree* %6, i32 0, i32 2
  %attr10 = load i32, i32* %attr9, align 4
  %8 = call i32 @depth(%"Array<Tree>"* %nodes6, i32 %attr10)
  store i32 %8, i32* %r, align 4
  %l12 = load i32, i32* %l, align 4
  %r13 = load i32, i32* %r, align 4
  %9 = icmp sgt i32 %l12, %r13
  br i1 %9, label %then14, label %end11

then14:                                           ; preds = %end
  %l15 = load i32, i32* %l, align 4
  %10 = add i32 %l15, 1
  ret i32 %10

end11:                                            ; preds = %end
  %r16 = load i32, i32* %r, align 4
  %11 = add i32 %r16, 1
  ret i32 %11
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Tree>", align 8
  %attr = alloca %Tree, align 8
  %attr5 = alloca %Tree, align 8
  %attr10 = alloca %Tree, align 8
  %attr15 = alloca %Tree, align 8
  %attr20 = alloca %Tree, align 8
  store %"Array<Tree>" zeroinitializer, %"Array<Tree>"* %nodes, align 8
  store %Tree zeroinitializer, %Tree* %attr, align 4
  %attr1 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 0
  store i32 50, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 1
  store i32 -1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Tree, %Tree* %attr, i32 0, i32 2
  store i32 -1, i32* %attr3, align 4
  %attr4 = load %Tree, %Tree* %attr, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr4)
  store %Tree zeroinitializer, %Tree* %attr5, align 4
  %attr6 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 0
  store i32 30, i32* %attr6, align 4
  %attr7 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 1
  store i32 -1, i32* %attr7, align 4
  %attr8 = getelementptr inbounds %Tree, %Tree* %attr5, i32 0, i32 2
  store i32 -1, i32* %attr8, align 4
  %attr9 = load %Tree, %Tree* %attr5, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr9)
  store %Tree zeroinitializer, %Tree* %attr10, align 4
  %attr11 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 0
  store i32 70, i32* %attr11, align 4
  %attr12 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 1
  store i32 -1, i32* %attr12, align 4
  %attr13 = getelementptr inbounds %Tree, %Tree* %attr10, i32 0, i32 2
  store i32 -1, i32* %attr13, align 4
  %attr14 = load %Tree, %Tree* %attr10, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr14)
  store %Tree zeroinitializer, %Tree* %attr15, align 4
  %attr16 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 0
  store i32 20, i32* %attr16, align 4
  %attr17 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 1
  store i32 -1, i32* %attr17, align 4
  %attr18 = getelementptr inbounds %Tree, %Tree* %attr15, i32 0, i32 2
  store i32 -1, i32* %attr18, align 4
  %attr19 = load %Tree, %Tree* %attr15, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr19)
  store %Tree zeroinitializer, %Tree* %attr20, align 4
  %attr21 = getelementptr inbounds %Tree, %Tree* %attr20, i32 0, i32 0
  store i32 40, i32* %attr21, align 4
  %attr22 = getelementptr inbounds %Tree, %Tree* %attr20, i32 0, i32 1
  store i32 -1, i32* %attr22, align 4
  %attr23 = getelementptr inbounds %Tree, %Tree* %attr20, i32 0, i32 2
  store i32 -1, i32* %attr23, align 4
  %attr24 = load %Tree, %Tree* %attr20, align 4
  call void @"Array<Tree>.push"(%"Array<Tree>"* %nodes, %Tree %attr24)
  call void @insert(%"Array<Tree>"* %nodes, i32 0, i32 1)
  call void @insert(%"Array<Tree>"* %nodes, i32 0, i32 2)
  call void @insert(%"Array<Tree>"* %nodes, i32 0, i32 3)
  call void @insert(%"Array<Tree>"* %nodes, i32 0, i32 4)
  %0 = call i32 @sum(%"Array<Tree>"* %nodes, i32 0)
  %1 = call i32 @depth(%"Array<Tree>"* %nodes, i32 0)
  %2 = add i32 %0, %1
  call void @operator.clean(%"Array<Tree>"* %nodes)
  ret i32 %2
}

define void @"Array<Tree>.push"(%"Array<Tree>"* %0, %Tree %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %value = alloca %Tree, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store %Tree %1, %Tree* %value, align 4
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %self7 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Tree>.reserve"(%"Array<Tree>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 0
  %attr12 = load %Tree*, %Tree** %attr11, align 8
  %self13 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr12, i32 %attr15
  %value16 = load %Tree, %Tree* %value, align 4
  store %Tree %value16, %Tree* %access, align 4
  %self17 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Tree>.reserve"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Tree*, align 8
  %used = alloca i64, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3))
  %5 = bitcast i8* %4 to %Tree*
  store %Tree* %5, %Tree** %grown, align 8
  %self6 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 3)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Tree*, %Tree** %grown, align 8
  %9 = bitcast %Tree* %grown13 to i8*
  %self14 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self14, i32 0, i32 0
  %attr16 = load %Tree*, %Tree** %attr15, align 8
  %10 = bitcast %Tree* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self18, i32 0, i32 0
  %attr20 = load %Tree*, %Tree** %attr19, align 8
  %12 = bitcast %Tree* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self21, i32 0, i32 0
  %grown23 = load %Tree*, %Tree** %grown, align 8
  store %Tree* %grown23, %Tree** %attr22, align 8
  %self24 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Tree>.clear"(%"Array<Tree>"* %0) {
entry:
  %self = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Tree>"*, %"Array<Tree>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Tree* @"operator[]"(%"Array<Tree>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list1, i32 0, i32 0
  %attr2 = load %Tree*, %Tree** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Tree, %Tree* %attr2, i32 %index3
  ret %Tree* %access
}

define void @operator.clean(%"Array<Tree>"* %0) {
entry:
  %list = alloca %"Array<Tree>"*, align 8
  store %"Array<Tree>"* %0, %"Array<Tree>"** %list, align 8
  %list1 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  call void @"Array<Tree>.clear"(%"Array<Tree>"* %list1)
  %list2 = load %"Array<Tree>"*, %"Array<Tree>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Tree>", %"Array<Tree>"* %list2, i32 0, i32 0
  %attr3 = load %Tree*, %Tree** %attr, align 8
  %1 = bitcast %Tree* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 158 — crazy: a linked list built in an Array loop

```llvm
%"Array<Node>" = type { %Node*, i32, i32 }
%Node = type { i32, i32 }

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define i32 @length(%"Array<Node>"* %0, i32 %1) {
entry:
  %nodes = alloca %"Array<Node>"*, align 8
  %at = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %nodes, align 8
  store i32 %1, i32* %at, align 4
  %at1 = load i32, i32* %at, align 4
  %2 = icmp slt i32 %at1, 0
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %nodes2 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %nodes3 = load %"Array<Node>"*, %"Array<Node>"** %nodes, align 8
  %at4 = load i32, i32* %at, align 4
  %3 = call %Node* @"operator[]"(%"Array<Node>"* %nodes3, i32 %at4)
  %4 = load %Node, %Node* %3, align 4
  %attr = getelementptr inbounds %Node, %Node* %3, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %5 = call i32 @length(%"Array<Node>"* %nodes2, i32 %attr5)
  %6 = add i32 1, %5
  ret i32 %6
}

define i32 @main() {
entry:
  %nodes = alloca %"Array<Node>", align 8
  %i = alloca i32, align 4
  %nxt = alloca i32, align 4
  %attr = alloca %Node, align 8
  %third = alloca i32, align 4
  store %"Array<Node>" zeroinitializer, %"Array<Node>"* %nodes, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end2, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  store i32 -1, i32* %nxt, align 4
  %i3 = load i32, i32* %i, align 4
  %1 = icmp slt i32 %i3, 2
  br i1 %1, label %then4, label %end2

then4:                                            ; preds = %then
  %i5 = load i32, i32* %i, align 4
  %2 = add i32 %i5, 1
  store i32 %2, i32* %nxt, align 4
  br label %end2

end2:                                             ; preds = %then4, %then
  store %Node zeroinitializer, %Node* %attr, align 4
  %i6 = load i32, i32* %i, align 4
  %3 = add i32 %i6, 1
  %4 = mul i32 %3, 10
  %attr7 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 0
  store i32 %4, i32* %attr7, align 4
  %nxt8 = load i32, i32* %nxt, align 4
  %attr9 = getelementptr inbounds %Node, %Node* %attr, i32 0, i32 1
  store i32 %nxt8, i32* %attr9, align 4
  %attr10 = load %Node, %Node* %attr, align 4
  call void @"Array<Node>.push"(%"Array<Node>"* %nodes, %Node %attr10)
  %i11 = load i32, i32* %i, align 4
  %5 = add i32 %i11, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %6 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 0)
  %7 = load %Node, %Node* %6, align 4
  %attr12 = getelementptr inbounds %Node, %Node* %6, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %8 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %attr13)
  %9 = load %Node, %Node* %8, align 4
  %attr14 = getelementptr inbounds %Node, %Node* %8, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %10 = call %Node* @"operator[]"(%"Array<Node>"* %nodes, i32 %attr15)
  %11 = load %Node, %Node* %10, align 4
  %attr16 = getelementptr inbounds %Node, %Node* %10, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  store i32 %attr17, i32* %third, align 4
  %12 = call i32 @length(%"Array<Node>"* %nodes, i32 0)
  %third18 = load i32, i32* %third, align 4
  %13 = add i32 %12, %third18
  call void @operator.clean(%"Array<Node>"* %nodes)
  ret i32 %13
}

define void @"Array<Node>.push"(%"Array<Node>"* %0, %Node %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %value = alloca %Node, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store %Node %1, %Node* %value, align 4
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %self7 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<Node>.reserve"(%"Array<Node>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 0
  %attr12 = load %Node*, %Node** %attr11, align 8
  %self13 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds %Node, %Node* %attr12, i32 %attr15
  %value16 = load %Node, %Node* %value, align 4
  store %Node %value16, %Node* %access, align 4
  %self17 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<Node>.reserve"(%"Array<Node>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca %Node*, align 8
  %used = alloca i64, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self2, i32 0, i32 2
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sle i32 %capacity1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = sext i32 %capacity4 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  %5 = bitcast i8* %4 to %Node*
  store %Node* %5, %Node** %grown, align 8
  %self6 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %6 = icmp sgt i32 %attr8, 0
  br i1 %6, label %then9, label %end5

then9:                                            ; preds = %end
  %self10 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %7 = sext i32 %attr12 to i64
  %8 = mul i64 %7, mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2)
  store i64 %8, i64* %used, align 8
  %grown13 = load %Node*, %Node** %grown, align 8
  %9 = bitcast %Node* %grown13 to i8*
  %self14 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr15 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self14, i32 0, i32 0
  %attr16 = load %Node*, %Node** %attr15, align 8
  %10 = bitcast %Node* %attr16 to i8*
  %used17 = load i64, i64* %used, align 8
  %11 = call i8* @memcpy(i8* %9, i8* %10, i64 %used17)
  br label %end5

end5:                                             ; preds = %then9, %end
  %self18 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self18, i32 0, i32 0
  %attr20 = load %Node*, %Node** %attr19, align 8
  %12 = bitcast %Node* %attr20 to i8*
  call void @free(i8* %12)
  %self21 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self21, i32 0, i32 0
  %grown23 = load %Node*, %Node** %grown, align 8
  store %Node* %grown23, %Node** %attr22, align 8
  %self24 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr25 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self24, i32 0, i32 2
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<Node>.clear"(%"Array<Node>"* %0) {
entry:
  %self = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %self, align 8
  br label %loop

loop:                                             ; preds = %then, %entry
  %self1 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sgt i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %self3 = load %"Array<Node>"*, %"Array<Node>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = sub i32 %attr5, 1
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %Node* @"operator[]"(%"Array<Node>"* %0, i32 %1) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  %index = alloca i32, align 4
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  store i32 %1, i32* %index, align 4
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list1, i32 0, i32 0
  %attr2 = load %Node*, %Node** %attr, align 8
  %index3 = load i32, i32* %index, align 4
  %access = getelementptr inbounds %Node, %Node* %attr2, i32 %index3
  ret %Node* %access
}

define void @operator.clean(%"Array<Node>"* %0) {
entry:
  %list = alloca %"Array<Node>"*, align 8
  store %"Array<Node>"* %0, %"Array<Node>"** %list, align 8
  %list1 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  call void @"Array<Node>.clear"(%"Array<Node>"* %list1)
  %list2 = load %"Array<Node>"*, %"Array<Node>"** %list, align 8
  %attr = getelementptr inbounds %"Array<Node>", %"Array<Node>"* %list2, i32 0, i32 0
  %attr3 = load %Node*, %Node** %attr, align 8
  %1 = bitcast %Node* %attr3 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 159 — string: empty, assign, size and at

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [2 x i8] c" \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@1 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@2 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.5 = private global [6 x i8] c"hello\00"
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c" \00"
@str.9 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1
@4 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@5 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c" \00"
@str.14 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [19 x i8] c"%s%c%s%c%s%d%s%d%s\00", align 1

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

define i8 @String.at(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %index8 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %index8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %value, align 1
  br label %end

end:                                              ; preds = %then, %entry
  %value10 = load i8, i8* %value, align 1
  ret i8 %value10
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

define i1 @String.is_empty(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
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
  %s1 = alloca %String, align 8
  %s2 = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %s1, align 8
  %0 = call i32 @String.size(%String* %s1)
  %1 = call i1 @String.is_empty(%String* %s1)
  %2 = select i1 %1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @2, i32 0, i32 0)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.5, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %s2, align 8
  %8 = call i8* @"operator$"(%String* %s2)
  %9 = call i32 @String.size(%String* %s2)
  %10 = call i1 @String.is_empty(%String* %s2)
  %11 = select i1 %10, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @5, i32 0, i32 0)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %13 = add i32 %12, 1
  %14 = sext i32 %13 to i64
  %15 = call i8* @malloc(i64 %14)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %15, i64 %14, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i32 %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %15)
  call void @free(i8* %15)
  %17 = call i8 @String.at(%String* %s2, i32 0)
  %18 = sext i8 %17 to i32
  %19 = call i8 @String.at(%String* %s2, i32 4)
  %20 = sext i8 %19 to i32
  %21 = call i8 @String.at(%String* %s2, i32 -1)
  %22 = sext i8 %21 to i32
  %23 = call i8 @String.at(%String* %s2, i32 99)
  %24 = sext i8 %23 to i32
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %26 = add i32 %25, 1
  %27 = sext i32 %26 to i64
  %28 = call i8* @malloc(i64 %27)
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %28, i64 %27, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %28)
  call void @free(i8* %28)
  %30 = bitcast %String* %s2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %30)
  %31 = bitcast %String* %s1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %31)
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

## 160 — string: reverse mutates in place

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [6 x i8] c"hello\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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

define void @String.reverse(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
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
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %j24 = load i32, i32* %j, align 4
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %j24
  %tmp26 = load i8, i8* %tmp, align 1
  store i8 %tmp26, i8* %access25, align 1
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
  %s = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %s, align 8
  call void @String.reverse(%String* %s)
  %0 = call i8* @"operator$"(%String* %s)
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i8* %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = bitcast %String* %s to %"Array<char>"*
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

## 161 — string: assign, push, pop, join and clear

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.1 = private global [3 x i8] c"%s\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [4 x i8] c"abc\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.7 = private global [36 x i8] c"hello world this is a longer string\00"
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c" \00"
@str.17 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.18 = private global [1 x i8] zeroinitializer
@str.19 = private global [2 x i8] c" \00"
@str.20 = private global [2 x i8] c" \00"
@str.21 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [15 x i8] c"%s%c%s%s%s%d%s\00", align 1
@str.22 = private global [1 x i8] zeroinitializer
@str.23 = private global [2 x i8] c" \00"
@str.24 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.25 = private global [6 x i8] c"hello\00"
@str.26 = private global [7 x i8] c" world\00"
@str.27 = private global [1 x i8] zeroinitializer
@str.28 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.29 = private global [1 x i8] zeroinitializer
@str.30 = private global [2 x i8] c" \00"
@str.31 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@10 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@11 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define i32 @String.size(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i1 @String.is_empty(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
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

define i8 @String.pop(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %letter = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i8 0, i8* %letter, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %letter3 = load i8, i8* %letter, align 1
  ret i8 %letter3

end:                                              ; preds = %entry
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %2 = sub i32 %attr6, 1
  store i32 %2, i32* %attr5, align 4
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %access = getelementptr inbounds i8, i8* %attr9, i32 %attr12
  %access13 = load i8, i8* %access, align 1
  store i8 %access13, i8* %letter, align 1
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %access20 = getelementptr inbounds i8, i8* %attr16, i32 %attr19
  store i8 0, i8* %access20, align 1
  %letter21 = load i8, i8* %letter, align 1
  ret i8 %letter21
}

define void @String.join(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i2, %count3
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %self4 = load %String*, %String** %self, align 8
  %text5 = load i8*, i8** %text, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %self4, i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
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
  %s = alloca %String, align 8
  %copy = alloca %String, align 8
  %copy2 = alloca %String, align 8
  %copy4 = alloca %String, align 8
  %copy6 = alloca %String, align 8
  %s2 = alloca %String, align 8
  %copy8 = alloca %String, align 8
  %c = alloca i8, align 1
  %c2 = alloca i8, align 1
  %s3 = alloca %String, align 8
  %copy12 = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %s, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator="(%String* %copy2, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.3, i32 0, i32 0))
  %copy3 = load %String, %String* %copy2, align 8
  %0 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %0)
  store %String %copy3, %String* %s, align 8
  %1 = call i8* @"operator$"(%String* %s)
  %2 = call i32 @String.size(%String* %s)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  store %String zeroinitializer, %String* %copy4, align 8
  call void @"operator="(%String* %copy4, i8* getelementptr inbounds ([36 x i8], [36 x i8]* @str.7, i32 0, i32 0))
  %copy5 = load %String, %String* %copy4, align 8
  %8 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %8)
  store %String %copy5, %String* %s, align 8
  %9 = call i8* @"operator$"(%String* %s)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  store %String zeroinitializer, %String* %copy6, align 8
  call void @"operator="(%String* %copy6, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0))
  %copy7 = load %String, %String* %copy6, align 8
  %15 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %15)
  store %String %copy7, %String* %s, align 8
  %16 = call i32 @String.size(%String* %s)
  %17 = call i1 @String.is_empty(%String* %s)
  %18 = select i1 %17, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i8* %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  store %String zeroinitializer, %String* %copy8, align 8
  call void @"operator="(%String* %copy8, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0))
  %copy9 = load %String, %String* %copy8, align 8
  store %String %copy9, %String* %s2, align 8
  call void @String.push(%String* %s2, i8 88)
  call void @String.push(%String* %s2, i8 89)
  call void @String.push(%String* %s2, i8 90)
  %24 = call i8* @"operator$"(%String* %s2)
  %25 = call i32 @String.size(%String* %s2)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i8* %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %25, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %27 = add i32 %26, 1
  %28 = sext i32 %27 to i64
  %29 = call i8* @malloc(i64 %28)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %29, i64 %28, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i8* %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i32 %25, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %29)
  call void @free(i8* %29)
  %31 = call i8 @String.pop(%String* %s2)
  store i8 %31, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %32 = sext i8 %c10 to i32
  %33 = call i8* @"operator$"(%String* %s2)
  %34 = call i32 @String.size(%String* %s2)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  %36 = add i32 %35, 1
  %37 = sext i32 %36 to i64
  %38 = call i8* @malloc(i64 %37)
  %39 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %38, i64 %37, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i32 %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0), i32 %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  call void @io.out(i8* %38)
  call void @free(i8* %38)
  %40 = call i8 @String.pop(%String* %s2)
  %41 = call i8 @String.pop(%String* %s2)
  %42 = call i8 @String.pop(%String* %s2)
  store i8 %42, i8* %c2, align 1
  %c211 = load i8, i8* %c2, align 1
  %43 = sext i8 %c211 to i32
  %44 = call i32 @String.size(%String* %s2)
  %45 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.22, i32 0, i32 0), i32 %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0), i32 %44, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %46 = add i32 %45, 1
  %47 = sext i32 %46 to i64
  %48 = call i8* @malloc(i64 %47)
  %49 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %48, i64 %47, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.22, i32 0, i32 0), i32 %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0), i32 %44, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %48)
  call void @free(i8* %48)
  store %String zeroinitializer, %String* %copy12, align 8
  call void @"operator="(%String* %copy12, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.25, i32 0, i32 0))
  %copy13 = load %String, %String* %copy12, align 8
  store %String %copy13, %String* %s3, align 8
  call void @String.join(%String* %s3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.26, i32 0, i32 0))
  %50 = call i8* @"operator$"(%String* %s3)
  %51 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  %52 = add i32 %51, 1
  %53 = sext i32 %52 to i64
  %54 = call i8* @malloc(i64 %53)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %54, i64 %53, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  call void @io.out(i8* %54)
  call void @free(i8* %54)
  call void @String.clear(%String* %s3)
  %56 = call i32 @String.size(%String* %s3)
  %57 = call i1 @String.is_empty(%String* %s3)
  %58 = select i1 %57, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @11, i32 0, i32 0)
  %59 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i8* %58, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  %60 = add i32 %59, 1
  %61 = sext i32 %60 to i64
  %62 = call i8* @malloc(i64 %61)
  %63 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %62, i64 %61, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0), i8* %58, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  call void @io.out(i8* %62)
  call void @free(i8* %62)
  %64 = bitcast %String* %s3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %64)
  %65 = bitcast %String* %s2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %65)
  %66 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %66)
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

## 162 — string: find, contains, starts_with and ends_with

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.1 = private global [12 x i8] c"hello world\00"
@str.2 = private global [1 x i8] zeroinitializer
@str.3 = private global [6 x i8] c"world\00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [6 x i8] c"hello\00"
@str.7 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [4 x i8] c"xyz\00"
@str.10 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.11 = private global [1 x i8] zeroinitializer
@str.12 = private global [1 x i8] zeroinitializer
@str.13 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [2 x i8] c"d\00"
@str.16 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [6 x i8] c"world\00"
@str.19 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@6 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@7 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.20 = private global [1 x i8] zeroinitializer
@str.21 = private global [4 x i8] c"xyz\00"
@str.22 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@9 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@10 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.23 = private global [1 x i8] zeroinitializer
@str.24 = private global [6 x i8] c"hello\00"
@str.25 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@12 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@13 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.26 = private global [1 x i8] zeroinitializer
@str.27 = private global [6 x i8] c"world\00"
@str.28 = private global [2 x i8] c"\0A\00"
@14 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@15 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@16 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.29 = private global [1 x i8] zeroinitializer
@str.30 = private global [1 x i8] zeroinitializer
@str.31 = private global [2 x i8] c"\0A\00"
@17 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@18 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@19 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.32 = private global [1 x i8] zeroinitializer
@str.33 = private global [6 x i8] c"world\00"
@str.34 = private global [2 x i8] c"\0A\00"
@20 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@21 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@22 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.35 = private global [1 x i8] zeroinitializer
@str.36 = private global [6 x i8] c"hello\00"
@str.37 = private global [2 x i8] c"\0A\00"
@23 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@24 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@25 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.38 = private global [1 x i8] zeroinitializer
@str.39 = private global [2 x i8] c"d\00"
@str.40 = private global [2 x i8] c"\0A\00"
@26 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@27 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@28 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.41 = private global [1 x i8] zeroinitializer
@str.42 = private global [1 x i8] zeroinitializer
@str.43 = private global [2 x i8] c"x\00"
@str.44 = private global [2 x i8] c"\0A\00"
@29 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.45 = private global [1 x i8] zeroinitializer
@str.46 = private global [2 x i8] c"x\00"
@str.47 = private global [2 x i8] c"\0A\00"
@30 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@31 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@32 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.48 = private global [1 x i8] zeroinitializer
@str.49 = private global [1 x i8] zeroinitializer
@str.50 = private global [2 x i8] c"\0A\00"
@33 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@34 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@35 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.51 = private global [1 x i8] zeroinitializer
@str.52 = private global [1 x i8] zeroinitializer
@str.53 = private global [2 x i8] c"\0A\00"
@36 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@37 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@38 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define i32 @String.find(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %4 = icmp eq i32 %needle2, 0
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %needle4 = load i32, i32* %needle, align 4
  %self5 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self5, i32 0, i32 1
  %attr6 = load i32, i32* %attr, align 4
  %5 = icmp sgt i32 %needle4, %attr6
  br i1 %5, label %then7, label %end3

then7:                                            ; preds = %end
  ret i32 -1

end3:                                             ; preds = %end
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end31, %end3
  %i9 = load i32, i32* %i, align 4
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %needle13 = load i32, i32* %needle, align 4
  %6 = sub i32 %attr12, %needle13
  %7 = icmp sle i32 %i9, %6
  br i1 %7, label %then14, label %end8

then14:                                           ; preds = %loop
  store i32 0, i32* %j, align 4
  br label %loop15

loop15:                                           ; preds = %then29, %then14
  %j17 = load i32, i32* %j, align 4
  %needle18 = load i32, i32* %needle, align 4
  %8 = icmp slt i32 %j17, %needle18
  %self19 = load %String*, %String** %self, align 8
  %attr20 = getelementptr inbounds %String, %String* %self19, i32 0, i32 0
  %attr21 = load i8*, i8** %attr20, align 8
  %i22 = load i32, i32* %i, align 4
  %j23 = load i32, i32* %j, align 4
  %9 = add i32 %i22, %j23
  %access = getelementptr inbounds i8, i8* %attr21, i32 %9
  %access24 = load i8, i8* %access, align 1
  %text25 = load i8*, i8** %text, align 8
  %j26 = load i32, i32* %j, align 4
  %access27 = getelementptr inbounds i8, i8* %text25, i32 %j26
  %access28 = load i8, i8* %access27, align 1
  %10 = icmp eq i8 %access24, %access28
  %11 = and i1 %8, %10
  br i1 %11, label %then29, label %end16

then29:                                           ; preds = %loop15
  %j30 = load i32, i32* %j, align 4
  %12 = add i32 %j30, 1
  store i32 %12, i32* %j, align 4
  br label %loop15

end16:                                            ; preds = %loop15
  %j32 = load i32, i32* %j, align 4
  %needle33 = load i32, i32* %needle, align 4
  %13 = icmp eq i32 %j32, %needle33
  br i1 %13, label %then34, label %end31

then34:                                           ; preds = %end16
  %i35 = load i32, i32* %i, align 4
  ret i32 %i35

end31:                                            ; preds = %end16
  %i36 = load i32, i32* %i, align 4
  %14 = add i32 %i36, 1
  store i32 %14, i32* %i, align 4
  br label %loop

end8:                                             ; preds = %loop
  ret i32 -1
}

define i1 @String.contains(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %self1 = load %String*, %String** %self, align 8
  %text2 = load i8*, i8** %text, align 8
  %2 = call i32 @String.find(%String* %self1, i8* %text2)
  %3 = icmp sge i32 %2, 0
  ret i1 %3
}

define i1 @String.starts_with(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %4 = icmp sgt i32 %needle2, %attr4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %end
  %i6 = load i32, i32* %i, align 4
  %needle7 = load i32, i32* %needle, align 4
  %5 = icmp slt i32 %i6, %needle7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %access14 = load i8, i8* %access, align 1
  %text15 = load i8*, i8** %text, align 8
  %i16 = load i32, i32* %i, align 4
  %access17 = getelementptr inbounds i8, i8* %text15, i32 %i16
  %access18 = load i8, i8* %access17, align 1
  %6 = icmp ne i8 %access14, %access18
  br i1 %6, label %then19, label %end9

then19:                                           ; preds = %then8
  ret i1 false

end9:                                             ; preds = %then8
  %i20 = load i32, i32* %i, align 4
  %7 = add i32 %i20, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end5:                                             ; preds = %loop
  ret i1 true
}

define i1 @String.ends_with(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %start = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %4 = icmp sgt i32 %needle2, %attr4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %needle8 = load i32, i32* %needle, align 4
  %5 = sub i32 %attr7, %needle8
  store i32 %5, i32* %start, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end13, %end
  %i10 = load i32, i32* %i, align 4
  %needle11 = load i32, i32* %needle, align 4
  %6 = icmp slt i32 %i10, %needle11
  br i1 %6, label %then12, label %end9

then12:                                           ; preds = %loop
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %start17 = load i32, i32* %start, align 4
  %i18 = load i32, i32* %i, align 4
  %7 = add i32 %start17, %i18
  %access = getelementptr inbounds i8, i8* %attr16, i32 %7
  %access19 = load i8, i8* %access, align 1
  %text20 = load i8*, i8** %text, align 8
  %i21 = load i32, i32* %i, align 4
  %access22 = getelementptr inbounds i8, i8* %text20, i32 %i21
  %access23 = load i8, i8* %access22, align 1
  %8 = icmp ne i8 %access19, %access23
  br i1 %8, label %then24, label %end13

then24:                                           ; preds = %then12
  ret i1 false

end13:                                            ; preds = %then12
  %i25 = load i32, i32* %i, align 4
  %9 = add i32 %i25, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end9:                                             ; preds = %loop
  ret i1 true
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
  %s = alloca %String, align 8
  %copy = alloca %String, align 8
  %empty = alloca %String, align 8
  %copy2 = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.1, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %s, align 8
  %0 = call i32 @String.find(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0))
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = call i32 @String.find(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0))
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i32 %6, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
  %12 = call i32 @String.find(%String* %s, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.9, i32 0, i32 0))
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  %18 = call i32 @String.find(%String* %s, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0))
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %20 = add i32 %19, 1
  %21 = sext i32 %20 to i64
  %22 = call i8* @malloc(i64 %21)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %22, i64 %21, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.11, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %22)
  call void @free(i8* %22)
  %24 = call i32 @String.find(%String* %s, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %26 = add i32 %25, 1
  %27 = sext i32 %26 to i64
  %28 = call i8* @malloc(i64 %27)
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %28, i64 %27, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %28)
  call void @free(i8* %28)
  %30 = call i1 @String.contains(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.18, i32 0, i32 0))
  %31 = select i1 %30, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @7, i32 0, i32 0)
  %32 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i8* %31, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  %33 = add i32 %32, 1
  %34 = sext i32 %33 to i64
  %35 = call i8* @malloc(i64 %34)
  %36 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %35, i64 %34, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i8* %31, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  call void @io.out(i8* %35)
  call void @free(i8* %35)
  %37 = call i1 @String.contains(%String* %s, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.21, i32 0, i32 0))
  %38 = select i1 %37, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @10, i32 0, i32 0)
  %39 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  %40 = add i32 %39, 1
  %41 = sext i32 %40 to i64
  %42 = call i8* @malloc(i64 %41)
  %43 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %42, i64 %41, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %38, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  call void @io.out(i8* %42)
  call void @free(i8* %42)
  %44 = call i1 @String.starts_with(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.24, i32 0, i32 0))
  %45 = select i1 %44, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @13, i32 0, i32 0)
  %46 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0))
  %47 = add i32 %46, 1
  %48 = sext i32 %47 to i64
  %49 = call i8* @malloc(i64 %48)
  %50 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %49, i64 %48, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0))
  call void @io.out(i8* %49)
  call void @free(i8* %49)
  %51 = call i1 @String.starts_with(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.27, i32 0, i32 0))
  %52 = select i1 %51, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @16, i32 0, i32 0)
  %53 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i8* %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  %54 = add i32 %53, 1
  %55 = sext i32 %54 to i64
  %56 = call i8* @malloc(i64 %55)
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %56, i64 %55, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i8* %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  call void @io.out(i8* %56)
  call void @free(i8* %56)
  %58 = call i1 @String.starts_with(%String* %s, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.30, i32 0, i32 0))
  %59 = select i1 %58, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @18, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @19, i32 0, i32 0)
  %60 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  %61 = add i32 %60, 1
  %62 = sext i32 %61 to i64
  %63 = call i8* @malloc(i64 %62)
  %64 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %63, i64 %62, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  call void @io.out(i8* %63)
  call void @free(i8* %63)
  %65 = call i1 @String.ends_with(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.33, i32 0, i32 0))
  %66 = select i1 %65, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @21, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @22, i32 0, i32 0)
  %67 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @20, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %66, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0))
  %68 = add i32 %67, 1
  %69 = sext i32 %68 to i64
  %70 = call i8* @malloc(i64 %69)
  %71 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %70, i64 %69, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @20, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %66, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0))
  call void @io.out(i8* %70)
  call void @free(i8* %70)
  %72 = call i1 @String.ends_with(%String* %s, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.36, i32 0, i32 0))
  %73 = select i1 %72, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @24, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @25, i32 0, i32 0)
  %74 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @23, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.35, i32 0, i32 0), i8* %73, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.37, i32 0, i32 0))
  %75 = add i32 %74, 1
  %76 = sext i32 %75 to i64
  %77 = call i8* @malloc(i64 %76)
  %78 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %77, i64 %76, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @23, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.35, i32 0, i32 0), i8* %73, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.37, i32 0, i32 0))
  call void @io.out(i8* %77)
  call void @free(i8* %77)
  %79 = call i1 @String.ends_with(%String* %s, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.39, i32 0, i32 0))
  %80 = select i1 %79, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @27, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @28, i32 0, i32 0)
  %81 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @26, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.38, i32 0, i32 0), i8* %80, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  %82 = add i32 %81, 1
  %83 = sext i32 %82 to i64
  %84 = call i8* @malloc(i64 %83)
  %85 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %84, i64 %83, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @26, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.38, i32 0, i32 0), i8* %80, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  call void @io.out(i8* %84)
  call void @free(i8* %84)
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator="(%String* %copy2, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.41, i32 0, i32 0))
  %copy3 = load %String, %String* %copy2, align 8
  store %String %copy3, %String* %empty, align 8
  %86 = call i32 @String.find(%String* %empty, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.43, i32 0, i32 0))
  %87 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @29, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %86, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0))
  %88 = add i32 %87, 1
  %89 = sext i32 %88 to i64
  %90 = call i8* @malloc(i64 %89)
  %91 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %90, i64 %89, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @29, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %86, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0))
  call void @io.out(i8* %90)
  call void @free(i8* %90)
  %92 = call i1 @String.contains(%String* %empty, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0))
  %93 = select i1 %92, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @31, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @32, i32 0, i32 0)
  %94 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @30, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.45, i32 0, i32 0), i8* %93, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  %95 = add i32 %94, 1
  %96 = sext i32 %95 to i64
  %97 = call i8* @malloc(i64 %96)
  %98 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %97, i64 %96, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @30, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.45, i32 0, i32 0), i8* %93, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  call void @io.out(i8* %97)
  call void @free(i8* %97)
  %99 = call i1 @String.starts_with(%String* %empty, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.49, i32 0, i32 0))
  %100 = select i1 %99, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @34, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @35, i32 0, i32 0)
  %101 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @33, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.48, i32 0, i32 0), i8* %100, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.50, i32 0, i32 0))
  %102 = add i32 %101, 1
  %103 = sext i32 %102 to i64
  %104 = call i8* @malloc(i64 %103)
  %105 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %104, i64 %103, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @33, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.48, i32 0, i32 0), i8* %100, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.50, i32 0, i32 0))
  call void @io.out(i8* %104)
  call void @free(i8* %104)
  %106 = call i1 @String.ends_with(%String* %empty, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.52, i32 0, i32 0))
  %107 = select i1 %106, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @37, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @38, i32 0, i32 0)
  %108 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @36, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.51, i32 0, i32 0), i8* %107, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.53, i32 0, i32 0))
  %109 = add i32 %108, 1
  %110 = sext i32 %109 to i64
  %111 = call i8* @malloc(i64 %110)
  %112 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %111, i64 %110, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @36, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.51, i32 0, i32 0), i8* %107, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.53, i32 0, i32 0))
  call void @io.out(i8* %111)
  call void @free(i8* %111)
  %113 = bitcast %String* %empty to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %113)
  %114 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %114)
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

## 163 — string: transforms: upper, lower, substr, trim, replace, repeat, reverse

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.2 = private global [3 x i8] c"%s\00"
@str.3 = private global [12 x i8] c"Hello World\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.12 = private global [1 x i8] zeroinitializer
@str.13 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.16 = private global [12 x i8] c"   hello   \00"
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.19 = private global [6 x i8] c"hello\00"
@str.20 = private global [1 x i8] zeroinitializer
@str.21 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.22 = private global [4 x i8] c"   \00"
@str.23 = private global [1 x i8] zeroinitializer
@str.24 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.25 = private global [16 x i8] c"foo bar foo baz\00"
@str.26 = private global [4 x i8] c"foo\00"
@str.27 = private global [4 x i8] c"qux\00"
@str.28 = private global [1 x i8] zeroinitializer
@str.29 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.30 = private global [4 x i8] c"xyz\00"
@str.31 = private global [4 x i8] c"qux\00"
@str.32 = private global [1 x i8] zeroinitializer
@str.33 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.34 = private global [1 x i8] zeroinitializer
@str.35 = private global [4 x i8] c"qux\00"
@str.36 = private global [1 x i8] zeroinitializer
@str.37 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.38 = private global [3 x i8] c"ab\00"
@str.39 = private global [1 x i8] zeroinitializer
@str.40 = private global [2 x i8] c"\0A\00"
@12 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.41 = private global [1 x i8] zeroinitializer
@str.42 = private global [2 x i8] c"\0A\00"
@13 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.43 = private global [6 x i8] c"abcde\00"
@str.44 = private global [1 x i8] zeroinitializer
@str.45 = private global [2 x i8] c"\0A\00"
@14 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.46 = private global [2 x i8] c"a\00"
@str.47 = private global [1 x i8] zeroinitializer
@str.48 = private global [2 x i8] c"\0A\00"
@15 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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

define void @String.reverse(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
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
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %j24 = load i32, i32* %j, align 4
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %j24
  %tmp26 = load i8, i8* %tmp, align 1
  store i8 %tmp26, i8* %access25, align 1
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

define i32 @String.size(%String* %0) {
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

define void @String.join(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i2, %count3
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %self4 = load %String*, %String** %self, align 8
  %text5 = load i8*, i8** %text, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %self4, i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define %String @String.upper(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i3 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %result, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i3, %attr4
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr5 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  store i8 %access8, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %2 = icmp sge i8 %c10, 97
  %c11 = load i8, i8* %c, align 1
  %3 = icmp sle i8 %c11, 122
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end9

then12:                                           ; preds = %then
  %attr13 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %c17 = load i8, i8* %c, align 1
  %5 = sext i8 %c17 to i32
  %6 = sub i32 %5, 32
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access16, align 1
  br label %end9

end9:                                             ; preds = %then12, %then
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result19 = load %String, %String* %result, align 8
  ret %String %result19
}

define %String @String.lower(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i3 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %result, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i3, %attr4
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr5 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  store i8 %access8, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %2 = icmp sge i8 %c10, 65
  %c11 = load i8, i8* %c, align 1
  %3 = icmp sle i8 %c11, 90
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end9

then12:                                           ; preds = %then
  %attr13 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %c17 = load i8, i8* %c, align 1
  %5 = sext i8 %c17 to i32
  %6 = add i32 %5, 32
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access16, align 1
  br label %end9

end9:                                             ; preds = %then12, %then
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result19 = load %String, %String* %result, align 8
  ret %String %result19
}

define %String @String.substr(%String* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %start = alloca i32, align 4
  %count = alloca i32, align 4
  %result = alloca %String, align 8
  %end7 = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %start, align 4
  store i32 %2, i32* %count, align 4
  store %String zeroinitializer, %String* %result, align 8
  %start1 = load i32, i32* %start, align 4
  %3 = icmp slt i32 %start1, 0
  %count2 = load i32, i32* %count, align 4
  %4 = icmp sle i32 %count2, 0
  %5 = or i1 %3, %4
  %start3 = load i32, i32* %start, align 4
  %self4 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %6 = icmp sge i32 %start3, %attr5
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  %result6 = load %String, %String* %result, align 8
  ret %String %result6

end:                                              ; preds = %entry
  %start8 = load i32, i32* %start, align 4
  %count9 = load i32, i32* %count, align 4
  %8 = add i32 %start8, %count9
  store i32 %8, i32* %end7, align 4
  %end11 = load i32, i32* %end7, align 4
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %9 = icmp sgt i32 %end11, %attr14
  br i1 %9, label %then15, label %end10

then15:                                           ; preds = %end
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 1
  %attr18 = load i32, i32* %attr17, align 4
  store i32 %attr18, i32* %end7, align 4
  br label %end10

end10:                                            ; preds = %then15, %end
  %start19 = load i32, i32* %start, align 4
  store i32 %start19, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then23, %end10
  %i21 = load i32, i32* %i, align 4
  %end22 = load i32, i32* %end7, align 4
  %10 = icmp slt i32 %i21, %end22
  br i1 %10, label %then23, label %end20

then23:                                           ; preds = %loop
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 0
  %attr26 = load i8*, i8** %attr25, align 8
  %i27 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr26, i32 %i27
  %access28 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access28)
  %i29 = load i32, i32* %i, align 4
  %11 = add i32 %i29, 1
  store i32 %11, i32* %i, align 4
  br label %loop

end20:                                            ; preds = %loop
  %result30 = load %String, %String* %result, align 8
  ret %String %result30
}

define %String @String.trim(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %start = alloca i32, align 4
  %c = alloca i8, align 1
  %space = alloca i1, align 1
  %end23 = alloca i32, align 4
  %c32 = alloca i8, align 1
  %space39 = alloca i1, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store %String zeroinitializer, %String* %result, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %result3 = load %String, %String* %result, align 8
  ret %String %result3

end:                                              ; preds = %entry
  store i32 0, i32* %start, align 4
  br label %loop

loop:                                             ; preds = %end19, %end
  %start5 = load i32, i32* %start, align 4
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %2 = icmp slt i32 %start5, %attr8
  br i1 %2, label %then9, label %end4

then9:                                            ; preds = %loop
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %start13 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %start13
  %access14 = load i8, i8* %access, align 1
  store i8 %access14, i8* %c, align 1
  %c15 = load i8, i8* %c, align 1
  %3 = icmp eq i8 %c15, 32
  %c16 = load i8, i8* %c, align 1
  %4 = icmp eq i8 %c16, 9
  %5 = or i1 %3, %4
  %c17 = load i8, i8* %c, align 1
  %6 = icmp eq i8 %c17, 10
  %7 = or i1 %5, %6
  %c18 = load i8, i8* %c, align 1
  %8 = icmp eq i8 %c18, 13
  %9 = or i1 %7, %8
  store i1 %9, i1* %space, align 1
  %space20 = load i1, i1* %space, align 1
  %10 = xor i1 %space20, true
  br i1 %10, label %then21, label %end19

then21:                                           ; preds = %then9
  br label %end4

end19:                                            ; preds = %then9
  %start22 = load i32, i32* %start, align 4
  %11 = add i32 %start22, 1
  store i32 %11, i32* %start, align 4
  br label %loop

end4:                                             ; preds = %then21, %loop
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 1
  %attr26 = load i32, i32* %attr25, align 4
  store i32 %attr26, i32* %end23, align 4
  br label %loop27

loop27:                                           ; preds = %end44, %end4
  %end29 = load i32, i32* %end23, align 4
  %start30 = load i32, i32* %start, align 4
  %12 = icmp sgt i32 %end29, %start30
  br i1 %12, label %then31, label %end28

then31:                                           ; preds = %loop27
  %self33 = load %String*, %String** %self, align 8
  %attr34 = getelementptr inbounds %String, %String* %self33, i32 0, i32 0
  %attr35 = load i8*, i8** %attr34, align 8
  %end36 = load i32, i32* %end23, align 4
  %13 = sub i32 %end36, 1
  %access37 = getelementptr inbounds i8, i8* %attr35, i32 %13
  %access38 = load i8, i8* %access37, align 1
  store i8 %access38, i8* %c32, align 1
  %c40 = load i8, i8* %c32, align 1
  %14 = icmp eq i8 %c40, 32
  %c41 = load i8, i8* %c32, align 1
  %15 = icmp eq i8 %c41, 9
  %16 = or i1 %14, %15
  %c42 = load i8, i8* %c32, align 1
  %17 = icmp eq i8 %c42, 10
  %18 = or i1 %16, %17
  %c43 = load i8, i8* %c32, align 1
  %19 = icmp eq i8 %c43, 13
  %20 = or i1 %18, %19
  store i1 %20, i1* %space39, align 1
  %space45 = load i1, i1* %space39, align 1
  %21 = xor i1 %space45, true
  br i1 %21, label %then46, label %end44

then46:                                           ; preds = %then31
  br label %end28

end44:                                            ; preds = %then31
  %end47 = load i32, i32* %end23, align 4
  %22 = sub i32 %end47, 1
  store i32 %22, i32* %end23, align 4
  br label %loop27

end28:                                            ; preds = %then46, %loop27
  %start48 = load i32, i32* %start, align 4
  store i32 %start48, i32* %i, align 4
  br label %loop49

loop49:                                           ; preds = %then53, %end28
  %i51 = load i32, i32* %i, align 4
  %end52 = load i32, i32* %end23, align 4
  %23 = icmp slt i32 %i51, %end52
  br i1 %23, label %then53, label %end50

then53:                                           ; preds = %loop49
  %self54 = load %String*, %String** %self, align 8
  %attr55 = getelementptr inbounds %String, %String* %self54, i32 0, i32 0
  %attr56 = load i8*, i8** %attr55, align 8
  %i57 = load i32, i32* %i, align 4
  %access58 = getelementptr inbounds i8, i8* %attr56, i32 %i57
  %access59 = load i8, i8* %access58, align 1
  call void @String.push(%String* %result, i8 %access59)
  %i60 = load i32, i32* %i, align 4
  %24 = add i32 %i60, 1
  store i32 %24, i32* %i, align 4
  br label %loop49

end50:                                            ; preds = %loop49
  %result61 = load %String, %String* %result, align 8
  ret %String %result61
}

define %String @String.replace(%String* %0, i8* %1, i8* %2) {
entry:
  %self = alloca %String*, align 8
  %old = alloca i8*, align 8
  %new = alloca i8*, align 8
  %result = alloca %String, align 8
  %needle = alloca i32, align 4
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %found = alloca i1, align 1
  %j = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %old, align 8
  store i8* %2, i8** %new, align 8
  store %String zeroinitializer, %String* %result, align 8
  %old1 = load i8*, i8** %old, align 8
  %3 = call i64 @strlen(i8* %old1)
  %4 = trunc i64 %3 to i32
  store i32 %4, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %5 = icmp eq i32 %needle2, 0
  br i1 %5, label %then, label %end

then:                                             ; preds = %entry
  %self3 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self3)
  %copy4 = load %String, %String* %copy, align 8
  %6 = bitcast %String* %result to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
  store %String %copy4, %String* %result, align 8
  %result5 = load %String, %String* %result, align 8
  ret %String %result5

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end36, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr9 = load i32, i32* %attr, align 4
  %7 = icmp slt i32 %i7, %attr9
  br i1 %7, label %then10, label %end6

then10:                                           ; preds = %loop
  store i1 false, i1* %found, align 1
  %i12 = load i32, i32* %i, align 4
  %needle13 = load i32, i32* %needle, align 4
  %8 = add i32 %i12, %needle13
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 1
  %attr16 = load i32, i32* %attr15, align 4
  %9 = icmp sle i32 %8, %attr16
  br i1 %9, label %then17, label %end11

then17:                                           ; preds = %then10
  store i32 0, i32* %j, align 4
  br label %loop18

loop18:                                           ; preds = %then32, %then17
  %j20 = load i32, i32* %j, align 4
  %needle21 = load i32, i32* %needle, align 4
  %10 = icmp slt i32 %j20, %needle21
  %self22 = load %String*, %String** %self, align 8
  %attr23 = getelementptr inbounds %String, %String* %self22, i32 0, i32 0
  %attr24 = load i8*, i8** %attr23, align 8
  %i25 = load i32, i32* %i, align 4
  %j26 = load i32, i32* %j, align 4
  %11 = add i32 %i25, %j26
  %access = getelementptr inbounds i8, i8* %attr24, i32 %11
  %access27 = load i8, i8* %access, align 1
  %old28 = load i8*, i8** %old, align 8
  %j29 = load i32, i32* %j, align 4
  %access30 = getelementptr inbounds i8, i8* %old28, i32 %j29
  %access31 = load i8, i8* %access30, align 1
  %12 = icmp eq i8 %access27, %access31
  %13 = and i1 %10, %12
  br i1 %13, label %then32, label %end19

then32:                                           ; preds = %loop18
  %j33 = load i32, i32* %j, align 4
  %14 = add i32 %j33, 1
  store i32 %14, i32* %j, align 4
  br label %loop18

end19:                                            ; preds = %loop18
  %j34 = load i32, i32* %j, align 4
  %needle35 = load i32, i32* %needle, align 4
  %15 = icmp eq i32 %j34, %needle35
  store i1 %15, i1* %found, align 1
  br label %end11

end11:                                            ; preds = %end19, %then10
  %found37 = load i1, i1* %found, align 1
  br i1 %found37, label %then38, label %else

then38:                                           ; preds = %end11
  %new39 = load i8*, i8** %new, align 8
  call void @String.join(%String* %result, i8* %new39)
  %needle40 = load i32, i32* %needle, align 4
  %i41 = load i32, i32* %i, align 4
  %16 = add i32 %i41, %needle40
  store i32 %16, i32* %i, align 4
  br label %end36

else:                                             ; preds = %end11
  %self42 = load %String*, %String** %self, align 8
  %attr43 = getelementptr inbounds %String, %String* %self42, i32 0, i32 0
  %attr44 = load i8*, i8** %attr43, align 8
  %i45 = load i32, i32* %i, align 4
  %access46 = getelementptr inbounds i8, i8* %attr44, i32 %i45
  %access47 = load i8, i8* %access46, align 1
  call void @String.push(%String* %result, i8 %access47)
  %i48 = load i32, i32* %i, align 4
  %17 = add i32 %i48, 1
  store i32 %17, i32* %i, align 4
  br label %end36

end36:                                            ; preds = %else, %then38
  br label %loop

end6:                                             ; preds = %loop
  %result49 = load %String, %String* %result, align 8
  ret %String %result49
}

define %String @String.repeat(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %times = alloca i32, align 4
  %result = alloca %String, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %times, align 4
  store %String zeroinitializer, %String* %result, align 8
  %times1 = load i32, i32* %times, align 4
  %2 = icmp sle i32 %times1, 0
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %3 = icmp eq i32 %attr3, 0
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %result4 = load %String, %String* %result, align 8
  ret %String %result4

end:                                              ; preds = %entry
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end10, %end
  %n6 = load i32, i32* %n, align 4
  %times7 = load i32, i32* %times, align 4
  %5 = icmp slt i32 %n6, %times7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  store i32 0, i32* %i, align 4
  br label %loop9

loop9:                                            ; preds = %then15, %then8
  %i11 = load i32, i32* %i, align 4
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp slt i32 %i11, %attr14
  br i1 %6, label %then15, label %end10

then15:                                           ; preds = %loop9
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr18, i32 %i19
  %access20 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access20)
  %i21 = load i32, i32* %i, align 4
  %7 = add i32 %i21, 1
  store i32 %7, i32* %i, align 4
  br label %loop9

end10:                                            ; preds = %loop9
  %n22 = load i32, i32* %n, align 4
  %8 = add i32 %n22, 1
  store i32 %8, i32* %n, align 4
  br label %loop

end5:                                             ; preds = %loop
  %result23 = load %String, %String* %result, align 8
  ret %String %result23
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %s = alloca %String, align 8
  %u = alloca %String, align 8
  %l = alloca %String, align 8
  %sub = alloca %String, align 8
  %sub2 = alloca %String, align 8
  %sub3 = alloca %String, align 8
  %sub4 = alloca %String, align 8
  %t1 = alloca %String, align 8
  %t2 = alloca %String, align 8
  %t3 = alloca %String, align 8
  %t4 = alloca %String, align 8
  %t5 = alloca %String, align 8
  %t6 = alloca %String, align 8
  %r1 = alloca %String, align 8
  %r2 = alloca %String, align 8
  %r3 = alloca %String, align 8
  %r4 = alloca %String, align 8
  %rep = alloca %String, align 8
  %rep2 = alloca %String, align 8
  %rep3 = alloca %String, align 8
  %rev = alloca %String, align 8
  %rev2 = alloca %String, align 8
  %copy = alloca %String, align 8
  %rev3 = alloca %String, align 8
  %rev4 = alloca %String, align 8
  %copy2 = alloca %String, align 8
  %0 = call %String @String.create(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.3, i32 0, i32 0))
  store %String %0, %String* %s, align 8
  %1 = call %String @String.upper(%String* %s)
  store %String %1, %String* %u, align 8
  %2 = call i8* @"operator$"(%String* %u)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i8* %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %8 = call %String @String.lower(%String* %s)
  store %String %8, %String* %l, align 8
  %9 = call i8* @"operator$"(%String* %l)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %11 = add i32 %10, 1
  %12 = sext i32 %11 to i64
  %13 = call i8* @malloc(i64 %12)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %13, i64 %12, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i8* %9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %13)
  call void @free(i8* %13)
  %15 = call %String @String.substr(%String* %s, i32 6, i32 5)
  store %String %15, %String* %sub, align 8
  %16 = call i8* @"operator$"(%String* %sub)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
  %22 = call %String @String.substr(%String* %s, i32 0, i32 5)
  store %String %22, %String* %sub2, align 8
  %23 = call i8* @"operator$"(%String* %sub2)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %25 = add i32 %24, 1
  %26 = sext i32 %25 to i64
  %27 = call i8* @malloc(i64 %26)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %27, i64 %26, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %27)
  call void @free(i8* %27)
  %29 = call %String @String.substr(%String* %s, i32 0, i32 100)
  store %String %29, %String* %sub3, align 8
  %30 = call i8* @"operator$"(%String* %sub3)
  %31 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i8* %30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %32 = add i32 %31, 1
  %33 = sext i32 %32 to i64
  %34 = call i8* @malloc(i64 %33)
  %35 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %34, i64 %33, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i8* %30, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %34)
  call void @free(i8* %34)
  %36 = call %String @String.substr(%String* %s, i32 -1, i32 5)
  store %String %36, %String* %sub4, align 8
  %37 = call i32 @String.size(%String* %sub4)
  %38 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %39 = add i32 %38, 1
  %40 = sext i32 %39 to i64
  %41 = call i8* @malloc(i64 %40)
  %42 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %41, i64 %40, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i32 %37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %41)
  call void @free(i8* %41)
  %43 = call %String @String.create(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.16, i32 0, i32 0))
  store %String %43, %String* %t1, align 8
  %44 = call %String @String.trim(%String* %t1)
  store %String %44, %String* %t2, align 8
  %45 = call i8* @"operator$"(%String* %t2)
  %46 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i8* %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %47 = add i32 %46, 1
  %48 = sext i32 %47 to i64
  %49 = call i8* @malloc(i64 %48)
  %50 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %49, i64 %48, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i8* %45, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %49)
  call void @free(i8* %49)
  %51 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.19, i32 0, i32 0))
  store %String %51, %String* %t3, align 8
  %52 = call %String @String.trim(%String* %t3)
  store %String %52, %String* %t4, align 8
  %53 = call i8* @"operator$"(%String* %t4)
  %54 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  %55 = add i32 %54, 1
  %56 = sext i32 %55 to i64
  %57 = call i8* @malloc(i64 %56)
  %58 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %57, i64 %56, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  call void @io.out(i8* %57)
  call void @free(i8* %57)
  %59 = call %String @String.create(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.22, i32 0, i32 0))
  store %String %59, %String* %t5, align 8
  %60 = call %String @String.trim(%String* %t5)
  store %String %60, %String* %t6, align 8
  %61 = call i32 @String.size(%String* %t6)
  %62 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i32 %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %63 = add i32 %62, 1
  %64 = sext i32 %63 to i64
  %65 = call i8* @malloc(i64 %64)
  %66 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %65, i64 %64, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i32 %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %65)
  call void @free(i8* %65)
  %67 = call %String @String.create(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.25, i32 0, i32 0))
  store %String %67, %String* %r1, align 8
  %68 = call %String @String.replace(%String* %r1, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.26, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.27, i32 0, i32 0))
  store %String %68, %String* %r2, align 8
  %69 = call i8* @"operator$"(%String* %r2)
  %70 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i8* %69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  %71 = add i32 %70, 1
  %72 = sext i32 %71 to i64
  %73 = call i8* @malloc(i64 %72)
  %74 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %73, i64 %72, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i8* %69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  call void @io.out(i8* %73)
  call void @free(i8* %73)
  %75 = call %String @String.replace(%String* %r1, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.30, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.31, i32 0, i32 0))
  store %String %75, %String* %r3, align 8
  %76 = call i8* @"operator$"(%String* %r3)
  %77 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %76, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  %78 = add i32 %77, 1
  %79 = sext i32 %78 to i64
  %80 = call i8* @malloc(i64 %79)
  %81 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %80, i64 %79, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %76, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  call void @io.out(i8* %80)
  call void @free(i8* %80)
  %82 = call %String @String.replace(%String* %r1, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.34, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.35, i32 0, i32 0))
  store %String %82, %String* %r4, align 8
  %83 = call i8* @"operator$"(%String* %r4)
  %84 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.36, i32 0, i32 0), i8* %83, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.37, i32 0, i32 0))
  %85 = add i32 %84, 1
  %86 = sext i32 %85 to i64
  %87 = call i8* @malloc(i64 %86)
  %88 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %87, i64 %86, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.36, i32 0, i32 0), i8* %83, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.37, i32 0, i32 0))
  call void @io.out(i8* %87)
  call void @free(i8* %87)
  %89 = call %String @String.create(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.38, i32 0, i32 0))
  store %String %89, %String* %rep, align 8
  %90 = call %String @String.repeat(%String* %rep, i32 3)
  store %String %90, %String* %rep2, align 8
  %91 = call i8* @"operator$"(%String* %rep2)
  %92 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i8* %91, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  %93 = add i32 %92, 1
  %94 = sext i32 %93 to i64
  %95 = call i8* @malloc(i64 %94)
  %96 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %95, i64 %94, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i8* %91, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  call void @io.out(i8* %95)
  call void @free(i8* %95)
  %97 = call %String @String.repeat(%String* %rep, i32 0)
  store %String %97, %String* %rep3, align 8
  %98 = call i32 @String.size(%String* %rep3)
  %99 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.41, i32 0, i32 0), i32 %98, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.42, i32 0, i32 0))
  %100 = add i32 %99, 1
  %101 = sext i32 %100 to i64
  %102 = call i8* @malloc(i64 %101)
  %103 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %102, i64 %101, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.41, i32 0, i32 0), i32 %98, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.42, i32 0, i32 0))
  call void @io.out(i8* %102)
  call void @free(i8* %102)
  %104 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.43, i32 0, i32 0))
  store %String %104, %String* %rev, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %rev)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %rev2, align 8
  call void @String.reverse(%String* %rev2)
  %105 = call i8* @"operator$"(%String* %rev2)
  %106 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.44, i32 0, i32 0), i8* %105, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0))
  %107 = add i32 %106, 1
  %108 = sext i32 %107 to i64
  %109 = call i8* @malloc(i64 %108)
  %110 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %109, i64 %108, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.44, i32 0, i32 0), i8* %105, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0))
  call void @io.out(i8* %109)
  call void @free(i8* %109)
  %111 = call %String @String.create(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.46, i32 0, i32 0))
  store %String %111, %String* %rev3, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator=.1"(%String* %copy2, %String* %rev3)
  %copy3 = load %String, %String* %copy2, align 8
  store %String %copy3, %String* %rev4, align 8
  call void @String.reverse(%String* %rev4)
  %112 = call i8* @"operator$"(%String* %rev4)
  %113 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.47, i32 0, i32 0), i8* %112, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.48, i32 0, i32 0))
  %114 = add i32 %113, 1
  %115 = sext i32 %114 to i64
  %116 = call i8* @malloc(i64 %115)
  %117 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %116, i64 %115, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.47, i32 0, i32 0), i8* %112, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.48, i32 0, i32 0))
  call void @io.out(i8* %116)
  call void @free(i8* %116)
  %118 = bitcast %String* %rev4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %118)
  %119 = bitcast %String* %rev3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %119)
  %120 = bitcast %String* %rev2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %120)
  %121 = bitcast %String* %rev to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %121)
  %122 = bitcast %String* %rep3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %122)
  %123 = bitcast %String* %rep2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %123)
  %124 = bitcast %String* %rep to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %124)
  %125 = bitcast %String* %r4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %125)
  %126 = bitcast %String* %r3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %126)
  %127 = bitcast %String* %r2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %127)
  %128 = bitcast %String* %r1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %128)
  %129 = bitcast %String* %t6 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %129)
  %130 = bitcast %String* %t5 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %130)
  %131 = bitcast %String* %t4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %131)
  %132 = bitcast %String* %t3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %132)
  %133 = bitcast %String* %t2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %133)
  %134 = bitcast %String* %t1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %134)
  %135 = bitcast %String* %sub4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %135)
  %136 = bitcast %String* %sub3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %136)
  %137 = bitcast %String* %sub2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %137)
  %138 = bitcast %String* %sub to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %138)
  %139 = bitcast %String* %l to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %139)
  %140 = bitcast %String* %u to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %140)
  %141 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %141)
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

## 164 — string: operators: + += == != < > against String and against a literal

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [6 x i8] c"hello\00"
@str.8 = private global [7 x i8] c" world\00"
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.11 = private global [7 x i8] c" there\00"
@str.12 = private global [1 x i8] zeroinitializer
@str.13 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.16 = private global [5 x i8] c"test\00"
@str.17 = private global [4 x i8] c"ing\00"
@str.18 = private global [1 x i8] zeroinitializer
@str.19 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.20 = private global [4 x i8] c"abc\00"
@str.21 = private global [4 x i8] c"abc\00"
@str.22 = private global [4 x i8] c"xyz\00"
@str.23 = private global [1 x i8] zeroinitializer
@str.24 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.25 = private global [1 x i8] zeroinitializer
@str.26 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@8 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@9 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.27 = private global [1 x i8] zeroinitializer
@str.28 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@11 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@12 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.29 = private global [1 x i8] zeroinitializer
@str.30 = private global [2 x i8] c"\0A\00"
@13 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@14 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@15 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.31 = private global [1 x i8] zeroinitializer
@str.32 = private global [2 x i8] c"\0A\00"
@16 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@17 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@18 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.33 = private global [1 x i8] zeroinitializer
@str.34 = private global [2 x i8] c"\0A\00"
@19 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@20 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@21 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.35 = private global [1 x i8] zeroinitializer
@str.36 = private global [2 x i8] c"\0A\00"
@22 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@23 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@24 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.37 = private global [1 x i8] zeroinitializer
@str.38 = private global [2 x i8] c"\0A\00"
@25 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@26 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@27 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.39 = private global [1 x i8] zeroinitializer
@str.40 = private global [4 x i8] c"abc\00"
@str.41 = private global [2 x i8] c"\0A\00"
@28 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@29 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@30 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.42 = private global [1 x i8] zeroinitializer
@str.43 = private global [4 x i8] c"xyz\00"
@str.44 = private global [2 x i8] c"\0A\00"
@31 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@32 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@33 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.45 = private global [1 x i8] zeroinitializer
@str.46 = private global [4 x i8] c"xyz\00"
@str.47 = private global [2 x i8] c"\0A\00"
@34 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@35 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@36 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.48 = private global [1 x i8] zeroinitializer
@str.49 = private global [4 x i8] c"abc\00"
@str.50 = private global [2 x i8] c"\0A\00"
@37 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@38 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@39 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.51 = private global [1 x i8] zeroinitializer
@str.52 = private global [1 x i8] zeroinitializer
@str.53 = private global [1 x i8] zeroinitializer
@str.54 = private global [2 x i8] c" \00"
@str.55 = private global [2 x i8] c"\0A\00"
@40 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1
@41 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@42 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define void @String.join(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i2, %count3
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %self4 = load %String*, %String** %self, align 8
  %text5 = load i8*, i8** %text, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %self4, i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @String.compare(%String* %0, %String* %1) {
entry:
  %self = alloca %String*, align 8
  %other = alloca %String*, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store %String* %1, %String** %other, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %n, align 4
  %other3 = load %String*, %String** %other, align 8
  %attr4 = getelementptr inbounds %String, %String* %other3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %n6 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %attr5, %n6
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %other7 = load %String*, %String** %other, align 8
  %attr8 = getelementptr inbounds %String, %String* %other7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  store i32 %attr9, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end29, %end
  %i11 = load i32, i32* %i, align 4
  %n12 = load i32, i32* %n, align 4
  %3 = icmp slt i32 %i11, %n12
  br i1 %3, label %then13, label %end10

then13:                                           ; preds = %loop
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %i17 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr16, i32 %i17
  %access18 = load i8, i8* %access, align 1
  %4 = sext i8 %access18 to i32
  store i32 %4, i32* %a, align 4
  %other19 = load %String*, %String** %other, align 8
  %attr20 = getelementptr inbounds %String, %String* %other19, i32 0, i32 0
  %attr21 = load i8*, i8** %attr20, align 8
  %i22 = load i32, i32* %i, align 4
  %access23 = getelementptr inbounds i8, i8* %attr21, i32 %i22
  %access24 = load i8, i8* %access23, align 1
  %5 = sext i8 %access24 to i32
  store i32 %5, i32* %b, align 4
  %a26 = load i32, i32* %a, align 4
  %b27 = load i32, i32* %b, align 4
  %6 = icmp slt i32 %a26, %b27
  br i1 %6, label %then28, label %end25

then28:                                           ; preds = %then13
  ret i32 -1

end25:                                            ; preds = %then13
  %a30 = load i32, i32* %a, align 4
  %b31 = load i32, i32* %b, align 4
  %7 = icmp sgt i32 %a30, %b31
  br i1 %7, label %then32, label %end29

then32:                                           ; preds = %end25
  ret i32 1

end29:                                            ; preds = %end25
  %i33 = load i32, i32* %i, align 4
  %8 = add i32 %i33, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end10:                                            ; preds = %loop
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 1
  %attr37 = load i32, i32* %attr36, align 4
  %other38 = load %String*, %String** %other, align 8
  %attr39 = getelementptr inbounds %String, %String* %other38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %9 = icmp slt i32 %attr37, %attr40
  br i1 %9, label %then41, label %end34

then41:                                           ; preds = %end10
  ret i32 -1

end34:                                            ; preds = %end10
  %self43 = load %String*, %String** %self, align 8
  %attr44 = getelementptr inbounds %String, %String* %self43, i32 0, i32 1
  %attr45 = load i32, i32* %attr44, align 4
  %other46 = load %String*, %String** %other, align 8
  %attr47 = getelementptr inbounds %String, %String* %other46, i32 0, i32 1
  %attr48 = load i32, i32* %attr47, align 4
  %10 = icmp sgt i32 %attr45, %attr48
  br i1 %10, label %then49, label %end42

then49:                                           ; preds = %end34
  ret i32 1

end42:                                            ; preds = %end34
  ret i32 0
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

define %String @"operator+"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %left1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %right4 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %2 = icmp slt i32 %i3, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %right6 = load %String*, %String** %right, align 8
  %attr7 = getelementptr inbounds %String, %String* %right6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %i9 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %i9
  %access10 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access10)
  %i11 = load i32, i32* %i, align 4
  %3 = add i32 %i11, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result12 = load %String, %String* %result, align 8
  ret %String %result12
}

define %String @"operator+.2"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %left1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  %right3 = load i8*, i8** %right, align 8
  call void @String.join(%String* %result, i8* %right3)
  %result4 = load %String, %String* %result, align 8
  ret %String %result4
}

define void @"operator+="(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %right2 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp slt i32 %i1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %left4 = load %String*, %String** %left, align 8
  %right5 = load %String*, %String** %right, align 8
  %attr6 = getelementptr inbounds %String, %String* %right5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  call void @String.push(%String* %left4, i8 %access9)
  %i10 = load i32, i32* %i, align 4
  %3 = add i32 %i10, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @"operator+=.3"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load i8*, i8** %right, align 8
  call void @String.join(%String* %left1, i8* %right2)
  ret void
}

define i1 @"operator=="(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %String*, %String** %right, align 8
  %attr4 = getelementptr inbounds %String, %String* %right3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp ne i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end12, %end
  %i7 = load i32, i32* %i, align 4
  %left8 = load %String*, %String** %left, align 8
  %attr9 = getelementptr inbounds %String, %String* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %3 = icmp slt i32 %i7, %attr10
  br i1 %3, label %then11, label %end6

then11:                                           ; preds = %loop
  %left13 = load %String*, %String** %left, align 8
  %attr14 = getelementptr inbounds %String, %String* %left13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  %i16 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr15, i32 %i16
  %access17 = load i8, i8* %access, align 1
  %right18 = load %String*, %String** %right, align 8
  %attr19 = getelementptr inbounds %String, %String* %right18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  %i21 = load i32, i32* %i, align 4
  %access22 = getelementptr inbounds i8, i8* %attr20, i32 %i21
  %access23 = load i8, i8* %access22, align 1
  %4 = icmp ne i8 %access17, %access23
  br i1 %4, label %then24, label %end12

then24:                                           ; preds = %then11
  ret i1 false

end12:                                            ; preds = %then11
  %i25 = load i32, i32* %i, align 4
  %5 = add i32 %i25, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  ret i1 true
}

define i1 @"operator==.4"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %right1 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %left2 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %count4 = load i32, i32* %count, align 4
  %4 = icmp ne i32 %attr3, %count4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %end
  %i6 = load i32, i32* %i, align 4
  %count7 = load i32, i32* %count, align 4
  %5 = icmp slt i32 %i6, %count7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  %left10 = load %String*, %String** %left, align 8
  %attr11 = getelementptr inbounds %String, %String* %left10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %access14 = load i8, i8* %access, align 1
  %right15 = load i8*, i8** %right, align 8
  %i16 = load i32, i32* %i, align 4
  %access17 = getelementptr inbounds i8, i8* %right15, i32 %i16
  %access18 = load i8, i8* %access17, align 1
  %6 = icmp ne i8 %access14, %access18
  br i1 %6, label %then19, label %end9

then19:                                           ; preds = %then8
  ret i1 false

end9:                                             ; preds = %then8
  %i20 = load i32, i32* %i, align 4
  %7 = add i32 %i20, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end5:                                             ; preds = %loop
  ret i1 true
}

define i1 @"operator!="(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %2 = call i1 @"operator=="(%String* %left1, %String* %right2)
  %3 = xor i1 %2, true
  ret i1 %3
}

define i1 @"operator!=.5"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load i8*, i8** %right, align 8
  %2 = call i1 @"operator==.4"(%String* %left1, i8* %right2)
  %3 = xor i1 %2, true
  ret i1 %3
}

define i1 @"operator<"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %2 = call i32 @String.compare(%String* %left1, %String* %right2)
  %3 = icmp slt i32 %2, 0
  ret i1 %3
}

define i1 @"operator>"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %2 = call i32 @String.compare(%String* %left1, %String* %right2)
  %3 = icmp sgt i32 %2, 0
  ret i1 %3
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.6, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %a = alloca %String, align 8
  %b = alloca %String, align 8
  %c = alloca %String, align 8
  %d = alloca %String, align 8
  %e = alloca %String, align 8
  %x = alloca %String, align 8
  %y = alloca %String, align 8
  %z = alloca %String, align 8
  %f = alloca %String, align 8
  %g = alloca %String, align 8
  %copy = alloca %String, align 8
  %0 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.7, i32 0, i32 0))
  store %String %0, %String* %a, align 8
  %1 = call %String @String.create(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0))
  store %String %1, %String* %b, align 8
  %2 = call %String @"operator+"(%String* %a, %String* %b)
  store %String %2, %String* %c, align 8
  %3 = call i8* @"operator$"(%String* %c)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  %9 = call %String @"operator+.2"(%String* %a, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.11, i32 0, i32 0))
  store %String %9, %String* %d, align 8
  %10 = call i8* @"operator$"(%String* %d)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %12 = add i32 %11, 1
  %13 = sext i32 %12 to i64
  %14 = call i8* @malloc(i64 %13)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %14, i64 %13, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.12, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %14)
  call void @free(i8* %14)
  call void @"operator+="(%String* %a, %String* %b)
  %16 = call i8* @"operator$"(%String* %a)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  %18 = add i32 %17, 1
  %19 = sext i32 %18 to i64
  %20 = call i8* @malloc(i64 %19)
  %21 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %20, i64 %19, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0), i8* %16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0))
  call void @io.out(i8* %20)
  call void @free(i8* %20)
  %22 = call %String @String.create(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.16, i32 0, i32 0))
  store %String %22, %String* %e, align 8
  call void @"operator+=.3"(%String* %e, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.17, i32 0, i32 0))
  %23 = call i8* @"operator$"(%String* %e)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  %25 = add i32 %24, 1
  %26 = sext i32 %25 to i64
  %27 = call i8* @malloc(i64 %26)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %27, i64 %26, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  call void @io.out(i8* %27)
  call void @free(i8* %27)
  %29 = call %String @String.create(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.20, i32 0, i32 0))
  store %String %29, %String* %x, align 8
  %30 = call %String @String.create(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.21, i32 0, i32 0))
  store %String %30, %String* %y, align 8
  %31 = call %String @String.create(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.22, i32 0, i32 0))
  store %String %31, %String* %z, align 8
  %32 = call i1 @"operator=="(%String* %x, %String* %y)
  %33 = select i1 %32, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  %35 = add i32 %34, 1
  %36 = sext i32 %35 to i64
  %37 = call i8* @malloc(i64 %36)
  %38 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %37, i64 %36, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.23, i32 0, i32 0), i8* %33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.24, i32 0, i32 0))
  call void @io.out(i8* %37)
  call void @free(i8* %37)
  %39 = call i1 @"operator=="(%String* %x, %String* %z)
  %40 = select i1 %39, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @9, i32 0, i32 0)
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i8* %40, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0))
  %42 = add i32 %41, 1
  %43 = sext i32 %42 to i64
  %44 = call i8* @malloc(i64 %43)
  %45 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %44, i64 %43, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.25, i32 0, i32 0), i8* %40, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0))
  call void @io.out(i8* %44)
  call void @free(i8* %44)
  %46 = call i1 @"operator!="(%String* %x, %String* %z)
  %47 = select i1 %46, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @12, i32 0, i32 0)
  %48 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  %49 = add i32 %48, 1
  %50 = sext i32 %49 to i64
  %51 = call i8* @malloc(i64 %50)
  %52 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %51, i64 %50, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.27, i32 0, i32 0), i8* %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  call void @io.out(i8* %51)
  call void @free(i8* %51)
  %53 = call i1 @"operator!="(%String* %x, %String* %y)
  %54 = select i1 %53, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @15, i32 0, i32 0)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  %56 = add i32 %55, 1
  %57 = sext i32 %56 to i64
  %58 = call i8* @malloc(i64 %57)
  %59 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %58, i64 %57, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  call void @io.out(i8* %58)
  call void @free(i8* %58)
  %60 = call i1 @"operator<"(%String* %x, %String* %z)
  %61 = select i1 %60, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @18, i32 0, i32 0)
  %62 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @16, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.31, i32 0, i32 0), i8* %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  %63 = add i32 %62, 1
  %64 = sext i32 %63 to i64
  %65 = call i8* @malloc(i64 %64)
  %66 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %65, i64 %64, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @16, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.31, i32 0, i32 0), i8* %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  call void @io.out(i8* %65)
  call void @free(i8* %65)
  %67 = call i1 @"operator<"(%String* %z, %String* %x)
  %68 = select i1 %67, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @20, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @21, i32 0, i32 0)
  %69 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @19, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.33, i32 0, i32 0), i8* %68, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0))
  %70 = add i32 %69, 1
  %71 = sext i32 %70 to i64
  %72 = call i8* @malloc(i64 %71)
  %73 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %72, i64 %71, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @19, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.33, i32 0, i32 0), i8* %68, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.34, i32 0, i32 0))
  call void @io.out(i8* %72)
  call void @free(i8* %72)
  %74 = call i1 @"operator>"(%String* %z, %String* %x)
  %75 = select i1 %74, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @23, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @24, i32 0, i32 0)
  %76 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @22, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.35, i32 0, i32 0), i8* %75, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0))
  %77 = add i32 %76, 1
  %78 = sext i32 %77 to i64
  %79 = call i8* @malloc(i64 %78)
  %80 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %79, i64 %78, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @22, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.35, i32 0, i32 0), i8* %75, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0))
  call void @io.out(i8* %79)
  call void @free(i8* %79)
  %81 = call i1 @"operator>"(%String* %x, %String* %z)
  %82 = select i1 %81, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @26, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @27, i32 0, i32 0)
  %83 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @25, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.37, i32 0, i32 0), i8* %82, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0))
  %84 = add i32 %83, 1
  %85 = sext i32 %84 to i64
  %86 = call i8* @malloc(i64 %85)
  %87 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %86, i64 %85, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @25, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.37, i32 0, i32 0), i8* %82, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0))
  call void @io.out(i8* %86)
  call void @free(i8* %86)
  %88 = call i1 @"operator==.4"(%String* %x, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.40, i32 0, i32 0))
  %89 = select i1 %88, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @29, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @30, i32 0, i32 0)
  %90 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @28, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i8* %89, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.41, i32 0, i32 0))
  %91 = add i32 %90, 1
  %92 = sext i32 %91 to i64
  %93 = call i8* @malloc(i64 %92)
  %94 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %93, i64 %92, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @28, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.39, i32 0, i32 0), i8* %89, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.41, i32 0, i32 0))
  call void @io.out(i8* %93)
  call void @free(i8* %93)
  %95 = call i1 @"operator==.4"(%String* %x, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.43, i32 0, i32 0))
  %96 = select i1 %95, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @32, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @33, i32 0, i32 0)
  %97 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @31, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i8* %96, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0))
  %98 = add i32 %97, 1
  %99 = sext i32 %98 to i64
  %100 = call i8* @malloc(i64 %99)
  %101 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %100, i64 %99, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @31, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i8* %96, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.44, i32 0, i32 0))
  call void @io.out(i8* %100)
  call void @free(i8* %100)
  %102 = call i1 @"operator!=.5"(%String* %x, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.46, i32 0, i32 0))
  %103 = select i1 %102, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @35, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @36, i32 0, i32 0)
  %104 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @34, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.45, i32 0, i32 0), i8* %103, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  %105 = add i32 %104, 1
  %106 = sext i32 %105 to i64
  %107 = call i8* @malloc(i64 %106)
  %108 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %107, i64 %106, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @34, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.45, i32 0, i32 0), i8* %103, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.47, i32 0, i32 0))
  call void @io.out(i8* %107)
  call void @free(i8* %107)
  %109 = call i1 @"operator!=.5"(%String* %x, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.49, i32 0, i32 0))
  %110 = select i1 %109, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @38, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @39, i32 0, i32 0)
  %111 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @37, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.48, i32 0, i32 0), i8* %110, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.50, i32 0, i32 0))
  %112 = add i32 %111, 1
  %113 = sext i32 %112 to i64
  %114 = call i8* @malloc(i64 %113)
  %115 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %114, i64 %113, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @37, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.48, i32 0, i32 0), i8* %110, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.50, i32 0, i32 0))
  call void @io.out(i8* %114)
  call void @free(i8* %114)
  %116 = call %String @String.create(i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.51, i32 0, i32 0))
  store %String %116, %String* %f, align 8
  %117 = call %String @String.create(i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.52, i32 0, i32 0))
  store %String %117, %String* %g, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %y)
  %copy1 = load %String, %String* %copy, align 8
  %118 = bitcast %String* %f to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %118)
  store %String %copy1, %String* %f, align 8
  %119 = call i8* @"operator$"(%String* %f)
  %120 = call i1 @"operator=="(%String* %f, %String* %y)
  %121 = select i1 %120, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @41, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @42, i32 0, i32 0)
  %122 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @40, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.53, i32 0, i32 0), i8* %119, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.54, i32 0, i32 0), i8* %121, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.55, i32 0, i32 0))
  %123 = add i32 %122, 1
  %124 = sext i32 %123 to i64
  %125 = call i8* @malloc(i64 %124)
  %126 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %125, i64 %124, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @40, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.53, i32 0, i32 0), i8* %119, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.54, i32 0, i32 0), i8* %121, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.55, i32 0, i32 0))
  call void @io.out(i8* %125)
  call void @free(i8* %125)
  %127 = bitcast %String* %g to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %127)
  %128 = bitcast %String* %f to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %128)
  %129 = bitcast %String* %z to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %129)
  %130 = bitcast %String* %y to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %130)
  %131 = bitcast %String* %x to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %131)
  %132 = bitcast %String* %e to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %132)
  %133 = bitcast %String* %d to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %133)
  %134 = bitcast %String* %c to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %134)
  %135 = bitcast %String* %b to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %135)
  %136 = bitcast %String* %a to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %136)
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

## 165 — string: to_int, compare and chained transformations

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.3 = private global [1 x i8] zeroinitializer
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [3 x i8] c"%s\00"
@str.6 = private global [6 x i8] c"12345\00"
@str.7 = private global [1 x i8] zeroinitializer
@str.8 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.9 = private global [4 x i8] c"-99\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.12 = private global [2 x i8] c"0\00"
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@3 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [6 x i8] c"apple\00"
@str.16 = private global [7 x i8] c"banana\00"
@str.17 = private global [1 x i8] zeroinitializer
@str.18 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.19 = private global [1 x i8] zeroinitializer
@str.20 = private global [2 x i8] c"\0A\00"
@5 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.21 = private global [1 x i8] zeroinitializer
@str.22 = private global [2 x i8] c"\0A\00"
@6 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.23 = private global [12 x i8] c"Hello World\00"
@str.24 = private global [1 x i8] zeroinitializer
@str.25 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.26 = private global [5 x i8] c"aaaa\00"
@str.27 = private global [5 x i8] c"bbbb\00"
@str.28 = private global [1 x i8] zeroinitializer
@str.29 = private global [2 x i8] c"\0A\00"
@8 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.30 = private global [1 x i8] zeroinitializer
@str.31 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.32 = private global [1 x i8] zeroinitializer
@str.33 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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

define void @String.reverse(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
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
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %j24 = load i32, i32* %j, align 4
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %j24
  %tmp26 = load i8, i8* %tmp, align 1
  store i8 %tmp26, i8* %access25, align 1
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

define i32 @String.size(%String* %0) {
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

define %String @String.create.1(i32 %0) {
entry:
  %n = alloca i32, align 4
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0))
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %4)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  call void @free(i8* %4)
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

define void @String.join(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i2, %count3
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %self4 = load %String*, %String** %self, align 8
  %text5 = load i8*, i8** %text, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %self4, i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @String.compare(%String* %0, %String* %1) {
entry:
  %self = alloca %String*, align 8
  %other = alloca %String*, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store %String* %1, %String** %other, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %n, align 4
  %other3 = load %String*, %String** %other, align 8
  %attr4 = getelementptr inbounds %String, %String* %other3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %n6 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %attr5, %n6
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %other7 = load %String*, %String** %other, align 8
  %attr8 = getelementptr inbounds %String, %String* %other7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  store i32 %attr9, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end29, %end
  %i11 = load i32, i32* %i, align 4
  %n12 = load i32, i32* %n, align 4
  %3 = icmp slt i32 %i11, %n12
  br i1 %3, label %then13, label %end10

then13:                                           ; preds = %loop
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %i17 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr16, i32 %i17
  %access18 = load i8, i8* %access, align 1
  %4 = sext i8 %access18 to i32
  store i32 %4, i32* %a, align 4
  %other19 = load %String*, %String** %other, align 8
  %attr20 = getelementptr inbounds %String, %String* %other19, i32 0, i32 0
  %attr21 = load i8*, i8** %attr20, align 8
  %i22 = load i32, i32* %i, align 4
  %access23 = getelementptr inbounds i8, i8* %attr21, i32 %i22
  %access24 = load i8, i8* %access23, align 1
  %5 = sext i8 %access24 to i32
  store i32 %5, i32* %b, align 4
  %a26 = load i32, i32* %a, align 4
  %b27 = load i32, i32* %b, align 4
  %6 = icmp slt i32 %a26, %b27
  br i1 %6, label %then28, label %end25

then28:                                           ; preds = %then13
  ret i32 -1

end25:                                            ; preds = %then13
  %a30 = load i32, i32* %a, align 4
  %b31 = load i32, i32* %b, align 4
  %7 = icmp sgt i32 %a30, %b31
  br i1 %7, label %then32, label %end29

then32:                                           ; preds = %end25
  ret i32 1

end29:                                            ; preds = %end25
  %i33 = load i32, i32* %i, align 4
  %8 = add i32 %i33, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end10:                                            ; preds = %loop
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 1
  %attr37 = load i32, i32* %attr36, align 4
  %other38 = load %String*, %String** %other, align 8
  %attr39 = getelementptr inbounds %String, %String* %other38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %9 = icmp slt i32 %attr37, %attr40
  br i1 %9, label %then41, label %end34

then41:                                           ; preds = %end10
  ret i32 -1

end34:                                            ; preds = %end10
  %self43 = load %String*, %String** %self, align 8
  %attr44 = getelementptr inbounds %String, %String* %self43, i32 0, i32 1
  %attr45 = load i32, i32* %attr44, align 4
  %other46 = load %String*, %String** %other, align 8
  %attr47 = getelementptr inbounds %String, %String* %other46, i32 0, i32 1
  %attr48 = load i32, i32* %attr47, align 4
  %10 = icmp sgt i32 %attr45, %attr48
  br i1 %10, label %then49, label %end42

then49:                                           ; preds = %end34
  ret i32 1

end42:                                            ; preds = %end34
  ret i32 0
}

define i32 @String.to_int(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %negative = alloca i1, align 1
  %value = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  store i1 false, i1* %negative, align 1
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %access = getelementptr inbounds i8, i8* %attr6, i32 0
  %access7 = load i8, i8* %access, align 1
  %2 = icmp eq i8 %access7, 45
  br i1 %2, label %then8, label %end3

then8:                                            ; preds = %end
  store i1 true, i1* %negative, align 1
  store i32 1, i32* %i, align 4
  br label %end3

end3:                                             ; preds = %then8, %end
  store i32 0, i32* %value, align 4
  br label %loop

loop:                                             ; preds = %end21, %end3
  %i10 = load i32, i32* %i, align 4
  %self11 = load %String*, %String** %self, align 8
  %attr12 = getelementptr inbounds %String, %String* %self11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = icmp slt i32 %i10, %attr13
  br i1 %3, label %then14, label %end9

then14:                                           ; preds = %loop
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %i18 = load i32, i32* %i, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %i18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %c, align 1
  %c22 = load i8, i8* %c, align 1
  %4 = icmp slt i8 %c22, 48
  %c23 = load i8, i8* %c, align 1
  %5 = icmp sgt i8 %c23, 57
  %6 = or i1 %4, %5
  br i1 %6, label %then24, label %end21

then24:                                           ; preds = %then14
  br label %end9

end21:                                            ; preds = %then14
  %value25 = load i32, i32* %value, align 4
  %7 = mul i32 %value25, 10
  %c26 = load i8, i8* %c, align 1
  %8 = sext i8 %c26 to i32
  %9 = sub i32 %8, 48
  %10 = add i32 %7, %9
  store i32 %10, i32* %value, align 4
  %i27 = load i32, i32* %i, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i, align 4
  br label %loop

end9:                                             ; preds = %then24, %loop
  %negative29 = load i1, i1* %negative, align 1
  br i1 %negative29, label %then30, label %end28

then30:                                           ; preds = %end9
  %value31 = load i32, i32* %value, align 4
  %12 = sub i32 0, %value31
  ret i32 %12

end28:                                            ; preds = %end9
  %value32 = load i32, i32* %value, align 4
  ret i32 %value32
}

define %String @String.upper(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.2"(%String* %copy, %String* %self1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i3 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %result, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i3, %attr4
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr5 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  store i8 %access8, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %2 = icmp sge i8 %c10, 97
  %c11 = load i8, i8* %c, align 1
  %3 = icmp sle i8 %c11, 122
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end9

then12:                                           ; preds = %then
  %attr13 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %c17 = load i8, i8* %c, align 1
  %5 = sext i8 %c17 to i32
  %6 = sub i32 %5, 32
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access16, align 1
  br label %end9

end9:                                             ; preds = %then12, %then
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result19 = load %String, %String* %result, align 8
  ret %String %result19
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

define void @"operator=.2"(%String* %0, %String* %1) {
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
  ret i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0)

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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.5, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %s1 = alloca %String, align 8
  %s2 = alloca %String, align 8
  %s3 = alloca %String, align 8
  %a = alloca %String, align 8
  %b = alloca %String, align 8
  %s = alloca %String, align 8
  %r = alloca %String, align 8
  %r2 = alloca %String, align 8
  %copy = alloca %String, align 8
  %big = alloca %String, align 8
  %i = alloca i32, align 4
  %n1 = alloca %String, align 8
  %n2 = alloca %String, align 8
  %0 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0))
  store %String %0, %String* %s1, align 8
  %1 = call i32 @String.to_int(%String* %s1)
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.7, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  %7 = call %String @String.create(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.9, i32 0, i32 0))
  store %String %7, %String* %s2, align 8
  %8 = call i32 @String.to_int(%String* %s2)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  %14 = call %String @String.create(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  store %String %14, %String* %s3, align 8
  %15 = call i32 @String.to_int(%String* %s3)
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %15, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  %21 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.15, i32 0, i32 0))
  store %String %21, %String* %a, align 8
  %22 = call %String @String.create(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.16, i32 0, i32 0))
  store %String %22, %String* %b, align 8
  %23 = call i32 @String.compare(%String* %a, %String* %b)
  %24 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %25 = add i32 %24, 1
  %26 = sext i32 %25 to i64
  %27 = call i8* @malloc(i64 %26)
  %28 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %27, i64 %26, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.17, i32 0, i32 0), i32 %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %27)
  call void @free(i8* %27)
  %29 = call i32 @String.compare(%String* %b, %String* %a)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  %31 = add i32 %30, 1
  %32 = sext i32 %31 to i64
  %33 = call i8* @malloc(i64 %32)
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %33, i64 %32, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.19, i32 0, i32 0), i32 %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.20, i32 0, i32 0))
  call void @io.out(i8* %33)
  call void @free(i8* %33)
  %35 = call i32 @String.compare(%String* %a, %String* %a)
  %36 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i32 %35, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  %37 = add i32 %36, 1
  %38 = sext i32 %37 to i64
  %39 = call i8* @malloc(i64 %38)
  %40 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %39, i64 %38, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @6, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.21, i32 0, i32 0), i32 %35, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  call void @io.out(i8* %39)
  call void @free(i8* %39)
  %41 = call %String @String.create(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.23, i32 0, i32 0))
  store %String %41, %String* %s, align 8
  %42 = call %String @String.upper(%String* %s)
  store %String %42, %String* %r, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.2"(%String* %copy, %String* %r)
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %r2, align 8
  call void @String.reverse(%String* %r2)
  %43 = call i8* @"operator$"(%String* %r2)
  %44 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.24, i32 0, i32 0), i8* %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0))
  %45 = add i32 %44, 1
  %46 = sext i32 %45 to i64
  %47 = call i8* @malloc(i64 %46)
  %48 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %47, i64 %46, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.24, i32 0, i32 0), i8* %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0))
  call void @io.out(i8* %47)
  call void @free(i8* %47)
  %49 = call %String @String.create(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.26, i32 0, i32 0))
  store %String %49, %String* %big, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %50 = icmp slt i32 %i2, 5
  br i1 %50, label %then, label %end

then:                                             ; preds = %loop
  call void @String.join(%String* %big, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.27, i32 0, i32 0))
  %i3 = load i32, i32* %i, align 4
  %51 = add i32 %i3, 1
  store i32 %51, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %52 = call i32 @String.size(%String* %big)
  %53 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  %54 = add i32 %53, 1
  %55 = sext i32 %54 to i64
  %56 = call i8* @malloc(i64 %55)
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %56, i64 %55, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.28, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  call void @io.out(i8* %56)
  call void @free(i8* %56)
  %58 = call %String @String.create.1(i32 1000000)
  store %String %58, %String* %n1, align 8
  %59 = call i8* @"operator$"(%String* %n1)
  %60 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.30, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  %61 = add i32 %60, 1
  %62 = sext i32 %61 to i64
  %63 = call i8* @malloc(i64 %62)
  %64 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %63, i64 %62, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.30, i32 0, i32 0), i8* %59, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.31, i32 0, i32 0))
  call void @io.out(i8* %63)
  call void @free(i8* %63)
  %65 = call %String @String.create.1(i32 -2000000)
  store %String %65, %String* %n2, align 8
  %66 = call i8* @"operator$"(%String* %n2)
  %67 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %66, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  %68 = add i32 %67, 1
  %69 = sext i32 %68 to i64
  %70 = call i8* @malloc(i64 %69)
  %71 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %70, i64 %69, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.32, i32 0, i32 0), i8* %66, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  call void @io.out(i8* %70)
  call void @free(i8* %70)
  %72 = bitcast %String* %n2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %72)
  %73 = bitcast %String* %n1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %73)
  %74 = bitcast %String* %big to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %74)
  %75 = bitcast %String* %r2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %75)
  %76 = bitcast %String* %r to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %76)
  %77 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %77)
  %78 = bitcast %String* %b to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %78)
  %79 = bitcast %String* %a to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %79)
  %80 = bitcast %String* %s3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %80)
  %81 = bitcast %String* %s2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %81)
  %82 = bitcast %String* %s1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %82)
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

## 166 — string: String::create empty literal int and at

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.2 = private global [1 x i8] zeroinitializer
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [3 x i8] c"%s\00"
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [1 x i8] zeroinitializer
@str.7 = private global [2 x i8] c" \00"
@str.8 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.9 = private global [6 x i8] c"hello\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [15 x i8] c"%s%s%s%d%s%s%s\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.14 = private global [1 x i8] zeroinitializer
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c" \00"
@str.17 = private global [2 x i8] c"\0A\00"
@7 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1
@8 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@9 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.18 = private global [1 x i8] zeroinitializer
@str.19 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.20 = private global [1 x i8] zeroinitializer
@str.21 = private global [2 x i8] c"\0A\00"
@11 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.22 = private global [1 x i8] zeroinitializer
@str.23 = private global [2 x i8] c"\0A\00"
@12 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.24 = private global [1 x i8] zeroinitializer
@str.25 = private global [2 x i8] c" \00"
@str.26 = private global [2 x i8] c" \00"
@str.27 = private global [2 x i8] c" \00"
@str.28 = private global [2 x i8] c"\0A\00"
@13 = private unnamed_addr constant [19 x i8] c"%s%c%s%c%s%d%s%d%s\00", align 1
@str.29 = private global [1 x i8] zeroinitializer
@str.30 = private global [2 x i8] c"\0A\00"
@14 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1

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

define i8 @String.at(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %index8 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %index8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %value, align 1
  br label %end

end:                                              ; preds = %then, %entry
  %value10 = load i8, i8* %value, align 1
  ret i8 %value10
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

define i1 @String.is_empty(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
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

define %String @String.create.1(i32 %0) {
entry:
  %n = alloca i32, align 4
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store i32 %0, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str, i32 0, i32 0), i32 %n1, i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.2, i32 0, i32 0))
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* %4)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  call void @free(i8* %4)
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
  ret i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0)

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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.4, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %s1 = alloca %String, align 8
  %s2 = alloca %String, align 8
  %s3 = alloca %String, align 8
  %s4 = alloca %String, align 8
  %s5 = alloca %String, align 8
  %s6 = alloca %String, align 8
  %0 = call %String @String.create(i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0))
  store %String %0, %String* %s1, align 8
  %1 = call i32 @String.size(%String* %s1)
  %2 = call i1 @String.is_empty(%String* %s1)
  %3 = select i1 %2, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %5 = add i32 %4, 1
  %6 = sext i32 %5 to i64
  %7 = call i8* @malloc(i64 %6)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %7, i64 %6, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.6, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0), i8* %3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %7)
  call void @free(i8* %7)
  %9 = call %String @String.create(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.9, i32 0, i32 0))
  store %String %9, %String* %s2, align 8
  %10 = call i8* @"operator$"(%String* %s2)
  %11 = call i32 @String.size(%String* %s2)
  %12 = call i1 @String.is_empty(%String* %s2)
  %13 = select i1 %12, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i8* %13, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  %19 = call %String @String.create(i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.14, i32 0, i32 0))
  store %String %19, %String* %s3, align 8
  %20 = call i32 @String.size(%String* %s3)
  %21 = call i1 @String.is_empty(%String* %s3)
  %22 = select i1 %21, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @8, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @9, i32 0, i32 0)
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i8* %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i32 %20, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i8* %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  %28 = call %String @String.create.1(i32 42)
  store %String %28, %String* %s4, align 8
  %29 = call i8* @"operator$"(%String* %s4)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  %31 = add i32 %30, 1
  %32 = sext i32 %31 to i64
  %33 = call i8* @malloc(i64 %32)
  %34 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %33, i64 %32, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.18, i32 0, i32 0), i8* %29, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0))
  call void @io.out(i8* %33)
  call void @free(i8* %33)
  %35 = call %String @String.create.1(i32 -123)
  store %String %35, %String* %s5, align 8
  %36 = call i8* @"operator$"(%String* %s5)
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  %38 = add i32 %37, 1
  %39 = sext i32 %38 to i64
  %40 = call i8* @malloc(i64 %39)
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %40, i64 %39, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0))
  call void @io.out(i8* %40)
  call void @free(i8* %40)
  %42 = call %String @String.create.1(i32 0)
  store %String %42, %String* %s6, align 8
  %43 = call i8* @"operator$"(%String* %s6)
  %44 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.22, i32 0, i32 0), i8* %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  %45 = add i32 %44, 1
  %46 = sext i32 %45 to i64
  %47 = call i8* @malloc(i64 %46)
  %48 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %47, i64 %46, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @12, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.22, i32 0, i32 0), i8* %43, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  call void @io.out(i8* %47)
  call void @free(i8* %47)
  %49 = call i8 @String.at(%String* %s2, i32 0)
  %50 = sext i8 %49 to i32
  %51 = call i8 @String.at(%String* %s2, i32 4)
  %52 = sext i8 %51 to i32
  %53 = call i8 @String.at(%String* %s2, i32 -1)
  %54 = sext i8 %53 to i32
  %55 = call i8 @String.at(%String* %s2, i32 99)
  %56 = sext i8 %55 to i32
  %57 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.24, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i32 %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  %58 = add i32 %57, 1
  %59 = sext i32 %58 to i64
  %60 = call i8* @malloc(i64 %59)
  %61 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %60, i64 %59, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.24, i32 0, i32 0), i32 %50, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.25, i32 0, i32 0), i32 %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.26, i32 0, i32 0), i32 %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i32 %56, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0))
  call void @io.out(i8* %60)
  call void @free(i8* %60)
  %62 = call i8* @"operator$"(%String* %s2)
  %63 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %62, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  %64 = add i32 %63, 1
  %65 = sext i32 %64 to i64
  %66 = call i8* @malloc(i64 %65)
  %67 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %66, i64 %65, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @14, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.29, i32 0, i32 0), i8* %62, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.30, i32 0, i32 0))
  call void @io.out(i8* %66)
  call void @free(i8* %66)
  %68 = bitcast %String* %s6 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %68)
  %69 = bitcast %String* %s5 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %69)
  %70 = bitcast %String* %s4 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %70)
  %71 = bitcast %String* %s3 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %71)
  %72 = bitcast %String* %s2 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %72)
  %73 = bitcast %String* %s1 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %73)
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

## 167 — string: trim find ops transforms to_int typeof

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.4 = private global [3 x i8] c"%s\00"
@str.5 = private global [16 x i8] c"  Hello World  \00"
@str.6 = private global [2 x i8] c"[\00"
@str.7 = private global [3 x i8] c"] \00"
@str.8 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [15 x i8] c"%s%s%s%s%s%s%s\00", align 1
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [6 x i8] c"World\00"
@str.15 = private global [2 x i8] c" \00"
@str.16 = private global [5 x i8] c"lo W\00"
@str.17 = private global [2 x i8] c" \00"
@str.18 = private global [5 x i8] c"Hell\00"
@str.19 = private global [2 x i8] c" \00"
@str.20 = private global [3 x i8] c"ld\00"
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [4 x i8] c"xyz\00"
@str.23 = private global [2 x i8] c"\0A\00"
@2 = private unnamed_addr constant [23 x i8] c"%s%d%s%s%s%s%s%s%s%d%s\00", align 1
@3 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@4 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@7 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@8 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.24 = private global [6 x i8] c"World\00"
@str.25 = private global [4 x i8] c"ura\00"
@str.26 = private global [1 x i8] zeroinitializer
@str.27 = private global [2 x i8] c" \00"
@str.28 = private global [2 x i8] c" \00"
@str.29 = private global [2 x i8] c"\0A\00"
@9 = private unnamed_addr constant [15 x i8] c"%s%s%s%s%s%s%s\00", align 1
@str.30 = private global [4 x i8] c"abc\00"
@str.31 = private global [4 x i8] c"abd\00"
@str.32 = private global [2 x i8] c"-\00"
@str.33 = private global [2 x i8] c"!\00"
@str.34 = private global [1 x i8] zeroinitializer
@str.35 = private global [2 x i8] c" \00"
@str.36 = private global [2 x i8] c" \00"
@str.37 = private global [4 x i8] c"abc\00"
@str.38 = private global [2 x i8] c" \00"
@str.39 = private global [2 x i8] c" \00"
@str.40 = private global [2 x i8] c"\0A\00"
@10 = private unnamed_addr constant [23 x i8] c"%s%s%s%s%s%s%s%s%s%d%s\00", align 1
@11 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@12 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@13 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@14 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@15 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@16 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.41 = private global [3 x i8] c"42\00"
@str.42 = private global [1 x i8] zeroinitializer
@str.43 = private global [2 x i8] c" \00"
@str.44 = private global [7 x i8] c"String\00"
@str.45 = private global [2 x i8] c"\0A\00"
@17 = private unnamed_addr constant [11 x i8] c"%s%d%s%s%s\00", align 1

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

define void @String.reverse(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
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
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %j24 = load i32, i32* %j, align 4
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %j24
  %tmp26 = load i8, i8* %tmp, align 1
  store i8 %tmp26, i8* %access25, align 1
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

define void @String.join(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i2 = load i32, i32* %i, align 4
  %count3 = load i32, i32* %count, align 4
  %4 = icmp slt i32 %i2, %count3
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %self4 = load %String*, %String** %self, align 8
  %text5 = load i8*, i8** %text, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %text5, i32 %i6
  %access7 = load i8, i8* %access, align 1
  call void @String.push(%String* %self4, i8 %access7)
  %i8 = load i32, i32* %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @String.find(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %4 = icmp eq i32 %needle2, 0
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  %needle4 = load i32, i32* %needle, align 4
  %self5 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self5, i32 0, i32 1
  %attr6 = load i32, i32* %attr, align 4
  %5 = icmp sgt i32 %needle4, %attr6
  br i1 %5, label %then7, label %end3

then7:                                            ; preds = %end
  ret i32 -1

end3:                                             ; preds = %end
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end31, %end3
  %i9 = load i32, i32* %i, align 4
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %needle13 = load i32, i32* %needle, align 4
  %6 = sub i32 %attr12, %needle13
  %7 = icmp sle i32 %i9, %6
  br i1 %7, label %then14, label %end8

then14:                                           ; preds = %loop
  store i32 0, i32* %j, align 4
  br label %loop15

loop15:                                           ; preds = %then29, %then14
  %j17 = load i32, i32* %j, align 4
  %needle18 = load i32, i32* %needle, align 4
  %8 = icmp slt i32 %j17, %needle18
  %self19 = load %String*, %String** %self, align 8
  %attr20 = getelementptr inbounds %String, %String* %self19, i32 0, i32 0
  %attr21 = load i8*, i8** %attr20, align 8
  %i22 = load i32, i32* %i, align 4
  %j23 = load i32, i32* %j, align 4
  %9 = add i32 %i22, %j23
  %access = getelementptr inbounds i8, i8* %attr21, i32 %9
  %access24 = load i8, i8* %access, align 1
  %text25 = load i8*, i8** %text, align 8
  %j26 = load i32, i32* %j, align 4
  %access27 = getelementptr inbounds i8, i8* %text25, i32 %j26
  %access28 = load i8, i8* %access27, align 1
  %10 = icmp eq i8 %access24, %access28
  %11 = and i1 %8, %10
  br i1 %11, label %then29, label %end16

then29:                                           ; preds = %loop15
  %j30 = load i32, i32* %j, align 4
  %12 = add i32 %j30, 1
  store i32 %12, i32* %j, align 4
  br label %loop15

end16:                                            ; preds = %loop15
  %j32 = load i32, i32* %j, align 4
  %needle33 = load i32, i32* %needle, align 4
  %13 = icmp eq i32 %j32, %needle33
  br i1 %13, label %then34, label %end31

then34:                                           ; preds = %end16
  %i35 = load i32, i32* %i, align 4
  ret i32 %i35

end31:                                            ; preds = %end16
  %i36 = load i32, i32* %i, align 4
  %14 = add i32 %i36, 1
  store i32 %14, i32* %i, align 4
  br label %loop

end8:                                             ; preds = %loop
  ret i32 -1
}

define i1 @String.contains(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %self1 = load %String*, %String** %self, align 8
  %text2 = load i8*, i8** %text, align 8
  %2 = call i32 @String.find(%String* %self1, i8* %text2)
  %3 = icmp sge i32 %2, 0
  ret i1 %3
}

define i1 @String.starts_with(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %4 = icmp sgt i32 %needle2, %attr4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %end
  %i6 = load i32, i32* %i, align 4
  %needle7 = load i32, i32* %needle, align 4
  %5 = icmp slt i32 %i6, %needle7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %access14 = load i8, i8* %access, align 1
  %text15 = load i8*, i8** %text, align 8
  %i16 = load i32, i32* %i, align 4
  %access17 = getelementptr inbounds i8, i8* %text15, i32 %i16
  %access18 = load i8, i8* %access17, align 1
  %6 = icmp ne i8 %access14, %access18
  br i1 %6, label %then19, label %end9

then19:                                           ; preds = %then8
  ret i1 false

end9:                                             ; preds = %then8
  %i20 = load i32, i32* %i, align 4
  %7 = add i32 %i20, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end5:                                             ; preds = %loop
  ret i1 true
}

define i1 @String.ends_with(%String* %0, i8* %1) {
entry:
  %self = alloca %String*, align 8
  %text = alloca i8*, align 8
  %needle = alloca i32, align 4
  %start = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %2 = call i64 @strlen(i8* %text1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %4 = icmp sgt i32 %needle2, %attr4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %self5 = load %String*, %String** %self, align 8
  %attr6 = getelementptr inbounds %String, %String* %self5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %needle8 = load i32, i32* %needle, align 4
  %5 = sub i32 %attr7, %needle8
  store i32 %5, i32* %start, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end13, %end
  %i10 = load i32, i32* %i, align 4
  %needle11 = load i32, i32* %needle, align 4
  %6 = icmp slt i32 %i10, %needle11
  br i1 %6, label %then12, label %end9

then12:                                           ; preds = %loop
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %start17 = load i32, i32* %start, align 4
  %i18 = load i32, i32* %i, align 4
  %7 = add i32 %start17, %i18
  %access = getelementptr inbounds i8, i8* %attr16, i32 %7
  %access19 = load i8, i8* %access, align 1
  %text20 = load i8*, i8** %text, align 8
  %i21 = load i32, i32* %i, align 4
  %access22 = getelementptr inbounds i8, i8* %text20, i32 %i21
  %access23 = load i8, i8* %access22, align 1
  %8 = icmp ne i8 %access19, %access23
  br i1 %8, label %then24, label %end13

then24:                                           ; preds = %then12
  ret i1 false

end13:                                            ; preds = %then12
  %i25 = load i32, i32* %i, align 4
  %9 = add i32 %i25, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end9:                                             ; preds = %loop
  ret i1 true
}

define i32 @String.compare(%String* %0, %String* %1) {
entry:
  %self = alloca %String*, align 8
  %other = alloca %String*, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store %String* %1, %String** %other, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %n, align 4
  %other3 = load %String*, %String** %other, align 8
  %attr4 = getelementptr inbounds %String, %String* %other3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %n6 = load i32, i32* %n, align 4
  %2 = icmp slt i32 %attr5, %n6
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  %other7 = load %String*, %String** %other, align 8
  %attr8 = getelementptr inbounds %String, %String* %other7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  store i32 %attr9, i32* %n, align 4
  br label %end

end:                                              ; preds = %then, %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end29, %end
  %i11 = load i32, i32* %i, align 4
  %n12 = load i32, i32* %n, align 4
  %3 = icmp slt i32 %i11, %n12
  br i1 %3, label %then13, label %end10

then13:                                           ; preds = %loop
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 0
  %attr16 = load i8*, i8** %attr15, align 8
  %i17 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr16, i32 %i17
  %access18 = load i8, i8* %access, align 1
  %4 = sext i8 %access18 to i32
  store i32 %4, i32* %a, align 4
  %other19 = load %String*, %String** %other, align 8
  %attr20 = getelementptr inbounds %String, %String* %other19, i32 0, i32 0
  %attr21 = load i8*, i8** %attr20, align 8
  %i22 = load i32, i32* %i, align 4
  %access23 = getelementptr inbounds i8, i8* %attr21, i32 %i22
  %access24 = load i8, i8* %access23, align 1
  %5 = sext i8 %access24 to i32
  store i32 %5, i32* %b, align 4
  %a26 = load i32, i32* %a, align 4
  %b27 = load i32, i32* %b, align 4
  %6 = icmp slt i32 %a26, %b27
  br i1 %6, label %then28, label %end25

then28:                                           ; preds = %then13
  ret i32 -1

end25:                                            ; preds = %then13
  %a30 = load i32, i32* %a, align 4
  %b31 = load i32, i32* %b, align 4
  %7 = icmp sgt i32 %a30, %b31
  br i1 %7, label %then32, label %end29

then32:                                           ; preds = %end25
  ret i32 1

end29:                                            ; preds = %end25
  %i33 = load i32, i32* %i, align 4
  %8 = add i32 %i33, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end10:                                            ; preds = %loop
  %self35 = load %String*, %String** %self, align 8
  %attr36 = getelementptr inbounds %String, %String* %self35, i32 0, i32 1
  %attr37 = load i32, i32* %attr36, align 4
  %other38 = load %String*, %String** %other, align 8
  %attr39 = getelementptr inbounds %String, %String* %other38, i32 0, i32 1
  %attr40 = load i32, i32* %attr39, align 4
  %9 = icmp slt i32 %attr37, %attr40
  br i1 %9, label %then41, label %end34

then41:                                           ; preds = %end10
  ret i32 -1

end34:                                            ; preds = %end10
  %self43 = load %String*, %String** %self, align 8
  %attr44 = getelementptr inbounds %String, %String* %self43, i32 0, i32 1
  %attr45 = load i32, i32* %attr44, align 4
  %other46 = load %String*, %String** %other, align 8
  %attr47 = getelementptr inbounds %String, %String* %other46, i32 0, i32 1
  %attr48 = load i32, i32* %attr47, align 4
  %10 = icmp sgt i32 %attr45, %attr48
  br i1 %10, label %then49, label %end42

then49:                                           ; preds = %end34
  ret i32 1

end42:                                            ; preds = %end34
  ret i32 0
}

define i32 @String.to_int(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %i = alloca i32, align 4
  %negative = alloca i1, align 1
  %value = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  ret i32 0

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  store i1 false, i1* %negative, align 1
  %self4 = load %String*, %String** %self, align 8
  %attr5 = getelementptr inbounds %String, %String* %self4, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %access = getelementptr inbounds i8, i8* %attr6, i32 0
  %access7 = load i8, i8* %access, align 1
  %2 = icmp eq i8 %access7, 45
  br i1 %2, label %then8, label %end3

then8:                                            ; preds = %end
  store i1 true, i1* %negative, align 1
  store i32 1, i32* %i, align 4
  br label %end3

end3:                                             ; preds = %then8, %end
  store i32 0, i32* %value, align 4
  br label %loop

loop:                                             ; preds = %end21, %end3
  %i10 = load i32, i32* %i, align 4
  %self11 = load %String*, %String** %self, align 8
  %attr12 = getelementptr inbounds %String, %String* %self11, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = icmp slt i32 %i10, %attr13
  br i1 %3, label %then14, label %end9

then14:                                           ; preds = %loop
  %self15 = load %String*, %String** %self, align 8
  %attr16 = getelementptr inbounds %String, %String* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %i18 = load i32, i32* %i, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %i18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %c, align 1
  %c22 = load i8, i8* %c, align 1
  %4 = icmp slt i8 %c22, 48
  %c23 = load i8, i8* %c, align 1
  %5 = icmp sgt i8 %c23, 57
  %6 = or i1 %4, %5
  br i1 %6, label %then24, label %end21

then24:                                           ; preds = %then14
  br label %end9

end21:                                            ; preds = %then14
  %value25 = load i32, i32* %value, align 4
  %7 = mul i32 %value25, 10
  %c26 = load i8, i8* %c, align 1
  %8 = sext i8 %c26 to i32
  %9 = sub i32 %8, 48
  %10 = add i32 %7, %9
  store i32 %10, i32* %value, align 4
  %i27 = load i32, i32* %i, align 4
  %11 = add i32 %i27, 1
  store i32 %11, i32* %i, align 4
  br label %loop

end9:                                             ; preds = %then24, %loop
  %negative29 = load i1, i1* %negative, align 1
  br i1 %negative29, label %then30, label %end28

then30:                                           ; preds = %end9
  %value31 = load i32, i32* %value, align 4
  %12 = sub i32 0, %value31
  ret i32 %12

end28:                                            ; preds = %end9
  %value32 = load i32, i32* %value, align 4
  ret i32 %value32
}

define %String @String.upper(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i3 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %result, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i3, %attr4
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr5 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  store i8 %access8, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %2 = icmp sge i8 %c10, 97
  %c11 = load i8, i8* %c, align 1
  %3 = icmp sle i8 %c11, 122
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end9

then12:                                           ; preds = %then
  %attr13 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %c17 = load i8, i8* %c, align 1
  %5 = sext i8 %c17 to i32
  %6 = sub i32 %5, 32
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access16, align 1
  br label %end9

end9:                                             ; preds = %then12, %then
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result19 = load %String, %String* %result, align 8
  ret %String %result19
}

define %String @String.lower(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %c = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %entry
  %i3 = load i32, i32* %i, align 4
  %attr = getelementptr inbounds %String, %String* %result, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i3, %attr4
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %attr5 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %i7 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr6, i32 %i7
  %access8 = load i8, i8* %access, align 1
  store i8 %access8, i8* %c, align 1
  %c10 = load i8, i8* %c, align 1
  %2 = icmp sge i8 %c10, 65
  %c11 = load i8, i8* %c, align 1
  %3 = icmp sle i8 %c11, 90
  %4 = and i1 %2, %3
  br i1 %4, label %then12, label %end9

then12:                                           ; preds = %then
  %attr13 = getelementptr inbounds %String, %String* %result, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access16 = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %c17 = load i8, i8* %c, align 1
  %5 = sext i8 %c17 to i32
  %6 = add i32 %5, 32
  %7 = trunc i32 %6 to i8
  store i8 %7, i8* %access16, align 1
  br label %end9

end9:                                             ; preds = %then12, %then
  %i18 = load i32, i32* %i, align 4
  %8 = add i32 %i18, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result19 = load %String, %String* %result, align 8
  ret %String %result19
}

define %String @String.substr(%String* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %String*, align 8
  %start = alloca i32, align 4
  %count = alloca i32, align 4
  %result = alloca %String, align 8
  %end7 = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %start, align 4
  store i32 %2, i32* %count, align 4
  store %String zeroinitializer, %String* %result, align 8
  %start1 = load i32, i32* %start, align 4
  %3 = icmp slt i32 %start1, 0
  %count2 = load i32, i32* %count, align 4
  %4 = icmp sle i32 %count2, 0
  %5 = or i1 %3, %4
  %start3 = load i32, i32* %start, align 4
  %self4 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %6 = icmp sge i32 %start3, %attr5
  %7 = or i1 %5, %6
  br i1 %7, label %then, label %end

then:                                             ; preds = %entry
  %result6 = load %String, %String* %result, align 8
  ret %String %result6

end:                                              ; preds = %entry
  %start8 = load i32, i32* %start, align 4
  %count9 = load i32, i32* %count, align 4
  %8 = add i32 %start8, %count9
  store i32 %8, i32* %end7, align 4
  %end11 = load i32, i32* %end7, align 4
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %9 = icmp sgt i32 %end11, %attr14
  br i1 %9, label %then15, label %end10

then15:                                           ; preds = %end
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 1
  %attr18 = load i32, i32* %attr17, align 4
  store i32 %attr18, i32* %end7, align 4
  br label %end10

end10:                                            ; preds = %then15, %end
  %start19 = load i32, i32* %start, align 4
  store i32 %start19, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then23, %end10
  %i21 = load i32, i32* %i, align 4
  %end22 = load i32, i32* %end7, align 4
  %10 = icmp slt i32 %i21, %end22
  br i1 %10, label %then23, label %end20

then23:                                           ; preds = %loop
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 0
  %attr26 = load i8*, i8** %attr25, align 8
  %i27 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr26, i32 %i27
  %access28 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access28)
  %i29 = load i32, i32* %i, align 4
  %11 = add i32 %i29, 1
  store i32 %11, i32* %i, align 4
  br label %loop

end20:                                            ; preds = %loop
  %result30 = load %String, %String* %result, align 8
  ret %String %result30
}

define %String @String.trim(%String* %0) {
entry:
  %self = alloca %String*, align 8
  %result = alloca %String, align 8
  %start = alloca i32, align 4
  %c = alloca i8, align 1
  %space = alloca i1, align 1
  %end23 = alloca i32, align 4
  %c32 = alloca i8, align 1
  %space39 = alloca i1, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store %String zeroinitializer, %String* %result, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %result3 = load %String, %String* %result, align 8
  ret %String %result3

end:                                              ; preds = %entry
  store i32 0, i32* %start, align 4
  br label %loop

loop:                                             ; preds = %end19, %end
  %start5 = load i32, i32* %start, align 4
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %2 = icmp slt i32 %start5, %attr8
  br i1 %2, label %then9, label %end4

then9:                                            ; preds = %loop
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %start13 = load i32, i32* %start, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %start13
  %access14 = load i8, i8* %access, align 1
  store i8 %access14, i8* %c, align 1
  %c15 = load i8, i8* %c, align 1
  %3 = icmp eq i8 %c15, 32
  %c16 = load i8, i8* %c, align 1
  %4 = icmp eq i8 %c16, 9
  %5 = or i1 %3, %4
  %c17 = load i8, i8* %c, align 1
  %6 = icmp eq i8 %c17, 10
  %7 = or i1 %5, %6
  %c18 = load i8, i8* %c, align 1
  %8 = icmp eq i8 %c18, 13
  %9 = or i1 %7, %8
  store i1 %9, i1* %space, align 1
  %space20 = load i1, i1* %space, align 1
  %10 = xor i1 %space20, true
  br i1 %10, label %then21, label %end19

then21:                                           ; preds = %then9
  br label %end4

end19:                                            ; preds = %then9
  %start22 = load i32, i32* %start, align 4
  %11 = add i32 %start22, 1
  store i32 %11, i32* %start, align 4
  br label %loop

end4:                                             ; preds = %then21, %loop
  %self24 = load %String*, %String** %self, align 8
  %attr25 = getelementptr inbounds %String, %String* %self24, i32 0, i32 1
  %attr26 = load i32, i32* %attr25, align 4
  store i32 %attr26, i32* %end23, align 4
  br label %loop27

loop27:                                           ; preds = %end44, %end4
  %end29 = load i32, i32* %end23, align 4
  %start30 = load i32, i32* %start, align 4
  %12 = icmp sgt i32 %end29, %start30
  br i1 %12, label %then31, label %end28

then31:                                           ; preds = %loop27
  %self33 = load %String*, %String** %self, align 8
  %attr34 = getelementptr inbounds %String, %String* %self33, i32 0, i32 0
  %attr35 = load i8*, i8** %attr34, align 8
  %end36 = load i32, i32* %end23, align 4
  %13 = sub i32 %end36, 1
  %access37 = getelementptr inbounds i8, i8* %attr35, i32 %13
  %access38 = load i8, i8* %access37, align 1
  store i8 %access38, i8* %c32, align 1
  %c40 = load i8, i8* %c32, align 1
  %14 = icmp eq i8 %c40, 32
  %c41 = load i8, i8* %c32, align 1
  %15 = icmp eq i8 %c41, 9
  %16 = or i1 %14, %15
  %c42 = load i8, i8* %c32, align 1
  %17 = icmp eq i8 %c42, 10
  %18 = or i1 %16, %17
  %c43 = load i8, i8* %c32, align 1
  %19 = icmp eq i8 %c43, 13
  %20 = or i1 %18, %19
  store i1 %20, i1* %space39, align 1
  %space45 = load i1, i1* %space39, align 1
  %21 = xor i1 %space45, true
  br i1 %21, label %then46, label %end44

then46:                                           ; preds = %then31
  br label %end28

end44:                                            ; preds = %then31
  %end47 = load i32, i32* %end23, align 4
  %22 = sub i32 %end47, 1
  store i32 %22, i32* %end23, align 4
  br label %loop27

end28:                                            ; preds = %then46, %loop27
  %start48 = load i32, i32* %start, align 4
  store i32 %start48, i32* %i, align 4
  br label %loop49

loop49:                                           ; preds = %then53, %end28
  %i51 = load i32, i32* %i, align 4
  %end52 = load i32, i32* %end23, align 4
  %23 = icmp slt i32 %i51, %end52
  br i1 %23, label %then53, label %end50

then53:                                           ; preds = %loop49
  %self54 = load %String*, %String** %self, align 8
  %attr55 = getelementptr inbounds %String, %String* %self54, i32 0, i32 0
  %attr56 = load i8*, i8** %attr55, align 8
  %i57 = load i32, i32* %i, align 4
  %access58 = getelementptr inbounds i8, i8* %attr56, i32 %i57
  %access59 = load i8, i8* %access58, align 1
  call void @String.push(%String* %result, i8 %access59)
  %i60 = load i32, i32* %i, align 4
  %24 = add i32 %i60, 1
  store i32 %24, i32* %i, align 4
  br label %loop49

end50:                                            ; preds = %loop49
  %result61 = load %String, %String* %result, align 8
  ret %String %result61
}

define %String @String.replace(%String* %0, i8* %1, i8* %2) {
entry:
  %self = alloca %String*, align 8
  %old = alloca i8*, align 8
  %new = alloca i8*, align 8
  %result = alloca %String, align 8
  %needle = alloca i32, align 4
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  %found = alloca i1, align 1
  %j = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i8* %1, i8** %old, align 8
  store i8* %2, i8** %new, align 8
  store %String zeroinitializer, %String* %result, align 8
  %old1 = load i8*, i8** %old, align 8
  %3 = call i64 @strlen(i8* %old1)
  %4 = trunc i64 %3 to i32
  store i32 %4, i32* %needle, align 4
  %needle2 = load i32, i32* %needle, align 4
  %5 = icmp eq i32 %needle2, 0
  br i1 %5, label %then, label %end

then:                                             ; preds = %entry
  %self3 = load %String*, %String** %self, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %self3)
  %copy4 = load %String, %String* %copy, align 8
  %6 = bitcast %String* %result to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %6)
  store %String %copy4, %String* %result, align 8
  %result5 = load %String, %String* %result, align 8
  ret %String %result5

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end36, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr9 = load i32, i32* %attr, align 4
  %7 = icmp slt i32 %i7, %attr9
  br i1 %7, label %then10, label %end6

then10:                                           ; preds = %loop
  store i1 false, i1* %found, align 1
  %i12 = load i32, i32* %i, align 4
  %needle13 = load i32, i32* %needle, align 4
  %8 = add i32 %i12, %needle13
  %self14 = load %String*, %String** %self, align 8
  %attr15 = getelementptr inbounds %String, %String* %self14, i32 0, i32 1
  %attr16 = load i32, i32* %attr15, align 4
  %9 = icmp sle i32 %8, %attr16
  br i1 %9, label %then17, label %end11

then17:                                           ; preds = %then10
  store i32 0, i32* %j, align 4
  br label %loop18

loop18:                                           ; preds = %then32, %then17
  %j20 = load i32, i32* %j, align 4
  %needle21 = load i32, i32* %needle, align 4
  %10 = icmp slt i32 %j20, %needle21
  %self22 = load %String*, %String** %self, align 8
  %attr23 = getelementptr inbounds %String, %String* %self22, i32 0, i32 0
  %attr24 = load i8*, i8** %attr23, align 8
  %i25 = load i32, i32* %i, align 4
  %j26 = load i32, i32* %j, align 4
  %11 = add i32 %i25, %j26
  %access = getelementptr inbounds i8, i8* %attr24, i32 %11
  %access27 = load i8, i8* %access, align 1
  %old28 = load i8*, i8** %old, align 8
  %j29 = load i32, i32* %j, align 4
  %access30 = getelementptr inbounds i8, i8* %old28, i32 %j29
  %access31 = load i8, i8* %access30, align 1
  %12 = icmp eq i8 %access27, %access31
  %13 = and i1 %10, %12
  br i1 %13, label %then32, label %end19

then32:                                           ; preds = %loop18
  %j33 = load i32, i32* %j, align 4
  %14 = add i32 %j33, 1
  store i32 %14, i32* %j, align 4
  br label %loop18

end19:                                            ; preds = %loop18
  %j34 = load i32, i32* %j, align 4
  %needle35 = load i32, i32* %needle, align 4
  %15 = icmp eq i32 %j34, %needle35
  store i1 %15, i1* %found, align 1
  br label %end11

end11:                                            ; preds = %end19, %then10
  %found37 = load i1, i1* %found, align 1
  br i1 %found37, label %then38, label %else

then38:                                           ; preds = %end11
  %new39 = load i8*, i8** %new, align 8
  call void @String.join(%String* %result, i8* %new39)
  %needle40 = load i32, i32* %needle, align 4
  %i41 = load i32, i32* %i, align 4
  %16 = add i32 %i41, %needle40
  store i32 %16, i32* %i, align 4
  br label %end36

else:                                             ; preds = %end11
  %self42 = load %String*, %String** %self, align 8
  %attr43 = getelementptr inbounds %String, %String* %self42, i32 0, i32 0
  %attr44 = load i8*, i8** %attr43, align 8
  %i45 = load i32, i32* %i, align 4
  %access46 = getelementptr inbounds i8, i8* %attr44, i32 %i45
  %access47 = load i8, i8* %access46, align 1
  call void @String.push(%String* %result, i8 %access47)
  %i48 = load i32, i32* %i, align 4
  %17 = add i32 %i48, 1
  store i32 %17, i32* %i, align 4
  br label %end36

end36:                                            ; preds = %else, %then38
  br label %loop

end6:                                             ; preds = %loop
  %result49 = load %String, %String* %result, align 8
  ret %String %result49
}

define %String @String.repeat(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %times = alloca i32, align 4
  %result = alloca %String, align 8
  %n = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %times, align 4
  store %String zeroinitializer, %String* %result, align 8
  %times1 = load i32, i32* %times, align 4
  %2 = icmp sle i32 %times1, 0
  %self2 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %3 = icmp eq i32 %attr3, 0
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %result4 = load %String, %String* %result, align 8
  ret %String %result4

end:                                              ; preds = %entry
  store i32 0, i32* %n, align 4
  br label %loop

loop:                                             ; preds = %end10, %end
  %n6 = load i32, i32* %n, align 4
  %times7 = load i32, i32* %times, align 4
  %5 = icmp slt i32 %n6, %times7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  store i32 0, i32* %i, align 4
  br label %loop9

loop9:                                            ; preds = %then15, %then8
  %i11 = load i32, i32* %i, align 4
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp slt i32 %i11, %attr14
  br i1 %6, label %then15, label %end10

then15:                                           ; preds = %loop9
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr18, i32 %i19
  %access20 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access20)
  %i21 = load i32, i32* %i, align 4
  %7 = add i32 %i21, 1
  store i32 %7, i32* %i, align 4
  br label %loop9

end10:                                            ; preds = %loop9
  %n22 = load i32, i32* %n, align 4
  %8 = add i32 %n22, 1
  store i32 %8, i32* %n, align 4
  br label %loop

end5:                                             ; preds = %loop
  %result23 = load %String, %String* %result, align 8
  ret %String %result23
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

define %String @"operator+"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %left1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %right4 = load %String*, %String** %right, align 8
  %attr = getelementptr inbounds %String, %String* %right4, i32 0, i32 1
  %attr5 = load i32, i32* %attr, align 4
  %2 = icmp slt i32 %i3, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %right6 = load %String*, %String** %right, align 8
  %attr7 = getelementptr inbounds %String, %String* %right6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %i9 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %i9
  %access10 = load i8, i8* %access, align 1
  call void @String.push(%String* %result, i8 %access10)
  %i11 = load i32, i32* %i, align 4
  %3 = add i32 %i11, 1
  store i32 %3, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %result12 = load %String, %String* %result, align 8
  ret %String %result12
}

define %String @"operator+.2"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %result = alloca %String, align 8
  %copy = alloca %String, align 8
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator=.1"(%String* %copy, %String* %left1)
  %copy2 = load %String, %String* %copy, align 8
  store %String %copy2, %String* %result, align 8
  %right3 = load i8*, i8** %right, align 8
  call void @String.join(%String* %result, i8* %right3)
  %result4 = load %String, %String* %result, align 8
  ret %String %result4
}

define void @"operator+="(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load i8*, i8** %right, align 8
  call void @String.join(%String* %left1, i8* %right2)
  ret void
}

define i1 @"operator=="(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %right3 = load %String*, %String** %right, align 8
  %attr4 = getelementptr inbounds %String, %String* %right3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp ne i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end12, %end
  %i7 = load i32, i32* %i, align 4
  %left8 = load %String*, %String** %left, align 8
  %attr9 = getelementptr inbounds %String, %String* %left8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %3 = icmp slt i32 %i7, %attr10
  br i1 %3, label %then11, label %end6

then11:                                           ; preds = %loop
  %left13 = load %String*, %String** %left, align 8
  %attr14 = getelementptr inbounds %String, %String* %left13, i32 0, i32 0
  %attr15 = load i8*, i8** %attr14, align 8
  %i16 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr15, i32 %i16
  %access17 = load i8, i8* %access, align 1
  %right18 = load %String*, %String** %right, align 8
  %attr19 = getelementptr inbounds %String, %String* %right18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  %i21 = load i32, i32* %i, align 4
  %access22 = getelementptr inbounds i8, i8* %attr20, i32 %i21
  %access23 = load i8, i8* %access22, align 1
  %4 = icmp ne i8 %access17, %access23
  br i1 %4, label %then24, label %end12

then24:                                           ; preds = %then11
  ret i1 false

end12:                                            ; preds = %then11
  %i25 = load i32, i32* %i, align 4
  %5 = add i32 %i25, 1
  store i32 %5, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  ret i1 true
}

define i1 @"operator==.3"(%String* %0, i8* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca i8*, align 8
  %count = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %left, align 8
  store i8* %1, i8** %right, align 8
  %right1 = load i8*, i8** %right, align 8
  %2 = call i64 @strlen(i8* %right1)
  %3 = trunc i64 %2 to i32
  store i32 %3, i32* %count, align 4
  %left2 = load %String*, %String** %left, align 8
  %attr = getelementptr inbounds %String, %String* %left2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %count4 = load i32, i32* %count, align 4
  %4 = icmp ne i32 %attr3, %count4
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end9, %end
  %i6 = load i32, i32* %i, align 4
  %count7 = load i32, i32* %count, align 4
  %5 = icmp slt i32 %i6, %count7
  br i1 %5, label %then8, label %end5

then8:                                            ; preds = %loop
  %left10 = load %String*, %String** %left, align 8
  %attr11 = getelementptr inbounds %String, %String* %left10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %access14 = load i8, i8* %access, align 1
  %right15 = load i8*, i8** %right, align 8
  %i16 = load i32, i32* %i, align 4
  %access17 = getelementptr inbounds i8, i8* %right15, i32 %i16
  %access18 = load i8, i8* %access17, align 1
  %6 = icmp ne i8 %access14, %access18
  br i1 %6, label %then19, label %end9

then19:                                           ; preds = %then8
  ret i1 false

end9:                                             ; preds = %then8
  %i20 = load i32, i32* %i, align 4
  %7 = add i32 %i20, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end5:                                             ; preds = %loop
  ret i1 true
}

define i1 @"operator!="(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %2 = call i1 @"operator=="(%String* %left1, %String* %right2)
  %3 = xor i1 %2, true
  ret i1 %3
}

define i1 @"operator<"(%String* %0, %String* %1) {
entry:
  %left = alloca %String*, align 8
  %right = alloca %String*, align 8
  store %String* %0, %String** %left, align 8
  store %String* %1, %String** %right, align 8
  %left1 = load %String*, %String** %left, align 8
  %right2 = load %String*, %String** %right, align 8
  %2 = call i32 @String.compare(%String* %left1, %String* %right2)
  %3 = icmp slt i32 %2, 0
  ret i1 %3
}

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.4, i32 0, i32 0), i8* %text1)
  ret void
}

define i32 @main() {
entry:
  %s = alloca %String, align 8
  %copy = alloca %String, align 8
  %t = alloca %String, align 8
  %u = alloca %String, align 8
  %l = alloca %String, align 8
  %rev = alloca %String, align 8
  %copy2 = alloca %String, align 8
  %r = alloca %String, align 8
  %substr.value = alloca %String, align 8
  %repeat.value = alloca %String, align 8
  %a = alloca %String, align 8
  %copy4 = alloca %String, align 8
  %b = alloca %String, align 8
  %copy6 = alloca %String, align 8
  %c = alloca %String, align 8
  %"operator+.value" = alloca %String, align 8
  %n = alloca %String, align 8
  %copy8 = alloca %String, align 8
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.5, i32 0, i32 0))
  %copy1 = load %String, %String* %copy, align 8
  store %String %copy1, %String* %s, align 8
  %0 = call %String @String.trim(%String* %s)
  store %String %0, %String* %t, align 8
  %1 = call i8* @"operator$"(%String* %t)
  %2 = call i32 @String.size(%String* %t)
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.7, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.7, i32 0, i32 0), i32 %2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.8, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %8 = call %String @String.upper(%String* %t)
  store %String %8, %String* %u, align 8
  %9 = call %String @String.lower(%String* %t)
  store %String %9, %String* %l, align 8
  store %String zeroinitializer, %String* %copy2, align 8
  call void @"operator=.1"(%String* %copy2, %String* %t)
  %copy3 = load %String, %String* %copy2, align 8
  store %String %copy3, %String* %rev, align 8
  call void @String.reverse(%String* %rev)
  %10 = call i8* @"operator$"(%String* %u)
  %11 = call i8* @"operator$"(%String* %l)
  %12 = call i8* @"operator$"(%String* %rev)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %14 = add i32 %13, 1
  %15 = sext i32 %14 to i64
  %16 = call i8* @malloc(i64 %15)
  %17 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %16, i64 %15, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i8* %11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i8* %12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %16)
  call void @free(i8* %16)
  %18 = call i32 @String.find(%String* %t, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.14, i32 0, i32 0))
  %19 = call i1 @String.contains(%String* %t, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.16, i32 0, i32 0))
  %20 = call i1 @String.starts_with(%String* %t, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.18, i32 0, i32 0))
  %21 = call i1 @String.ends_with(%String* %t, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.20, i32 0, i32 0))
  %22 = call i32 @String.find(%String* %t, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.22, i32 0, i32 0))
  %23 = select i1 %19, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @3, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @4, i32 0, i32 0)
  %24 = select i1 %20, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %25 = select i1 %21, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @7, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @8, i32 0, i32 0)
  %26 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* %25, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  %27 = add i32 %26, 1
  %28 = sext i32 %27 to i64
  %29 = call i8* @malloc(i64 %28)
  %30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %29, i64 %28, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %18, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i8* %23, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0), i8* %24, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.19, i32 0, i32 0), i8* %25, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %22, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.23, i32 0, i32 0))
  call void @io.out(i8* %29)
  call void @free(i8* %29)
  %31 = call %String @String.replace(%String* %t, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.24, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.25, i32 0, i32 0))
  store %String %31, %String* %r, align 8
  %32 = call i8* @"operator$"(%String* %r)
  %33 = call %String @String.substr(%String* %r, i32 1, i32 3)
  store %String zeroinitializer, %String* %substr.value, align 8
  store %String %33, %String* %substr.value, align 8
  %34 = call i8* @"operator$"(%String* %substr.value)
  %35 = call %String @String.repeat(%String* %r, i32 2)
  store %String zeroinitializer, %String* %repeat.value, align 8
  store %String %35, %String* %repeat.value, align 8
  %36 = call i8* @"operator$"(%String* %repeat.value)
  %37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i8* %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  %38 = add i32 %37, 1
  %39 = sext i32 %38 to i64
  %40 = call i8* @malloc(i64 %39)
  %41 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %40, i64 %39, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @9, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.26, i32 0, i32 0), i8* %32, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.27, i32 0, i32 0), i8* %34, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.28, i32 0, i32 0), i8* %36, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.29, i32 0, i32 0))
  call void @io.out(i8* %40)
  call void @free(i8* %40)
  %42 = bitcast %String* %repeat.value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %42)
  %43 = bitcast %String* %substr.value to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %43)
  store %String zeroinitializer, %String* %copy4, align 8
  call void @"operator="(%String* %copy4, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.30, i32 0, i32 0))
  %copy5 = load %String, %String* %copy4, align 8
  store %String %copy5, %String* %a, align 8
  store %String zeroinitializer, %String* %copy6, align 8
  call void @"operator="(%String* %copy6, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.31, i32 0, i32 0))
  %copy7 = load %String, %String* %copy6, align 8
  store %String %copy7, %String* %b, align 8
  %44 = call %String @"operator+.2"(%String* %a, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.32, i32 0, i32 0))
  store %String zeroinitializer, %String* %"operator+.value", align 8
  store %String %44, %String* %"operator+.value", align 8
  %45 = call %String @"operator+"(%String* %"operator+.value", %String* %b)
  store %String %45, %String* %c, align 8
  %46 = bitcast %String* %"operator+.value" to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %46)
  call void @"operator+="(%String* %c, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.33, i32 0, i32 0))
  %47 = call i8* @"operator$"(%String* %c)
  %48 = call i1 @"operator<"(%String* %a, %String* %b)
  %49 = call i1 @"operator==.3"(%String* %a, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.37, i32 0, i32 0))
  %50 = call i1 @"operator!="(%String* %a, %String* %b)
  %51 = call i32 @String.size(%String* %c)
  %52 = select i1 %48, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @11, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @12, i32 0, i32 0)
  %53 = select i1 %49, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @13, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @14, i32 0, i32 0)
  %54 = select i1 %50, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @15, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @16, i32 0, i32 0)
  %55 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.34, i32 0, i32 0), i8* %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.35, i32 0, i32 0), i8* %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0), i8* %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0), i8* %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.39, i32 0, i32 0), i32 %51, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  %56 = add i32 %55, 1
  %57 = sext i32 %56 to i64
  %58 = call i8* @malloc(i64 %57)
  %59 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %58, i64 %57, i8* getelementptr inbounds ([23 x i8], [23 x i8]* @10, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.34, i32 0, i32 0), i8* %47, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.35, i32 0, i32 0), i8* %52, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.36, i32 0, i32 0), i8* %53, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.38, i32 0, i32 0), i8* %54, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.39, i32 0, i32 0), i32 %51, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.40, i32 0, i32 0))
  call void @io.out(i8* %58)
  call void @free(i8* %58)
  store %String zeroinitializer, %String* %copy8, align 8
  call void @"operator="(%String* %copy8, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.41, i32 0, i32 0))
  %copy9 = load %String, %String* %copy8, align 8
  store %String %copy9, %String* %n, align 8
  %60 = call i32 @String.to_int(%String* %n)
  %61 = add i32 %60, 1
  %62 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.43, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.44, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0))
  %63 = add i32 %62, 1
  %64 = sext i32 %63 to i64
  %65 = call i8* @malloc(i64 %64)
  %66 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %65, i64 %64, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @17, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.42, i32 0, i32 0), i32 %61, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.43, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.44, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.45, i32 0, i32 0))
  call void @io.out(i8* %65)
  call void @free(i8* %65)
  %67 = bitcast %String* %n to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %67)
  %68 = bitcast %String* %c to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %68)
  %69 = bitcast %String* %b to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %69)
  %70 = bitcast %String* %a to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %70)
  %71 = bitcast %String* %r to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %71)
  %72 = bitcast %String* %rev to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %72)
  %73 = bitcast %String* %l to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %73)
  %74 = bitcast %String* %u to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %74)
  %75 = bitcast %String* %t to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %75)
  %76 = bitcast %String* %s to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %76)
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

