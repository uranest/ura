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
%"Box<i32>" = type { i32 }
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
@str = private global [5 x i8] c"\1B[0m\00"
@str.3 = private global [5 x i8] c"\1B[1m\00"
@str.4 = private global [5 x i8] c"\1B[2m\00"
@str.5 = private global [6 x i8] c"\1B[31m\00"
@str.6 = private global [6 x i8] c"\1B[32m\00"
@str.7 = private global [6 x i8] c"\1B[33m\00"
@str.8 = private global [6 x i8] c"\1B[34m\00"
@str.9 = private global [6 x i8] c"\1B[35m\00"
@str.10 = private global [6 x i8] c"\1B[36m\00"
@str.11 = private global [6 x i8] c"\1B[37m\00"

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %match.1138 = alloca i8*, align 8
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
  store i8* null, i8** %match.1138, align 8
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
  store i8* %ptr27, i8** %match.1138, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113828 = load i8*, i8** %match.1138, align 8
  store i8* %match.113828, i8** %grown, align 8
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
  %b = alloca %"Box<i32>", align 8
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
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %b, align 4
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
  %match.6962 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.6962, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.6962, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.696228 = load %HeapChunk*, %HeapChunk** %match.6962, align 8
  store %HeapChunk* %match.696228, %HeapChunk** %grown, align 8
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
  %match.8437 = alloca %String*, align 8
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
  store %String* null, %String** %match.8437, align 8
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
  store %String* %ptr27, %String** %match.8437, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.843728 = load %String*, %String** %match.8437, align 8
  store %String* %match.843728, %String** %grown, align 8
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
```

## 016 — template: Maybe<T> is some(value) or none()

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
%"Maybe<i32>" = type { i32, [1 x i32] }
%"Maybe<i32>.some" = type { i32 }
%"Maybe<i8>" = type { i32, [1 x i8] }
%"Maybe<i32>.none" = type {}
%"Maybe<i8>.some" = type { i8 }
%"Maybe<i8>.none" = type {}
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
@str = private global [5 x i8] c"\1B[0m\00"
@str.3 = private global [5 x i8] c"\1B[1m\00"
@str.4 = private global [5 x i8] c"\1B[2m\00"
@str.5 = private global [6 x i8] c"\1B[31m\00"
@str.6 = private global [6 x i8] c"\1B[32m\00"
@str.7 = private global [6 x i8] c"\1B[33m\00"
@str.8 = private global [6 x i8] c"\1B[34m\00"
@str.9 = private global [6 x i8] c"\1B[35m\00"
@str.10 = private global [6 x i8] c"\1B[36m\00"
@str.11 = private global [6 x i8] c"\1B[37m\00"

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %match.1140 = alloca i8*, align 8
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
  store i8* null, i8** %match.1140, align 8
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
  store i8* %ptr27, i8** %match.1140, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.114028 = load i8*, i8** %match.1140, align 8
  store i8* %match.114028, i8** %grown, align 8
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
  %3 = icmp eq i32 %attr5, 0
  br i1 %3, label %then7, label %elif

then7:                                            ; preds = %then
  %c8 = load i32, i32* %c, align 4
  %4 = add i32 %c8, 1
  store i32 %4, i32* %c, align 4
  br label %end6

elif:                                             ; preds = %then
  %5 = icmp eq i32 %attr5, 1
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
  store i32 256, i32* @cstd.S_IRUSR, align 4
  store i32 128, i32* @cstd.S_IWUSR, align 4
  store i256 57896044618658097711785492504343953926634992332820282019728792003956564819967, i256* @max.i256Type, align 8
  %max.i256Type = load i256, i256* @max.i256Type, align 8
  %4 = sub i256 -1, %max.i256Type
  %ura.argc = load i32, i32* @ura.argc, align 4
  %5 = call %"Array<String>" @os.args()
  store %"Array<String>" %5, %"Array<String>"* @os.argv, align 8
  %cstd.S_IRUSR = load i32, i32* @cstd.S_IRUSR, align 4
  %cstd.S_IWUSR = load i32, i32* @cstd.S_IWUSR, align 4
  %6 = or i32 %cstd.S_IRUSR, %cstd.S_IWUSR
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr, align 4
  %attr1 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr, i32 0, i32 1
  %7 = bitcast [1 x i32]* %attr2 to %"Maybe<i32>.none"*
  %attr3 = load %"Maybe<i32>", %"Maybe<i32>"* %attr, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr4, align 4
  %attr5 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr4, i32 0, i32 0
  store i32 1, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr4, i32 0, i32 1
  %8 = bitcast [1 x i32]* %attr6 to %"Maybe<i32>.some"*
  %attr7 = getelementptr inbounds %"Maybe<i32>.some", %"Maybe<i32>.some"* %8, i32 0, i32 0
  store i32 5, i32* %attr7, align 4
  %attr8 = load %"Maybe<i32>", %"Maybe<i32>"* %attr4, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr9, align 4
  %attr10 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr9, i32 0, i32 0
  store i32 0, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr9, i32 0, i32 1
  %9 = bitcast [1 x i32]* %attr11 to %"Maybe<i32>.none"*
  %attr12 = load %"Maybe<i32>", %"Maybe<i32>"* %attr9, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr13, align 4
  %attr14 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr13, i32 0, i32 0
  store i32 0, i32* %attr14, align 4
  %attr15 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr13, i32 0, i32 1
  %10 = bitcast [1 x i32]* %attr15 to %"Maybe<i32>.none"*
  %attr16 = load %"Maybe<i32>", %"Maybe<i32>"* %attr13, align 4
  store %"Maybe<i32>" zeroinitializer, %"Maybe<i32>"* %attr17, align 4
  %attr18 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr17, i32 0, i32 0
  store i32 1, i32* %attr18, align 4
  %attr19 = getelementptr inbounds %"Maybe<i32>", %"Maybe<i32>"* %attr17, i32 0, i32 1
  %11 = bitcast [1 x i32]* %attr19 to %"Maybe<i32>.some"*
  %attr20 = getelementptr inbounds %"Maybe<i32>.some", %"Maybe<i32>.some"* %11, i32 0, i32 0
  store i32 7, i32* %attr20, align 4
  %attr21 = load %"Maybe<i32>", %"Maybe<i32>"* %attr17, align 4
  %12 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 0
  store %"Maybe<i32>" %attr3, %"Maybe<i32>"* %12, align 4
  %13 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 1
  store %"Maybe<i32>" %attr8, %"Maybe<i32>"* %13, align 4
  %14 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 2
  store %"Maybe<i32>" %attr12, %"Maybe<i32>"* %14, align 4
  %15 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 3
  store %"Maybe<i32>" %attr16, %"Maybe<i32>"* %15, align 4
  %16 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 4
  store %"Maybe<i32>" %attr21, %"Maybe<i32>"* %16, align 4
  %17 = getelementptr inbounds [5 x %"Maybe<i32>"], [5 x %"Maybe<i32>"]* %2, i32 0, i32 0
  store %"Maybe<i32>"* %17, %"Maybe<i32>"** %a, align 8
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr22, align 4
  %attr23 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr22, i32 0, i32 0
  store i32 1, i32* %attr23, align 4
  %attr24 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr22, i32 0, i32 1
  %18 = bitcast [1 x i8]* %attr24 to %"Maybe<i8>.some"*
  %attr25 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %18, i32 0, i32 0
  store i8 97, i8* %attr25, align 1
  %attr26 = load %"Maybe<i8>", %"Maybe<i8>"* %attr22, align 4
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr27, align 4
  %attr28 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr27, i32 0, i32 0
  store i32 1, i32* %attr28, align 4
  %attr29 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr27, i32 0, i32 1
  %19 = bitcast [1 x i8]* %attr29 to %"Maybe<i8>.some"*
  %attr30 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %19, i32 0, i32 0
  store i8 98, i8* %attr30, align 1
  %attr31 = load %"Maybe<i8>", %"Maybe<i8>"* %attr27, align 4
  store %"Maybe<i8>" zeroinitializer, %"Maybe<i8>"* %attr32, align 4
  %attr33 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr32, i32 0, i32 0
  store i32 0, i32* %attr33, align 4
  %attr34 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %attr32, i32 0, i32 1
  %20 = bitcast [1 x i8]* %attr34 to %"Maybe<i8>.none"*
  %attr35 = load %"Maybe<i8>", %"Maybe<i8>"* %attr32, align 4
  %21 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 0
  store %"Maybe<i8>" %attr26, %"Maybe<i8>"* %21, align 4
  %22 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 1
  store %"Maybe<i8>" %attr31, %"Maybe<i8>"* %22, align 4
  %23 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 2
  store %"Maybe<i8>" %attr35, %"Maybe<i8>"* %23, align 4
  %24 = getelementptr inbounds [3 x %"Maybe<i8>"], [3 x %"Maybe<i8>"]* %3, i32 0, i32 0
  store %"Maybe<i8>"* %24, %"Maybe<i8>"** %s, align 8
  %a36 = load %"Maybe<i32>"*, %"Maybe<i32>"** %a, align 8
  %25 = call i32 @count_none(%"Maybe<i32>"* %a36, i32 5)
  %26 = mul i32 %25, 10
  store i32 %26, i32* %r, align 4
  %s37 = load %"Maybe<i8>"*, %"Maybe<i8>"** %s, align 8
  %access = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %s37, i32 2
  %attr38 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access, i32 0, i32 0
  %attr39 = load i32, i32* %attr38, align 4
  %27 = icmp eq i32 %attr39, 0
  br i1 %27, label %then, label %elif

then:                                             ; preds = %entry
  %r40 = load i32, i32* %r, align 4
  %28 = add i32 %r40, 1
  store i32 %28, i32* %r, align 4
  br label %end

elif:                                             ; preds = %entry
  %29 = icmp eq i32 %attr39, 1
  br i1 %29, label %then41, label %end

then41:                                           ; preds = %elif
  %attr42 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access, i32 0, i32 1
  %30 = bitcast [1 x i8]* %attr42 to %"Maybe<i8>.some"*
  store i8* null, i8** %c, align 8
  %attr43 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %30, i32 0, i32 0
  store i8* %attr43, i8** %c, align 8
  br label %end

end:                                              ; preds = %then41, %elif, %then
  %s44 = load %"Maybe<i8>"*, %"Maybe<i8>"** %s, align 8
  %access45 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %s44, i32 0
  %attr46 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access45, i32 0, i32 0
  %attr47 = load i32, i32* %attr46, align 4
  %31 = icmp eq i32 %attr47, 1
  br i1 %31, label %then49, label %elif50

then49:                                           ; preds = %end
  %attr51 = getelementptr inbounds %"Maybe<i8>", %"Maybe<i8>"* %access45, i32 0, i32 1
  %32 = bitcast [1 x i8]* %attr51 to %"Maybe<i8>.some"*
  store i8* null, i8** %c52, align 8
  %attr53 = getelementptr inbounds %"Maybe<i8>.some", %"Maybe<i8>.some"* %32, i32 0, i32 0
  store i8* %attr53, i8** %c52, align 8
  %r54 = load i32, i32* %r, align 4
  %33 = add i32 %r54, 2
  store i32 %33, i32* %r, align 4
  br label %end48

elif50:                                           ; preds = %end
  %34 = icmp eq i32 %attr47, 0
  br i1 %34, label %then55, label %end48

then55:                                           ; preds = %elif50
  br label %end48

end48:                                            ; preds = %then55, %elif50, %then49
  %r56 = load i32, i32* %r, align 4
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %r56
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
  %match.7106 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.7106, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.7106, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.710628 = load %HeapChunk*, %HeapChunk** %match.7106, align 8
  store %HeapChunk* %match.710628, %HeapChunk** %grown, align 8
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
  %match.8581 = alloca %String*, align 8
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
  store %String* null, %String** %match.8581, align 8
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
  store %String* %ptr27, %String** %match.8581, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.858128 = load %String*, %String** %match.8581, align 8
  store %String* %match.858128, %String** %grown, align 8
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
```

