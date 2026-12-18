# templates llvm

## 001 — template: struct with a type parameter

```llvm
%"Box<i32>" = type { i32 }

define i32 @main() {
entry:
  %b = alloca %"Box<i32>", align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %b, align 4
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %b, i32 0, i32 0
  store i32 7, i32* %attr, align 4
  %attr1 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %b, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  ret i32 %attr2
}
```

## 002 — template: method that takes the type parameter

```llvm
%"Box<i32>" = type { i32 }

define i32 @main() {
entry:
  %b = alloca %"Box<i32>", align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %b, align 4
  call void @"Box<i32>.set"(%"Box<i32>"* %b, i32 20)
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %b, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}

define void @"Box<i32>.set"(%"Box<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Box<i32>"*, align 8
  %v = alloca i32, align 4
  store %"Box<i32>"* %0, %"Box<i32>"** %self, align 8
  store i32 %1, i32* %v, align 4
  %self1 = load %"Box<i32>"*, %"Box<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %self1, i32 0, i32 0
  %v2 = load i32, i32* %v, align 4
  store i32 %v2, i32* %attr, align 4
  ret void
}
```

## 003 — template: two type parameters

```llvm
%"Pair<i8,i32>" = type { i8, i32 }

define i32 @main() {
entry:
  %p = alloca %"Pair<i8,i32>", align 8
  store %"Pair<i8,i32>" zeroinitializer, %"Pair<i8,i32>"* %p, align 4
  %attr = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 0
  store i8 122, i8* %attr, align 1
  %attr1 = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 1
  store i32 5, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 1
  %attr3 = load i32, i32* %attr2, align 4
  ret i32 %attr3
}
```

## 004 — template: two instances of the same template

```llvm
%"Box<i32>" = type { i32 }
%"Box<i8>" = type { i8 }

define i32 @main() {
entry:
  %a = alloca %"Box<i32>", align 8
  %b = alloca %"Box<i8>", align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %a, align 4
  store %"Box<i8>" zeroinitializer, %"Box<i8>"* %b, align 1
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %"Box<i8>", %"Box<i8>"* %b, i32 0, i32 0
  store i8 97, i8* %attr1, align 1
  %attr2 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %a, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  ret i32 %attr3
}
```

## 005 — template: a template inside itself

```llvm
%"Box<Box<i32>>" = type { %"Box<i32>" }
%"Box<i32>" = type { i32 }

define i32 @main() {
entry:
  %n = alloca %"Box<Box<i32>>", align 8
  store %"Box<Box<i32>>" zeroinitializer, %"Box<Box<i32>>"* %n, align 4
  %attr = getelementptr inbounds %"Box<Box<i32>>", %"Box<Box<i32>>"* %n, i32 0, i32 0
  %attr1 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %attr, i32 0, i32 0
  store i32 9, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Box<Box<i32>>", %"Box<Box<i32>>"* %n, i32 0, i32 0
  %attr3 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %attr2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  ret i32 %attr4
}
```

## 006 — template: proto inside a template keeps its symbol

```llvm
%"Vec<i32>" = type { i32* }

define i32 @main() {
entry:
  %v = alloca %"Vec<i32>", align 8
  store %"Vec<i32>" zeroinitializer, %"Vec<i32>"* %v, align 8
  call void @"Vec<i32>.init"(%"Vec<i32>"* %v)
  call void @operator.clean(%"Vec<i32>"* %v)
  ret i32 0
}

declare i32* @malloc(i64)

declare void @free(i32*)

define void @"Vec<i32>.init"(%"Vec<i32>"* %0) {
entry:
  %self = alloca %"Vec<i32>"*, align 8
  store %"Vec<i32>"* %0, %"Vec<i32>"** %self, align 8
  %self1 = load %"Vec<i32>"*, %"Vec<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %self1, i32 0, i32 0
  %1 = call i32* @malloc(i64 40)
  store i32* %1, i32** %attr, align 8
  ret void
}

define void @operator.clean(%"Vec<i32>"* %0) {
entry:
  %self = alloca %"Vec<i32>"*, align 8
  store %"Vec<i32>"* %0, %"Vec<i32>"** %self, align 8
  %self1 = load %"Vec<i32>"*, %"Vec<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  call void @free(i32* %attr2)
  ret void
}
```

## 007 — template: function called with type arguments

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i8, align 1
  %c = alloca i32, align 4
  %0 = call i32 @"twice<i32>"(i32 5)
  store i32 %0, i32* %a, align 4
  %1 = call i8 @"twice<i8>"(i8 3)
  store i8 %1, i8* %b, align 1
  store i32 0, i32* %c, align 4
  %b1 = load i8, i8* %b, align 1
  %2 = icmp eq i8 %b1, 6
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  store i32 1, i32* %c, align 4
  br label %end

end:                                              ; preds = %then, %entry
  %a2 = load i32, i32* %a, align 4
  %c3 = load i32, i32* %c, align 4
  %3 = add i32 %a2, %c3
  ret i32 %3
}

define i32 @"twice<i32>"(i32 %0) {
entry:
  %v = alloca i32, align 4
  store i32 %0, i32* %v, align 4
  %v1 = load i32, i32* %v, align 4
  %v2 = load i32, i32* %v, align 4
  %1 = add i32 %v1, %v2
  ret i32 %1
}

