# m03 llvm

## 002 — struct: declare: attributes start at zero

```llvm
%User = type { i32, i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %attr2 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  %attr3 = load i32, i32* %attr2, align 4
  %0 = add i32 %attr1, %attr3
  ret i32 %0
}
```

## 003 — struct: write an attribute, read it back

```llvm
%User = type { i32, i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  store i32 7, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  %attr2 = load i32, i32* %attr1, align 4
  ret i32 %attr2
}
```

## 004 — struct: attributes don't overlap

```llvm
%User = type { i32, i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  store i32 4, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %0 = mul i32 %attr3, 10
  %attr4 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = add i32 %0, %attr5
  ret i32 %1
}
```

## 005 — struct: compound assignment on an attribute

```llvm
%User = type { i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %0 = add i32 %attr2, 2
  store i32 %0, i32* %attr1, align 4
  %attr3 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %1 = mul i32 %attr4, 3
  store i32 %1, i32* %attr3, align 4
  %attr5 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  ret i32 %attr6
}
```

## 006 — struct: two variables of one struct are separate

```llvm
%User = type { i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %v = alloca %User, align 8
  store %User zeroinitializer, %User* %v, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %v, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %0 = mul i32 %attr3, 10
  %attr4 = getelementptr inbounds %User, %User* %v, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %1 = add i32 %0, %attr5
  ret i32 %1
}
```

## 007 — struct: attributes of different types

```llvm
%Item = type { i32, i1, i8 }

define i32 @main() {
entry:
  %it = alloca %Item, align 8
  store %Item zeroinitializer, %Item* %it, align 4
  %attr = getelementptr inbounds %Item, %Item* %it, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Item, %Item* %it, i32 0, i32 1
  store i1 true, i1* %attr1, align 1
  %attr2 = getelementptr inbounds %Item, %Item* %it, i32 0, i32 2
  store i8 120, i8* %attr2, align 1
  %attr3 = getelementptr inbounds %Item, %Item* %it, i32 0, i32 1
  %attr4 = load i1, i1* %attr3, align 1
  %attr5 = getelementptr inbounds %Item, %Item* %it, i32 0, i32 2
  %attr6 = load i8, i8* %attr5, align 1
  %0 = icmp eq i8 %attr6, 120
  %1 = and i1 %attr4, %0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr7 = getelementptr inbounds %Item, %Item* %it, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  ret i32 %attr8

end:                                              ; preds = %entry
  ret i32 0
}
```

## 008 — struct: nested struct: r.b.x

```llvm
%Rect = type { %Point, %Point }
%Point = type { i32, i32 }

define i32 @main() {
entry:
  %r = alloca %Rect, align 8
  store %Rect zeroinitializer, %Rect* %r, align 4
  %attr = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr1 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr3 = getelementptr inbounds %Point, %Point* %attr2, i32 0, i32 0
  store i32 5, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr5 = getelementptr inbounds %Point, %Point* %attr4, i32 0, i32 1
  store i32 2, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr7 = getelementptr inbounds %Point, %Point* %attr6, i32 0, i32 0
  %attr8 = load i32, i32* %attr7, align 4
  %attr9 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr10 = getelementptr inbounds %Point, %Point* %attr9, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %0 = sub i32 %attr8, %attr11
  %attr12 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr13 = getelementptr inbounds %Point, %Point* %attr12, i32 0, i32 1
  %attr14 = load i32, i32* %attr13, align 4
  %1 = add i32 %0, %attr14
  ret i32 %1
}
```

## 009 — struct: attributes in a loop

```llvm
%Counter = type { i32, i32 }

define i32 @main() {
entry:
  %c = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %c, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %attr = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %0 = icmp slt i32 %attr1, 4
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  %attr2 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %1 = add i32 %attr3, 1
  store i32 %1, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %2 = add i32 %attr5, %attr7
  store i32 %2, i32* %attr4, align 4
  br label %loop

end:                                              ; preds = %loop
  %attr8 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  ret i32 %attr9
}
```

## 010 — struct: array attribute