## 017 — template: Promise<T> is pending, ok(value) or fail(String)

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
%"Promise<i32>" = type { i32, [4 x i64] }
%"Promise<i32>.pending" = type {}
%"Promise<i32>.ok" = type { i32 }
%"Promise<i32>.fail" = type { %String }
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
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
@str = private global [5 x i8] c"\1B[0m\00"
@str.3 = private global [5 x i8] c"\1B[1m\00"
@str.4 = private global [5 x i8] c"\1B[2m\00"
@str.5 = private global [6 x i8] c"\1B[31m\00"
@str.6 = private global [6 x i8] c"\1B[32m\00"
@str.7 = private global [6 x i8] c"\1B[33m\00"
@str.8 = private global [6 x i8] c"\1B[34m\00"
@str.9 = private global [6 x i8] c"\1B[35m\00"
@str.10 = private global [6 x i8] c"\1B[36m\00"
@str.11 = private global [6 x i8] c"\1B[37m\00"
@str.12 = private global [5 x i8] c"down\00"

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %r = alloca i32, align 4
  %pending = alloca %"Promise<i32>", align 8
  %attr = alloca %"Promise<i32>", align 8
  %ready = alloca %"Promise<i32>", align 8
  %attr4 = alloca %"Promise<i32>", align 8
  %down = alloca %"Promise<i32>", align 8
  %attr9 = alloca %"Promise<i32>", align 8
  %copy = alloca %String, align 8
  %value = alloca i32*, align 8
  %text = alloca %String*, align 8
  %value31 = alloca i32*, align 8
  %text40 = alloca %String*, align 8
  %text48 = alloca %String*, align 8
  %value55 = alloca i32*, align 8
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
  store i32 0, i32* %r, align 4
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr, align 8
  %attr1 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr, i32 0, i32 0
  store i32 0, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr, i32 0, i32 1
  %5 = bitcast [4 x i64]* %attr2 to %"Promise<i32>.pending"*
  %attr3 = load %"Promise<i32>", %"Promise<i32>"* %attr, align 8
  store %"Promise<i32>" %attr3, %"Promise<i32>"* %pending, align 8
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr4, align 8
  %attr5 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr4, i32 0, i32 0
  store i32 1, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr4, i32 0, i32 1
  %6 = bitcast [4 x i64]* %attr6 to %"Promise<i32>.ok"*
  %attr7 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %6, i32 0, i32 0
  store i32 40, i32* %attr7, align 4
  %attr8 = load %"Promise<i32>", %"Promise<i32>"* %attr4, align 8
  store %"Promise<i32>" %attr8, %"Promise<i32>"* %ready, align 8
  store %"Promise<i32>" zeroinitializer, %"Promise<i32>"* %attr9, align 8
  %attr10 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr9, i32 0, i32 0
  store i32 2, i32* %attr10, align 4
  %attr11 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %attr9, i32 0, i32 1
  %7 = bitcast [4 x i64]* %attr11 to %"Promise<i32>.fail"*
  store %String zeroinitializer, %String* %copy, align 8
  call void @"operator="(%String* %copy, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0))
  %copy12 = load %String, %String* %copy, align 8
  %attr13 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %7, i32 0, i32 0
  store %String %copy12, %String* %attr13, align 8
  %attr14 = load %"Promise<i32>", %"Promise<i32>"* %attr9, align 8
  store %"Promise<i32>" %attr14, %"Promise<i32>"* %down, align 8
  %attr15 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 0
  %attr16 = load i32, i32* %attr15, align 4
  %8 = icmp eq i32 %attr16, 0
  br i1 %8, label %then, label %elif