define i8 @"twice<i8>"(i8 %0) {
entry:
  %v = alloca i8, align 1
  store i8 %0, i8* %v, align 1
  %v1 = load i8, i8* %v, align 1
  %v2 = load i8, i8* %v, align 1
  %1 = add i8 %v1, %v2
  ret i8 %1
}
```

## 009 — templates: too many type arguments

```llvm
```

## 010 — templates: used without type arguments

```llvm
```

## 011 — templates: parameter is not a name

```llvm
```

## 012 — templates: body holds something else

```llvm
```

## 013 — templates: missing colon

```llvm
```

## 014 — template: declared inside a function

```llvm
%"Box<i32>" = type { i32 }

define i32 @main() {
entry:
  %b = alloca %"Box<i32>", align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %b, align 4
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %b, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %b, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  ret i32 %attr2
}
```

## 015 — templates: used outside the scope it is declared in

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Box<i32>" = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer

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
  %b = alloca %"Box<i32>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %b, align 4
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

## 016 — template: Maybe<T> is some(value) or none()

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Maybe<i32>" = type { i32, [1 x i32] }
%"Maybe<i32>.some" = type { i32 }
%"Maybe<i8>" = type { i32, [1 x i8] }
%"Maybe<i32>.none" = type {}
%"Maybe<i8>.some" = type { i8 }
%"Maybe<i8>.none" = type {}
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer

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

define i32 @count_none(%"Maybe<i32>"* %0, i32 %1) {
entry:
  %a = alloca %"Maybe<i32>"*, align 8
  %n = alloca i32, align 4
  %c = alloca i32, align 4
  %i = alloca i32, align 4
  %n11 = alloca i32*, align 8
  store %"Maybe<i32>"* %0, %"Maybe<i32>"** %a, align 8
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
  %a3 = load %"Maybe<i32>"*, %"Maybe<i32>"** %a, align 8
  %i4 = load i32, i32* %i, align 4
  %access = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %a3, i32 %i4
  %attr = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %access, i32 0, i32 0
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
  %attr10 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %access, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr10 to %"Maybe<i32>.some"*
  store i32* null, i32** %n11, align 8
  %attr12 = getelementptr inbounds %"Maybe<i32>.some", %"Maybe<i32>.some"* %6, i32 0, i32 0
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

define i32 @main(i32 %0, i8** %1) {
entry:
  %a = alloca %"Maybe<i32>"*, align 8
  %attr = alloca %"Maybe<i32>", align 8
  %attr4 = alloca %"Maybe<i32>", align 8
  %attr9 = alloca %"Maybe<i32>", align 8
  %attr13 = alloca %"Maybe<i32>", align 8
  %attr17 = alloca %"Maybe<i32>", align 8
  %2 = alloca [5 x %"Maybe<i32>"], align 8
  %s = alloca %"Maybe<i8>"*, align 8
  %attr22 = alloca %"Maybe<i8>", align 8
  %attr27 = alloca %"Maybe<i8>", align 8
  %attr32 = alloca %"Maybe<i8>", align 8
  %3 = alloca [3 x %"Maybe<i8>"], align 8
  %r = alloca i32, align 4
  %c = alloca i8*, align 8
  %c52 = alloca i8*, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %4 = call %"Array<String>" @os.args()
  store %"Array<String>" %4, %"Array<String>"* @os.argv, align 8
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr, align 4
  %attr1 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr, i32 0, i32 1
  %5 = bitcast [1 x i32]* %attr2 to %"Maybe<i32>.none"*
  %attr3 = load %"Maybe<i32>", %"Maybe<i32>"* %attr, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr4, align 4
  %attr5 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr4, i32 0, i32 0
  store i32 0, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr4, i32 0, i32 1
  %6 = bitcast [1 x i32]* %attr6 to %"Maybe<i32>.some"*
  %attr7 = getelementptr inbounds %"Maybe<i32>.some", %"Maybe<i32>.some"* %6, i32 0, i32 0
  store i32 5, i32* %attr7, align 4
  %attr8 = load %"Maybe<i32>", %"Maybe<i32>"* %attr4, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr9, align 4
  %attr10 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr9, i32 0, i32 1
  %7 = bitcast [1 x i32]* %attr11 to %"Maybe<i32>.none"*
  %attr12 = load %"Maybe<i32>", %"Maybe<i32>"* %attr9, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr13, align 4
  %attr14 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr13, i32 0, i32 0
  store i32 1, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr13, i32 0, i32 1
  %8 = bitcast [1 x i32]* %attr15 to %"Maybe<i32>.none"*
  %attr16 = load %"Maybe<i32>", %"Maybe<i32>"* %attr13, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr17, align 4
  %attr18 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr17, i32 0, i32 0
  store i32 0, i32* %attr18, align 4
  %attr19 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr17, i32 0, i32 1
  %9 = bitcast [1 x i32]* %attr19 to %"Maybe<i32>.some"*
  %attr20 = getelementptr inbounds %"Maybe<i32>.some", %"Maybe<i32>.some"* %9, i32 0, i32 0
  store i32 7, i32* %attr20, align 4
  %attr21 = load %"Maybe<i32>", %"Maybe<i32>"* %attr17, align 4
  %10 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 0
  store %"Maybe<i32>" %attr3, %"Maybe<i32>"* %10, align 4
  %11 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 1
  store %"Maybe<i32>" %attr8, %"Maybe<i32>"* %11, align 4
  %12 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 2
  store %"Maybe<i32>" %attr12, %"Maybe<i32>"* %12, align 4
  %13 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 3
  store %"Maybe<i32>" %attr16, %"Maybe<i32>"* %13, align 4
  %14 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 4
  store %"Maybe<i32>" %attr21, %"Maybe<i32>"* %14, align 4
  %15 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 0
  store %"Maybe<i32>"* %15, %"Maybe<i32>"** %a, align 8
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr22, align 4
  %attr23 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr22, i32 0, i32 0
  store i32 0, i32* %attr23, align 4
  %attr24 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr22, i32 0, i32 1
  %16 = bitcast [1 x i8]* %attr24 to %"Maybe<i8>.some"*
  %attr25 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %16, i32 0, i32 0
  store i8 97, i8* %attr25, align 1
  %attr26 = load %"Maybe<i8>", %"Maybe<i8>"* %attr22, align 4
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr27, align 4
  %attr28 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr27, i32 0, i32 0
  store i32 0, i32* %attr28, align 4
  %attr29 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr27, i32 0, i32 1
  %17 = bitcast [1 x i8]* %attr29 to %"Maybe<i8>.some"*
  %attr30 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %17, i32 0, i32 0
  store i8 98, i8* %attr30, align 1
  %attr31 = load %"Maybe<i8>", %"Maybe<i8>"* %attr27, align 4
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr32, align 4
  %attr33 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr32, i32 0, i32 0
  store i32 1, i32* %attr33, align 4
  %attr34 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr32, i32 0, i32 1
  %18 = bitcast [1 x i8]* %attr34 to %"Maybe<i8>.none"*
  %attr35 = load %"Maybe<i8>", %"Maybe<i8>"* %attr32, align 4
  %19 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 0
  store %"Maybe<i8>" %attr26, %"Maybe<i8>"* %19, align 4
  %20 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 1
  store %"Maybe<i8>" %attr31, %"Maybe<i8>"* %20, align 4
  %21 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 2
  store %"Maybe<i8>" %attr35, %"Maybe<i8>"* %21, align 4
  %22 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 0
  store %"Maybe<i8>"* %22, %"Maybe<i8>"** %s, align 8
  %a36 = load %"Maybe<i32>"*, %"Maybe<i32>"** %a, align 8
  %23 = call i32 @count_none(%"Maybe<i32>"* %a36, i32 5)
  %24 = mul i32 %23, 10
  store i32 %24, i32* %r, align 4
  %s37 = load %"Maybe<i8>"*, %"Maybe<i8>"** %s, align 8
  %access = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %s37, i32 2
  %attr38 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access, i32 0, i32 0
  %attr39 = load i32, i32* %attr38, align 4
  %25 = icmp eq i32 %attr39, 1
  br i1 %25, label %then, label %elif

then:                                             ; preds = %entry
  %r40 = load i32, i32* %r, align 4
  %26 = add i32 %r40, 1
  store i32 %26, i32* %r, align 4
  br label %end

elif:                                             ; preds = %entry
  %27 = icmp eq i32 %attr39, 0
  br i1 %27, label %then41, label %end

then41:                                           ; preds = %elif
  %attr42 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access, i32 0, i32 1
  %28 = bitcast [1 x i8]* %attr42 to %"Maybe<i8>.some"*
  store i8* null, i8** %c, align 8
  %attr43 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %28, i32 0, i32 0
  store i8* %attr43, i8** %c, align 8
  br label %end

end:                                              ; preds = %then41, %elif, %then
  %s44 = load %"Maybe<i8>"*, %"Maybe<i8>"** %s, align 8
  %access45 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %s44, i32 0
  %attr46 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access45, i32 0, i32 0
  %attr47 = load i32, i32* %attr46, align 4
  %29 = icmp eq i32 %attr47, 0
  br i1 %29, label %then49, label %elif50

then49:                                           ; preds = %end
  %attr51 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access45, i32 0, i32 1
  %30 = bitcast [1 x i8]* %attr51 to %"Maybe<i8>.some"*
  store i8* null, i8** %c52, align 8
  %attr53 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %30, i32 0, i32 0
  store i8* %attr53, i8** %c52, align 8
  %r54 = load i32, i32* %r, align 4
  %31 = add i32 %r54, 2
  store i32 %31, i32* %r, align 4
  br label %end48

elif50:                                           ; preds = %end
  %32 = icmp eq i32 %attr47, 1
  br i1 %32, label %then55, label %end48

then55:                                           ; preds = %elif50
  br label %end48

end48:                                            ; preds = %then55, %elif50, %then49
  %r56 = load i32, i32* %r, align 4
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %r56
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

## 017 — template: Promise<T> is pending, ok(value) or fail(text)

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Promise<i32>" = type { i32, [1 x i64] }
%"Promise<i32>.pending" = type {}
%"Promise<i32>.ok" = type { i32 }
%"Promise<i32>.fail" = type { i8* }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [5 x i8] c"down\00"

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
  %r = alloca i32, align 4
  %pending = alloca %"Promise<i32>", align 8
  %attr = alloca %"Promise<i32>", align 8
  %ready = alloca %"Promise<i32>", align 8
  %attr4 = alloca %"Promise<i32>", align 8
  %down = alloca %"Promise<i32>", align 8
  %attr9 = alloca %"Promise<i32>", align 8
  %value = alloca i32*, align 8
  %text = alloca i8**, align 8
  %value30 = alloca i32*, align 8
  %text39 = alloca i8**, align 8
  %text47 = alloca i8**, align 8
  %value54 = alloca i32*, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  store i32 0, i32* %r, align 4
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr, align 8
  %attr1 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr, i32 0, i32 1
  %3 = bitcast [1 x i64]* %attr2 to %"Promise<i32>.pending"*
  %attr3 = load %"Promise<i32>", %"Promise<i32>"* %attr, align 8
  store %"Promise<i32>" %attr3, %"Promise<i32>"* %pending, align 8
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr4, align 8
  %attr5 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr4, i32 0, i32 0
  store i32 1, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr4, i32 0, i32 1
  %4 = bitcast [1 x i64]* %attr6 to %"Promise<i32>.ok"*
  %attr7 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %4, i32 0, i32 0
  store i32 40, i32* %attr7, align 4
  %attr8 = load %"Promise<i32>", %"Promise<i32>"* %attr4, align 8
  store %"Promise<i32>" %attr8, %"Promise<i32>"* %ready, align 8
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr9, i32 0, i32 0
  store i32 2, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr9, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr11 to %"Promise<i32>.fail"*
  %attr12 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %5, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0), i8** %attr12, align 8
  %attr13 = load %"Promise<i32>", %"Promise<i32>"* %attr9, align 8
  store %"Promise<i32>" %attr13, %"Promise<i32>"* %down, align 8
  %attr14 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %6 = icmp eq i32 %attr15, 0
  br i1 %6, label %then, label %elif

then:                                             ; preds = %entry
  %r16 = load i32, i32* %r, align 4
  %7 = add i32 %r16, 1
  store i32 %7, i32* %r, align 4
  br label %end

elif:                                             ; preds = %entry
  %8 = icmp eq i32 %attr15, 1
  br i1 %8, label %then17, label %elif18

then17:                                           ; preds = %elif
  %attr19 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr19 to %"Promise<i32>.ok"*
  store i32* null, i32** %value, align 8
  %attr20 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %9, i32 0, i32 0
  store i32* %attr20, i32** %value, align 8
  br label %end

elif18:                                           ; preds = %elif
  %10 = icmp eq i32 %attr15, 2
  br i1 %10, label %then21, label %end

then21:                                           ; preds = %elif18
  %attr22 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 1
  %11 = bitcast [1 x i64]* %attr22 to %"Promise<i32>.fail"*
  store i8** null, i8*** %text, align 8
  %attr23 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %11, i32 0, i32 0
  store i8** %attr23, i8*** %text, align 8
  br label %end

end:                                              ; preds = %then21, %elif18, %then17, %then
  %attr24 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %12 = icmp eq i32 %attr25, 1
  br i1 %12, label %then27, label %elif28

then27:                                           ; preds = %end
  %attr29 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 1
  %13 = bitcast [1 x i64]* %attr29 to %"Promise<i32>.ok"*
  store i32* null, i32** %value30, align 8
  %attr31 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %13, i32 0, i32 0
  store i32* %attr31, i32** %value30, align 8
  %value32 = load i32*, i32** %value30, align 8
  %value33 = load i32, i32* %value32, align 4
  %r34 = load i32, i32* %r, align 4
  %14 = add i32 %r34, %value33
  store i32 %14, i32* %r, align 4
  br label %end26

elif28:                                           ; preds = %end
  %15 = icmp eq i32 %attr25, 0
  br i1 %15, label %then35, label %elif36

then35:                                           ; preds = %elif28
  br label %end26

elif36:                                           ; preds = %elif28
  %16 = icmp eq i32 %attr25, 2
  br i1 %16, label %then37, label %end26

then37:                                           ; preds = %elif36
  %attr38 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 1
  %17 = bitcast [1 x i64]* %attr38 to %"Promise<i32>.fail"*
  store i8** null, i8*** %text39, align 8
  %attr40 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %17, i32 0, i32 0
  store i8** %attr40, i8*** %text39, align 8
  br label %end26

end26:                                            ; preds = %then37, %elif36, %then35, %then27
  %attr41 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 0
  %attr42 = load i32, i32* %attr41, align 4
  %18 = icmp eq i32 %attr42, 2
  br i1 %18, label %then44, label %elif45

then44:                                           ; preds = %end26
  %attr46 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 1
  %19 = bitcast [1 x i64]* %attr46 to %"Promise<i32>.fail"*
  store i8** null, i8*** %text47, align 8
  %attr48 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %19, i32 0, i32 0
  store i8** %attr48, i8*** %text47, align 8
  %r49 = load i32, i32* %r, align 4
  %20 = add i32 %r49, 1
  store i32 %20, i32* %r, align 4
  br label %end43

elif45:                                           ; preds = %end26
  %21 = icmp eq i32 %attr42, 0
  br i1 %21, label %then50, label %elif51

then50:                                           ; preds = %elif45
  br label %end43

elif51:                                           ; preds = %elif45
  %22 = icmp eq i32 %attr42, 1
  br i1 %22, label %then52, label %end43

then52:                                           ; preds = %elif51
  %attr53 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 1
  %23 = bitcast [1 x i64]* %attr53 to %"Promise<i32>.ok"*
  store i32* null, i32** %value54, align 8
  %attr55 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %23, i32 0, i32 0
  store i32* %attr55, i32** %value54, align 8
  br label %end43

end43:                                            ; preds = %then52, %elif51, %then50, %then44
  %r56 = load i32, i32* %r, align 4
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %r56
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

## 018 — template: Vec of T filled with Array push

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Vec<i32>" = type { %"Array<i32>" }
%"Array<i32>" = type { i32*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<i32>.ok" = type { i32* }
%"Mem<i32>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer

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
  %x = alloca %"Vec<i32>", align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  store %"Vec<i32>" zeroinitializer, %"Vec<i32>"* %x, align 8
  call void @"Vec<i32>.init"(%"Vec<i32>"* %x)
  %attr = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  %3 = call i32* @"operator[]"(%"Array<i32>"* %attr, i32 3)
  %4 = load i32, i32* %3, align 4
  store i32 7, i32* %3, align 4
  %attr1 = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  %5 = call i32* @"operator[]"(%"Array<i32>"* %attr1, i32 3)
  %6 = load i32, i32* %5, align 4
  %7 = load i32, i32* %5, align 4
  %attr2 = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  call void @operator.clean.3(%"Array<i32>"* %attr2)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %7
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

define void @"Vec<i32>.init"(%"Vec<i32>"* %0) {
entry:
  %self = alloca %"Vec<i32>"*, align 8
  %i = alloca i32, align 4
  %v = alloca i32, align 4
  store %"Vec<i32>"* %0, %"Vec<i32>"** %self, align 8
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %1 = icmp slt i32 %i1, 10
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  store i32 0, i32* %v, align 4
  %self2 = load %"Vec<i32>"*, %"Vec<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %self2, i32 0, i32 0
  %v3 = load i32, i32* %v, align 4
  call void @"Array<i32>.push"(%"Array<i32>"* %attr, i32 %v3)
  %i4 = load i32, i32* %i, align 4
  %2 = add i32 %i4, 1
  store i32 %2, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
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
  %alloc.value = alloca %"Mem<i32>", align 8
  %grown = alloca i32**, align 8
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
  %capacity4 = load i32, i32* %capacity, align 4
  %3 = call %"Mem<i32>" @"Heap<i32>.alloc"(i32 %capacity4)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %alloc.value, align 8
  store %"Mem<i32>" %3, %"Mem<i32>"* %alloc.value, align 8
  %attr5 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %4 = icmp eq i32 %attr6, 0
  br i1 %4, label %then8, label %elif

then8:                                            ; preds = %end
  %attr9 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr9 to %"Mem<i32>.ok"*
  store i32** null, i32*** %grown, align 8
  %attr10 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %5, i32 0, i32 0
  store i32** %attr10, i32*** %grown, align 8
  %self12 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %6 = icmp sgt i32 %attr14, 0
  br i1 %6, label %then15, label %end11

elif:                                             ; preds = %end
  %7 = icmp eq i32 %attr6, 1
  br i1 %7, label %then44, label %end7

then15:                                           ; preds = %then8
  %grown16 = load i32**, i32*** %grown, align 8
  %grown17 = load i32*, i32** %grown16, align 8
  %self18 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr19 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self18, i32 0, i32 0
  %attr20 = load i32*, i32** %attr19, align 8
  %self21 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self21, i32 0, i32 1
  %attr23 = load i32, i32* %attr22, align 4
  %8 = call %"Mem<i32>" @"Heap<i32>.copy"(i32* %grown17, i32* %attr20, i32 %attr23)
  store %"Mem<i32>" zeroinitializer, %"Mem<i32>"* %copy.value, align 8
  store %"Mem<i32>" %8, %"Mem<i32>"* %copy.value, align 8
  %attr24 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 0
  %attr25 = load i32, i32* %attr24, align 4
  %9 = icmp eq i32 %attr25, 0
  br i1 %9, label %then27, label %elif28

then27:                                           ; preds = %then15
  %attr29 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %copy.value, i32 0, i32 1
  %10 = bitcast [1 x i64]* %attr29 to %"Mem<i32>.ok"*
  store i32** null, i32*** %p, align 8
  %attr30 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %10, i32 0, i32 0
  store i32** %attr30, i32*** %p, align 8
  br label %end26

elif28:                                           ; preds = %then15
  %11 = icmp eq i32 %attr25, 1
  br i1 %11, label %then31, label %end26

then31:                                           ; preds = %elif28
  %grown32 = load i32**, i32*** %grown, align 8
  %grown33 = load i32*, i32** %grown32, align 8
  call void @"Heap<i32>.release"(i32* %grown33)
  ret void

end26:                                            ; preds = %elif28, %then27
  br label %end11

end11:                                            ; preds = %end26, %then8
  %self34 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self34, i32 0, i32 0
  %attr36 = load i32*, i32** %attr35, align 8
  call void @"Heap<i32>.release"(i32* %attr36)
  %self37 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr38 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self37, i32 0, i32 0
  %grown39 = load i32**, i32*** %grown, align 8
  %grown40 = load i32*, i32** %grown39, align 8
  store i32* %grown40, i32** %attr38, align 8
  %self41 = load %"Array<i32>"*, %"Array<i32>"** %self, align 8
  %attr42 = getelementptr inbounds %"Array<i32>", %"Array<i32>"* %self41, i32 0, i32 2
  %capacity43 = load i32, i32* %capacity, align 4
  store i32 %capacity43, i32* %attr42, align 4
  br label %end7

then44:                                           ; preds = %elif
  ret void

end7:                                             ; preds = %elif, %end11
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

define void @operator.clean.3(%"Array<i32>"* %0) {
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

define %"Mem<i32>" @"Heap<i32>.alloc"(i32 %0) {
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

define %"Mem<i32>" @"Heap<i32>.copy"(i32* %0, i32* %1, i32 %2) {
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

define void @"Heap<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}
```

