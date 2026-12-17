# tokens llvm

## 004 — parser error: a function with no name

```llvm
```

## 005 — parser error: nothing after =

```llvm
```

## 006 — parser error: nothing after an operator

```llvm
```

## 007 — if: basic if: first floor greeting

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [13 x i8] c"Fresh start\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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
  %floor = alloca i32, align 4
  store i32 1, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %0 = icmp eq i32 %floor1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.13, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 008 — if: if-else: alive or dead check

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [15 x i8] c"Hero is alive\0A\00"
@str.14 = private global [17 x i8] c"Hero has fallen\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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
  %hp = alloca i32, align 4
  store i32 0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %0 = icmp sgt i32 %hp1, 0
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.13, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.14, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 009 — if: if-elif-else: floor difficulty rating

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [6 x i8] c"Easy\0A\00"
@str.14 = private global [8 x i8] c"Normal\0A\00"
@str.15 = private global [6 x i8] c"Hard\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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
  %floor = alloca i32, align 4
  store i32 6, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %0 = icmp slt i32 %floor1, 3
  br i1 %0, label %then, label %elif

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.13, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %floor2 = load i32, i32* %floor, align 4
  %1 = icmp slt i32 %floor2, 7
  br i1 %1, label %then3, label %else

then3:                                            ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.14, i32 0, i32 0))
  br label %end

else:                                             ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.15, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then3, %then
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 010 — function: void fn: announce dungeon floor

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [20 x i8] c"=== Entering floor \00"
@str.14 = private global [6 x i8] c" ===\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [7 x i8] c"BOSS: \00"
@str.16 = private global [11 x i8] c" appears!\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.17 = private global [14 x i8] c"The Lich King\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define void @announce_floor(i32 %0) {
entry:
  %floor = alloca i32, align 4
  store i32 %0, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([20 x i8], [20 x i8]* @str.13, i32 0, i32 0), i32 %floor1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.14, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([20 x i8], [20 x i8]* @str.13, i32 0, i32 0), i32 %floor1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define void @announce_boss(i8* %0) {
entry:
  %name = alloca i8*, align 8
  store i8* %0, i8** %name, align 8
  %name1 = load i8*, i8** %name, align 8
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.15, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.16, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.15, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  call void @announce_floor(i32 1)
  call void @announce_floor(i32 5)
  call void @announce_boss(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.17, i32 0, i32 0))
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 011 — function: fn with return value + single-line fns

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [16 x i8] c"Floor 3 bonus: \00"
@str.14 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [16 x i8] c"Hero alive:    \00"
@str.16 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.17 = private global [16 x i8] c"Boss floor:    \00"
@str.18 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define i32 @victory_bonus(i32 %0) {
entry:
  %floor = alloca i32, align 4
  store i32 %0, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %1 = mul i32 %floor1, 50
  ret i32 %1
}

define i1 @is_alive(i32 %0) {
entry:
  %hp = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %1 = icmp sgt i32 %hp1, 0
  ret i1 %1
}

define i1 @is_boss_floor(i32 %0) {
entry:
  %floor = alloca i32, align 4
  store i32 %0, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %1 = icmp eq i32 %floor1, 10
  ret i1 %1
}

define i32 @main() {
entry:
  %bonus = alloca i32, align 4
  %0 = call i32 @victory_bonus(i32 3)
  store i32 %0, i32* %bonus, align 4
  %bonus1 = load i32, i32* %bonus, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.13, i32 0, i32 0), i32 %bonus1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.13, i32 0, i32 0), i32 %bonus1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = call i1 @is_alive(i32 80)
  %7 = select i1 %6, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.15, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.15, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  %13 = call i1 @is_boss_floor(i32 10)
  %14 = select i1 %13, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.17, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  %16 = add i32 %15, 1
  %17 = sext i32 %16 to i64
  %18 = call i8* @malloc(i64 %17)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %18, i64 %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.17, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  call void @io.out(i8* %18)
  call void @free(i8* %18)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 012 — function: multi-fn: clamp, damage, is_dead

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [11 x i8] c"Orc takes \00"
@str.14 = private global [9 x i8] c" damage\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.15 = private global [11 x i8] c"Orc dead: \00"
@str.16 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define i32 @clamp(i32 %0, i32 %1, i32 %2) {
entry:
  %val = alloca i32, align 4
  %lo = alloca i32, align 4
  %hi = alloca i32, align 4
  store i32 %0, i32* %val, align 4
  store i32 %1, i32* %lo, align 4
  store i32 %2, i32* %hi, align 4
  %val1 = load i32, i32* %val, align 4
  %lo2 = load i32, i32* %lo, align 4
  %3 = icmp slt i32 %val1, %lo2
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %lo3 = load i32, i32* %lo, align 4
  ret i32 %lo3

end:                                              ; preds = %entry
  %val5 = load i32, i32* %val, align 4
  %hi6 = load i32, i32* %hi, align 4
  %4 = icmp sgt i32 %val5, %hi6
  br i1 %4, label %then7, label %end4

then7:                                            ; preds = %end
  %hi8 = load i32, i32* %hi, align 4
  ret i32 %hi8

end4:                                             ; preds = %end
  %val9 = load i32, i32* %val, align 4
  ret i32 %val9
}