then:                                             ; preds = %entry
  %r17 = load i32, i32* %r, align 4
  %9 = add i32 %r17, 1
  store i32 %9, i32* %r, align 4
  br label %end

elif:                                             ; preds = %entry
  %10 = icmp eq i32 %attr16, 1
  br i1 %10, label %then18, label %elif19

then18:                                           ; preds = %elif
  %attr20 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 1
  %11 = bitcast [4 x i64]* %attr20 to %"Promise<i32>.ok"*
  store i32* null, i32** %value, align 8
  %attr21 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %11, i32 0, i32 0
  store i32* %attr21, i32** %value, align 8
  br label %end

elif19:                                           ; preds = %elif
  %12 = icmp eq i32 %attr16, 2
  br i1 %12, label %then22, label %end

then22:                                           ; preds = %elif19
  %attr23 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 1
  %13 = bitcast [4 x i64]* %attr23 to %"Promise<i32>.fail"*
  store %String* null, %String** %text, align 8
  %attr24 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %13, i32 0, i32 0
  store %String* %attr24, %String** %text, align 8
  br label %end

end:                                              ; preds = %then22, %elif19, %then18, %then
  %attr25 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 0
  %attr26 = load i32, i32* %attr25, align 4
  %14 = icmp eq i32 %attr26, 1
  br i1 %14, label %then28, label %elif29