## 019 — heap: Heap alloc copy release returns Mem ok or err

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<P>" = type { i32, [1 x i64] }
%P = type { i32, i32 }
%"Mem<i32>.ok" = type { i32* }
%"Mem<P>.ok" = type { %P* }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i32>.err" = type {}
%"Mem<P>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [1 x i8] zeroinitializer
@str.4 = private global [2 x i8] c" \00"
@str.5 = private global [2 x i8] c" \00"
@str.6 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@str.7 = private global [10 x i8] c"copy err\0A\00"
@str.8 = private global [7 x i8] c"b err\0A\00"
@str.9 = private global [7 x i8] c"a err\0A\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [2 x i8] c" \00"
@str.12 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.13 = private global [7 x i8] c"p err\0A\00"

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
  %a = alloca %"Mem<i32>", align 8
  %ptr = alloca i32**, align 8
  %b = alloca %"Mem<i32>", align 8
  %dst = alloca i32**, align 8
  %c = alloca %"Mem<i32>", align 8
  %out = alloca i32**, align 8
  %ps = alloca %"Mem<P>", align 8
  %rows = alloca %P**, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  %3 = call %"Mem<i32>" @"Heap<i32>.alloc"(i32 3)
  store %"Mem<i32>" %3, %"Mem<i32>"* %a, align 8
  %attr = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %4 = icmp eq i32 %attr1, 0
  br i1 %4, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %a, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr2 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr3 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %5, i32 0, i32 0
  store i32** %attr3, i32*** %ptr, align 8
  %ptr4 = load i32**, i32*** %ptr, align 8
  %ptr5 = load i32*, i32** %ptr4, align 8
  %access = getelementptr inbounds i32, i32* %ptr5, i32 0
  store i32 10, i32* %access, align 4
  %ptr6 = load i32**, i32*** %ptr, align 8
  %ptr7 = load i32*, i32** %ptr6, align 8
  %access8 = getelementptr inbounds i32, i32* %ptr7, i32 1
  store i32 20, i32* %access8, align 4
  %ptr9 = load i32**, i32*** %ptr, align 8
  %ptr10 = load i32*, i32** %ptr9, align 8
  %access11 = getelementptr inbounds i32, i32* %ptr10, i32 2
  store i32 30, i32* %access11, align 4
  %6 = call %"Mem<i32>" @"Heap<i32>.alloc"(i32 3)
  store %"Mem<i32>" %6, %"Mem<i32>"* %b, align 8
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %b, i32 0, i32 0
  %attr13 = load i32, i32* %attr12, align 4
  %7 = icmp eq i32 %attr13, 0
  br i1 %7, label %then15, label %elif16

