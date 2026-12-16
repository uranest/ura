# names llvm

## 042 — method: a method reads self

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [6 x i8] c"room \00"
@str.9 = private global [11 x i8] c" on floor \00"
@str.10 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.11 = private global [5 x i8] c"hall\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @Room.describe(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i8*, i8** %attr, align 8
  %self3 = load %Room*, %Room** %self, align 8
  %attr4 = getelementptr inbounds %Room, %Room* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.8, i32 0, i32 0), i8* %attr2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.9, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.8, i32 0, i32 0), i8* %attr2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.9, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  %r = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %r, align 8
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.11, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  call void @Room.describe(%Room* %r)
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

## 043 — method: a method mutates through self, and the caller sees it

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [9 x i8] c"floor = \00"
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @Room.climb(%Room* %0, i32 %1) {
entry:
  %self = alloca %Room*, align 8
  %n = alloca i32, align 4
  store %Room* %0, %Room** %self, align 8
  store i32 %1, i32* %n, align 4
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %self2 = load %Room*, %Room** %self, align 8
  %attr3 = getelementptr inbounds %Room, %Room* %self2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %n5 = load i32, i32* %n, align 4
  %2 = add i32 %attr4, %n5
  store i32 %2, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %r = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %r, align 4
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i32 2, i32* %attr, align 4
  call void @Room.climb(%Room* %r, i32 3)
  %attr1 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 044 — method: a method with a return value

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [9 x i8] c"depth = \00"
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @Room.depth(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = mul i32 %attr2, 10
  ret i32 %1
}

define i32 @main() {
entry:
  %r = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %r, align 4
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %0 = call i32 @Room.depth(%Room* %r)
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.8, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.8, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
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

## 045 — method: a method calling a sibling method declared below it

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [7 x i8] c"floor \00"
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @Room.show(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %1 = call i32 @Room.twice(%Room* %self1)
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i32 %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret void
}

define i32 @Room.twice(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = mul i32 %attr2, 2
  ret i32 %1
}

define i32 @main() {
entry:
  %r = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %r, align 4
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  call void @Room.show(%Room* %r)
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

## 046 — method: two structs may declare the same method name

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%Tower = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [15 x i8] c"room on floor \00"
@str.9 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.10 = private global [17 x i8] c"tower of height \00"
@str.11 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @Room.describe(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define void @Tower.describe(%Tower* %0) {
entry:
  %self = alloca %Tower*, align 8
  store %Tower* %0, %Tower** %self, align 8
  %self1 = load %Tower*, %Tower** %self, align 8
  %attr = getelementptr inbounds %Tower, %Tower* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.10, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.10, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  %r = alloca %Room, align 8
  %t = alloca %Tower, align 8
  store %Room zeroinitializer, %Room* %r, align 4
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  store %Tower zeroinitializer, %Tower* %t, align 4
  %attr1 = getelementptr inbounds %Tower, %Tower* %t, i32 0, i32 0
  store i32 9, i32* %attr1, align 4
  call void @Room.describe(%Room* %r)
  call void @Tower.describe(%Tower* %t)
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

## 047 — method: a method on a nested struct field

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%Dungeon = type { %Room }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [13 x i8] c"entry depth \00"
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @Room.depth(%Room* %0) {
entry:
  %self = alloca %Room*, align 8
  store %Room* %0, %Room** %self, align 8
  %self1 = load %Room*, %Room** %self, align 8
  %attr = getelementptr inbounds %Room, %Room* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @main() {
entry:
  %d = alloca %Dungeon, align 8
  store %Dungeon zeroinitializer, %Dungeon* %d, align 4
  %attr = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 0
  %attr1 = getelementptr inbounds %Room, %Room* %attr, i32 0, i32 0
  store i32 3, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 0
  %0 = call i32 @Room.depth(%Room* %attr2)
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.8, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.8, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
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

## 048 — method: chaining a field access onto a call

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [8 x i8] c"static \00"
@str.9 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.10 = private global [8 x i8] c"plain  \00"
@str.11 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %Room @make(i32 %0) {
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

define i32 @main() {
entry:
  %create.value = alloca %Room, align 8
  %make.value = alloca %Room, align 8
  %0 = call %Room @Room.create(i32 7)
  store %Room zeroinitializer, %Room* %create.value, align 4
  store %Room %0, %Room* %create.value, align 4
  %attr = getelementptr inbounds %Room, %Room* %create.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.8, i32 0, i32 0), i32 %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.8, i32 0, i32 0), i32 %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = call %Room @make(i32 3)
  store %Room zeroinitializer, %Room* %make.value, align 4
  store %Room %6, %Room* %make.value, align 4
  %attr2 = getelementptr inbounds %Room, %Room* %make.value, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %7 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %8 = add i32 %7, 1
  %9 = sext i32 %8 to i64
  %10 = call i8* @malloc(i64 %9)
  %11 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %10, i64 %9, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.10, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %10)
  call void @free(i8* %10)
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

## 049 — struct: declare a struct and a local: named type, alloca, zero-init

```llvm
%String = type { i8*, i32, i32 }
%Player = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %p = alloca %Player, align 8
  store %Player zeroinitializer, %Player* %p, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 050 — struct: a field whose type is another struct

```llvm
%String = type { i8*, i32, i32 }
%Dungeon = type { i8*, %Room }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %d = alloca %Dungeon, align 8
  store %Dungeon zeroinitializer, %Dungeon* %d, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 051 — struct: forward reference: a field type declared later in the file

```llvm
%String = type { i8*, i32, i32 }
%Dungeon = type { i8*, %Room }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %d = alloca %Dungeon, align 8
  store %Dungeon zeroinitializer, %Dungeon* %d, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 052 — struct: a struct declared inside a function body

```llvm
%String = type { i8*, i32, i32 }
%Local = type { i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %l = alloca %Local, align 8
  store %Local zeroinitializer, %Local* %l, align 4
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 053 — struct: a struct declared inside an if block

```llvm
%String = type { i8*, i32, i32 }
%Inner = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %n = alloca i32, align 4
  %i = alloca %Inner, align 8
  store i32 1, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = icmp eq i32 %n1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  store %Inner zeroinitializer, %Inner* %i, align 4
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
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
```

## 054 — struct: an array-of-struct field is a fat pointer to the named type

```llvm
%String = type { i8*, i32, i32 }
%Tree = type { i8*, %Room* }
%Room = type { i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %t = alloca %Tree, align 8
  store %Tree zeroinitializer, %Tree* %t, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 055 — struct: a struct nested inside another struct's body

```llvm
%String = type { i8*, i32, i32 }
%Outer = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %o = alloca %Outer, align 8
  store %Outer zeroinitializer, %Outer* %o, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 056 — struct: self reference through an array stays finite

```llvm
%String = type { i8*, i32, i32 }
%Tree = type { i8*, %Tree* }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %t = alloca %Tree, align 8
  store %Tree zeroinitializer, %Tree* %t, align 8
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 058 — struct: the same struct name in three nested scopes: innermost wins

```llvm
%String = type { i8*, i32, i32 }
%Local.0 = type { i32, i32 }
%Local.1 = type { i8* }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [4 x i8] c"ok\0A\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %l0 = alloca %Local.0, align 8
  %n = alloca i32, align 4
  %l3 = alloca %Local.1, align 8
  %l = alloca %Local.0, align 8
  store %Local.0 zeroinitializer, %Local.0* %l0, align 4
  store i32 1, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %0 = icmp eq i32 %n1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  store %Local.1 zeroinitializer, %Local.1* %l3, align 8
  br label %end

end:                                              ; preds = %then, %entry
  store %Local.0 zeroinitializer, %Local.0* %l, align 4
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0))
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
```

## 059 — struct: read and write a field

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [7 x i8] c"armory\00"
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [11 x i8] c" on floor \00"
@str.11 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.12 = private global [11 x i8] c"floor now \00"
@str.13 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %p = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %p, align 8
  %attr = getelementptr inbounds %Room, %Room* %p, i32 0, i32 0
  store i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 1
  store i32 3, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 0
  %attr3 = load i8*, i8** %attr2, align 8
  %attr4 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %attr3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.10, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %attr3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.10, i32 0, i32 0), i32 %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
  %attr6 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 1
  %attr7 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %5 = add i32 %attr8, 10
  store i32 %5, i32* %attr6, align 4
  %attr9 = getelementptr inbounds %Room, %Room* %p, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.12, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %7 = add i32 %6, 1
  %8 = sext i32 %7 to i64
  %9 = call i8* @malloc(i64 %8)
  %10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %9, i64 %8, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.12, i32 0, i32 0), i32 %attr10, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %9)
  call void @free(i8* %9)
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

## 060 — struct: nested field access through a struct field

```llvm
%String = type { i8*, i32, i32 }
%Dungeon = type { i8*, %Room }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [5 x i8] c"keep\00"
@str.9 = private global [5 x i8] c"gate\00"
@str.10 = private global [1 x i8] zeroinitializer
@str.11 = private global [8 x i8] c" entry \00"
@str.12 = private global [8 x i8] c" floor \00"
@str.13 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [15 x i8] c"%s%s%s%s%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %d = alloca %Dungeon, align 8
  store %Dungeon zeroinitializer, %Dungeon* %d, align 8
  %attr = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.8, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 1
  %attr2 = getelementptr inbounds %Room, %Room* %attr1, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.9, i32 0, i32 0), i8** %attr2, align 8
  %attr3 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 1
  %attr4 = getelementptr inbounds %Room, %Room* %attr3, i32 0, i32 1
  store i32 1, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 0
  %attr6 = load i8*, i8** %attr5, align 8
  %attr7 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 1
  %attr8 = getelementptr inbounds %Room, %Room* %attr7, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %attr10 = getelementptr inbounds %Dungeon, %Dungeon* %d, i32 0, i32 1
  %attr11 = getelementptr inbounds %Room, %Room* %attr10, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %attr6, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.11, i32 0, i32 0), i8* %attr9, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.12, i32 0, i32 0), i32 %attr12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([15 x i8], [15 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.10, i32 0, i32 0), i8* %attr6, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.11, i32 0, i32 0), i8* %attr9, i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.12, i32 0, i32 0), i32 %attr12, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 061 — struct: 'stack' and 'heap' are ordinary identifiers

```llvm
%String = type { i8*, i32, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c" \00"
@str.10 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %stack = alloca i32, align 4
  %heap = alloca i32, align 4
  store i32 5, i32* %stack, align 4
  store i32 7, i32* %heap, align 4
  %stack1 = load i32, i32* %stack, align 4
  %heap2 = load i32, i32* %heap, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %stack1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %heap2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %stack1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %heap2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 062 — struct: a 'ref?' field may refer to its own struct

```llvm
%String = type { i8*, i32, i32 }
%Node = type { i32, %Node* }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [1 x i8] zeroinitializer
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  %attr = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 063 — struct: struct assignment copies by value

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [5 x i8] c"hall\00"
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [4 x i8] c" / \00"
@str.12 = private global [2 x i8] c" \00"
@str.13 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [19 x i8] c"%s%s%s%d%s%s%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define i32 @main() {
entry:
  %a = alloca %Room, align 8
  %b = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %a, align 8
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.8, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  store %Room zeroinitializer, %Room* %b, align 8
  %a2 = load %Room, %Room* %a, align 8
  store %Room %a2, %Room* %b, align 8
  %attr3 = getelementptr inbounds %Room, %Room* %b, i32 0, i32 1
  store i32 9, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Room, %Room* %b, i32 0, i32 0
  %attr5 = load i8*, i8** %attr4, align 8
  %attr6 = getelementptr inbounds %Room, %Room* %b, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Room, %Room* %a, i32 0, i32 0
  %attr9 = load i8*, i8** %attr8, align 8
  %attr10 = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.11, i32 0, i32 0), i8* %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %attr11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([19 x i8], [19 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %attr5, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr7, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.11, i32 0, i32 0), i8* %attr9, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.12, i32 0, i32 0), i32 %attr11, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.13, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 064 — struct: a struct as a by-value parameter

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [6 x i8] c"room \00"
@str.9 = private global [2 x i8] c"@\00"
@str.10 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1
@str.11 = private global [5 x i8] c"hall\00"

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @show(%Room %0) {
entry:
  %r = alloca %Room, align 8
  store %Room %0, %Room* %r, align 8
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %attr1 = load i8*, i8** %attr, align 8
  %attr2 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 1
  %attr3 = load i32, i32* %attr2, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.8, i32 0, i32 0), i8* %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.8, i32 0, i32 0), i8* %attr1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0), i32 %attr3, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %a, align 8
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.11, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %a2 = load %Room, %Room* %a, align 8
  call void @show(%Room %a2)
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