then28:                                           ; preds = %end
  %attr30 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 1
  %15 = bitcast [4 x i64]* %attr30 to %"Promise<i32>.ok"*
  store i32* null, i32** %value31, align 8
  %attr32 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %15, i32 0, i32 0
  store i32* %attr32, i32** %value31, align 8
  %value33 = load i32*, i32** %value31, align 8
  %value34 = load i32, i32* %value33, align 4
  %r35 = load i32, i32* %r, align 4
  %16 = add i32 %r35, %value34
  store i32 %16, i32* %r, align 4
  br label %end27

elif29:                                           ; preds = %end
  %17 = icmp eq i32 %attr26, 0
  br i1 %17, label %then36, label %elif37

then36:                                           ; preds = %elif29
  br label %end27

elif37:                                           ; preds = %elif29
  %18 = icmp eq i32 %attr26, 2
  br i1 %18, label %then38, label %end27

then38:                                           ; preds = %elif37
  %attr39 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 1
  %19 = bitcast [4 x i64]* %attr39 to %"Promise<i32>.fail"*
  store %String* null, %String** %text40, align 8
  %attr41 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %19, i32 0, i32 0
  store %String* %attr41, %String** %text40, align 8
  br label %end27

end27:                                            ; preds = %then38, %elif37, %then36, %then28
  %attr42 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 0
  %attr43 = load i32, i32* %attr42, align 4
  %20 = icmp eq i32 %attr43, 2
  br i1 %20, label %then45, label %elif46

then45:                                           ; preds = %end27
  %attr47 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 1
  %21 = bitcast [4 x i64]* %attr47 to %"Promise<i32>.fail"*
  store %String* null, %String** %text48, align 8
  %attr49 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %21, i32 0, i32 0
  store %String* %attr49, %String** %text48, align 8
  %r50 = load i32, i32* %r, align 4
  %22 = add i32 %r50, 1
  store i32 %22, i32* %r, align 4
  br label %end44

