; ModuleID = 'ura'
source_filename = "ura"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

%"Box<i32>" = type { i32 }
%"Box<Box<i32>>" = type { %"Box<i32>" }
%"Pair<i8,i32>" = type { i8, i32 }

define i32 @main() {
entry:
  %a = alloca %"Box<i32>", align 8
  store %"Box<i32>" zeroinitializer, %"Box<i32>"* %a, align 4
  call void @"Box<i32>.set"(%"Box<i32>"* %a, i32 20)
  %n = alloca %"Box<Box<i32>>", align 8
  store %"Box<Box<i32>>" zeroinitializer, %"Box<Box<i32>>"* %n, align 4
  %attr = getelementptr inbounds %"Box<Box<i32>>", %"Box<Box<i32>>"* %n, i32 0, i32 0
  %attr1 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %attr, i32 0, i32 0
  store i32 9, i32* %attr1, align 4
  %p = alloca %"Pair<i8,i32>", align 8
  store %"Pair<i8,i32>" zeroinitializer, %"Pair<i8,i32>"* %p, align 4
  %attr2 = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 0
  store i8 122, i8* %attr2, align 1
  %attr3 = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 1
  store i32 5, i32* %attr3, align 4
  %x = alloca i32, align 4
  %0 = call i32 @"twice<i32>"(i32 5)
  store i32 %0, i32* %x, align 4
  %attr4 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %a, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %"Box<Box<i32>>", %"Box<Box<i32>>"* %n, i32 0, i32 0
  %attr7 = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %attr6, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %1 = add i32 %attr5, %attr8
  %attr9 = getelementptr inbounds %"Pair<i8,i32>", %"Pair<i8,i32>"* %p, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %2 = add i32 %1, %attr10
  %x11 = load i32, i32* %x, align 4
  %3 = add i32 %2, %x11
  ret i32 %3
}

define void @"Box<i32>.set"(%"Box<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Box<i32>"*, align 8
  store %"Box<i32>"* %0, %"Box<i32>"** %self, align 8
  %v = alloca i32, align 4
  store i32 %1, i32* %v, align 4
  %self1 = load %"Box<i32>"*, %"Box<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %self1, i32 0, i32 0
  %v2 = load i32, i32* %v, align 4
  store i32 %v2, i32* %attr, align 4
  ret void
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

define void @"Box<Box<i32>>.set"(%"Box<Box<i32>>"* %0, %"Box<i32>" %1) {
entry:
  %self = alloca %"Box<Box<i32>>"*, align 8
  store %"Box<Box<i32>>"* %0, %"Box<Box<i32>>"** %self, align 8
  %v = alloca %"Box<i32>", align 8
  store %"Box<i32>" %1, %"Box<i32>"* %v, align 4
  %self1 = load %"Box<Box<i32>>"*, %"Box<Box<i32>>"** %self, align 8
  %attr = getelementptr inbounds %"Box<Box<i32>>", %"Box<Box<i32>>"* %self1, i32 0, i32 0
  %v2 = load %"Box<i32>", %"Box<i32>"* %v, align 4
  store %"Box<i32>" %v2, %"Box<i32>"* %attr, align 4
  ret void
}

define %"Box<i32>" @"twice<Box<i32>>"(%"Box<i32>" %0) {
entry:
  %v = alloca %"Box<i32>", align 8
  store %"Box<i32>" %0, %"Box<i32>"* %v, align 4
  %v1 = load %"Box<i32>", %"Box<i32>"* %v, align 4
  %v2 = load %"Box<i32>", %"Box<i32>"* %v, align 4
  %1 = add %"Box<i32>" %v1, %v2
  ret %"Box<i32>" %1
}

define void @"Box<i32>.set.1"(%"Box<i32>"* %0, i32 %1) {
entry:
  %self = alloca %"Box<i32>"*, align 8
  store %"Box<i32>"* %0, %"Box<i32>"** %self, align 8
  %v = alloca i32, align 4
  store i32 %1, i32* %v, align 4
  %self1 = load %"Box<i32>"*, %"Box<i32>"** %self, align 8
  %attr = getelementptr inbounds %"Box<i32>", %"Box<i32>"* %self1, i32 0, i32 0
  %v2 = load i32, i32* %v, align 4
  store i32 %v2, i32* %attr, align 4
  ret void
}

define i32 @"twice<i32>.2"(i32 %0) {
entry:
  %v = alloca i32, align 4
  store i32 %0, i32* %v, align 4
  %v1 = load i32, i32* %v, align 4
  %v2 = load i32, i32* %v, align 4
  %1 = add i32 %v1, %v2
  ret i32 %1
}
