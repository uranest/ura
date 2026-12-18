# modules llvm

## 001 — macro: @if/@elif/@else selects the matching platform branch

```llvm
@str = private global [6 x i8] c"unix\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 002 — macro: or joins two platform checks

```llvm
@str = private global [7 x i8] c"posix\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 003 — macro: a non-matching branch is cleaned before parsing

```llvm
@str = private global [6 x i8] c"kept\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 004 — macro: a platform-gated top-level declaration

```llvm
@n = global i32 0
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  store i32 7, i32* @n, align 4
  %n = load i32, i32* @n, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %n)
  ret i32 0
}
```

## 005 — macro: @if selects a return inside a function

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @tag() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = call i32 @tag()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 006 — macro: @if inside a struct picks an attribute

```llvm
%Box = type { i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %b = alloca %Box, align 8
  store %Box zeroinitializer, %Box* %b, align 4
  %attr = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Box, %Box* %b, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret i32 0
}
```

## 007 — lexer: use missing opening quote

```llvm
```

## 008 — lexer: use with unclosed quote

```llvm
```

## 009 — lexer: link missing opening quote

```llvm
```

## 010 — lexer: link with unclosed quote

```llvm
```

## 011 — mod: a module function is called with ::

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @lib.foo() {
entry:
  ret i32 1
}

define i32 @main() {
entry:
  %0 = call i32 @lib.foo()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 012 — mod: nested modules: a::b::f()

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @a.b.f() {
entry:
  ret i32 42
}

define i32 @main() {
entry:
  %0 = call i32 @a.b.f()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 014 — mod: a module may be referenced before it is declared

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 @later.hi()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}

define i32 @later.hi() {
entry:
  ret i32 7
}
```

## 015 — mod: a module function calls a sibling unqualified

```llvm
@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @m.helper() {
entry:
  ret i32 5
}

define i32 @m.use_it() {
entry:
  %0 = call i32 @m.helper()
  %1 = add i32 %0, 1
  ret i32 %1
}

define i32 @main() {
entry:
  %0 = call i32 @m.use_it()
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %0)
  ret i32 0
}
```

## 016 — mod: a struct declared in a module, used as mod::Type

```llvm
%Point = type { i32 }

@str = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 9, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %attr2)
  ret i32 0
}
```

## 018 — mod: calling a module member with . is an error

```llvm
```

## 019 — mod: an unknown member of a known module is an error

```llvm
```

## 020 — mod: a global inside a module, read and written with ::

```llvm
@lib.x = global i32 0
@str = private global [4 x i8] c"%d \00"
@str.1 = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define void @lib.bump() {
entry:
  %lib.x = load i32, i32* @lib.x, align 4
  %0 = add i32 %lib.x, 1
  store i32 %0, i32* @lib.x, align 4
  ret void
}

define i32 @main() {
entry:
  store i32 5, i32* @lib.x, align 4
  %lib.x = load i32, i32* @lib.x, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 %lib.x)
  call void @lib.bump()
  %lib.x1 = load i32, i32* @lib.x, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i32 %lib.x1)
  ret i32 0
}
```

## 021 — mod: a module call is arity-checked

```llvm
```

## 023 — mod: a struct attribute with the name of a module global

```llvm
%Point = type { i32 }

@geo.x = global i32 0
@str = private global [7 x i8] c"%d %d\0A\00"

declare i32 @printf(i8*, ...)

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %geo.x = load i32, i32* @geo.x, align 4
  %self1 = load %Point*, %Point** %self, align 8
  %attr = getelementptr inbounds %Point, %Point* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str, i32 0, i32 0), i32 %geo.x, i32 %attr2)
  ret void
}

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store i32 1, i32* @geo.x, align 4
  store %Point zeroinitializer, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 2, i32* %attr, align 4
  call void @Point.show(%Point* %p)
  ret i32 0
}
```

## 024 — ura::line, ura::filename, ura::function