elif46:                                           ; preds = %end27
  %23 = icmp eq i32 %attr43, 0
  br i1 %23, label %then51, label %elif52

then51:                                           ; preds = %elif46
  br label %end44

elif52:                                           ; preds = %elif46
  %24 = icmp eq i32 %attr43, 1
  br i1 %24, label %then53, label %end44

then53:                                           ; preds = %elif52
  %attr54 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 1
  %25 = bitcast [4 x i64]* %attr54 to %"Promise<i32>.ok"*
  store i32* null, i32** %value55, align 8
  %attr56 = getelementptr inbounds %"Promise<i32>.ok", %"Promise<i32>.ok"* %25, i32 0, i32 0
  store i32* %attr56, i32** %value55, align 8
  br label %end44

end44:                                            ; preds = %then53, %elif52, %then51, %then45
  %r57 = load i32, i32* %r, align 4
  %attr58 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 0
  %attr59 = load i32, i32* %attr58, align 4
  %26 = icmp eq i32 %attr59, 2
  br i1 %26, label %then61, label %end60

then61:                                           ; preds = %end44
  %attr62 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %down, i32 0, i32 1
  %27 = bitcast [4 x i64]* %attr62 to %"Promise<i32>.fail"*
  %attr63 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %27, i32 0, i32 0
  %28 = bitcast %String* %attr63 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %28)
  br label %end60

end60:                                            ; preds = %then61, %end44
  %attr64 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 0
  %attr65 = load i32, i32* %attr64, align 4
  %29 = icmp eq i32 %attr65, 2
  br i1 %29, label %then67, label %end66

then67:                                           ; preds = %end60
  %attr68 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %ready, i32 0, i32 1
  %30 = bitcast [4 x i64]* %attr68 to %"Promise<i32>.fail"*
  %attr69 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %30, i32 0, i32 0
  %31 = bitcast %String* %attr69 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %31)
  br label %end66

end66:                                            ; preds = %then67, %end60
  %attr70 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 0
  %attr71 = load i32, i32* %attr70, align 4
  %32 = icmp eq i32 %attr71, 2
  br i1 %32, label %then73, label %end72

then73:                                           ; preds = %end66
  %attr74 = getelementptr inbounds %"Promise<i32>", %"Promise<i32>"* %pending, i32 0, i32 1
  %33 = bitcast [4 x i64]* %attr74 to %"Promise<i32>.fail"*
  %attr75 = getelementptr inbounds %"Promise<i32>.fail", %"Promise<i32>.fail"* %33, i32 0, i32 0
  %34 = bitcast %String* %attr75 to %"Array<char>"*
  call void @operator.clean(%"Array<char>"* %34)
  br label %end72

end72:                                            ; preds = %then73, %end66
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %r57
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
  %match.7106 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.7106, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.7106, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.710628 = load %HeapChunk*, %HeapChunk** %match.7106, align 8
  store %HeapChunk* %match.710628, %HeapChunk** %grown, align 8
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
  %match.8581 = alloca %String*, align 8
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
  store %String* null, %String** %match.8581, align 8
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
  store %String* %ptr27, %String** %match.8581, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.858128 = load %String*, %String** %match.8581, align 8
  store %String* %match.858128, %String** %grown, align 8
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
```

## 018 — template: Vec of T filled with Array push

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
%"Vec<i32>" = type { %"Array<i32>" }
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
@str = private global [5 x i8] c"\1B[0m\00"
@str.5 = private global [5 x i8] c"\1B[1m\00"
@str.6 = private global [5 x i8] c"\1B[2m\00"
@str.7 = private global [6 x i8] c"\1B[31m\00"
@str.8 = private global [6 x i8] c"\1B[32m\00"
@str.9 = private global [6 x i8] c"\1B[33m\00"
@str.10 = private global [6 x i8] c"\1B[34m\00"
@str.11 = private global [6 x i8] c"\1B[35m\00"
@str.12 = private global [6 x i8] c"\1B[36m\00"
@str.13 = private global [6 x i8] c"\1B[37m\00"

declare i64 @strlen(i8*)

declare i8* @memcpy(i8*, i8*, i64)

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
  %match.1138 = alloca i8*, align 8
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
  store i8* null, i8** %match.1138, align 8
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
  store i8* %ptr27, i8** %match.1138, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.113828 = load i8*, i8** %match.1138, align 8
  store i8* %match.113828, i8** %grown, align 8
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
  %x = alloca %"Vec<i32>", align 8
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
  store %"Vec<i32>" zeroinitializer, %"Vec<i32>"* %x, align 8
  call void @"Vec<i32>.init"(%"Vec<i32>"* %x)
  %attr = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  %5 = call i32* @"operator[].3"(%"Array<i32>"* %attr, i32 3)
  %6 = load i32, i32* %5, align 4
  store i32 7, i32* %5, align 4
  %attr1 = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  %7 = call i32* @"operator[].3"(%"Array<i32>"* %attr1, i32 3)
  %8 = load i32, i32* %7, align 4
  %9 = load i32, i32* %7, align 4
  %attr2 = getelementptr inbounds %"Vec<i32>", %"Vec<i32>"* %x, i32 0, i32 0
  call void @operator.clean.4(%"Array<i32>"* %attr2)
  call void @operator.clean.2(%"Array<String>"* @os.argv)
  ret i32 %9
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
  %match.6974 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.6974, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.6974, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.697428 = load %HeapChunk*, %HeapChunk** %match.6974, align 8
  store %HeapChunk* %match.697428, %HeapChunk** %grown, align 8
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
  %match.8449 = alloca %String*, align 8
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
  store %String* null, %String** %match.8449, align 8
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
  store %String* %ptr27, %String** %match.8449, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.844928 = load %String*, %String** %match.8449, align 8
  store %String* %match.844928, %String** %grown, align 8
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
  %match.11341 = alloca i32*, align 8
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
  store i32* null, i32** %match.11341, align 8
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
  store i32* %ptr27, i32** %match.11341, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.1134128 = load i32*, i32** %match.11341, align 8
  store i32* %match.1134128, i32** %grown, align 8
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
```