define i32 @damage(i32 %0, i32 %1) {
entry:
  %atk = alloca i32, align 4
  %def = alloca i32, align 4
  store i32 %0, i32* %atk, align 4
  store i32 %1, i32* %def, align 4
  %atk1 = load i32, i32* %atk, align 4
  %def2 = load i32, i32* %def, align 4
  %2 = sub i32 %atk1, %def2
  %3 = call i32 @clamp(i32 %2, i32 0, i32 999)
  ret i32 %3
}

define i1 @is_dead(i32 %0) {
entry:
  %hp = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %1 = icmp sle i32 %hp1, 0
  ret i1 %1
}

define i32 @main() {
entry:
  %d = alloca i32, align 4
  %0 = call i32 @damage(i32 25, i32 8)
  store i32 %0, i32* %d, align 4
  %d1 = load i32, i32* %d, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.13, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.14, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.13, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %d2 = load i32, i32* %d, align 4
  %6 = sub i32 %d2, 60
  %7 = call i1 @is_dead(i32 %6)
  %8 = select i1 %7, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.15, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.15, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.16, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 013 — function: value parameters: take_damage

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [2 x i8] c"<\00"
@str.14 = private global [3 x i8] c">\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define i32 @take_damage(i32 %0, i32 %1) {
entry:
  %hp = alloca i32, align 4
  %atk = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  store i32 %1, i32* %atk, align 4
  %hp1 = load i32, i32* %hp, align 4
  %atk2 = load i32, i32* %atk, align 4
  %2 = sub i32 %hp1, %atk2
  ret i32 %2
}

define i32 @main() {
entry:
  %result = alloca i32, align 4
  %0 = call i32 @take_damage(i32 100, i32 18)
  store i32 %0, i32* %result, align 4
  %result1 = load i32, i32* %result, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %result1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %result1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 014 — function: a bare return in a void function

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [15 x i8] c"floor cleared\0A\00"
@str.14 = private global [6 x i8] c"down\0A\00"
@str.15 = private global [10 x i8] c"still up\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define void @announce() {
entry:
  call void @io.out(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.13, i32 0, i32 0))
  ret void
}

define void @guard(i32 %0) {
entry:
  %hp = alloca i32, align 4
  store i32 %0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %1 = icmp sle i32 %hp1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.14, i32 0, i32 0))
  ret void

end:                                              ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.15, i32 0, i32 0))
  ret void
}

define i32 @main() {
entry:
  call void @announce()
  call void @guard(i32 0)
  call void @guard(i32 5)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 015 — lexer: an unknown escape sequence

```llvm
```

## 016 — lexer: a function declaration missing its colon

```llvm
```

## 017 — lexer: a function declaration missing its name

```llvm
```

## 018 — function: a fn without a return type returns nothing

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [4 x i8] c"hi\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define void @greet() {
entry:
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.13, i32 0, i32 0))
  ret void
}