elif:                                             ; preds = %entry
  %8 = icmp eq i32 %attr1, 1
  br i1 %8, label %then48, label %end

then15:                                           ; preds = %then
  %attr17 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %b, i32 0, i32 1
  %9 = bitcast [1 x i64]* %attr17 to %"Mem<i32>.ok"*
  store i32** null, i32*** %dst, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %9, i32 0, i32 0
  store i32** %attr18, i32*** %dst, align 8
  %dst19 = load i32**, i32*** %dst, align 8
  %dst20 = load i32*, i32** %dst19, align 8
  %ptr21 = load i32**, i32*** %ptr, align 8
  %ptr22 = load i32*, i32** %ptr21, align 8
  %10 = call %"Mem<i32>" @"Heap<i32>.copy"(i32* %dst20, i32* %ptr22, i32 3)
  store %"Mem<i32>" %10, %"Mem<i32>"* %c, align 8
  %attr23 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %c, i32 0, i32 0
  %attr24 = load i32, i32* %attr23, align 4
  %11 = icmp eq i32 %attr24, 0
  br i1 %11, label %then26, label %elif27

elif16:                                           ; preds = %then
  %12 = icmp eq i32 %attr13, 1
  br i1 %12, label %then45, label %end14

then26:                                           ; preds = %then15
  %attr28 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %c, i32 0, i32 1
  %13 = bitcast [1 x i64]* %attr28 to %"Mem<i32>.ok"*
  store i32** null, i32*** %out, align 8
  %attr29 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %13, i32 0, i32 0
  store i32** %attr29, i32*** %out, align 8
  %out30 = load i32**, i32*** %out, align 8
  %out31 = load i32*, i32** %out30, align 8
  %access32 = getelementptr inbounds i32, i32* %out31, i32 0
  %access33 = load i32, i32* %access32, align 4
  %out34 = load i32**, i32*** %out, align 8
  %out35 = load i32*, i32** %out34, align 8
  %access36 = getelementptr inbounds i32, i32* %out35, i32 1
  %access37 = load i32, i32* %access36, align 4
  %out38 = load i32**, i32*** %out, align 8
  %out39 = load i32*, i32** %out38, align 8
  %access40 = getelementptr inbounds i32, i32* %out39, i32 2
  %access41 = load i32, i32* %access40, align 4
  %14 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %access33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %access37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %access41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %15 = add i32 %14, 1
  %16 = sext i32 %15 to i64
  %17 = call i8* @malloc(i64 %16)
  %18 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %17, i64 %16, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.3, i32 0, i32 0), i32 %access33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i32 %access37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0), i32 %access41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %17)
  call void @free(i8* %17)
  br label %end25