## 019 — heap: Raw alloc copy release returns Mem ok or err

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
%"Mem<i32>" = type { i32, [1 x i64] }
%"Mem<P>" = type { i32, [1 x i64] }
%P = type { i32, i32 }
%"Mem<i32>.ok" = type { i32* }
%"Mem<P>.ok" = type { %P* }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i32>.err" = type {}
%"Mem<P>.err" = type {}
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
@str.14 = private global [2 x i8] c" \00"
@str.15 = private global [2 x i8] c" \00"
@str.16 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%d%s%d%s%d%s\00", align 1
@str.17 = private global [10 x i8] c"copy err\0A\00"
@str.18 = private global [7 x i8] c"b err\0A\00"
@str.19 = private global [7 x i8] c"a err\0A\00"
@str.20 = private global [1 x i8] zeroinitializer
@str.21 = private global [2 x i8] c" \00"
@str.22 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [11 x i8] c"%s%d%s%d%s\00", align 1
@str.23 = private global [7 x i8] c"p err\0A\00"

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
  %match.1141 = alloca i8*, align 8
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
  store i8* null, i8** %match.1141, align 8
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
  store i8* %ptr27, i8** %match.1141, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.114128 = load i8*, i8** %match.1141, align 8
  store i8* %match.114128, i8** %grown, align 8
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
  %5 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 3)
  store %"Mem<i32>" %5, %"Mem<i32>"* %a, align 8
  %attr = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %6 = icmp eq i32 %attr1, 0
  br i1 %6, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %a, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr2 to %"Mem<i32>.ok"*
  store i32** null, i32*** %ptr, align 8
  %attr3 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %7, i32 0, i32 0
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
  %8 = call %"Mem<i32>" @"Raw<i32>.alloc"(i32 3)
  store %"Mem<i32>" %8, %"Mem<i32>"* %b, align 8
  %attr12 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %b, i32 0, i32 0
  %attr13 = load i32, i32* %attr12, align 4
  %9 = icmp eq i32 %attr13, 0
  br i1 %9, label %then15, label %elif16

elif:                                             ; preds = %entry
  %10 = icmp eq i32 %attr1, 1
  br i1 %10, label %then48, label %end

then15:                                           ; preds = %then
  %attr17 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %b, i32 0, i32 1
  %11 = bitcast [1 x i64]* %attr17 to %"Mem<i32>.ok"*
  store i32** null, i32*** %dst, align 8
  %attr18 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %11, i32 0, i32 0
  store i32** %attr18, i32*** %dst, align 8
  %dst19 = load i32**, i32*** %dst, align 8
  %dst20 = load i32*, i32** %dst19, align 8
  %ptr21 = load i32**, i32*** %ptr, align 8
  %ptr22 = load i32*, i32** %ptr21, align 8
  %12 = call %"Mem<i32>" @"Raw<i32>.copy"(i32* %dst20, i32* %ptr22, i32 3)
  store %"Mem<i32>" %12, %"Mem<i32>"* %c, align 8
  %attr23 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %c, i32 0, i32 0
  %attr24 = load i32, i32* %attr23, align 4
  %13 = icmp eq i32 %attr24, 0
  br i1 %13, label %then26, label %elif27

elif16:                                           ; preds = %then
  %14 = icmp eq i32 %attr13, 1
  br i1 %14, label %then45, label %end14