```llvm
%Point = type { i32 }

@str = private global [13 x i8] c"%s:%d in %s\0A\00"
@str.1 = private global [9 x i8] c"test.ura\00"
@str.2 = private global [6 x i8] c"where\00"
@str.3 = private global [7 x i8] c"%s %d\0A\00"
@str.4 = private global [5 x i8] c"show\00"
@str.5 = private global [4 x i8] c"%d\0A\00"

declare i32 @printf(i8*, ...)

define void @where() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.1, i32 0, i32 0), i32 8, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  ret void
}

define void @Point.show(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.4, i32 0, i32 0), i32 13)
  ret void
}

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  %n = alloca i32, align 4
  call void @where()
  store %Point zeroinitializer, %Point* %p, align 4
  call void @Point.show(%Point* %p)
  store i32 20, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.5, i32 0, i32 0), i32 %n1)
  ret i32 0
}
```

## 030 — macro: has() is false for a library that is not there

```llvm
@str = private global [12 x i8] c"no nothing\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str, i32 0, i32 0))
  ret i32 0
}
```

## 031 — macro: @error stops the build with a message

```llvm
```

## 032 — macro: @if on something it can't check

```llvm
```

## 033 — macros: @if / @elif / @else on os and has()

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@name = global i8* null
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [5 x i8] c"unix\00"
@str.4 = private global [7 x i8] c"other\0A\00"

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %alloc.value = alloca %"Mem<char>", align 8
  %grown = alloca i8**, align 8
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
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = call %"Mem<char>" @"Heap<char>.alloc"(i32 %capacity4)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %3, %"Mem<char>"* %alloc.value, align 8
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 0
  br i1 %4, label %then8, label %elif

then8:                                            ; preds = %end
  %attr9 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %"Mem<char>.ok"*
  store i8** null, i8*** %grown, align 8
  %attr10 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %5, i32 0, i32 0
  store i8** %attr10, i8*** %grown, align 8
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sgt i32 %attr14, 0
  br i1 %6, label %then15, label %end11

elif:                                             ; preds = %end
  %7 = icmp eq i32 %attr6, 1
  br i1 %7, label %then44, label %end7

then15:                                           ; preds = %then8
  %grown16 = load i8**, i8*** %grown, align 8
  %grown17 = load i8*, i8** %grown16, align 8
  %self18 = load %String*, %String** %self, align 8
  %attr19 = getelementptr inbounds %String, %String* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %8 = call %"Mem<char>" @"Heap<char>.copy"(i8* %grown17, i8* %attr20, i32 %attr23)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %8, %"Mem<char>"* %copy.value, align 8
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %9 = icmp eq i32 %attr25, 0
  br i1 %9, label %then27, label %elif28

then27:                                           ; preds = %then15
  %attr29 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr29 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr30 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %10, i32 0, i32 0
  store i8** %attr30, i8*** %p, align 8
  br label %end26

elif28:                                           ; preds = %then15
  %11 = icmp eq i32 %attr25, 1
  br i1 %11, label %then31, label %end26

then31:                                           ; preds = %elif28
  %grown32 = load i8**, i8*** %grown, align 8
  %grown33 = load i8*, i8** %grown32, align 8
  call void @"Heap<char>.release"(i8* %grown33)
  ret void

end26:                                            ; preds = %elif28, %then27
  br label %end11

end11:                                            ; preds = %end26, %then8
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 0
  %attr36 = load i8*, i8** %attr35, align 8
  call void @"Heap<char>.release"(i8* %attr36)
  %self37 = load %String*, %String** %self, align 8
  %attr38 = getelementptr inbounds %String, %String* %self37, i32 0, i32 0
  %grown39 = load i8**, i8*** %grown, align 8
  %grown40 = load i8*, i8** %grown39, align 8
  store i8* %grown40, i8** %attr38, align 8
  %self41 = load %String*, %String** %self, align 8
  %attr42 = getelementptr inbounds %String, %String* %self41, i32 0, i32 2
  %capacity43 = load i32, i32* %capacity, align 4
  store i32 %capacity43, i32* %attr42, align 4
  br label %end7