```llvm
%Row = type { i32* }

define i32 @main() {
entry:
  %r = alloca %Row, align 8
  store %Row zeroinitializer, %Row* %r, align 8
  %attr = getelementptr inbounds %Row, %Row* %r, i32 0, i32 0
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %attr, align 8
  %attr1 = getelementptr inbounds %Row, %Row* %r, i32 0, i32 0
  %attr2 = load i32*, i32** %attr1, align 8
  %access = getelementptr inbounds i32, i32* %attr2, i32 0
  store i32 9, i32* %access, align 4
  %attr3 = getelementptr inbounds %Row, %Row* %r, i32 0, i32 0
  %attr4 = load i32*, i32** %attr3, align 8
  %access5 = getelementptr inbounds i32, i32* %attr4, i32 0
  %access6 = load i32, i32* %access5, align 4
  %attr7 = getelementptr inbounds %Row, %Row* %r, i32 0, i32 0
  %attr8 = load i32*, i32** %attr7, align 8
  %access9 = getelementptr inbounds i32, i32* %attr8, i32 2
  %access10 = load i32, i32* %access9, align 4
  %5 = add i32 %access6, %access10
  ret i32 %5
}
```

## 011 — struct: print attributes

```llvm
%User = type { i32, i8* }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 8
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 42, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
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
  store i8* %5, i8** %attr1, align 8
  %6 = alloca [7 x i8], align 1
  %7 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 0
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 1
  store i8 115, i8* %8, align 1
  %9 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 2
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 3
  store i8 37, i8* %10, align 1
  %11 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 4
  store i8 100, i8* %11, align 1
  %12 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 5
  store i8 10, i8* %12, align 1
  %13 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 6
  store i8 0, i8* %13, align 1
  %14 = getelementptr inbounds [7 x i8], [7 x i8]* %6, i32 0, i32 0
  %attr2 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  %attr3 = load i8*, i8** %attr2, align 8
  %attr4 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %15 = call i32 (i8*, ...) @printf(i8* %14, i8* %attr3, i32 %attr5)
  ret i32 0
}
```

## 012 — struct: a function returns a struct

```llvm
%User = type { i32 }

define %User @make(i32 %0) {
entry:
  %a = alloca i32, align 4
  store i32 %0, i32* %a, align 4
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %a1 = load i32, i32* %a, align 4
  store i32 %a1, i32* %attr, align 4
  %u2 = load %User, %User* %u, align 4
  ret %User %u2
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  %0 = call %User @make(i32 5)
  store %User %0, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}
```

## 013 — struct: a ref variable to a struct

```llvm
%User = type { i32 }

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %p = alloca %User*, align 8
  store %User* %u, %User** %p, align 8
  %p1 = load %User*, %User** %p, align 8
  %attr = getelementptr inbounds %User, %User* %p1, i32 0, i32 0
  store i32 8, i32* %attr, align 4
  %attr2 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  ret i32 %attr3
}
```

## 014 — struct: write through a ref parameter

```llvm
%User = type { i32 }

define void @set(%User* %0) {
entry:
  %p = alloca %User*, align 8
  store %User* %0, %User** %p, align 8
  %p1 = load %User*, %User** %p, align 8
  %attr = getelementptr inbounds %User, %User* %p1, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  call void @set(%User* %u)
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}
```

## 015 — struct: read through a ref parameter

```llvm
%User = type { i32, i32 }

define i32 @total(%User* %0) {
entry:
  %p = alloca %User*, align 8
  store %User* %0, %User** %p, align 8
  %p1 = load %User*, %User** %p, align 8
  %attr = getelementptr inbounds %User, %User* %p1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %p3 = load %User*, %User** %p, align 8
  %attr4 = getelementptr inbounds %User, %User* %p3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = add i32 %attr2, %attr5
  ret i32 %1
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 2, i32* %attr, align 4
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  store i32 5, i32* %attr1, align 4
  %0 = call i32 @total(%User* %u)
  ret i32 %0
}
```

## 001 — global scope: no main: the file is the program