## 065 — struct: a 'ref' struct parameter mutates the caller's struct

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [7 x i8] c"after \00"
@str.9 = private global [2 x i8] c"\0A\00"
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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define void @bump(%Room* %0) {
entry:
  %r = alloca %Room*, align 8
  store %Room* %0, %Room** %r, align 8
  %r1 = load %Room*, %Room** %r, align 8
  %attr = getelementptr inbounds %Room, %Room* %r1, i32 0, i32 1
  %r2 = load %Room*, %Room** %r, align 8
  %attr3 = getelementptr inbounds %Room, %Room* %r2, i32 0, i32 1
  %attr4 = load i32, i32* %attr3, align 4
  %1 = add i32 %attr4, 1
  store i32 %1, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Room, align 8
  store %Room zeroinitializer, %Room* %a, align 8
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  store i32 2, i32* %attr, align 4
  call void @bump(%Room* %a)
  %attr1 = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  %attr2 = load i32, i32* %attr1, align 4
  %0 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  %1 = add i32 %0, 1
  %2 = sext i32 %1 to i64
  %3 = call i8* @malloc(i64 %2)
  %4 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %3, i64 %2, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.8, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.9, i32 0, i32 0))
  call void @io.out(i8* %3)
  call void @free(i8* %3)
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

## 066 — struct: returning a struct: the create() constructor convention