then44:                                           ; preds = %elif
  ret void

end7:                                             ; preds = %elif, %end11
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
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.3, i32 0, i32 0), i8** @name, align 8
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.4, i32 0, i32 0))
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
  %alloc.value = alloca %"Mem<String>", align 8
  %grown = alloca %String**, align 8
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
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = call %"Mem<String>" @"Heap<String>.alloc"(i32 %capacity4)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %3, %"Mem<String>"* %alloc.value, align 8
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 0
  br i1 %4, label %then8, label %elif

then8:                                            ; preds = %end
  %attr9 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %"Mem<String>.ok"*
  store %String** null, %String*** %grown, align 8
  %attr10 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %5, i32 0, i32 0
  store %String** %attr10, %String*** %grown, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sgt i32 %attr14, 0
  br i1 %6, label %then15, label %end11

elif:                                             ; preds = %end
  %7 = icmp eq i32 %attr6, 1
  br i1 %7, label %then44, label %end7

then15:                                           ; preds = %then8
  %grown16 = load %String**, %String*** %grown, align 8
  %grown17 = load %String*, %String** %grown16, align 8
  %self18 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self18, i32 0, i32 0
  %attr20 = load %String*, %String** %attr19, align 8
  %self21 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %8 = call %"Mem<String>" @"Heap<String>.copy"(%String* %grown17, %String* %attr20, i32 %attr23)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %8, %"Mem<String>"* %copy.value, align 8
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %9 = icmp eq i32 %attr25, 0
  br i1 %9, label %then27, label %elif28

then27:                                           ; preds = %then15
  %attr29 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr29 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr30 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %10, i32 0, i32 0
  store %String** %attr30, %String*** %p, align 8
  br label %end26

elif28:                                           ; preds = %then15
  %11 = icmp eq i32 %attr25, 1
  br i1 %11, label %then31, label %end26

then31:                                           ; preds = %elif28
  %grown32 = load %String**, %String*** %grown, align 8
  %grown33 = load %String*, %String** %grown32, align 8
  call void @"Heap<String>.release"(%String* %grown33)
  ret void

end26:                                            ; preds = %elif28, %then27
  br label %end11

end11:                                            ; preds = %end26, %then8
  %self34 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self34, i32 0, i32 0
  %attr36 = load %String*, %String** %attr35, align 8
  call void @"Heap<String>.release"(%String* %attr36)
  %self37 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr38 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self37, i32 0, i32 0
  %grown39 = load %String**, %String*** %grown, align 8
  %grown40 = load %String*, %String** %grown39, align 8
  store %String* %grown40, %String** %attr38, align 8
  %self41 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr42 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self41, i32 0, i32 2
  %capacity43 = load i32, i32* %capacity, align 4
  store i32 %capacity43, i32* %attr42, align 4
  br label %end7

then44:                                           ; preds = %elif
  ret void

end7:                                             ; preds = %elif, %end11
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