then26:                                           ; preds = %then15
  %attr28 = getelementptr inbounds %"Mem<i32>", %"Mem<i32>"* %c, i32 0, i32 1
  %15 = bitcast [1 x i64]* %attr28 to %"Mem<i32>.ok"*
  store i32** null, i32*** %out, align 8
  %attr29 = getelementptr inbounds %"Mem<i32>.ok", %"Mem<i32>.ok"* %15, i32 0, i32 0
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
  %16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %access33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %access37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i32 %access41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %17 = add i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = call i8* @malloc(i64 %18)
  %20 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %19, i64 %18, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %access33, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i32 %access37, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.15, i32 0, i32 0), i32 %access41, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %19)
  call void @free(i8* %19)
  br label %end25

elif27:                                           ; preds = %then15
  %21 = icmp eq i32 %attr24, 1
  br i1 %21, label %then42, label %end25

then42:                                           ; preds = %elif27
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.17, i32 0, i32 0))
  br label %end25

end25:                                            ; preds = %then42, %elif27, %then26
  %dst43 = load i32**, i32*** %dst, align 8
  %dst44 = load i32*, i32** %dst43, align 8
  call void @"Raw<i32>.release"(i32* %dst44)
  br label %end14

then45:                                           ; preds = %elif16
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.18, i32 0, i32 0))
  br label %end14

end14:                                            ; preds = %then45, %elif16, %end25
  %ptr46 = load i32**, i32*** %ptr, align 8
  %ptr47 = load i32*, i32** %ptr46, align 8
  call void @"Raw<i32>.release"(i32* %ptr47)
  br label %end

then48:                                           ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.19, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then48, %elif, %end14
  %22 = call %"Mem<P>" @"Raw<P>.alloc"(i32 2)
  store %"Mem<P>" %22, %"Mem<P>"* %ps, align 8
  %attr49 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %ps, i32 0, i32 0
  %attr50 = load i32, i32* %attr49, align 4
  %23 = icmp eq i32 %attr50, 0
  br i1 %23, label %then52, label %elif53

then52:                                           ; preds = %end
  %attr54 = getelementptr inbounds %"Mem<P>", %"Mem<P>"* %ps, i32 0, i32 1
  %24 = bitcast [1 x i64]* %attr54 to %"Mem<P>.ok"*
  store %P** null, %P*** %rows, align 8
  %attr55 = getelementptr inbounds %"Mem<P>.ok", %"Mem<P>.ok"* %24, i32 0, i32 0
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
  %25 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i32 %attr64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %attr69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  %26 = add i32 %25, 1
  %27 = sext i32 %26 to i64
  %28 = call i8* @malloc(i64 %27)
  %29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %28, i64 %27, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.20, i32 0, i32 0), i32 %attr64, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.21, i32 0, i32 0), i32 %attr69, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.22, i32 0, i32 0))
  call void @io.out(i8* %28)
  call void @free(i8* %28)
  %rows70 = load %P**, %P*** %rows, align 8
  %rows71 = load %P*, %P** %rows70, align 8
  call void @"Raw<P>.release"(%P* %rows71)
  br label %end51

elif53:                                           ; preds = %end
  %30 = icmp eq i32 %attr50, 1
  br i1 %30, label %then72, label %end51

then72:                                           ; preds = %elif53
  call void @io.out(i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.23, i32 0, i32 0))
  br label %end51

end51:                                            ; preds = %then72, %elif53, %then52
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
  %match.7102 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.7102, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.7102, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.710228 = load %HeapChunk*, %HeapChunk** %match.7102, align 8
  store %HeapChunk* %match.710228, %HeapChunk** %grown, align 8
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
  %match.8577 = alloca %String*, align 8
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
  store %String* null, %String** %match.8577, align 8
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
  store %String* %ptr27, %String** %match.8577, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.857728 = load %String*, %String** %match.8577, align 8
  store %String* %match.857728, %String** %grown, align 8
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