define i32 @main() {
entry:
  call void @greet()
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 019 — literal: char literals: declare, print, escapes, in a function

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [1 x i8] zeroinitializer
@str.14 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%c%s\00", align 1
@str.15 = private global [3 x i8] c"!\0A\00"
@str.16 = private global [1 x i8] zeroinitializer
@str.17 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%c%s\00", align 1
@str.18 = private global [2 x i8] c"\0A\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define i8 @grade() {
entry:
  ret i8 65
}

define i32 @main() {
entry:
  %c = alloca i8, align 1
  store i8 122, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %0 = sext i8 %c1 to i32
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.13, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  call void @io.out(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.15, i32 0, i32 0))
  %6 = call i8 @grade()
  %7 = sext i8 %6 to i32
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.16, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.16, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.17, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.18, i32 0, i32 0))
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 020 — loop: basic while: count enemy kills

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"
@str.13 = private global [2 x i8] c"<\00"
@str.14 = private global [3 x i8] c">\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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
  %kills = alloca i32, align 4
  store i32 0, i32* %kills, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %kills1 = load i32, i32* %kills, align 4
  %0 = icmp slt i32 %kills1, 5
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %kills2 = load i32, i32* %kills, align 4
  %1 = add i32 %kills2, 1
  store i32 %1, i32* %kills, align 4
  br label %loop

end:                                              ; preds = %loop
  %kills3 = load i32, i32* %kills, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.14, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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

## 069 — tokenizer error: character with two letters

```llvm
```

## 070 — name error: a variable used before its declaration

```llvm
```

## 071 — name error: a variable declared twice

```llvm
```

## 072 — name error: a function declared twice

```llvm
```

## 073 — function: redeclaring a function

```llvm
```

## 074 — function: too many arguments

```llvm
```

## 075 — function: an argument of the wrong type

```llvm
```

## 076 — function: two parameters with the same name

```llvm
```

## 077 — lexer: unterminated block comment

```llvm
```

## 078 — lexer: a parameter missing its type

```llvm
```

## 079 — lexer: if and while missing their colon

```llvm
```

## 080 — lexer: a struct declaration missing its name

```llvm
```

## 092 — tokenizer: character with two letters

```llvm
```

## 093 — functions: missing name

```llvm
```

## 094 — functions: defined twice

```llvm
```

## 095 — functions: overloaded on return type only

```llvm
```

## 096 — expressions: missing operand

```llvm
```

## 097 — expressions: assign to a literal

```llvm
```

## 098 — expressions: assign to a call

```llvm
```

## 099 — expressions: compare a number and a string

```llvm
```

## 100 — calls: trailing comma

```llvm
```

## 101 — calls: use a void result

```llvm
```

## 102 — types: bool into i32

```llvm
```

## 103 — types: number into bool

```llvm
```

## 112 — functions: parameter declared twice

```llvm
```

## 113 — variables: declared twice

```llvm
```

## 114 — variables: used before its declaration

```llvm
```

## 116 — type: compound assignment/unary operator

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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
  %a = alloca i32, align 4
  store i32 -10, i32* %a, align 4
  %a1 = load i32, i32* %a, align 4
  %0 = add i32 %a1, 2
  store i32 %0, i32* %a, align 4
  %a2 = load i32, i32* %a, align 4
  %1 = mul i32 %a2, 4
  store i32 %1, i32* %a, align 4
  %a3 = load i32, i32* %a, align 4
  %2 = sdiv i32 %a3, 2
  store i32 %2, i32* %a, align 4
  %a4 = load i32, i32* %a, align 4
  %3 = sub i32 %a4, 2
  store i32 %3, i32* %a, align 4
  %a5 = load i32, i32* %a, align 4
  %4 = srem i32 %a5, 3
  store i32 %4, i32* %a, align 4
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 118 — lexer: member access with no member name after .

```llvm
```

## 119 — name error: unknown type

```llvm
```

## 120 — functions: variadic not last

```llvm
```

## 121 — functions: unknown return type

```llvm
```

## 122 — functions: unknown parameter type

```llvm
```

## 123 — variables: unknown type

```llvm
```

## 124 — control flow: if without a condition

```llvm
```

## 125 — lexer: proto not followed by fn

```llvm
```

## 126 — builtin: custom putchar via write: print dungeon tiles