```llvm
%Finder = type { i32*, i32 }

@f = global %Finder zeroinitializer

define i32 @Finder.index_of(%Finder* %0, i32 %1) {
entry:
  %self = alloca %Finder*, align 8
  store %Finder* %0, %Finder** %self, align 8
  %v = alloca i32, align 4
  store i32 %1, i32* %v, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end6, %entry
  br i1 true, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %self3 = load %Finder*, %Finder** %self, align 8
  %attr = getelementptr inbounds %Finder, %Finder* %self3, i32 0, i32 1
  %attr4 = load i32, i32* %attr, align 4
  %2 = icmp eq i32 %i2, %attr4
  br i1 %2, label %then5, label %end1

then5:                                            ; preds = %then
  br label %end

end1:                                             ; preds = %then
  %self7 = load %Finder*, %Finder** %self, align 8
  %attr8 = getelementptr inbounds %Finder, %Finder* %self7, i32 0, i32 0
  %attr9 = load i32*, i32** %attr8, align 8
  %i10 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr9, i32 %i10
  %access11 = load i32, i32* %access, align 4
  %v12 = load i32, i32* %v, align 4
  %3 = icmp eq i32 %access11, %v12
  br i1 %3, label %then13, label %end6

then13:                                           ; preds = %end1
  %i14 = load i32, i32* %i, align 4
  ret i32 %i14

end6:                                             ; preds = %end1
  %i15 = load i32, i32* %i, align 4
  %4 = add i32 %i15, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %then5, %loop
  ret i32 -1
}

define i32 @main() {
entry:
  %0 = alloca [6 x i32], align 4
  %1 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 0
  store i32 4, i32* %1, align 4
  %2 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 1
  store i32 8, i32* %2, align 4
  %3 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 2
  store i32 15, i32* %3, align 4
  %4 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 3
  store i32 16, i32* %4, align 4
  %5 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 4
  store i32 23, i32* %5, align 4
  %6 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 5
  store i32 42, i32* %6, align 4
  %7 = getelementptr inbounds [6 x i32], [6 x i32]* %0, i32 0, i32 0
  store i32* %7, i32** getelementptr inbounds (%Finder, %Finder* @f, i32 0, i32 0), align 8
  store i32 6, i32* getelementptr inbounds (%Finder, %Finder* @f, i32 0, i32 1), align 4
  %8 = call i32 @Finder.index_of(%Finder* @f, i32 23)
  %9 = mul i32 %8, 10
  %10 = call i32 @Finder.index_of(%Finder* @f, i32 4)
  %11 = add i32 %9, %10
  %12 = call i32 @Finder.index_of(%Finder* @f, i32 99)
  %13 = add i32 %12, 1
  %14 = mul i32 %13, 100
  %15 = add i32 %11, %14
  ret i32 %15
}
```

## 016 — method: a method reads self

```llvm
%User = type { i32 }

define i32 @User.get(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %0 = call i32 @User.get(%User* %u)
  ret i32 %0
}
```

## 017 — method: a method writes self

```llvm
%User = type { i32 }

define void @User.set(%User* %0, i32 %1) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  store i32 %n2, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  call void @User.set(%User* %u, i32 9)
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}
```

## 018 — method: a method reads and writes self

```llvm
%User = type { i32 }

define i32 @User.bump(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = add i32 %attr2, 1
  store i32 %1, i32* %attr, align 4
  %self3 = load %User*, %User** %self, align 8
  %attr4 = getelementptr inbounds %User, %User* %self3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  ret i32 %attr5
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %0 = call i32 @User.bump(%User* %u)
  %1 = call i32 @User.bump(%User* %u)
  ret i32 %1
}
```

## 019 — method: a method with arguments

```llvm
%User = type { i32 }

define i32 @User.add(%User* %0, i32 %1) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %n3 = load i32, i32* %n, align 4
  %2 = add i32 %attr2, %n3
  ret i32 %2
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %0 = call i32 @User.add(%User* %u, i32 3)
  ret i32 %0
}
```

## 020 — method: a method calls another method

```llvm
%User = type { i32 }

define i32 @User.get(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @User.twice(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %1 = call i32 @User.get(%User* %self1)
  %2 = mul i32 %1, 2
  ret i32 %2
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 6, i32* %attr, align 4
  %0 = call i32 @User.twice(%User* %u)
  ret i32 %0
}
```

## 021 — method: a method returns a bool

```llvm
%User = type { i32 }

define i1 @User.adult(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp sge i32 %attr2, 18
  ret i1 %1
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 20, i32* %attr, align 4
  %0 = call i1 @User.adult(%User* %u)
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  ret i32 0
}
```

## 022 — method: a method in a loop