define %"Mem<P>" @"Raw<P>.alloc"(i32 %0) {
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

define void @"Raw<P>.release"(%P* %0) {
entry:
  %data = alloca %P*, align 8
  store %P* %0, %P** %data, align 8
  %data1 = load %P*, %P** %data, align 8
  %1 = bitcast %P* %data1 to i8*
  call void @free(i8* %1)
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

## 020 — template: Raw of i8[] rows, sizeof through T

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
%"Mem<i8[]>" = type { i32, [1 x i64] }
%"Mem<i8[]>.ok" = type { i8** }
%"Mem<HeapChunk>" = type { i32, [1 x i64] }
%"Mem<HeapChunk>.ok" = type { %HeapChunk* }
%"Mem<i8>.err" = type {}
%"Array<char>" = type { i8*, i32, i32, %"Maybe<&Heap>" }
%"Mem<String>" = type { i32, [1 x i64] }
%"Mem<String>.ok" = type { %String* }
%"Mem<i8[]>.err" = type {}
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
@str.13 = private global [2 x i8] c"a\00"
@str.14 = private global [2 x i8] c"b\00"
@str.15 = private global [1 x i8] zeroinitializer
@str.16 = private global [2 x i8] c" \00"
@str.17 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%s%s\00", align 1
@str.18 = private global [5 x i8] c"err\0A\00"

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
  %alloc.value = alloca %"Mem<i8[]>", align 8
  %rows = alloca i8***, align 8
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
  %5 = call %"Mem<i8[]>" @"Raw<i8[]>.alloc"(i32 2)
  store %"Mem<i8[]>" zeroinitializer, %"Mem<i8[]>"* %alloc.value, align 8
  store %"Mem<i8[]>" %5, %"Mem<i8[]>"* %alloc.value, align 8
  %attr = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %6 = icmp eq i32 %attr1, 0
  br i1 %6, label %then, label %elif

then:                                             ; preds = %entry
  %attr2 = getelementptr inbounds %"Mem<i8[]>", %"Mem<i8[]>"* %alloc.value, i32 0, i32 1
  %7 = bitcast [1 x i64]* %attr2 to %"Mem<i8[]>.ok"*
  store i8*** null, i8**** %rows, align 8
  %attr3 = getelementptr inbounds %"Mem<i8[]>.ok", %"Mem<i8[]>.ok"* %7, i32 0, i32 0
  store i8*** %attr3, i8**** %rows, align 8
  %rows4 = load i8***, i8**** %rows, align 8
  %rows5 = load i8**, i8*** %rows4, align 8
  %access = getelementptr inbounds i8*, i8** %rows5, i32 0
  store i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i8** %access, align 8
  %rows6 = load i8***, i8**** %rows, align 8
  %rows7 = load i8**, i8*** %rows6, align 8
  %access8 = getelementptr inbounds i8*, i8** %rows7, i32 1
  store i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0), i8** %access8, align 8
  %rows9 = load i8***, i8**** %rows, align 8
  %rows10 = load i8**, i8*** %rows9, align 8
  %access11 = getelementptr inbounds i8*, i8** %rows10, i32 0
  %access12 = load i8*, i8** %access11, align 8
  %rows13 = load i8***, i8**** %rows, align 8
  %rows14 = load i8**, i8*** %rows13, align 8
  %access15 = getelementptr inbounds i8*, i8** %rows14, i32 1
  %access16 = load i8*, i8** %access15, align 8
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i8* %access12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i8* %access16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.15, i32 0, i32 0), i8* %access12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0), i8* %access16, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  %rows17 = load i8***, i8**** %rows, align 8
  %rows18 = load i8**, i8*** %rows17, align 8
  call void @"Raw<i8[]>.release"(i8** %rows18)
  br label %end

elif:                                             ; preds = %entry
  %13 = icmp eq i32 %attr1, 1
  br i1 %13, label %then19, label %end

then19:                                           ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.18, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then19, %elif, %then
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
  %match.7003 = alloca %HeapChunk*, align 8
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
  store %HeapChunk* null, %HeapChunk** %match.7003, align 8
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
  store %HeapChunk* %ptr27, %HeapChunk** %match.7003, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.700328 = load %HeapChunk*, %HeapChunk** %match.7003, align 8
  store %HeapChunk* %match.700328, %HeapChunk** %grown, align 8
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
  %match.8478 = alloca %String*, align 8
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
  store %String* null, %String** %match.8478, align 8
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
  store %String* %ptr27, %String** %match.8478, align 8
  br label %end20

end20:                                            ; preds = %then23, %elif22
  %match.847828 = load %String*, %String** %match.8478, align 8
  store %String* %match.847828, %String** %grown, align 8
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

define void @"Raw<i8[]>.release"(i8** %0) {
entry:
  %data = alloca i8**, align 8
  store i8** %0, i8*** %data, align 8
  %data1 = load i8**, i8*** %data, align 8
  %1 = bitcast i8** %data1 to i8*
  call void @free(i8* %1)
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

## 021 — template: method on a struct uses self

```llvm
%Text = type { i32 }

define i32 @"Text.to<i32>"(%Text* %0) {
entry:
  %self = alloca %Text*, align 8
  store %Text* %0, %Text** %self, align 8
  %self1 = load %Text*, %Text** %self, align 8
  %attr = getelementptr inbounds %Text, %Text* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @main() {
entry:
  %t = alloca %Text, align 8
  store %Text zeroinitializer, %Text* %t, align 4
  %attr = getelementptr inbounds %Text, %Text* %t, i32 0, i32 0
  store i32 42, i32* %attr, align 4
  %0 = call i32 @"Text.to<i32>"(%Text* %t)
  ret i32 %0
}
```