```llvm
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [1 x i8] zeroinitializer
@str.10 = private global [3 x i8] c"%s\00"
@str.11 = private global [3 x i8] c"%s\00"
@str.12 = private global [5 x i8] c"%.*s\00"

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

define void @String.insert(%String* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr4 = getelementptr inbounds %String, %String* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %self7 = load %String*, %String** %self, align 8
  %attr8 = getelementptr inbounds %String, %String* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @String.reserve(%String* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %String*, %String** %self, align 8
  %attr11 = getelementptr inbounds %String, %String* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %String*, %String** %self, align 8
  %attr18 = getelementptr inbounds %String, %String* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %String*, %String** %self, align 8
  %attr22 = getelementptr inbounds %String, %String* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %String*, %String** %self, align 8
  %attr29 = getelementptr inbounds %String, %String* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %String*, %String** %self, align 8
  %attr35 = getelementptr inbounds %String, %String* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @String.remove(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %String*, %String** %self, align 8
  %attr9 = getelementptr inbounds %String, %String* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %String*, %String** %self, align 8
  %attr13 = getelementptr inbounds %String, %String* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %String*, %String** %self, align 8
  %attr17 = getelementptr inbounds %String, %String* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %String*, %String** %self, align 8
  %attr24 = getelementptr inbounds %String, %String* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @String.pop(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %String*, %String** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @String.remove(%String* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define void @String.resize(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %size = alloca i32, align 4
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %String*, %String** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @String.reserve(%String* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %String*, %String** %self, align 8
  %attr7 = getelementptr inbounds %String, %String* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %String*, %String** %self, align 8
  %attr10 = getelementptr inbounds %String, %String* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define i8* @String.first(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %self1 = load %String*, %String** %self, align 8
  %attr = getelementptr inbounds %String, %String* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @String.last(%String* %0) {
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
  ret i8* %access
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

define void @String.pop.1(%String* %0) {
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
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.10, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.err(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.11, i32 0, i32 0), i8* %text1)
  ret void
}

define void @io.write(i32 %0, i8* %1, i32 %2) {
entry:
  %fd = alloca i32, align 4
  %data = alloca i8*, align 8
  %size = alloca i32, align 4
  store i32 %0, i32* %fd, align 4
  store i8* %1, i8** %data, align 8
  store i32 %2, i32* %size, align 4
  %fd1 = load i32, i32* %fd, align 4
  %size2 = load i32, i32* %size, align 4
  %data3 = load i8*, i8** %data, align 8
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.12, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %String @"operator$.3"(i128* %0) {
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

define %String @"operator$.5"(i256* %0) {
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

define %Range @Range.create.6(i32 %0, i32 %1, i32 %2) {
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

define i32 @putchar(i8 %0) {
entry:
  %c = alloca i8, align 1
  %buf = alloca i8*, align 8
  %1 = alloca [2 x i8], align 1
  store i8 %0, i8* %c, align 1
  %c1 = load i8, i8* %c, align 1
  %2 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 0
  store i8 %c1, i8* %2, align 1
  %3 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 1
  store i8 0, i8* %3, align 1
  %4 = getelementptr inbounds [2 x i8], [2 x i8]* %1, i32 0, i32 0
  store i8* %4, i8** %buf, align 8
  %buf2 = load i8*, i8** %buf, align 8
  call void @io.write(i32 1, i8* %buf2, i32 1)
  ret i32 0
}

define i32 @main() {
entry:
  %0 = call i32 @putchar(i8 68)
  %1 = call i32 @putchar(i8 85)
  %2 = call i32 @putchar(i8 78)
  %3 = call i32 @putchar(i8 71)
  %4 = call i32 @putchar(i8 69)
  %5 = call i32 @putchar(i8 79)
  %6 = call i32 @putchar(i8 78)
  %7 = call i32 @putchar(i8 10)
  ret i32 0
}

define void @"Array<char>.push"(%"Array<char>"* %0, i8 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %value = alloca i8, align 1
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
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr9, 2
  %4 = add i32 %3, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %4)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %self13 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr14 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %access = getelementptr inbounds i8, i8* %attr12, i32 %attr15
  %value16 = load i8, i8* %value, align 1
  store i8 %value16, i8* %access, align 1
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 1
  %attr19 = load i32, i32* %attr18, align 4
  %5 = add i32 %attr19, 1
  store i32 %5, i32* %attr18, align 4
  ret void
}

define void @"Array<char>.reserve"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %capacity = alloca i32, align 4
  %grown = alloca i8*, align 8
  %used = alloca i64, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %capacity, align 4
  %capacity1 = load i32, i32* %capacity, align 4
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 2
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
  %capacity26 = load i32, i32* %capacity, align 4
  store i32 %capacity26, i32* %attr25, align 4
  ret void
}

define void @"Array<char>.insert"(%"Array<char>"* %0, i32 %1, i8 %2) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 %2, i8* %value, align 1
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr4 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 2
  %attr5 = load i32, i32* %attr4, align 4
  %3 = icmp eq i32 %attr2, %attr5
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self7 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr8 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %4 = mul i32 %attr9, 2
  %5 = add i32 %4, 2
  call void @"Array<char>.reserve"(%"Array<char>"* %self6, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  store i32 %attr12, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then16, %end
  %i14 = load i32, i32* %i, align 4
  %index15 = load i32, i32* %index, align 4
  %6 = icmp sgt i32 %i14, %index15
  br i1 %6, label %then16, label %end13

then16:                                           ; preds = %loop
  %self17 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr18 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self17, i32 0, i32 0
  %attr19 = load i8*, i8** %attr18, align 8
  %i20 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr19, i32 %i20
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
  %attr23 = load i8*, i8** %attr22, align 8
  %i24 = load i32, i32* %i, align 4
  %7 = sub i32 %i24, 1
  %access25 = getelementptr inbounds i8, i8* %attr23, i32 %7
  %access26 = load i8, i8* %access25, align 1
  store i8 %access26, i8* %access, align 1
  %i27 = load i32, i32* %i, align 4
  %8 = sub i32 %i27, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end13:                                            ; preds = %loop
  %self28 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr29 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self28, i32 0, i32 0
  %attr30 = load i8*, i8** %attr29, align 8
  %index31 = load i32, i32* %index, align 4
  %access32 = getelementptr inbounds i8, i8* %attr30, i32 %index31
  %value33 = load i8, i8* %value, align 1
  store i8 %value33, i8* %access32, align 1
  %self34 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr35 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self34, i32 0, i32 1
  %attr36 = load i32, i32* %attr35, align 4
  %9 = add i32 %attr36, 1
  store i32 %9, i32* %attr35, align 4
  ret void
}

define void @"Array<char>.remove"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %i = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  ret void

end:                                              ; preds = %entry
  %index5 = load i32, i32* %index, align 4
  store i32 %index5, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then11, %end
  %i7 = load i32, i32* %i, align 4
  %self8 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr9 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %5 = sub i32 %attr10, 1
  %6 = icmp slt i32 %i7, %5
  br i1 %6, label %then11, label %end6

then11:                                           ; preds = %loop
  %self12 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr13 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self12, i32 0, i32 0
  %attr14 = load i8*, i8** %attr13, align 8
  %i15 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr14, i32 %i15
  %self16 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr17 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self16, i32 0, i32 0
  %attr18 = load i8*, i8** %attr17, align 8
  %i19 = load i32, i32* %i, align 4
  %7 = add i32 %i19, 1
  %access20 = getelementptr inbounds i8, i8* %attr18, i32 %7
  %access21 = load i8, i8* %access20, align 1
  store i8 %access21, i8* %access, align 1
  %i22 = load i32, i32* %i, align 4
  %8 = add i32 %i22, 1
  store i32 %8, i32* %i, align 4
  br label %loop

end6:                                             ; preds = %loop
  %self23 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr24 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self23, i32 0, i32 1
  %attr25 = load i32, i32* %attr24, align 4
  %9 = sub i32 %attr25, 1
  store i32 %9, i32* %attr24, align 4
  ret void
}

define i8 @"Array<char>.pop"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp slt i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp sge i32 %index2, %attr4
  %4 = or i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %value5 = load i8, i8* %value, align 1
  ret i8 %value5

end:                                              ; preds = %entry
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 0
  %attr8 = load i8*, i8** %attr7, align 8
  %index9 = load i32, i32* %index, align 4
  %access = getelementptr inbounds i8, i8* %attr8, i32 %index9
  %access10 = load i8, i8* %access, align 1
  store i8 %access10, i8* %value, align 1
  %self11 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %index12 = load i32, i32* %index, align 4
  call void @"Array<char>.remove"(%"Array<char>"* %self11, i32 %index12)
  %value13 = load i8, i8* %value, align 1
  ret i8 %value13
}

define i8 @"Array<char>.pop.7"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %self2 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr3, 1
  %2 = call i8 @"Array<char>.pop"(%"Array<char>"* %self1, i32 %1)
  ret i8 %2
}

define void @"Array<char>.resize"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %size = alloca i32, align 4
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %size, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %size2 = load i32, i32* %size, align 4
  call void @"Array<char>.reserve"(%"Array<char>"* %self1, i32 %size2)
  br label %loop

loop:                                             ; preds = %then, %entry
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %size5 = load i32, i32* %size, align 4
  %2 = icmp sgt i32 %attr4, %size5
  br i1 %2, label %then, label %end

then:                                             ; preds = %loop
  %self6 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr7 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %3 = sub i32 %attr8, 1
  store i32 %3, i32* %attr7, align 4
  br label %loop

end:                                              ; preds = %loop
  %self9 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr10 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self9, i32 0, i32 1
  %size11 = load i32, i32* %size, align 4
  store i32 %size11, i32* %attr10, align 4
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

define void @"Array<char>.reverse"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %i = alloca i32, align 4
  %j = alloca i32, align 4
  %tmp = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 0, i32* %i, align 4
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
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
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
  %attr7 = load i8*, i8** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i8, i8* %attr7, i32 %i8
  %access9 = load i8, i8* %access, align 1
  store i8 %access9, i8* %tmp, align 1
  %self10 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr11 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self10, i32 0, i32 0
  %attr12 = load i8*, i8** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds i8, i8* %attr12, i32 %i13
  %self15 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr16 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self15, i32 0, i32 0
  %attr17 = load i8*, i8** %attr16, align 8
  %j18 = load i32, i32* %j, align 4
  %access19 = getelementptr inbounds i8, i8* %attr17, i32 %j18
  %access20 = load i8, i8* %access19, align 1
  store i8 %access20, i8* %access14, align 1
  %self21 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr22 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self21, i32 0, i32 0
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

define i8 @"Array<char>.at"(%"Array<char>"* %0, i32 %1) {
entry:
  %self = alloca %"Array<char>"*, align 8
  %index = alloca i32, align 4
  %value = alloca i8, align 1
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  store i32 %1, i32* %index, align 4
  store i8 0, i8* %value, align 1
  %index1 = load i32, i32* %index, align 4
  %2 = icmp sge i32 %index1, 0
  %index2 = load i32, i32* %index, align 4
  %self3 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %3 = icmp slt i32 %index2, %attr4
  %4 = and i1 %2, %3
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %self5 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr6 = getelementptr inbounds %"Array<char>", %"Array<char>"* %self5, i32 0, i32 0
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

define i8* @"Array<char>.first"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %access = getelementptr inbounds i8, i8* %attr2, i32 0
  ret i8* %access
}

define i8* @"Array<char>.last"(%"Array<char>"* %0) {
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
  ret i8* %access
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

define i1 @"Array<char>.is_empty"(%"Array<char>"* %0) {
entry:
  %self = alloca %"Array<char>"*, align 8
  store %"Array<char>"* %0, %"Array<char>"** %self, align 8
  %self1 = load %"Array<char>"*, %"Array<char>"** %self, align 8
  %attr = getelementptr inbounds %"Array<char>", %"Array<char>"* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define void @"operator=.8"(%"Array<char>"* %0, %"Array<char>"* %1) {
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

define i1 @operator.in.9(%"Array<char>"* %0, i32* %1, i8* %2) {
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
```

## 127 — lexer: a newline inside a string is an error, join two strings instead

```llvm
```