define %"Mem<char>" @"Heap<char>.alloc"(i32 %0) {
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

define %"Mem<char>" @"Heap<char>.copy"(i8* %0, i8* %1, i32 %2) {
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

define void @"Heap<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Heap<String>.alloc"(i32 %0) {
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

define %"Mem<String>" @"Heap<String>.copy"(%String* %0, %String* %1, i32 %2) {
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

define void @"Heap<String>.release"(%String* %0) {
entry:
  %data = alloca %String*, align 8
  store %String* %0, %String** %data, align 8
  %data1 = load %String*, %String** %data, align 8
  %1 = bitcast %String* %data1 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 034 — os: argc and argv from mod os

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [7 x i8] c"argc: \00"
@str.4 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.5 = private global [7 x i8] c"argv: \00"
@str.6 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

declare i32 @dprintf(i32, i8*, ...)

declare i8* @calloc(i64, i64)

declare void @free(i8*)

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %capacity = alloca i32, align 4
  %alloc.value = alloca %"Mem<char>", align 8
  %grown = alloca i8**, align 8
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
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = call %"Mem<char>" @"Heap<char>.alloc"(i32 %capacity4)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %alloc.value, align 8
  store %"Mem<char>" %3, %"Mem<char>"* %alloc.value, align 8
  %attr5 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 0
  br i1 %4, label %then8, label %elif

then8:                                            ; preds = %end
  %attr9 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %"Mem<char>.ok"*
  store i8** null, i8*** %grown, align 8
  %attr10 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %5, i32 0, i32 0
  store i8** %attr10, i8*** %grown, align 8
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sgt i32 %attr14, 0
  br i1 %6, label %then15, label %end11

elif:                                             ; preds = %end
  %7 = icmp eq i32 %attr6, 1
  br i1 %7, label %then44, label %end7

then15:                                           ; preds = %then8
  %grown16 = load i8**, i8*** %grown, align 8
  %grown17 = load i8*, i8** %grown16, align 8
  %self18 = load %String*, %String** %self, align 8
  %attr19 = getelementptr inbounds %String, %String* %self18, i32 0, i32 0
  %attr20 = load i8*, i8** %attr19, align 8
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %8 = call %"Mem<char>" @"Heap<char>.copy"(i8* %grown17, i8* %attr20, i32 %attr23)
  store %"Mem<char>" zeroinitializer, %"Mem<char>"* %copy.value, align 8
  store %"Mem<char>" %8, %"Mem<char>"* %copy.value, align 8
  %attr24 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %9 = icmp eq i32 %attr25, 0
  br i1 %9, label %then27, label %elif28

then27:                                           ; preds = %then15
  %attr29 = getelementptr inbounds %"Mem<char>", %"Mem<char>"* %copy.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr29 to %"Mem<char>.ok"*
  store i8** null, i8*** %p, align 8
  %attr30 = getelementptr inbounds %"Mem<char>.ok", %"Mem<char>.ok"* %10, i32 0, i32 0
  store i8** %attr30, i8*** %p, align 8
  br label %end26

elif28:                                           ; preds = %then15
  %11 = icmp eq i32 %attr25, 1
  br i1 %11, label %then31, label %end26

then31:                                           ; preds = %elif28
  %grown32 = load i8**, i8*** %grown, align 8
  %grown33 = load i8*, i8** %grown32, align 8
  call void @"Heap<char>.release"(i8* %grown33)
  ret void

end26:                                            ; preds = %elif28, %then27
  br label %end11

end11:                                            ; preds = %end26, %then8
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 0
  %attr36 = load i8*, i8** %attr35, align 8
  call void @"Heap<char>.release"(i8* %attr36)
  %self37 = load %String*, %String** %self, align 8
  %attr38 = getelementptr inbounds %String, %String* %self37, i32 0, i32 0
  %grown39 = load i8**, i8*** %grown, align 8
  %grown40 = load i8*, i8** %grown39, align 8
  store i8* %grown40, i8** %attr38, align 8
  %self41 = load %String*, %String** %self, align 8
  %attr42 = getelementptr inbounds %String, %String* %self41, i32 0, i32 2
  %capacity43 = load i32, i32* %capacity, align 4
  store i32 %capacity43, i32* %attr42, align 4
  br label %end7

then44:                                           ; preds = %elif
  ret void

end7:                                             ; preds = %elif, %end11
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
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  %os.argc = load i32, i32* @os.argc, align 4
  %3 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %os.argc, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %4 = add i32 %3, 1
  %5 = sext i32 %4 to i64
  %6 = call i8* @malloc(i64 %5)
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %6, i64 %5, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i32 %os.argc, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %6)
  call void @free(i8* %6)
  %8 = call i32 @"Array<String>.len"(%"Array<String>"* @os.argv)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.5, i32 0, i32 0), i32 %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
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
  %alloc.value = alloca %"Mem<String>", align 8
  %grown = alloca %String**, align 8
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
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = call %"Mem<String>" @"Heap<String>.alloc"(i32 %capacity4)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %alloc.value, align 8
  store %"Mem<String>" %3, %"Mem<String>"* %alloc.value, align 8
  %attr5 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 0
  br i1 %4, label %then8, label %elif

then8:                                            ; preds = %end
  %attr9 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %"Mem<String>.ok"*
  store %String** null, %String*** %grown, align 8
  %attr10 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %5, i32 0, i32 0
  store %String** %attr10, %String*** %grown, align 8
  %self12 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sgt i32 %attr14, 0
  br i1 %6, label %then15, label %end11

elif:                                             ; preds = %end
  %7 = icmp eq i32 %attr6, 1
  br i1 %7, label %then44, label %end7

then15:                                           ; preds = %then8
  %grown16 = load %String**, %String*** %grown, align 8
  %grown17 = load %String*, %String** %grown16, align 8
  %self18 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self18, i32 0, i32 0
  %attr20 = load %String*, %String** %attr19, align 8
  %self21 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %8 = call %"Mem<String>" @"Heap<String>.copy"(%String* %grown17, %String* %attr20, i32 %attr23)
  store %"Mem<String>" zeroinitializer, %"Mem<String>"* %copy.value, align 8
  store %"Mem<String>" %8, %"Mem<String>"* %copy.value, align 8
  %attr24 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %9 = icmp eq i32 %attr25, 0
  br i1 %9, label %then27, label %elif28

then27:                                           ; preds = %then15
  %attr29 = getelementptr inbounds %"Mem<String>", %"Mem<String>"* %copy.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr29 to %"Mem<String>.ok"*
  store %String** null, %String*** %p, align 8
  %attr30 = getelementptr inbounds %"Mem<String>.ok", %"Mem<String>.ok"* %10, i32 0, i32 0
  store %String** %attr30, %String*** %p, align 8
  br label %end26

elif28:                                           ; preds = %then15
  %11 = icmp eq i32 %attr25, 1
  br i1 %11, label %then31, label %end26

then31:                                           ; preds = %elif28
  %grown32 = load %String**, %String*** %grown, align 8
  %grown33 = load %String*, %String** %grown32, align 8
  call void @"Heap<String>.release"(%String* %grown33)
  ret void

end26:                                            ; preds = %elif28, %then27
  br label %end11

end11:                                            ; preds = %end26, %then8
  %self34 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self34, i32 0, i32 0
  %attr36 = load %String*, %String** %attr35, align 8
  call void @"Heap<String>.release"(%String* %attr36)
  %self37 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr38 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self37, i32 0, i32 0
  %grown39 = load %String**, %String*** %grown, align 8
  %grown40 = load %String*, %String** %grown39, align 8
  store %String* %grown40, %String** %attr38, align 8
  %self41 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr42 = getelementptr inbounds %"Array<String>", %"Array<String>"* %self41, i32 0, i32 2
  %capacity43 = load i32, i32* %capacity, align 4
  store i32 %capacity43, i32* %attr42, align 4
  br label %end7

then44:                                           ; preds = %elif
  ret void

end7:                                             ; preds = %elif, %end11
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

define i32 @"Array<String>.len"(%"Array<String>"* %0) {
entry:
  %self = alloca %"Array<String>"*, align 8
  store %"Array<String>"* %0, %"Array<String>"** %self, align 8
  %self1 = load %"Array<String>"*, %"Array<String>"** %self, align 8
  %attr = getelementptr inbounds %"Array<String>", %"Array<String>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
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

define %"Mem<char>" @"Heap<char>.alloc"(i32 %0) {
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

define %"Mem<char>" @"Heap<char>.copy"(i8* %0, i8* %1, i32 %2) {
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

define void @"Heap<char>.release"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %data1 = load i8*, i8** %data, align 8
  call void @free(i8* %data1)
  ret void
}

define %"Mem<String>" @"Heap<String>.alloc"(i32 %0) {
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

define %"Mem<String>" @"Heap<String>.copy"(%String* %0, %String* %1, i32 %2) {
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

define void @"Heap<String>.release"(%String* %0) {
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