```llvm
%String = type { i8*, i32, i32 }
%Room = type { i8*, i32 }
%"Array<char>" = type { i8*, i32, i32 }

@str = private global [3 x i8] c"%s\00"
@str.6 = private global [3 x i8] c"%s\00"
@str.7 = private global [5 x i8] c"%.*s\00"
@str.8 = private global [5 x i8] c"made\00"
@str.9 = private global [1 x i8] zeroinitializer
@str.10 = private global [2 x i8] c" \00"
@str.11 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [11 x i8] c"%s%s%s%d%s\00", align 1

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.7, i32 0, i32 0), i32 %size2, i8* %data3)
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

define %Room @create(i32 %0) {
entry:
  %f = alloca i32, align 4
  %r = alloca %Room, align 8
  store i32 %0, i32* %f, align 4
  store %Room zeroinitializer, %Room* %r, align 8
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.8, i32 0, i32 0), i8** %attr, align 8
  %attr1 = getelementptr inbounds %Room, %Room* %r, i32 0, i32 1
  %f2 = load i32, i32* %f, align 4
  store i32 %f2, i32* %attr1, align 4
  %r3 = load %Room, %Room* %r, align 8
  ret %Room %r3
}

define i8* @describe(%Room %0) {
entry:
  %r = alloca %Room, align 8
  store %Room %0, %Room* %r, align 8
  %attr = getelementptr inbounds %Room, %Room* %r, i32 0, i32 0
  %attr1 = load i8*, i8** %attr, align 8
  ret i8* %attr1
}

define i32 @main() {
entry:
  %a = alloca %Room, align 8
  %0 = call %Room @create(i32 4)
  store %Room %0, %Room* %a, align 8
  %a1 = load %Room, %Room* %a, align 8
  %1 = call i8* @describe(%Room %a1)
  %attr = getelementptr inbounds %Room, %Room* %a, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.9, i32 0, i32 0), i8* %1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.10, i32 0, i32 0), i32 %attr2, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.11, i32 0, i32 0))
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

## 084 — name error: a struct declared twice

```llvm
```

## 085 — method: wrong argument count to a method

```llvm
```

## 086 — struct: a field declared twice

```llvm
```

## 087 — struct: a struct that contains itself by value

```llvm
```

## 088 — struct: two structs that contain each other by value

```llvm
```

## 089 — struct: reading a field the struct does not have

```llvm
```

## 090 — struct: reading a field from a scalar

```llvm
```

## 091 — struct: a struct declared twice in the same scope

```llvm
```

## 106 — structs: missing name

```llvm
```

## 107 — structs: expression inside a struct

```llvm
```

## 108 — structs: attribute without a type

```llvm
```

## 109 — structs: no attributes

```llvm
```

## 110 — structs: contains itself by value

```llvm
```

## 111 — structs: method with wrong arguments

```llvm
```

## 115 — structs: attribute declared twice

```llvm
```

## 117 — struct: struct redefinition

```llvm
```