elif27:                                           ; preds = %then15
  %19 = icmp eq i32 %attr24, 1
  br i1 %19, label %then42, label %end25

then42:                                           ; preds = %elif27
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.7, i32 0, i32 0))
  br label %end25

end25:                                            ; preds = %then42, %elif27, %then26
  %dst43 = load i32**, i32*** %dst, align 8
  %dst44 = load i32*, i32** %dst43, align 8
  call void @"Heap<i32>.release"(i32* %dst44)
  br label %end14

then45:                                           ; preds = %elif16
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0))
  br label %end14

end14:                                            ; preds = %then45, %elif16, %end25
  %ptr46 = load i32**, i32*** %ptr, align 8
  %ptr47 = load i32*, i32** %ptr46, align 8
  call void @"Heap<i32>.release"(i32* %ptr47)
  br label %end

then48:                                           ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.9, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then48, %elif, %end14
  %20 = call %"Mem<P>" @"Heap<P>.alloc"(i32 2)
  store %"Mem<P>" %20, %"Mem<P>"* %ps, align 8
  %attr49 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %ps, i32 0, i32 0
  %attr50 = load i32, i32* %attr49, align 4
  %21 = icmp eq i32 %attr50, 0
  br i1 %21, label %then52, label %elif53

then52:                                           ; preds = %end
  %attr54 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %ps, i32 0, i32 1
  %22 = bitcast [1 x i64]* %attr54 to %"Mem<P>.ok"*
  store %P** null, %P*** %rows, align 8
  %attr55 = getelementptr inbounds %"Mem<P>.ok", %"Mem<P>.ok"* %22, i32 0, i32 0
  store %P** %attr55, %P*** %rows, align 8
  %rows56 = load %P**, %P*** %rows, align 8
  %rows57 = load %P*, %P** %rows56, align 8
  %access58 = getelementptr inbounds %P, %P* %rows57, i32 1
  %attr59 = getelementptr inbounds %P, %P* %access58, i32 0, i32 1
  store i32 7, i32* %attr59, align 4
  %rows60 = load %P**, %P*** %rows, align 8
  %rows61 = load %P*, %P** %rows60, align 8
  %access62 = getelementptr inbounds %P, %P* %rows61, i32 0
  %attr63 = getelementptr inbounds %P, %P* %access62, i32 0, i32 0
  %attr64 = load i32, i32* %attr63, align 4
  %rows65 = load %P**, %P*** %rows, align 8
  %rows66 = load %P*, %P** %rows65, align 8
  %access67 = getelementptr inbounds %P, %P* %rows66, i32 1
  %attr68 = getelementptr inbounds %P, %P* %access67, i32 0, i32 1
  %attr69 = load i32, i32* %attr68, align 4
  %23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %attr64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %attr69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  %24 = add i32 %23, 1
  %25 = sext i32 %24 to i64
  %26 = call i8* @malloc(i64 %25)
  %27 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %26, i64 %25, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i32 %attr64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0), i32 %attr69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0))
  call void @io.out(i8* %26)
  call void @free(i8* %26)
  %rows70 = load %P**, %P*** %rows, align 8
  %rows71 = load %P*, %P** %rows70, align 8
  call void @"Heap<P>.release"(%P* %rows71)
  br label %end51