```llvm
%Counter = type { i32 }

declare i32 @printf(i8*, ...)

define void @Counter.tick(%Counter* %0) {
entry:
  %self = alloca %Counter*, align 8
  store %Counter* %0, %Counter** %self, align 8
  %self1 = load %Counter*, %Counter** %self, align 8
  %attr = getelementptr inbounds %Counter, %Counter* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = add i32 %attr2, 1
  store i32 %1, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %c = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %c, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %0 = icmp slt i32 %i1, 3
  br i1 %0, label %then, label %end

then:                                             ; preds = %loop
  call void @Counter.tick(%Counter* %c)
  %i2 = load i32, i32* %i, align 4
  %1 = add i32 %i2, 1
  store i32 %1, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %2 = alloca [4 x i8], align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  store i8 37, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 1
  store i8 100, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 2
  store i8 10, i8* %5, align 1
  %6 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 3
  store i8 0, i8* %6, align 1
  %7 = getelementptr inbounds [4 x i8], [4 x i8]* %2, i32 0, i32 0
  %attr = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr3 = load i32, i32* %attr, align 4
  %8 = call i32 (i8*, ...) @printf(i8* %7, i32 %attr3)
  %attr4 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  ret i32 %attr5
}
```

## 023 — method: two structs, one method name

```llvm
%A = type { i32 }
%B = type { i32 }

define i32 @A.get(%A* %0) {
entry:
  %self = alloca %A*, align 8
  store %A* %0, %A** %self, align 8
  %self1 = load %A*, %A** %self, align 8
  %attr = getelementptr inbounds %A, %A* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @B.get(%B* %0) {
entry:
  %self = alloca %B*, align 8
  store %B* %0, %B** %self, align 8
  %self1 = load %B*, %B** %self, align 8
  %attr = getelementptr inbounds %B, %B* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = mul i32 %attr2, 10
  ret i32 %1
}

define i32 @main() {
entry:
  %a = alloca %A, align 8
  store %A zeroinitializer, %A* %a, align 4
  %b = alloca %B, align 8
  store %B zeroinitializer, %B* %b, align 4
  %attr = getelementptr inbounds %A, %A* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %B, %B* %b, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %0 = call i32 @A.get(%A* %a)
  %1 = call i32 @B.get(%B* %b)
  %2 = add i32 %0, %1
  ret i32 %2
}
```

## 024 — method: a method on a nested attribute

```llvm
%Point = type { i32 }
%Rect = type { %Point, %Point }

define i32 @Point.get(%Point* %0) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %self1 = load %Point*, %Point** %self, align 8
  %attr = getelementptr inbounds %Point, %Point* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @main() {
entry:
  %r = alloca %Rect, align 8
  store %Rect zeroinitializer, %Rect* %r, align 4
  %attr = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr1 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  store i32 7, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %0 = call i32 @Point.get(%Point* %attr2)
  ret i32 %0
}
```

## 025 — method: overloaded method

```llvm
%User = type { i32 }

define void @User.set(%User* %0, i32 %1) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  store i32 %n2, i32* %attr, align 4
  ret void
}

define void @User.set.1(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  call void @User.set.1(%User* %u)
  %first = alloca i32, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  store i32 %attr1, i32* %first, align 4
  call void @User.set(%User* %u, i32 5)
  %first2 = load i32, i32* %first, align 4
  %attr3 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %0 = add i32 %first2, %attr4
  ret i32 %0
}
```

## 026 — method: a method on a ref receiver

```llvm
%User = type { i32 }

define i32 @User.get(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @via(%User* %0) {
entry:
  %p = alloca %User*, align 8
  store %User* %0, %User** %p, align 8
  %p1 = load %User*, %User** %p, align 8
  %1 = call i32 @User.get(%User* %p1)
  ret i32 %1
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %0 = call i32 @via(%User* %u)
  ret i32 %0
}
```

## 027 — method: a method through a ref changes the caller

```llvm
%User = type { i32 }

define void @User.set(%User* %0, i32 %1) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  store i32 %n2, i32* %attr, align 4
  ret void
}

define void @reset(%User* %0) {
entry:
  %p = alloca %User*, align 8
  store %User* %0, %User** %p, align 8
  %p1 = load %User*, %User** %p, align 8
  call void @User.set(%User* %p1, i32 11)
  ret void
}

define i32 @main() {
entry:
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  call void @reset(%User* %u)
  %attr1 = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  ret i32 %attr2
}
```