elif53:                                           ; preds = %end
  %28 = icmp eq i32 %attr50, 1
  br i1 %28, label %then72, label %end51

then72:                                           ; preds = %elif53
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.13, i32 0, i32 0))
  br label %end51

end51:                                            ; preds = %then72, %elif53, %then52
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

define %"Mem<i32>" @"Heap<i32>.alloc"(i32 %0) {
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

define %"Mem<i32>" @"Heap<i32>.copy"(i32* %0, i32* %1, i32 %2) {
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

define void @"Heap<i32>.release"(i32* %0) {
entry:
  %data = alloca i32*, align 8
  store i32* %0, i32** %data, align 8
  %data1 = load i32*, i32** %data, align 8
  %1 = bitcast i32* %data1 to i8*
  call void @free(i8* %1)
  ret void
}

define %"Mem<P>" @"Heap<P>.alloc"(i32 %0) {
entry:
  %count = alloca i32, align 4
  %attr = alloca %"Mem<P>", align 8
  %raw = alloca i8*, align 8
  %attr9 = alloca %"Mem<P>", align 8
  %attr13 = alloca %"Mem<P>", align 8
  store i32 %0, i32* %count, align 4
  %count1 = load i32, i32* %count, align 4
  %1 = icmp slt i32 %count1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  store %"Mem<P>" zeroinitializer, %"Mem<P>"* %attr, align 8
  %attr2 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr, i32 0, i32 1
  %2 = bitcast [1 x i64]* %attr3 to %"Mem<P>.err"*
  %attr4 = load %"Mem<P>", %"Mem<P>"* %attr, align 8
  ret %"Mem<P>" %attr4

end:                                              ; preds = %entry
  %count5 = load i32, i32* %count, align 4
  %3 = sext i32 %count5 to i64
  %4 = call i8* @calloc(i64 %3, i64 mul nuw (i64 ptrtoint (i32* getelementptr (i32, i32* null, i32 1) to i64), i64 2))
  store i8* %4, i8** %raw, align 8
  %raw7 = load i8*, i8** %raw, align 8
  %5 = icmp eq i8* %raw7, null
  br i1 %5, label %then8, label %end6

then8:                                            ; preds = %end
  store %"Mem<P>" zeroinitializer, %"Mem<P>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr9, i32 0, i32 0
  store i32 1, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr9, i32 0, i32 1
  %6 = bitcast [1 x i64]* %attr11 to %"Mem<P>.err"*
  %attr12 = load %"Mem<P>", %"Mem<P>"* %attr9, align 8
  ret %"Mem<P>" %attr12

end6:                                             ; preds = %end
  store %"Mem<P>" zeroinitializer, %"Mem<P>"* %attr13, align 8
  %attr14 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %attr13, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr15 to %"Mem<P>.ok"*
  %raw16 = load i8*, i8** %raw, align 8
  %8 = bitcast i8* %raw16 to %P*
  %attr17 = getelementptr inbounds %"Mem<P>.ok", %"Mem<P>.ok"* %7, i32 0, i32 0
  store %P* %8, %P** %attr17, align 8
  %attr18 = load %"Mem<P>", %"Mem<P>"* %attr13, align 8
  ret %"Mem<P>" %attr18
}

define void @"Heap<P>.release"(%P* %0) {
entry:
  %data = alloca %P*, align 8
  store %P* %0, %P** %data, align 8
  %data1 = load %P*, %P** %data, align 8
  %1 = bitcast %P* %data1 to i8*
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

## 020 — template: Heap of i8[] rows, sizeof through T

```llvm
%"Array<String>" = type { %String*, i32, i32 }
%String = type { i8*, i32, i32 }
%"Mem<char>" = type { i32, [1 x i64] }
%"Mem<char>.ok" = type { i8* }
%"Mem<i8[]>" = type { i32, [1 x i64] }
%"Mem<i8[]>.ok" = type { i8** }
%"Array<char>" = type { i8*, i32, i32 }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i8[]>.err" = type {}
%"Mem<char>.err" = type {}
%"Mem<String>.err" = type {}

@ura.argc = global i32 0
@ura.argv = global i8** null
@os.argc = global i32 0
@os.argv = global %"Array<String>" zeroinitializer
@str = private global [3 x i8] c"%s\00"
@str.3 = private global [2 x i8] c"a\00"
@str.4 = private global [2 x i8] c"b\00"
@str.5 = private global [1 x i8] zeroinitializer
@str.6 = private global [2 x i8] c" \00"
@str.7 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1
@str.8 = private global [5 x i8] c"err\0A\00"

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
  %alloc.value = alloca %"Mem<i8[]>", align 8
  %rows = alloca i8***, align 8
  store i32 %0, i32* @ura.argc, align 4
  store i8** %1, i8*** @ura.argv, align 8
  %ura.argc = load i32, i32* @ura.argc, align 4
  store i32 %ura.argc, i32* @os.argc, align 4
  %2 = call %"Array<String>" @os.args()
  store %"Array<String>" %2, %"Array<String>"* @os.argv, align 8
  %3 = call %"Mem<i8[]>" @"Heap<i8[]>.alloc"(i32 2)
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %alloc.value, align 8
  store %"Mem<i8[]>" %3, %"Mem<i8[]>"* %alloc.value, align 8
  %attr = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %4 = icmp eq i32 %attr1, 0
  br i1 %4, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 1
  %5 = bitcast [1 x i64]* %attr2 to %"Mem<i8[]>.ok"*
  store i8*** null, i8**** %rows, align 8
  %attr3 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %5, i32 0, i32 0
  store i8*** %attr3, i8**** %rows, align 8
  %rows4 = load i8***, i8**** %rows, align 8
  %rows5 = load i8**, i8*** %rows4, align 8
  %access = getelementptr inbounds i8*, i8** %rows5, i32 0
  store i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8** %access, align 8
  %rows6 = load i8***, i8**** %rows, align 8
  %rows7 = load i8**, i8*** %rows6, align 8
  %access8 = getelementptr inbounds i8*, i8** %rows7, i32 1
  store i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0), i8** %access8, align 8
  %rows9 = load i8***, i8**** %rows, align 8
  %rows10 = load i8**, i8*** %rows9, align 8
  %access11 = getelementptr inbounds i8*, i8** %rows10, i32 0
  %access12 = load i8*, i8** %access11, align 8
  %rows13 = load i8***, i8**** %rows, align 8
  %rows14 = load i8**, i8*** %rows13, align 8
  %access15 = getelementptr inbounds i8*, i8** %rows14, i32 1
  %access16 = load i8*, i8** %access15, align 8
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i8* %access12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %access16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.5, i32 0, i32 0), i8* %access12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0), i8* %access16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.7, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
  %rows17 = load i8***, i8**** %rows, align 8
  %rows18 = load i8**, i8*** %rows17, align 8
  call void @"Heap<i8[]>.release"(i8** %rows18)
  br label %end

elif:                                             ; preds = %entry
  %11 = icmp eq i32 %attr1, 1
  br i1 %11, label %then19, label %end

then19:                                           ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.8, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then19, %elif, %then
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

define %"Mem<i8[]>" @"Heap<i8[]>.alloc"(i32 %0) {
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

define void @"Heap<i8[]>.release"(i8** %0) {
entry:
  %data = alloca i8**, align 8
  store i8** %0, i8*** %data, align 8
  %data1 = load i8**, i8*** %data, align 8
  %1 = bitcast i8** %data1 to i8*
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

