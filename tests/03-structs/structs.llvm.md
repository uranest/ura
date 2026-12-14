# structs llvm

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
  %attr5 = getelementptr inbounds %Counter, %Counter* %c, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  %attr7 = load i32, i32* %attr4, align 4
  %2 = add i32 %attr7, %attr6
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

## 028 — crazy: a method called three times through a ref

```llvm
%Pair = type { i32, i32 }

define void @Pair.swap(%Pair* %0) {
entry:
  %self = alloca %Pair*, align 8
  store %Pair* %0, %Pair** %self, align 8
  %t = alloca i32, align 4
  %self1 = load %Pair*, %Pair** %self, align 8
  %attr = getelementptr inbounds %Pair, %Pair* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  store i32 %attr2, i32* %t, align 4
  %self3 = load %Pair*, %Pair** %self, align 8
  %attr4 = getelementptr inbounds %Pair, %Pair* %self3, i32 0, i32 0
  %self5 = load %Pair*, %Pair** %self, align 8
  %attr6 = getelementptr inbounds %Pair, %Pair* %self5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  store i32 %attr7, i32* %attr4, align 4
  %self8 = load %Pair*, %Pair** %self, align 8
  %attr9 = getelementptr inbounds %Pair, %Pair* %self8, i32 0, i32 1
  %t10 = load i32, i32* %t, align 4
  store i32 %t10, i32* %attr9, align 4
  ret void
}

define void @thrice(%Pair* %0) {
entry:
  %p = alloca %Pair*, align 8
  store %Pair* %0, %Pair** %p, align 8
  %p1 = load %Pair*, %Pair** %p, align 8
  call void @Pair.swap(%Pair* %p1)
  %p2 = load %Pair*, %Pair** %p, align 8
  call void @Pair.swap(%Pair* %p2)
  %p3 = load %Pair*, %Pair** %p, align 8
  call void @Pair.swap(%Pair* %p3)
  ret void
}

define i32 @main() {
entry:
  %x = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %x, align 4
  %attr = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  call void @thrice(%Pair* %x)
  %attr2 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %0 = mul i32 %attr3, 10
  %attr4 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = add i32 %0, %attr5
  ret i32 %1
}
```

## 029 — crazy: methods of a nested struct, called through self

```llvm
%Point = type { i32, i32 }
%Rect = type { %Point, %Point }

define void @Point.move(%Point* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %Point*, align 8
  store %Point* %0, %Point** %self, align 8
  %dx = alloca i32, align 4
  store i32 %1, i32* %dx, align 4
  %dy = alloca i32, align 4
  store i32 %2, i32* %dy, align 4
  %self1 = load %Point*, %Point** %self, align 8
  %attr = getelementptr inbounds %Point, %Point* %self1, i32 0, i32 0
  %dx2 = load i32, i32* %dx, align 4
  %attr3 = load i32, i32* %attr, align 4
  %3 = add i32 %attr3, %dx2
  store i32 %3, i32* %attr, align 4
  %self4 = load %Point*, %Point** %self, align 8
  %attr5 = getelementptr inbounds %Point, %Point* %self4, i32 0, i32 1
  %dy6 = load i32, i32* %dy, align 4
  %attr7 = load i32, i32* %attr5, align 4
  %4 = add i32 %attr7, %dy6
  store i32 %4, i32* %attr5, align 4
  ret void
}

define void @Rect.shift(%Rect* %0, i32 %1) {
entry:
  %self = alloca %Rect*, align 8
  store %Rect* %0, %Rect** %self, align 8
  %d = alloca i32, align 4
  store i32 %1, i32* %d, align 4
  %self1 = load %Rect*, %Rect** %self, align 8
  %attr = getelementptr inbounds %Rect, %Rect* %self1, i32 0, i32 0
  %d2 = load i32, i32* %d, align 4
  %d3 = load i32, i32* %d, align 4
  call void @Point.move(%Point* %attr, i32 %d2, i32 %d3)
  %self4 = load %Rect*, %Rect** %self, align 8
  %attr5 = getelementptr inbounds %Rect, %Rect* %self4, i32 0, i32 1
  %d6 = load i32, i32* %d, align 4
  %d7 = load i32, i32* %d, align 4
  call void @Point.move(%Point* %attr5, i32 %d6, i32 %d7)
  ret void
}

define i32 @Rect.area(%Rect* %0) {
entry:
  %self = alloca %Rect*, align 8
  store %Rect* %0, %Rect** %self, align 8
  %self1 = load %Rect*, %Rect** %self, align 8
  %attr = getelementptr inbounds %Rect, %Rect* %self1, i32 0, i32 1
  %attr2 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %self4 = load %Rect*, %Rect** %self, align 8
  %attr5 = getelementptr inbounds %Rect, %Rect* %self4, i32 0, i32 0
  %attr6 = getelementptr inbounds %Point, %Point* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %1 = sub i32 %attr3, %attr7
  %self8 = load %Rect*, %Rect** %self, align 8
  %attr9 = getelementptr inbounds %Rect, %Rect* %self8, i32 0, i32 1
  %attr10 = getelementptr inbounds %Point, %Point* %attr9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %self12 = load %Rect*, %Rect** %self, align 8
  %attr13 = getelementptr inbounds %Rect, %Rect* %self12, i32 0, i32 0
  %attr14 = getelementptr inbounds %Point, %Point* %attr13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %2 = sub i32 %attr11, %attr15
  %3 = mul i32 %1, %2
  ret i32 %3
}

define i32 @main() {
entry:
  %r = alloca %Rect, align 8
  store %Rect zeroinitializer, %Rect* %r, align 4
  %attr = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  call void @Point.move(%Point* %attr, i32 4, i32 5)
  call void @Rect.shift(%Rect* %r, i32 10)
  %0 = call i32 @Rect.area(%Rect* %r)
  %attr1 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr2 = getelementptr inbounds %Point, %Point* %attr1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %1 = add i32 %0, %attr3
  ret i32 %1
}
```

## 030 — crazy: bubble sort: a struct with an array, methods calling methods

```llvm
%List = type { i32*, i32 }

declare i32 @printf(i8*, ...)

define void @List.swap(%List* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %List*, align 8
  store %List* %0, %List** %self, align 8
  %i = alloca i32, align 4
  store i32 %1, i32* %i, align 4
  %j = alloca i32, align 4
  store i32 %2, i32* %j, align 4
  %t = alloca i32, align 4
  %self1 = load %List*, %List** %self, align 8
  %attr = getelementptr inbounds %List, %List* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %i3 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %i3
  %access4 = load i32, i32* %access, align 4
  store i32 %access4, i32* %t, align 4
  %self5 = load %List*, %List** %self, align 8
  %attr6 = getelementptr inbounds %List, %List* %self5, i32 0, i32 0
  %attr7 = load i32*, i32** %attr6, align 8
  %i8 = load i32, i32* %i, align 4
  %access9 = getelementptr inbounds i32, i32* %attr7, i32 %i8
  %self10 = load %List*, %List** %self, align 8
  %attr11 = getelementptr inbounds %List, %List* %self10, i32 0, i32 0
  %attr12 = load i32*, i32** %attr11, align 8
  %j13 = load i32, i32* %j, align 4
  %access14 = getelementptr inbounds i32, i32* %attr12, i32 %j13
  %access15 = load i32, i32* %access14, align 4
  store i32 %access15, i32* %access9, align 4
  %self16 = load %List*, %List** %self, align 8
  %attr17 = getelementptr inbounds %List, %List* %self16, i32 0, i32 0
  %attr18 = load i32*, i32** %attr17, align 8
  %j19 = load i32, i32* %j, align 4
  %access20 = getelementptr inbounds i32, i32* %attr18, i32 %j19
  %t21 = load i32, i32* %t, align 4
  store i32 %t21, i32* %access20, align 4
  ret void
}

define void @List.sort(%List* %0) {
entry:
  %self = alloca %List*, align 8
  store %List* %0, %List** %self, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end5, %entry
  %i1 = load i32, i32* %i, align 4
  %self2 = load %List*, %List** %self, align 8
  %attr = getelementptr inbounds %List, %List* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i1, %attr3
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  store i32 0, i32* %j, align 4
  br label %loop4

loop4:                                            ; preds = %end12, %then
  %j6 = load i32, i32* %j, align 4
  %self7 = load %List*, %List** %self, align 8
  %attr8 = getelementptr inbounds %List, %List* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %2 = sub i32 %attr9, 1
  %i10 = load i32, i32* %i, align 4
  %3 = sub i32 %2, %i10
  %4 = icmp slt i32 %j6, %3
  br i1 %4, label %then11, label %end5

then11:                                           ; preds = %loop4
  %self13 = load %List*, %List** %self, align 8
  %attr14 = getelementptr inbounds %List, %List* %self13, i32 0, i32 0
  %attr15 = load i32*, i32** %attr14, align 8
  %j16 = load i32, i32* %j, align 4
  %access = getelementptr inbounds i32, i32* %attr15, i32 %j16
  %access17 = load i32, i32* %access, align 4
  %self18 = load %List*, %List** %self, align 8
  %attr19 = getelementptr inbounds %List, %List* %self18, i32 0, i32 0
  %attr20 = load i32*, i32** %attr19, align 8
  %j21 = load i32, i32* %j, align 4
  %5 = add i32 %j21, 1
  %access22 = getelementptr inbounds i32, i32* %attr20, i32 %5
  %access23 = load i32, i32* %access22, align 4
  %6 = icmp sgt i32 %access17, %access23
  br i1 %6, label %then24, label %end12

then24:                                           ; preds = %then11
  %self25 = load %List*, %List** %self, align 8
  %j26 = load i32, i32* %j, align 4
  %j27 = load i32, i32* %j, align 4
  %7 = add i32 %j27, 1
  call void @List.swap(%List* %self25, i32 %j26, i32 %7)
  br label %end12

end12:                                            ; preds = %then24, %then11
  %j28 = load i32, i32* %j, align 4
  %8 = add i32 %j28, 1
  store i32 %8, i32* %j, align 4
  br label %loop4

end5:                                             ; preds = %loop4
  %i29 = load i32, i32* %i, align 4
  %9 = add i32 %i29, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define void @List.show(%List* %0) {
entry:
  %self = alloca %List*, align 8
  store %List* %0, %List** %self, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end4, %entry
  %i1 = load i32, i32* %i, align 4
  %self2 = load %List*, %List** %self, align 8
  %attr = getelementptr inbounds %List, %List* %self2, i32 0, i32 1
  %attr3 = load i32, i32* %attr, align 4
  %1 = icmp slt i32 %i1, %attr3
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %i5 = load i32, i32* %i, align 4
  %2 = icmp sgt i32 %i5, 0
  br i1 %2, label %then6, label %end4

then6:                                            ; preds = %then
  %3 = alloca [2 x i8], align 1
  %4 = getelementptr inbounds [2 x i8], [2 x i8]* %3, i32 0, i32 0
  store i8 32, i8* %4, align 1
  %5 = getelementptr inbounds [2 x i8], [2 x i8]* %3, i32 0, i32 1
  store i8 0, i8* %5, align 1
  %6 = getelementptr inbounds [2 x i8], [2 x i8]* %3, i32 0, i32 0
  %7 = call i32 (i8*, ...) @printf(i8* %6)
  br label %end4

end4:                                             ; preds = %then6, %then
  %8 = alloca [3 x i8], align 1
  %9 = getelementptr inbounds [3 x i8], [3 x i8]* %8, i32 0, i32 0
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [3 x i8], [3 x i8]* %8, i32 0, i32 1
  store i8 100, i8* %10, align 1
  %11 = getelementptr inbounds [3 x i8], [3 x i8]* %8, i32 0, i32 2
  store i8 0, i8* %11, align 1
  %12 = getelementptr inbounds [3 x i8], [3 x i8]* %8, i32 0, i32 0
  %self7 = load %List*, %List** %self, align 8
  %attr8 = getelementptr inbounds %List, %List* %self7, i32 0, i32 0
  %attr9 = load i32*, i32** %attr8, align 8
  %i10 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %attr9, i32 %i10
  %access11 = load i32, i32* %access, align 4
  %13 = call i32 (i8*, ...) @printf(i8* %12, i32 %access11)
  %i12 = load i32, i32* %i, align 4
  %14 = add i32 %i12, 1
  store i32 %14, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %15 = alloca [2 x i8], align 1
  %16 = getelementptr inbounds [2 x i8], [2 x i8]* %15, i32 0, i32 0
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [2 x i8], [2 x i8]* %15, i32 0, i32 1
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [2 x i8], [2 x i8]* %15, i32 0, i32 0
  %19 = call i32 (i8*, ...) @printf(i8* %18)
  ret void
}

define i32 @main() {
entry:
  %l = alloca %List, align 8
  store %List zeroinitializer, %List* %l, align 8
  %attr = getelementptr inbounds %List, %List* %l, i32 0, i32 0
  %0 = alloca [5 x i32], align 4
  %1 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32 5, i32* %1, align 4
  %2 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 1
  store i32 3, i32* %2, align 4
  %3 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 2
  store i32 9, i32* %3, align 4
  %4 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 3
  store i32 1, i32* %4, align 4
  %5 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 4
  store i32 4, i32* %5, align 4
  %6 = getelementptr inbounds [5 x i32], [5 x i32]* %0, i32 0, i32 0
  store i32* %6, i32** %attr, align 8
  %attr1 = getelementptr inbounds %List, %List* %l, i32 0, i32 1
  store i32 5, i32* %attr1, align 4
  call void @List.sort(%List* %l)
  call void @List.show(%List* %l)
  %attr2 = getelementptr inbounds %List, %List* %l, i32 0, i32 0
  %attr3 = load i32*, i32** %attr2, align 8
  %access = getelementptr inbounds i32, i32* %attr3, i32 0
  %access4 = load i32, i32* %access, align 4
  %7 = mul i32 %access4, 10
  %attr5 = getelementptr inbounds %List, %List* %l, i32 0, i32 0
  %attr6 = load i32*, i32** %attr5, align 8
  %access7 = getelementptr inbounds i32, i32* %attr6, i32 4
  %access8 = load i32, i32* %access7, align 4
  %8 = add i32 %7, %access8
  ret i32 %8
}
```

## 031 — crazy: bank account: methods, a ref parameter, an array of bills

```llvm
%Account = type { i32, i32 }

declare i32 @printf(i8*, ...)

define void @Account.deposit(%Account* %0, i32 %1) {
entry:
  %self = alloca %Account*, align 8
  store %Account* %0, %Account** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %Account*, %Account** %self, align 8
  %attr = getelementptr inbounds %Account, %Account* %self1, i32 0, i32 0
  %n2 = load i32, i32* %n, align 4
  %attr3 = load i32, i32* %attr, align 4
  %2 = add i32 %attr3, %n2
  store i32 %2, i32* %attr, align 4
  %self4 = load %Account*, %Account** %self, align 8
  %attr5 = getelementptr inbounds %Account, %Account* %self4, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %3 = add i32 %attr6, 1
  store i32 %3, i32* %attr5, align 4
  ret void
}

define i1 @Account.withdraw(%Account* %0, i32 %1) {
entry:
  %self = alloca %Account*, align 8
  store %Account* %0, %Account** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %n1 = load i32, i32* %n, align 4
  %self2 = load %Account*, %Account** %self, align 8
  %attr = getelementptr inbounds %Account, %Account* %self2, i32 0, i32 0
  %attr3 = load i32, i32* %attr, align 4
  %2 = icmp sgt i32 %n1, %attr3
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %self4 = load %Account*, %Account** %self, align 8
  %attr5 = getelementptr inbounds %Account, %Account* %self4, i32 0, i32 0
  %n6 = load i32, i32* %n, align 4
  %attr7 = load i32, i32* %attr5, align 4
  %3 = sub i32 %attr7, %n6
  store i32 %3, i32* %attr5, align 4
  %self8 = load %Account*, %Account** %self, align 8
  %attr9 = getelementptr inbounds %Account, %Account* %self8, i32 0, i32 1
  %attr10 = load i32, i32* %attr9, align 4
  %4 = add i32 %attr10, 1
  store i32 %4, i32* %attr9, align 4
  ret i1 true
}

define i32 @pay_all(%Account* %0, i32* %1, i32 %2) {
entry:
  %acc = alloca %Account*, align 8
  store %Account* %0, %Account** %acc, align 8
  %bills = alloca i32*, align 8
  store i32* %1, i32** %bills, align 8
  %count = alloca i32, align 4
  store i32 %2, i32* %count, align 4
  %failed = alloca i32, align 4
  store i32 0, i32* %failed, align 4
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i1 = load i32, i32* %i, align 4
  %count2 = load i32, i32* %count, align 4
  %3 = icmp slt i32 %i1, %count2
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %acc4 = load %Account*, %Account** %acc, align 8
  %bills5 = load i32*, i32** %bills, align 8
  %i6 = load i32, i32* %i, align 4
  %access = getelementptr inbounds i32, i32* %bills5, i32 %i6
  %access7 = load i32, i32* %access, align 4
  %4 = call i1 @Account.withdraw(%Account* %acc4, i32 %access7)
  %5 = icmp eq i1 %4, false
  br i1 %5, label %then8, label %end3

then8:                                            ; preds = %then
  %failed9 = load i32, i32* %failed, align 4
  %6 = add i32 %failed9, 1
  store i32 %6, i32* %failed, align 4
  br label %end3

end3:                                             ; preds = %then8, %then
  %i10 = load i32, i32* %i, align 4
  %7 = add i32 %i10, 1
  store i32 %7, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %failed11 = load i32, i32* %failed, align 4
  ret i32 %failed11
}

define i32 @main() {
entry:
  %a = alloca %Account, align 8
  store %Account zeroinitializer, %Account* %a, align 4
  call void @Account.deposit(%Account* %a, i32 100)
  %bills = alloca i32*, align 8
  %0 = alloca [4 x i32], align 4
  %1 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32 30, i32* %1, align 4
  %2 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 1
  store i32 50, i32* %2, align 4
  %3 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 2
  store i32 40, i32* %3, align 4
  %4 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 3
  store i32 10, i32* %4, align 4
  %5 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32* %5, i32** %bills, align 8
  %failed = alloca i32, align 4
  %bills1 = load i32*, i32** %bills, align 8
  %6 = call i32 @pay_all(%Account* %a, i32* %bills1, i32 4)
  store i32 %6, i32* %failed, align 4
  %7 = alloca [31 x i8], align 1
  %8 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 0
  store i8 98, i8* %8, align 1
  %9 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 1
  store i8 97, i8* %9, align 1
  %10 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 2
  store i8 108, i8* %10, align 1
  %11 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 3
  store i8 97, i8* %11, align 1
  %12 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 4
  store i8 110, i8* %12, align 1
  %13 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 5
  store i8 99, i8* %13, align 1
  %14 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 6
  store i8 101, i8* %14, align 1
  %15 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 7
  store i8 32, i8* %15, align 1
  %16 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 8
  store i8 37, i8* %16, align 1
  %17 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 9
  store i8 100, i8* %17, align 1
  %18 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 10
  store i8 44, i8* %18, align 1
  %19 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 11
  store i8 32, i8* %19, align 1
  %20 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 12
  store i8 111, i8* %20, align 1
  %21 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 13
  store i8 112, i8* %21, align 1
  %22 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 14
  store i8 115, i8* %22, align 1
  %23 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 15
  store i8 32, i8* %23, align 1
  %24 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 16
  store i8 37, i8* %24, align 1
  %25 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 17
  store i8 100, i8* %25, align 1
  %26 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 18
  store i8 44, i8* %26, align 1
  %27 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 19
  store i8 32, i8* %27, align 1
  %28 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 20
  store i8 102, i8* %28, align 1
  %29 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 21
  store i8 97, i8* %29, align 1
  %30 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 22
  store i8 105, i8* %30, align 1
  %31 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 23
  store i8 108, i8* %31, align 1
  %32 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 24
  store i8 101, i8* %32, align 1
  %33 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 25
  store i8 100, i8* %33, align 1
  %34 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 26
  store i8 32, i8* %34, align 1
  %35 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 27
  store i8 37, i8* %35, align 1
  %36 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 28
  store i8 100, i8* %36, align 1
  %37 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 29
  store i8 10, i8* %37, align 1
  %38 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 30
  store i8 0, i8* %38, align 1
  %39 = getelementptr inbounds [31 x i8], [31 x i8]* %7, i32 0, i32 0
  %attr = getelementptr inbounds %Account, %Account* %a, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %attr3 = getelementptr inbounds %Account, %Account* %a, i32 0, i32 1
  %attr4 = load i32, i32* %attr3, align 4
  %failed5 = load i32, i32* %failed, align 4
  %40 = call i32 (i8*, ...) @printf(i8* %39, i32 %attr2, i32 %attr4, i32 %failed5)
  %attr6 = getelementptr inbounds %Account, %Account* %a, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  ret i32 %attr7
}
```

## 032 — crazy: an array of structs is a copy

```llvm
%Point = type { i32, i32 }

define i32 @main() {
entry:
  %p = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %p, align 4
  %q = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %q, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %q, i32 0, i32 0
  store i32 2, i32* %attr1, align 4
  %ps = alloca %Point*, align 8
  %p2 = load %Point, %Point* %p, align 4
  %q3 = load %Point, %Point* %q, align 4
  %0 = alloca [2 x %Point], align 8
  %1 = getelementptr inbounds [2 x %Point], [2 x %Point]* %0, i32 0, i32 0
  store %Point %p2, %Point* %1, align 4
  %2 = getelementptr inbounds [2 x %Point], [2 x %Point]* %0, i32 0, i32 1
  store %Point %q3, %Point* %2, align 4
  %3 = getelementptr inbounds [2 x %Point], [2 x %Point]* %0, i32 0, i32 0
  store %Point* %3, %Point** %ps, align 8
  %ps4 = load %Point*, %Point** %ps, align 8
  %access = getelementptr inbounds %Point, %Point* %ps4, i32 1
  %attr5 = getelementptr inbounds %Point, %Point* %access, i32 0, i32 0
  store i32 7, i32* %attr5, align 4
  %ps6 = load %Point*, %Point** %ps, align 8
  %access7 = getelementptr inbounds %Point, %Point* %ps6, i32 0
  %attr8 = getelementptr inbounds %Point, %Point* %access7, i32 0, i32 0
  %attr9 = load i32, i32* %attr8, align 4
  %ps10 = load %Point*, %Point** %ps, align 8
  %access11 = getelementptr inbounds %Point, %Point* %ps10, i32 1
  %attr12 = getelementptr inbounds %Point, %Point* %access11, i32 0, i32 0
  %attr13 = load i32, i32* %attr12, align 4
  %4 = add i32 %attr9, %attr13
  %attr14 = getelementptr inbounds %Point, %Point* %q, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %5 = add i32 %4, %attr15
  ret i32 %5
}
```

## 033 — crazy: vectors: struct parameters, struct returns, chained calls

```llvm
%Vec = type { i32, i32 }

define %Vec @Vec.add(%Vec* %0, %Vec %1) {
entry:
  %self = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %self, align 8
  %o = alloca %Vec, align 8
  store %Vec %1, %Vec* %o, align 4
  %r = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %r, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 0
  %self1 = load %Vec*, %Vec** %self, align 8
  %attr2 = getelementptr inbounds %Vec, %Vec* %self1, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Vec, %Vec* %o, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %2 = add i32 %attr3, %attr5
  store i32 %2, i32* %attr, align 4
  %attr6 = getelementptr inbounds %Vec, %Vec* %r, i32 0, i32 1
  %self7 = load %Vec*, %Vec** %self, align 8
  %attr8 = getelementptr inbounds %Vec, %Vec* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %attr10 = getelementptr inbounds %Vec, %Vec* %o, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %3 = add i32 %attr9, %attr11
  store i32 %3, i32* %attr6, align 4
  %r12 = load %Vec, %Vec* %r, align 4
  ret %Vec %r12
}

define i32 @Vec.dot(%Vec* %0, %Vec %1) {
entry:
  %self = alloca %Vec*, align 8
  store %Vec* %0, %Vec** %self, align 8
  %o = alloca %Vec, align 8
  store %Vec %1, %Vec* %o, align 4
  %self1 = load %Vec*, %Vec** %self, align 8
  %attr = getelementptr inbounds %Vec, %Vec* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %attr3 = getelementptr inbounds %Vec, %Vec* %o, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = mul i32 %attr2, %attr4
  %self5 = load %Vec*, %Vec** %self, align 8
  %attr6 = getelementptr inbounds %Vec, %Vec* %self5, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Vec, %Vec* %o, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %3 = mul i32 %attr7, %attr9
  %4 = add i32 %2, %3
  ret i32 %4
}

define %Vec @make(i32 %0, i32 %1) {
entry:
  %x = alloca i32, align 4
  store i32 %0, i32* %x, align 4
  %y = alloca i32, align 4
  store i32 %1, i32* %y, align 4
  %v = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %v, align 4
  %attr = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 0
  %x1 = load i32, i32* %x, align 4
  store i32 %x1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Vec, %Vec* %v, i32 0, i32 1
  %y3 = load i32, i32* %y, align 4
  store i32 %y3, i32* %attr2, align 4
  %v4 = load %Vec, %Vec* %v, align 4
  ret %Vec %v4
}

define i32 @main() {
entry:
  %a = alloca %Vec, align 8
  %0 = call %Vec @make(i32 1, i32 2)
  store %Vec %0, %Vec* %a, align 4
  %b = alloca %Vec, align 8
  %1 = call %Vec @make(i32 3, i32 4)
  store %Vec %1, %Vec* %b, align 4
  %c = alloca %Vec, align 8
  %b1 = load %Vec, %Vec* %b, align 4
  %2 = call %Vec @Vec.add(%Vec* %a, %Vec %b1)
  %add.value = alloca %Vec, align 8
  store %Vec zeroinitializer, %Vec* %add.value, align 4
  store %Vec %2, %Vec* %add.value, align 4
  %b2 = load %Vec, %Vec* %b, align 4
  %3 = call %Vec @Vec.add(%Vec* %add.value, %Vec %b2)
  store %Vec %3, %Vec* %c, align 4
  %a3 = load %Vec, %Vec* %a, align 4
  %4 = call i32 @Vec.dot(%Vec* %c, %Vec %a3)
  ret i32 %4
}
```

## 034 — crazy: a recursive method that counts its calls

```llvm
%Math = type { i32 }

define i32 @Math.fact(%Math* %0, i32 %1) {
entry:
  %self = alloca %Math*, align 8
  store %Math* %0, %Math** %self, align 8
  %n = alloca i32, align 4
  store i32 %1, i32* %n, align 4
  %self1 = load %Math*, %Math** %self, align 8
  %attr = getelementptr inbounds %Math, %Math* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %2 = add i32 %attr2, 1
  store i32 %2, i32* %attr, align 4
  %n3 = load i32, i32* %n, align 4
  %3 = icmp sle i32 %n3, 1
  br i1 %3, label %then, label %end

then:                                             ; preds = %entry
  ret i32 1

end:                                              ; preds = %entry
  %n4 = load i32, i32* %n, align 4
  %self5 = load %Math*, %Math** %self, align 8
  %n6 = load i32, i32* %n, align 4
  %4 = sub i32 %n6, 1
  %5 = call i32 @Math.fact(%Math* %self5, i32 %4)
  %6 = mul i32 %n4, %5
  ret i32 %6
}

define i32 @main() {
entry:
  %m = alloca %Math, align 8
  store %Math zeroinitializer, %Math* %m, align 4
  %r = alloca i32, align 4
  %0 = call i32 @Math.fact(%Math* %m, i32 5)
  store i32 %0, i32* %r, align 4
  %r1 = load i32, i32* %r, align 4
  %attr = getelementptr inbounds %Math, %Math* %m, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %1 = add i32 %r1, %attr2
  ret i32 %1
}
```

## 035 — crazy: a method takes a ref to its own struct type

```llvm
%Counter = type { i32 }

define void @Counter.absorb(%Counter* %0, %Counter* %1) {
entry:
  %self = alloca %Counter*, align 8
  store %Counter* %0, %Counter** %self, align 8
  %other = alloca %Counter*, align 8
  store %Counter* %1, %Counter** %other, align 8
  %self1 = load %Counter*, %Counter** %self, align 8
  %attr = getelementptr inbounds %Counter, %Counter* %self1, i32 0, i32 0
  %other2 = load %Counter*, %Counter** %other, align 8
  %attr3 = getelementptr inbounds %Counter, %Counter* %other2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %attr5 = load i32, i32* %attr, align 4
  %2 = add i32 %attr5, %attr4
  store i32 %2, i32* %attr, align 4
  %other6 = load %Counter*, %Counter** %other, align 8
  %attr7 = getelementptr inbounds %Counter, %Counter* %other6, i32 0, i32 0
  store i32 0, i32* %attr7, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %a, align 4
  %b = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %b, align 4
  %attr = getelementptr inbounds %Counter, %Counter* %a, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Counter, %Counter* %b, i32 0, i32 0
  store i32 6, i32* %attr1, align 4
  call void @Counter.absorb(%Counter* %a, %Counter* %b)
  call void @Counter.absorb(%Counter* %a, %Counter* %b)
  %attr2 = getelementptr inbounds %Counter, %Counter* %a, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %0 = mul i32 %attr3, 10
  %attr4 = getelementptr inbounds %Counter, %Counter* %b, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %1 = add i32 %0, %attr5
  ret i32 %1
}
```

## 036 — crazy: stack: push squares, pop until empty

```llvm
%Stack = type { i32*, i32 }

define void @Stack.push(%Stack* %0, i32 %1) {
entry:
  %self = alloca %Stack*, align 8
  store %Stack* %0, %Stack** %self, align 8
  %v = alloca i32, align 4
  store i32 %1, i32* %v, align 4
  %self1 = load %Stack*, %Stack** %self, align 8
  %attr = getelementptr inbounds %Stack, %Stack* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %self3 = load %Stack*, %Stack** %self, align 8
  %attr4 = getelementptr inbounds %Stack, %Stack* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %attr5
  %v6 = load i32, i32* %v, align 4
  store i32 %v6, i32* %access, align 4
  %self7 = load %Stack*, %Stack** %self, align 8
  %attr8 = getelementptr inbounds %Stack, %Stack* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %2 = add i32 %attr9, 1
  store i32 %2, i32* %attr8, align 4
  ret void
}

define i32 @Stack.pop(%Stack* %0) {
entry:
  %self = alloca %Stack*, align 8
  store %Stack* %0, %Stack** %self, align 8
  %self1 = load %Stack*, %Stack** %self, align 8
  %attr = getelementptr inbounds %Stack, %Stack* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = sub i32 %attr2, 1
  store i32 %1, i32* %attr, align 4
  %self3 = load %Stack*, %Stack** %self, align 8
  %attr4 = getelementptr inbounds %Stack, %Stack* %self3, i32 0, i32 0
  %attr5 = load i32*, i32** %attr4, align 8
  %self6 = load %Stack*, %Stack** %self, align 8
  %attr7 = getelementptr inbounds %Stack, %Stack* %self6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %access = getelementptr inbounds i32, i32* %attr5, i32 %attr8
  %access9 = load i32, i32* %access, align 4
  ret i32 %access9
}

define i1 @Stack.empty(%Stack* %0) {
entry:
  %self = alloca %Stack*, align 8
  store %Stack* %0, %Stack** %self, align 8
  %self1 = load %Stack*, %Stack** %self, align 8
  %attr = getelementptr inbounds %Stack, %Stack* %self1, i32 0, i32 1
  %attr2 = load i32, i32* %attr, align 4
  %1 = icmp eq i32 %attr2, 0
  ret i1 %1
}

define i32 @main() {
entry:
  %s = alloca %Stack, align 8
  store %Stack zeroinitializer, %Stack* %s, align 8
  %attr = getelementptr inbounds %Stack, %Stack* %s, i32 0, i32 0
  %0 = alloca [8 x i32], align 4
  %1 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 0
  store i32 0, i32* %1, align 4
  %2 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 1
  store i32 0, i32* %2, align 4
  %3 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 2
  store i32 0, i32* %3, align 4
  %4 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 3
  store i32 0, i32* %4, align 4
  %5 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 4
  store i32 0, i32* %5, align 4
  %6 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 5
  store i32 0, i32* %6, align 4
  %7 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 6
  store i32 0, i32* %7, align 4
  %8 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 7
  store i32 0, i32* %8, align 4
  %9 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 0
  store i32* %9, i32** %attr, align 8
  %i = alloca i32, align 4
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i1 = load i32, i32* %i, align 4
  %10 = icmp sle i32 %i1, 5
  br i1 %10, label %then, label %end

then:                                             ; preds = %loop
  %i2 = load i32, i32* %i, align 4
  %i3 = load i32, i32* %i, align 4
  %11 = mul i32 %i2, %i3
  call void @Stack.push(%Stack* %s, i32 %11)
  %i4 = load i32, i32* %i, align 4
  %12 = add i32 %i4, 1
  store i32 %12, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %total = alloca i32, align 4
  store i32 0, i32* %total, align 4
  br label %loop5

loop5:                                            ; preds = %then7, %end
  %13 = call i1 @Stack.empty(%Stack* %s)
  %14 = xor i1 %13, true
  br i1 %14, label %then7, label %end6

then7:                                            ; preds = %loop5
  %total8 = load i32, i32* %total, align 4
  %15 = mul i32 %total8, 2
  %16 = call i32 @Stack.pop(%Stack* %s)
  %17 = srem i32 %16, 10
  %18 = add i32 %15, %17
  store i32 %18, i32* %total, align 4
  br label %loop5

end6:                                             ; preds = %loop5
  %total9 = load i32, i32* %total, align 4
  ret i32 %total9
}
```

## 037 — crazy: ring-buffer queue: full, wrap around, drain

```llvm
%Queue = type { i32*, i32, i32, i32, i32 }

define i1 @Queue.put(%Queue* %0, i32 %1) {
entry:
  %self = alloca %Queue*, align 8
  store %Queue* %0, %Queue** %self, align 8
  %v = alloca i32, align 4
  store i32 %1, i32* %v, align 4
  %self1 = load %Queue*, %Queue** %self, align 8
  %attr = getelementptr inbounds %Queue, %Queue* %self1, i32 0, i32 3
  %attr2 = load i32, i32* %attr, align 4
  %self3 = load %Queue*, %Queue** %self, align 8
  %attr4 = getelementptr inbounds %Queue, %Queue* %self3, i32 0, i32 4
  %attr5 = load i32, i32* %attr4, align 4
  %2 = icmp eq i32 %attr2, %attr5
  br i1 %2, label %then, label %end

then:                                             ; preds = %entry
  ret i1 false

end:                                              ; preds = %entry
  %self6 = load %Queue*, %Queue** %self, align 8
  %attr7 = getelementptr inbounds %Queue, %Queue* %self6, i32 0, i32 0
  %attr8 = load i32*, i32** %attr7, align 8
  %self9 = load %Queue*, %Queue** %self, align 8
  %attr10 = getelementptr inbounds %Queue, %Queue* %self9, i32 0, i32 2
  %attr11 = load i32, i32* %attr10, align 4
  %access = getelementptr inbounds i32, i32* %attr8, i32 %attr11
  %v12 = load i32, i32* %v, align 4
  store i32 %v12, i32* %access, align 4
  %self13 = load %Queue*, %Queue** %self, align 8
  %attr14 = getelementptr inbounds %Queue, %Queue* %self13, i32 0, i32 2
  %self15 = load %Queue*, %Queue** %self, align 8
  %attr16 = getelementptr inbounds %Queue, %Queue* %self15, i32 0, i32 2
  %attr17 = load i32, i32* %attr16, align 4
  %3 = add i32 %attr17, 1
  %self18 = load %Queue*, %Queue** %self, align 8
  %attr19 = getelementptr inbounds %Queue, %Queue* %self18, i32 0, i32 4
  %attr20 = load i32, i32* %attr19, align 4
  %4 = srem i32 %3, %attr20
  store i32 %4, i32* %attr14, align 4
  %self21 = load %Queue*, %Queue** %self, align 8
  %attr22 = getelementptr inbounds %Queue, %Queue* %self21, i32 0, i32 3
  %attr23 = load i32, i32* %attr22, align 4
  %5 = add i32 %attr23, 1
  store i32 %5, i32* %attr22, align 4
  ret i1 true
}

define i32 @Queue.take(%Queue* %0) {
entry:
  %self = alloca %Queue*, align 8
  store %Queue* %0, %Queue** %self, align 8
  %v = alloca i32, align 4
  %self1 = load %Queue*, %Queue** %self, align 8
  %attr = getelementptr inbounds %Queue, %Queue* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %self3 = load %Queue*, %Queue** %self, align 8
  %attr4 = getelementptr inbounds %Queue, %Queue* %self3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %attr5
  %access6 = load i32, i32* %access, align 4
  store i32 %access6, i32* %v, align 4
  %self7 = load %Queue*, %Queue** %self, align 8
  %attr8 = getelementptr inbounds %Queue, %Queue* %self7, i32 0, i32 1
  %self9 = load %Queue*, %Queue** %self, align 8
  %attr10 = getelementptr inbounds %Queue, %Queue* %self9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %1 = add i32 %attr11, 1
  %self12 = load %Queue*, %Queue** %self, align 8
  %attr13 = getelementptr inbounds %Queue, %Queue* %self12, i32 0, i32 4
  %attr14 = load i32, i32* %attr13, align 4
  %2 = srem i32 %1, %attr14
  store i32 %2, i32* %attr8, align 4
  %self15 = load %Queue*, %Queue** %self, align 8
  %attr16 = getelementptr inbounds %Queue, %Queue* %self15, i32 0, i32 3
  %attr17 = load i32, i32* %attr16, align 4
  %3 = sub i32 %attr17, 1
  store i32 %3, i32* %attr16, align 4
  %v18 = load i32, i32* %v, align 4
  ret i32 %v18
}

define i32 @main() {
entry:
  %q = alloca %Queue, align 8
  store %Queue zeroinitializer, %Queue* %q, align 8
  %attr = getelementptr inbounds %Queue, %Queue* %q, i32 0, i32 0
  %0 = alloca [3 x i32], align 4
  %1 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32 0, i32* %1, align 4
  %2 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 1
  store i32 0, i32* %2, align 4
  %3 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 2
  store i32 0, i32* %3, align 4
  %4 = getelementptr inbounds [3 x i32], [3 x i32]* %0, i32 0, i32 0
  store i32* %4, i32** %attr, align 8
  %attr1 = getelementptr inbounds %Queue, %Queue* %q, i32 0, i32 4
  store i32 3, i32* %attr1, align 4
  %dropped = alloca i32, align 4
  store i32 0, i32* %dropped, align 4
  %i = alloca i32, align 4
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %i2 = load i32, i32* %i, align 4
  %5 = icmp sle i32 %i2, 5
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %i4 = load i32, i32* %i, align 4
  %6 = call i1 @Queue.put(%Queue* %q, i32 %i4)
  %7 = xor i1 %6, true
  br i1 %7, label %then5, label %end3

then5:                                            ; preds = %then
  %dropped6 = load i32, i32* %dropped, align 4
  %8 = add i32 %dropped6, 1
  store i32 %8, i32* %dropped, align 4
  br label %end3

end3:                                             ; preds = %then5, %then
  %i7 = load i32, i32* %i, align 4
  %9 = add i32 %i7, 1
  store i32 %9, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %first = alloca i32, align 4
  %10 = call i32 @Queue.take(%Queue* %q)
  store i32 %10, i32* %first, align 4
  %11 = call i1 @Queue.put(%Queue* %q, i32 9)
  %sum = alloca i32, align 4
  store i32 0, i32* %sum, align 4
  br label %loop8

loop8:                                            ; preds = %then12, %end
  %attr10 = getelementptr inbounds %Queue, %Queue* %q, i32 0, i32 3
  %attr11 = load i32, i32* %attr10, align 4
  %12 = icmp sgt i32 %attr11, 0
  br i1 %12, label %then12, label %end9

then12:                                           ; preds = %loop8
  %13 = call i32 @Queue.take(%Queue* %q)
  %sum13 = load i32, i32* %sum, align 4
  %14 = add i32 %sum13, %13
  store i32 %14, i32* %sum, align 4
  br label %loop8

end9:                                             ; preds = %loop8
  %first14 = load i32, i32* %first, align 4
  %15 = mul i32 %first14, 100
  %sum15 = load i32, i32* %sum, align 4
  %16 = mul i32 %sum15, 10
  %17 = add i32 %15, %16
  %dropped16 = load i32, i32* %dropped, align 4
  %18 = add i32 %17, %dropped16
  ret i32 %18
}
```

## 038 — crazy: assigning a struct copies it

```llvm
%Point = type { i32, i32 }

define i32 @main() {
entry:
  %a = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %a, align 4
  %attr = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Point, align 8
  %a2 = load %Point, %Point* %a, align 4
  store %Point %a2, %Point* %b, align 4
  %attr3 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 0
  store i32 10, i32* %attr3, align 4
  %c = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %c, align 4
  %b4 = load %Point, %Point* %b, align 4
  store %Point %b4, %Point* %c, align 4
  %attr5 = getelementptr inbounds %Point, %Point* %c, i32 0, i32 1
  store i32 20, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %0 = mul i32 %attr9, 10
  %1 = add i32 %attr7, %0
  %attr10 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %2 = add i32 %1, %attr11
  %attr12 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %2, %attr13
  %attr14 = getelementptr inbounds %Point, %Point* %c, i32 0, i32 0
  %attr15 = load i32, i32* %attr14, align 4
  %4 = add i32 %3, %attr15
  %attr16 = getelementptr inbounds %Point, %Point* %c, i32 0, i32 1
  %attr17 = load i32, i32* %attr16, align 4
  %5 = add i32 %4, %attr17
  ret i32 %5
}
```

## 039 — crazy: a struct parameter is a copy

```llvm
%Point = type { i32 }

define i32 @bump(%Point %0) {
entry:
  %p = alloca %Point, align 8
  store %Point %0, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %1 = add i32 %attr1, 5
  store i32 %1, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  ret i32 %attr3
}

define i32 @main() {
entry:
  %a = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %a, align 4
  %attr = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %r = alloca i32, align 4
  %a1 = load %Point, %Point* %a, align 4
  %0 = call i32 @bump(%Point %a1)
  store i32 %0, i32* %r, align 4
  %r2 = load i32, i32* %r, align 4
  %1 = mul i32 %r2, 10
  %attr3 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %2 = add i32 %1, %attr4
  ret i32 %2
}
```

## 040 — crazy: a method on an array element

```llvm
%Counter = type { i32 }

define void @Counter.add(%Counter* %0, i32 %1) {
entry:
  %self = alloca %Counter*, align 8
  store %Counter* %0, %Counter** %self, align 8
  %k = alloca i32, align 4
  store i32 %1, i32* %k, align 4
  %self1 = load %Counter*, %Counter** %self, align 8
  %attr = getelementptr inbounds %Counter, %Counter* %self1, i32 0, i32 0
  %k2 = load i32, i32* %k, align 4
  %attr3 = load i32, i32* %attr, align 4
  %2 = add i32 %attr3, %k2
  store i32 %2, i32* %attr, align 4
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %a, align 4
  %b = alloca %Counter, align 8
  store %Counter zeroinitializer, %Counter* %b, align 4
  %cs = alloca %Counter*, align 8
  %a1 = load %Counter, %Counter* %a, align 4
  %b2 = load %Counter, %Counter* %b, align 4
  %0 = alloca [2 x %Counter], align 8
  %1 = getelementptr inbounds [2 x %Counter], [2 x %Counter]* %0, i32 0, i32 0
  store %Counter %a1, %Counter* %1, align 4
  %2 = getelementptr inbounds [2 x %Counter], [2 x %Counter]* %0, i32 0, i32 1
  store %Counter %b2, %Counter* %2, align 4
  %3 = getelementptr inbounds [2 x %Counter], [2 x %Counter]* %0, i32 0, i32 0
  store %Counter* %3, %Counter** %cs, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %then, %entry
  %i3 = load i32, i32* %i, align 4
  %4 = icmp slt i32 %i3, 2
  br i1 %4, label %then, label %end

then:                                             ; preds = %loop
  %cs4 = load %Counter*, %Counter** %cs, align 8
  %i5 = load i32, i32* %i, align 4
  %access = getelementptr inbounds %Counter, %Counter* %cs4, i32 %i5
  %i6 = load i32, i32* %i, align 4
  %5 = add i32 %i6, 3
  call void @Counter.add(%Counter* %access, i32 %5)
  %cs7 = load %Counter*, %Counter** %cs, align 8
  %i8 = load i32, i32* %i, align 4
  %access9 = getelementptr inbounds %Counter, %Counter* %cs7, i32 %i8
  call void @Counter.add(%Counter* %access9, i32 1)
  %i10 = load i32, i32* %i, align 4
  %6 = add i32 %i10, 1
  store i32 %6, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %cs11 = load %Counter*, %Counter** %cs, align 8
  %access12 = getelementptr inbounds %Counter, %Counter* %cs11, i32 0
  %attr = getelementptr inbounds %Counter, %Counter* %access12, i32 0, i32 0
  %attr13 = load i32, i32* %attr, align 4
  %7 = mul i32 %attr13, 10
  %cs14 = load %Counter*, %Counter** %cs, align 8
  %access15 = getelementptr inbounds %Counter, %Counter* %cs14, i32 1
  %attr16 = getelementptr inbounds %Counter, %Counter* %access15, i32 0, i32 0
  %attr17 = load i32, i32* %attr16, align 4
  %8 = add i32 %7, %attr17
  ret i32 %8
}
```

## 041 — crazy: a struct holding an array of structs

```llvm
%Shape = type { %Point*, i32 }
%Point = type { i32, i32 }

define i32 @Shape.width(%Shape* %0) {
entry:
  %self = alloca %Shape*, align 8
  store %Shape* %0, %Shape** %self, align 8
  %lo = alloca i32, align 4
  %self1 = load %Shape*, %Shape** %self, align 8
  %attr = getelementptr inbounds %Shape, %Shape* %self1, i32 0, i32 0
  %attr2 = load %Point*, %Point** %attr, align 8
  %access = getelementptr inbounds %Point, %Point* %attr2, i32 0
  %attr3 = getelementptr inbounds %Point, %Point* %access, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  store i32 %attr4, i32* %lo, align 4
  %hi = alloca i32, align 4
  %lo5 = load i32, i32* %lo, align 4
  store i32 %lo5, i32* %hi, align 4
  %i = alloca i32, align 4
  store i32 1, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end22, %entry
  %i6 = load i32, i32* %i, align 4
  %self7 = load %Shape*, %Shape** %self, align 8
  %attr8 = getelementptr inbounds %Shape, %Shape* %self7, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %1 = icmp slt i32 %i6, %attr9
  br i1 %1, label %then, label %end

then:                                             ; preds = %loop
  %x = alloca i32, align 4
  %self10 = load %Shape*, %Shape** %self, align 8
  %attr11 = getelementptr inbounds %Shape, %Shape* %self10, i32 0, i32 0
  %attr12 = load %Point*, %Point** %attr11, align 8
  %i13 = load i32, i32* %i, align 4
  %access14 = getelementptr inbounds %Point, %Point* %attr12, i32 %i13
  %attr15 = getelementptr inbounds %Point, %Point* %access14, i32 0, i32 0
  %attr16 = load i32, i32* %attr15, align 4
  store i32 %attr16, i32* %x, align 4
  %x18 = load i32, i32* %x, align 4
  %lo19 = load i32, i32* %lo, align 4
  %2 = icmp slt i32 %x18, %lo19
  br i1 %2, label %then20, label %end17

then20:                                           ; preds = %then
  %x21 = load i32, i32* %x, align 4
  store i32 %x21, i32* %lo, align 4
  br label %end17

end17:                                            ; preds = %then20, %then
  %x23 = load i32, i32* %x, align 4
  %hi24 = load i32, i32* %hi, align 4
  %3 = icmp sgt i32 %x23, %hi24
  br i1 %3, label %then25, label %end22

then25:                                           ; preds = %end17
  %x26 = load i32, i32* %x, align 4
  store i32 %x26, i32* %hi, align 4
  br label %end22

end22:                                            ; preds = %then25, %end17
  %i27 = load i32, i32* %i, align 4
  %4 = add i32 %i27, 1
  store i32 %4, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %hi28 = load i32, i32* %hi, align 4
  %lo29 = load i32, i32* %lo, align 4
  %5 = sub i32 %hi28, %lo29
  ret i32 %5
}

define i32 @main() {
entry:
  %a = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %a, align 4
  %b = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %b, align 4
  %c = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %c, align 4
  %attr = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 0
  store i32 -3, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Point, %Point* %c, i32 0, i32 0
  store i32 9, i32* %attr2, align 4
  %s = alloca %Shape, align 8
  store %Shape zeroinitializer, %Shape* %s, align 8
  %attr3 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 0
  %a4 = load %Point, %Point* %a, align 4
  %b5 = load %Point, %Point* %b, align 4
  %c6 = load %Point, %Point* %c, align 4
  %0 = alloca [3 x %Point], align 8
  %1 = getelementptr inbounds [3 x %Point], [3 x %Point]* %0, i32 0, i32 0
  store %Point %a4, %Point* %1, align 4
  %2 = getelementptr inbounds [3 x %Point], [3 x %Point]* %0, i32 0, i32 1
  store %Point %b5, %Point* %2, align 4
  %3 = getelementptr inbounds [3 x %Point], [3 x %Point]* %0, i32 0, i32 2
  store %Point %c6, %Point* %3, align 4
  %4 = getelementptr inbounds [3 x %Point], [3 x %Point]* %0, i32 0, i32 0
  store %Point* %4, %Point** %attr3, align 8
  %attr7 = getelementptr inbounds %Shape, %Shape* %s, i32 0, i32 1
  store i32 3, i32* %attr7, align 4
  %5 = call i32 @Shape.width(%Shape* %s)
  ret i32 %5
}
```

## 042 — crazy: a function returns a ref into a struct, the caller binds it

```llvm
%Pair = type { i32, i32 }

define i32* @bigger(%Pair* %0) {
entry:
  %p = alloca %Pair*, align 8
  store %Pair* %0, %Pair** %p, align 8
  %p1 = load %Pair*, %Pair** %p, align 8
  %attr = getelementptr inbounds %Pair, %Pair* %p1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %p3 = load %Pair*, %Pair** %p, align 8
  %attr4 = getelementptr inbounds %Pair, %Pair* %p3, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %1 = icmp sgt i32 %attr2, %attr5
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %p6 = load %Pair*, %Pair** %p, align 8
  %attr7 = getelementptr inbounds %Pair, %Pair* %p6, i32 0, i32 0
  ret i32* %attr7

end:                                              ; preds = %entry
  %p8 = load %Pair*, %Pair** %p, align 8
  %attr9 = getelementptr inbounds %Pair, %Pair* %p8, i32 0, i32 1
  ret i32* %attr9
}

define i32 @main() {
entry:
  %x = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %x, align 4
  %attr = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 1
  store i32 7, i32* %attr1, align 4
  %r = alloca i32*, align 8
  %0 = call i32* @bigger(%Pair* %x)
  store i32* %0, i32** %r, align 8
  %r2 = load i32*, i32** %r, align 8
  store i32 100, i32* %r2, align 4
  %attr3 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %attr5 = getelementptr inbounds %Pair, %Pair* %x, i32 0, i32 1
  %attr6 = load i32, i32* %attr5, align 4
  %1 = add i32 %attr4, %attr6
  ret i32 %1
}
```

## 043 — crazy: fibonacci as a pair: recursion returning a struct, .a on a call

```llvm
%Pair = type { i32, i32 }

define %Pair @fib(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %r = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %r, align 4
  %n1 = load i32, i32* %n, align 4
  %1 = icmp eq i32 %n1, 0
  br i1 %1, label %then, label %end

then:                                             ; preds = %entry
  %attr = getelementptr inbounds %Pair, %Pair* %r, i32 0, i32 0
  store i32 0, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Pair, %Pair* %r, i32 0, i32 1
  store i32 1, i32* %attr2, align 4
  %r3 = load %Pair, %Pair* %r, align 4
  ret %Pair %r3

end:                                              ; preds = %entry
  %p = alloca %Pair, align 8
  %n4 = load i32, i32* %n, align 4
  %2 = sub i32 %n4, 1
  %3 = call %Pair @fib(i32 %2)
  store %Pair %3, %Pair* %p, align 4
  %attr5 = getelementptr inbounds %Pair, %Pair* %r, i32 0, i32 0
  %attr6 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  %attr7 = load i32, i32* %attr6, align 4
  store i32 %attr7, i32* %attr5, align 4
  %attr8 = getelementptr inbounds %Pair, %Pair* %r, i32 0, i32 1
  %attr9 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  %attr10 = load i32, i32* %attr9, align 4
  %attr11 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  %attr12 = load i32, i32* %attr11, align 4
  %4 = add i32 %attr10, %attr12
  store i32 %4, i32* %attr8, align 4
  %r13 = load %Pair, %Pair* %r, align 4
  ret %Pair %r13
}

define i32 @main() {
entry:
  %0 = call %Pair @fib(i32 10)
  %fib.value = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %fib.value, align 4
  store %Pair %0, %Pair* %fib.value, align 4
  %attr = getelementptr inbounds %Pair, %Pair* %fib.value, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}
```

## 044 — crazy: method calls nested as arguments

```llvm
%Acc = type { i32 }

define i32 @Acc.get(%Acc* %0) {
entry:
  %self = alloca %Acc*, align 8
  store %Acc* %0, %Acc** %self, align 8
  %self1 = load %Acc*, %Acc** %self, align 8
  %attr = getelementptr inbounds %Acc, %Acc* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  ret i32 %attr2
}

define i32 @Acc.add(%Acc* %0, i32 %1) {
entry:
  %self = alloca %Acc*, align 8
  store %Acc* %0, %Acc** %self, align 8
  %k = alloca i32, align 4
  store i32 %1, i32* %k, align 4
  %self1 = load %Acc*, %Acc** %self, align 8
  %attr = getelementptr inbounds %Acc, %Acc* %self1, i32 0, i32 0
  %k2 = load i32, i32* %k, align 4
  %attr3 = load i32, i32* %attr, align 4
  %2 = add i32 %attr3, %k2
  store i32 %2, i32* %attr, align 4
  %self4 = load %Acc*, %Acc** %self, align 8
  %attr5 = getelementptr inbounds %Acc, %Acc* %self4, i32 0, i32 0
  %attr6 = load i32, i32* %attr5, align 4
  ret i32 %attr6
}

define i32 @main() {
entry:
  %a = alloca %Acc, align 8
  store %Acc zeroinitializer, %Acc* %a, align 4
  %b = alloca %Acc, align 8
  store %Acc zeroinitializer, %Acc* %b, align 4
  %attr = getelementptr inbounds %Acc, %Acc* %b, i32 0, i32 0
  store i32 5, i32* %attr, align 4
  %0 = call i32 @Acc.get(%Acc* %b)
  %1 = call i32 @Acc.add(%Acc* %a, i32 %0)
  %2 = call i32 @Acc.add(%Acc* %b, i32 %1)
  %3 = call i32 @Acc.add(%Acc* %a, i32 %2)
  %attr1 = getelementptr inbounds %Acc, %Acc* %a, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %4 = mul i32 %attr2, 10
  %attr3 = getelementptr inbounds %Acc, %Acc* %b, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  %5 = add i32 %4, %attr4
  ret i32 %5
}
```

## 045 — crazy: sort structs in an array by an attribute

```llvm
%Item = type { i32, i8 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca %Item, align 8
  store %Item zeroinitializer, %Item* %a, align 4
  %b = alloca %Item, align 8
  store %Item zeroinitializer, %Item* %b, align 4
  %c = alloca %Item, align 8
  store %Item zeroinitializer, %Item* %c, align 4
  %attr = getelementptr inbounds %Item, %Item* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Item, %Item* %a, i32 0, i32 1
  store i8 99, i8* %attr1, align 1
  %attr2 = getelementptr inbounds %Item, %Item* %b, i32 0, i32 0
  store i32 1, i32* %attr2, align 4
  %attr3 = getelementptr inbounds %Item, %Item* %b, i32 0, i32 1
  store i8 97, i8* %attr3, align 1
  %attr4 = getelementptr inbounds %Item, %Item* %c, i32 0, i32 0
  store i32 2, i32* %attr4, align 4
  %attr5 = getelementptr inbounds %Item, %Item* %c, i32 0, i32 1
  store i8 98, i8* %attr5, align 1
  %items = alloca %Item*, align 8
  %a6 = load %Item, %Item* %a, align 4
  %b7 = load %Item, %Item* %b, align 4
  %c8 = load %Item, %Item* %c, align 4
  %0 = alloca [3 x %Item], align 8
  %1 = getelementptr inbounds [3 x %Item], [3 x %Item]* %0, i32 0, i32 0
  store %Item %a6, %Item* %1, align 4
  %2 = getelementptr inbounds [3 x %Item], [3 x %Item]* %0, i32 0, i32 1
  store %Item %b7, %Item* %2, align 4
  %3 = getelementptr inbounds [3 x %Item], [3 x %Item]* %0, i32 0, i32 2
  store %Item %c8, %Item* %3, align 4
  %4 = getelementptr inbounds [3 x %Item], [3 x %Item]* %0, i32 0, i32 0
  store %Item* %4, %Item** %items, align 8
  %i = alloca i32, align 4
  store i32 0, i32* %i, align 4
  br label %loop

loop:                                             ; preds = %end12, %entry
  %i9 = load i32, i32* %i, align 4
  %5 = icmp slt i32 %i9, 3
  br i1 %5, label %then, label %end

then:                                             ; preds = %loop
  %j = alloca i32, align 4
  %i10 = load i32, i32* %i, align 4
  %6 = add i32 %i10, 1
  store i32 %6, i32* %j, align 4
  br label %loop11

loop11:                                           ; preds = %end15, %then
  %j13 = load i32, i32* %j, align 4
  %7 = icmp slt i32 %j13, 3
  br i1 %7, label %then14, label %end12

then14:                                           ; preds = %loop11
  %items16 = load %Item*, %Item** %items, align 8
  %j17 = load i32, i32* %j, align 4
  %access = getelementptr inbounds %Item, %Item* %items16, i32 %j17
  %attr18 = getelementptr inbounds %Item, %Item* %access, i32 0, i32 0
  %attr19 = load i32, i32* %attr18, align 4
  %items20 = load %Item*, %Item** %items, align 8
  %i21 = load i32, i32* %i, align 4
  %access22 = getelementptr inbounds %Item, %Item* %items20, i32 %i21
  %attr23 = getelementptr inbounds %Item, %Item* %access22, i32 0, i32 0
  %attr24 = load i32, i32* %attr23, align 4
  %8 = icmp slt i32 %attr19, %attr24
  br i1 %8, label %then25, label %end15

then25:                                           ; preds = %then14
  %t = alloca %Item, align 8
  %items26 = load %Item*, %Item** %items, align 8
  %i27 = load i32, i32* %i, align 4
  %access28 = getelementptr inbounds %Item, %Item* %items26, i32 %i27
  %access29 = load %Item, %Item* %access28, align 4
  store %Item %access29, %Item* %t, align 4
  %items30 = load %Item*, %Item** %items, align 8
  %i31 = load i32, i32* %i, align 4
  %access32 = getelementptr inbounds %Item, %Item* %items30, i32 %i31
  %items33 = load %Item*, %Item** %items, align 8
  %j34 = load i32, i32* %j, align 4
  %access35 = getelementptr inbounds %Item, %Item* %items33, i32 %j34
  %access36 = load %Item, %Item* %access35, align 4
  store %Item %access36, %Item* %access32, align 4
  %items37 = load %Item*, %Item** %items, align 8
  %j38 = load i32, i32* %j, align 4
  %access39 = getelementptr inbounds %Item, %Item* %items37, i32 %j38
  %t40 = load %Item, %Item* %t, align 4
  store %Item %t40, %Item* %access39, align 4
  br label %end15

end15:                                            ; preds = %then25, %then14
  %j41 = load i32, i32* %j, align 4
  %9 = add i32 %j41, 1
  store i32 %9, i32* %j, align 4
  br label %loop11

end12:                                            ; preds = %loop11
  %i42 = load i32, i32* %i, align 4
  %10 = add i32 %i42, 1
  store i32 %10, i32* %i, align 4
  br label %loop

end:                                              ; preds = %loop
  %11 = alloca [8 x i8], align 1
  %12 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 0
  store i8 37, i8* %12, align 1
  %13 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 1
  store i8 99, i8* %13, align 1
  %14 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 2
  store i8 37, i8* %14, align 1
  %15 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 3
  store i8 99, i8* %15, align 1
  %16 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 4
  store i8 37, i8* %16, align 1
  %17 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 5
  store i8 99, i8* %17, align 1
  %18 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 6
  store i8 10, i8* %18, align 1
  %19 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 7
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [8 x i8], [8 x i8]* %11, i32 0, i32 0
  %items43 = load %Item*, %Item** %items, align 8
  %access44 = getelementptr inbounds %Item, %Item* %items43, i32 0
  %attr45 = getelementptr inbounds %Item, %Item* %access44, i32 0, i32 1
  %attr46 = load i8, i8* %attr45, align 1
  %21 = sext i8 %attr46 to i32
  %items47 = load %Item*, %Item** %items, align 8
  %access48 = getelementptr inbounds %Item, %Item* %items47, i32 1
  %attr49 = getelementptr inbounds %Item, %Item* %access48, i32 0, i32 1
  %attr50 = load i8, i8* %attr49, align 1
  %22 = sext i8 %attr50 to i32
  %items51 = load %Item*, %Item** %items, align 8
  %access52 = getelementptr inbounds %Item, %Item* %items51, i32 2
  %attr53 = getelementptr inbounds %Item, %Item* %access52, i32 0, i32 1
  %attr54 = load i8, i8* %attr53, align 1
  %23 = sext i8 %attr54 to i32
  %24 = call i32 (i8*, ...) @printf(i8* %20, i32 %21, i32 %22, i32 %23)
  %items55 = load %Item*, %Item** %items, align 8
  %access56 = getelementptr inbounds %Item, %Item* %items55, i32 0
  %attr57 = getelementptr inbounds %Item, %Item* %access56, i32 0, i32 0
  %attr58 = load i32, i32* %attr57, align 4
  %25 = mul i32 %attr58, 100
  %items59 = load %Item*, %Item** %items, align 8
  %access60 = getelementptr inbounds %Item, %Item* %items59, i32 1
  %attr61 = getelementptr inbounds %Item, %Item* %access60, i32 0, i32 0
  %attr62 = load i32, i32* %attr61, align 4
  %26 = mul i32 %attr62, 10
  %27 = add i32 %25, %26
  %items63 = load %Item*, %Item** %items, align 8
  %access64 = getelementptr inbounds %Item, %Item* %items63, i32 2
  %attr65 = getelementptr inbounds %Item, %Item* %access64, i32 0, i32 0
  %attr66 = load i32, i32* %attr65, align 4
  %28 = add i32 %27, %attr66
  ret i32 %28
}
```

## 046 — crazy: ping pong: two structs that name each other, before either is declared

```llvm
%Ping = type { i32 }
%Pong = type { i32 }

define void @Ping.hit(%Ping* %0, %Pong* %1, i32 %2) {
entry:
  %self = alloca %Ping*, align 8
  store %Ping* %0, %Ping** %self, align 8
  %o = alloca %Pong*, align 8
  store %Pong* %1, %Pong** %o, align 8
  %n = alloca i32, align 4
  store i32 %2, i32* %n, align 4
  %self1 = load %Ping*, %Ping** %self, align 8
  %attr = getelementptr inbounds %Ping, %Ping* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %3 = add i32 %attr2, 1
  store i32 %3, i32* %attr, align 4
  %n3 = load i32, i32* %n, align 4
  %4 = icmp sgt i32 %n3, 0
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %o4 = load %Pong*, %Pong** %o, align 8
  %self5 = load %Ping*, %Ping** %self, align 8
  %n6 = load i32, i32* %n, align 4
  %5 = sub i32 %n6, 1
  call void @Pong.hit(%Pong* %o4, %Ping* %self5, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  ret void
}

define void @Pong.hit(%Pong* %0, %Ping* %1, i32 %2) {
entry:
  %self = alloca %Pong*, align 8
  store %Pong* %0, %Pong** %self, align 8
  %o = alloca %Ping*, align 8
  store %Ping* %1, %Ping** %o, align 8
  %n = alloca i32, align 4
  store i32 %2, i32* %n, align 4
  %self1 = load %Pong*, %Pong** %self, align 8
  %attr = getelementptr inbounds %Pong, %Pong* %self1, i32 0, i32 0
  %attr2 = load i32, i32* %attr, align 4
  %3 = add i32 %attr2, 1
  store i32 %3, i32* %attr, align 4
  %n3 = load i32, i32* %n, align 4
  %4 = icmp sgt i32 %n3, 0
  br i1 %4, label %then, label %end

then:                                             ; preds = %entry
  %o4 = load %Ping*, %Ping** %o, align 8
  %self5 = load %Pong*, %Pong** %self, align 8
  %n6 = load i32, i32* %n, align 4
  %5 = sub i32 %n6, 1
  call void @Ping.hit(%Ping* %o4, %Pong* %self5, i32 %5)
  br label %end

end:                                              ; preds = %then, %entry
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Ping, align 8
  store %Ping zeroinitializer, %Ping* %a, align 4
  %b = alloca %Pong, align 8
  store %Pong zeroinitializer, %Pong* %b, align 4
  call void @Ping.hit(%Ping* %a, %Pong* %b, i32 5)
  %attr = getelementptr inbounds %Ping, %Ping* %a, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %0 = mul i32 %attr1, 10
  %attr2 = getelementptr inbounds %Pong, %Pong* %b, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %1 = add i32 %0, %attr3
  ret i32 %1
}
```

## 047 — crazy: while True with break and return inside a method

```llvm
%Finder = type { i32*, i32 }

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
  %f = alloca %Finder, align 8
  store %Finder zeroinitializer, %Finder* %f, align 8
  %attr = getelementptr inbounds %Finder, %Finder* %f, i32 0, i32 0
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
  store i32* %7, i32** %attr, align 8
  %attr1 = getelementptr inbounds %Finder, %Finder* %f, i32 0, i32 1
  store i32 6, i32* %attr1, align 4
  %8 = call i32 @Finder.index_of(%Finder* %f, i32 23)
  %9 = mul i32 %8, 10
  %10 = call i32 @Finder.index_of(%Finder* %f, i32 4)
  %11 = add i32 %9, %10
  %12 = call i32 @Finder.index_of(%Finder* %f, i32 99)
  %13 = add i32 %12, 1
  %14 = mul i32 %13, 100
  %15 = add i32 %11, %14
  ret i32 %15
}
```

## 048 — crazy: script: a global stack evaluates postfix 3 4 + 2 *

```llvm
%Stack = type { i32*, i32 }

@stack = global %Stack zeroinitializer

define void @push(i32 %0) {
entry:
  %v = alloca i32, align 4
  store i32 %0, i32* %v, align 4
  %attr = load i32*, i32** getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 0), align 8
  %attr1 = load i32, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  %access = getelementptr inbounds i32, i32* %attr, i32 %attr1
  %v2 = load i32, i32* %v, align 4
  store i32 %v2, i32* %access, align 4
  %attr3 = load i32, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  %1 = add i32 %attr3, 1
  store i32 %1, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  ret void
}

define i32 @pop() {
entry:
  %attr = load i32, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  %0 = sub i32 %attr, 1
  store i32 %0, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  %attr1 = load i32*, i32** getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 0), align 8
  %attr2 = load i32, i32* getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 1), align 4
  %access = getelementptr inbounds i32, i32* %attr1, i32 %attr2
  %access3 = load i32, i32* %access, align 4
  ret i32 %access3
}

define i32 @main() {
entry:
  %0 = alloca [8 x i32], align 4
  %1 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 0
  store i32 0, i32* %1, align 4
  %2 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 1
  store i32 0, i32* %2, align 4
  %3 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 2
  store i32 0, i32* %3, align 4
  %4 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 3
  store i32 0, i32* %4, align 4
  %5 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 4
  store i32 0, i32* %5, align 4
  %6 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 5
  store i32 0, i32* %6, align 4
  %7 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 6
  store i32 0, i32* %7, align 4
  %8 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 7
  store i32 0, i32* %8, align 4
  %9 = getelementptr inbounds [8 x i32], [8 x i32]* %0, i32 0, i32 0
  store i32* %9, i32** getelementptr inbounds (%Stack, %Stack* @stack, i32 0, i32 0), align 8
  call void @push(i32 3)
  call void @push(i32 4)
  %10 = call i32 @pop()
  %11 = call i32 @pop()
  %12 = add i32 %10, %11
  call void @push(i32 %12)
  call void @push(i32 2)
  %13 = call i32 @pop()
  %14 = call i32 @pop()
  %15 = mul i32 %13, %14
  call void @push(i32 %15)
  %16 = call i32 @pop()
  ret i32 %16
}
```

## 049 — crazy: structs used before declared, a struct local to a function

```llvm
%Point = type { i32, i32 }
%Rect = type { %Point, %Point }
%Local = type { i32 }

@origin = global %Point zeroinitializer
@r = global %Rect zeroinitializer

define i32 @area(%Rect* %0) {
entry:
  %r = alloca %Rect*, align 8
  store %Rect* %0, %Rect** %r, align 8
  %r1 = load %Rect*, %Rect** %r, align 8
  %attr = getelementptr inbounds %Rect, %Rect* %r1, i32 0, i32 1
  %attr2 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %r4 = load %Rect*, %Rect** %r, align 8
  %attr5 = getelementptr inbounds %Rect, %Rect* %r4, i32 0, i32 0
  %attr6 = getelementptr inbounds %Point, %Point* %attr5, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %1 = sub i32 %attr3, %attr7
  %r8 = load %Rect*, %Rect** %r, align 8
  %attr9 = getelementptr inbounds %Rect, %Rect* %r8, i32 0, i32 1
  %attr10 = getelementptr inbounds %Point, %Point* %attr9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %r12 = load %Rect*, %Rect** %r, align 8
  %attr13 = getelementptr inbounds %Rect, %Rect* %r12, i32 0, i32 0
  %attr14 = getelementptr inbounds %Point, %Point* %attr13, i32 0, i32 1
  %attr15 = load i32, i32* %attr14, align 4
  %2 = sub i32 %attr11, %attr15
  %3 = mul i32 %1, %2
  ret i32 %3
}

define i32 @make() {
entry:
  %l = alloca %Local, align 8
  store %Local zeroinitializer, %Local* %l, align 4
  %attr = getelementptr inbounds %Local, %Local* %l, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Local, %Local* %l, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  ret i32 %attr2
}

define i32 @main() {
entry:
  store i32 2, i32* getelementptr inbounds (%Point, %Point* @origin, i32 0, i32 0), align 4
  %origin = load %Point, %Point* @origin, align 4
  store %Point %origin, %Point* getelementptr inbounds (%Rect, %Rect* @r, i32 0, i32 0), align 4
  store i32 7, i32* getelementptr inbounds (%Rect, %Rect* @r, i32 0, i32 1, i32 0), align 4
  store i32 4, i32* getelementptr inbounds (%Rect, %Rect* @r, i32 0, i32 1, i32 1), align 4
  %0 = call i32 @area(%Rect* @r)
  %1 = mul i32 %0, 10
  %2 = call i32 @make()
  %3 = add i32 %1, %2
  ret i32 %3
}
```

## 050 — crazy: 2x2 matrix product with methods and ref parameters

```llvm
%Mat = type { i32* }

@a = global %Mat zeroinitializer
@b = global %Mat zeroinitializer
@c = global %Mat zeroinitializer

define i32 @Mat.at(%Mat* %0, i32 %1, i32 %2) {
entry:
  %self = alloca %Mat*, align 8
  store %Mat* %0, %Mat** %self, align 8
  %r = alloca i32, align 4
  store i32 %1, i32* %r, align 4
  %c = alloca i32, align 4
  store i32 %2, i32* %c, align 4
  %self1 = load %Mat*, %Mat** %self, align 8
  %attr = getelementptr inbounds %Mat, %Mat* %self1, i32 0, i32 0
  %attr2 = load i32*, i32** %attr, align 8
  %r3 = load i32, i32* %r, align 4
  %3 = mul i32 %r3, 2
  %c4 = load i32, i32* %c, align 4
  %4 = add i32 %3, %c4
  %access = getelementptr inbounds i32, i32* %attr2, i32 %4
  %access5 = load i32, i32* %access, align 4
  ret i32 %access5
}

define void @Mat.mul(%Mat* %0, %Mat* %1, %Mat* %2) {
entry:
  %self = alloca %Mat*, align 8
  store %Mat* %0, %Mat** %self, align 8
  %o = alloca %Mat*, align 8
  store %Mat* %1, %Mat** %o, align 8
  %out = alloca %Mat*, align 8
  store %Mat* %2, %Mat** %out, align 8
  %r = alloca i32, align 4
  store i32 0, i32* %r, align 4
  br label %loop

loop:                                             ; preds = %end3, %entry
  %r1 = load i32, i32* %r, align 4
  %3 = icmp slt i32 %r1, 2
  br i1 %3, label %then, label %end

then:                                             ; preds = %loop
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  br label %loop2

loop2:                                            ; preds = %end7, %then
  %c4 = load i32, i32* %c, align 4
  %4 = icmp slt i32 %c4, 2
  br i1 %4, label %then5, label %end3

then5:                                            ; preds = %loop2
  %s = alloca i32, align 4
  store i32 0, i32* %s, align 4
  %k = alloca i32, align 4
  store i32 0, i32* %k, align 4
  br label %loop6

loop6:                                            ; preds = %then9, %then5
  %k8 = load i32, i32* %k, align 4
  %5 = icmp slt i32 %k8, 2
  br i1 %5, label %then9, label %end7

then9:                                            ; preds = %loop6
  %self10 = load %Mat*, %Mat** %self, align 8
  %r11 = load i32, i32* %r, align 4
  %k12 = load i32, i32* %k, align 4
  %6 = call i32 @Mat.at(%Mat* %self10, i32 %r11, i32 %k12)
  %o13 = load %Mat*, %Mat** %o, align 8
  %k14 = load i32, i32* %k, align 4
  %c15 = load i32, i32* %c, align 4
  %7 = call i32 @Mat.at(%Mat* %o13, i32 %k14, i32 %c15)
  %8 = mul i32 %6, %7
  %s16 = load i32, i32* %s, align 4
  %9 = add i32 %s16, %8
  store i32 %9, i32* %s, align 4
  %k17 = load i32, i32* %k, align 4
  %10 = add i32 %k17, 1
  store i32 %10, i32* %k, align 4
  br label %loop6

end7:                                             ; preds = %loop6
  %out18 = load %Mat*, %Mat** %out, align 8
  %attr = getelementptr inbounds %Mat, %Mat* %out18, i32 0, i32 0
  %attr19 = load i32*, i32** %attr, align 8
  %r20 = load i32, i32* %r, align 4
  %11 = mul i32 %r20, 2
  %c21 = load i32, i32* %c, align 4
  %12 = add i32 %11, %c21
  %access = getelementptr inbounds i32, i32* %attr19, i32 %12
  %s22 = load i32, i32* %s, align 4
  store i32 %s22, i32* %access, align 4
  %c23 = load i32, i32* %c, align 4
  %13 = add i32 %c23, 1
  store i32 %13, i32* %c, align 4
  br label %loop2

end3:                                             ; preds = %loop2
  %r24 = load i32, i32* %r, align 4
  %14 = add i32 %r24, 1
  store i32 %14, i32* %r, align 4
  br label %loop

end:                                              ; preds = %loop
  ret void
}

define i32 @main() {
entry:
  %0 = alloca [4 x i32], align 4
  %1 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32 1, i32* %1, align 4
  %2 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 1
  store i32 2, i32* %2, align 4
  %3 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 2
  store i32 3, i32* %3, align 4
  %4 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 3
  store i32 4, i32* %4, align 4
  %5 = getelementptr inbounds [4 x i32], [4 x i32]* %0, i32 0, i32 0
  store i32* %5, i32** getelementptr inbounds (%Mat, %Mat* @a, i32 0, i32 0), align 8
  %6 = alloca [4 x i32], align 4
  %7 = getelementptr inbounds [4 x i32], [4 x i32]* %6, i32 0, i32 0
  store i32 5, i32* %7, align 4
  %8 = getelementptr inbounds [4 x i32], [4 x i32]* %6, i32 0, i32 1
  store i32 6, i32* %8, align 4
  %9 = getelementptr inbounds [4 x i32], [4 x i32]* %6, i32 0, i32 2
  store i32 7, i32* %9, align 4
  %10 = getelementptr inbounds [4 x i32], [4 x i32]* %6, i32 0, i32 3
  store i32 8, i32* %10, align 4
  %11 = getelementptr inbounds [4 x i32], [4 x i32]* %6, i32 0, i32 0
  store i32* %11, i32** getelementptr inbounds (%Mat, %Mat* @b, i32 0, i32 0), align 8
  %12 = alloca [4 x i32], align 4
  %13 = getelementptr inbounds [4 x i32], [4 x i32]* %12, i32 0, i32 0
  store i32 0, i32* %13, align 4
  %14 = getelementptr inbounds [4 x i32], [4 x i32]* %12, i32 0, i32 1
  store i32 0, i32* %14, align 4
  %15 = getelementptr inbounds [4 x i32], [4 x i32]* %12, i32 0, i32 2
  store i32 0, i32* %15, align 4
  %16 = getelementptr inbounds [4 x i32], [4 x i32]* %12, i32 0, i32 3
  store i32 0, i32* %16, align 4
  %17 = getelementptr inbounds [4 x i32], [4 x i32]* %12, i32 0, i32 0
  store i32* %17, i32** getelementptr inbounds (%Mat, %Mat* @c, i32 0, i32 0), align 8
  call void @Mat.mul(%Mat* @a, %Mat* @b, %Mat* @c)
  %attr = load i32*, i32** getelementptr inbounds (%Mat, %Mat* @c, i32 0, i32 0), align 8
  %access = getelementptr inbounds i32, i32* %attr, i32 0
  %access1 = load i32, i32* %access, align 4
  %attr2 = load i32*, i32** getelementptr inbounds (%Mat, %Mat* @c, i32 0, i32 0), align 8
  %access3 = getelementptr inbounds i32, i32* %attr2, i32 1
  %access4 = load i32, i32* %access3, align 4
  %18 = add i32 %access1, %access4
  %attr5 = load i32*, i32** getelementptr inbounds (%Mat, %Mat* @c, i32 0, i32 0), align 8
  %access6 = getelementptr inbounds i32, i32* %attr5, i32 2
  %access7 = load i32, i32* %access6, align 4
  %19 = add i32 %18, %access7
  %attr8 = load i32*, i32** getelementptr inbounds (%Mat, %Mat* @c, i32 0, i32 0), align 8
  %access9 = getelementptr inbounds i32, i32* %attr8, i32 3
  %access10 = load i32, i32* %access9, align 4
  %20 = add i32 %19, %access10
  ret i32 %20
}
```

## 051 — name error: unknown attribute

```llvm
```

## 052 — name error: unknown method

```llvm
```

## 053 — name error: self outside a method

```llvm
```

## 054 — structs: missing colon

```llvm
```

## 055 — structs: unknown attribute

```llvm
```

## 056 — structs: unknown method

```llvm
```

## 057 — structs: bare attribute inside a method

```llvm
```

## 058 — structs: bare method call inside a method

```llvm
```

## 059 — structs: self outside a method

```llvm
```

## 060 — expressions: add a struct and a number

```llvm
```

## 061 — expressions: compare structs

```llvm
```

## 062 — types: struct into another struct

```llvm
```

## 063 — struct: init a struct

```llvm
%User = type { i32, i32 }

define i32 @main() {
entry:
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  ret i32 0
}
```

## 064 — struct: modify struct attribute

```llvm
%User = type { i32, i32 }

define i32 @main() {
entry:
  %c = alloca i32, align 4
  store i32 0, i32* %c, align 4
  %u = alloca %User, align 8
  store %User zeroinitializer, %User* %u, align 4
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 1
  store i32 10, i32* %attr, align 4
  ret i32 0
}
```

## 065 — struct: method reads and writes self

```llvm
%User = type { i32 }

define i32 @User.method(%User* %0) {
entry:
  %self = alloca %User*, align 8
  store %User* %0, %User** %self, align 8
  %self1 = load %User*, %User** %self, align 8
  %attr = getelementptr inbounds %User, %User* %self1, i32 0, i32 0
  store i32 10, i32* %attr, align 4
  %self2 = load %User*, %User** %self, align 8
  %attr3 = getelementptr inbounds %User, %User* %self2, i32 0, i32 0
  %attr4 = load i32, i32* %attr3, align 4
  ret i32 %attr4
}

define i32 @main() {
entry:
  ret i32 0
}
```

## 066 — struct: overloaded method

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
  %attr = getelementptr inbounds %User, %User* %u, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  ret i32 %attr1
}
```

## 067 — method: calling a method the struct does not have

```llvm
```

## 068 — method: calling a method on a non-struct

```llvm
```

## 069 — struct: a struct declared in a block is not visible outside it

```llvm
```

## 070 — struct: accessing an undefined field

```llvm
```

## 071 — struct: calling undefined method on struct

```llvm
```

## 072 — struct: a struct as a parameter and as a return value

```llvm
%Point = type { i32, i32 }

define i32 @sum(%Point %0) {
entry:
  %p = alloca %Point, align 8
  store %Point %0, %Point* %p, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %attr1 = load i32, i32* %attr, align 4
  %attr2 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 1
  %attr3 = load i32, i32* %attr2, align 4
  %1 = add i32 %attr1, %attr3
  ret i32 %1
}

define %Point @scale(%Point %0, i32 %1) {
entry:
  %p = alloca %Point, align 8
  store %Point %0, %Point* %p, align 4
  %k = alloca i32, align 4
  store i32 %1, i32* %k, align 4
  %attr = getelementptr inbounds %Point, %Point* %p, i32 0, i32 0
  %k1 = load i32, i32* %k, align 4
  %attr2 = load i32, i32* %attr, align 4
  %2 = mul i32 %attr2, %k1
  store i32 %2, i32* %attr, align 4
  %attr3 = getelementptr inbounds %Point, %Point* %p, i32 0, i32 1
  %k4 = load i32, i32* %k, align 4
  %attr5 = load i32, i32* %attr3, align 4
  %3 = mul i32 %attr5, %k4
  store i32 %3, i32* %attr3, align 4
  %p6 = load %Point, %Point* %p, align 4
  ret %Point %p6
}

define i32 @main() {
entry:
  %a = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %a, align 4
  %attr = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  store i32 3, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 1
  store i32 4, i32* %attr1, align 4
  %b = alloca %Point, align 8
  %a2 = load %Point, %Point* %a, align 4
  %0 = call %Point @scale(%Point %a2, i32 2)
  store %Point %0, %Point* %b, align 4
  %a3 = load %Point, %Point* %a, align 4
  %1 = call i32 @sum(%Point %a3)
  %b4 = load %Point, %Point* %b, align 4
  %2 = call i32 @sum(%Point %b4)
  %3 = add i32 %1, %2
  ret i32 %3
}
```

## 073 — struct: assigning a struct copies it

```llvm
%Point = type { i32, i32 }

define i32 @main() {
entry:
  %a = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %a, align 4
  %attr = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  store i32 1, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 1
  store i32 2, i32* %attr1, align 4
  %b = alloca %Point, align 8
  store %Point zeroinitializer, %Point* %b, align 4
  %a2 = load %Point, %Point* %a, align 4
  store %Point %a2, %Point* %b, align 4
  %attr3 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 0
  store i32 5, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = add i32 %attr5, 5
  store i32 %0, i32* %attr4, align 4
  %attr6 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 0
  %attr7 = load i32, i32* %attr6, align 4
  %attr8 = getelementptr inbounds %Point, %Point* %a, i32 0, i32 1
  %attr9 = load i32, i32* %attr8, align 4
  %1 = add i32 %attr7, %attr9
  %attr10 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 0
  %attr11 = load i32, i32* %attr10, align 4
  %2 = add i32 %1, %attr11
  %attr12 = getelementptr inbounds %Point, %Point* %b, i32 0, i32 1
  %attr13 = load i32, i32* %attr12, align 4
  %3 = add i32 %2, %attr13
  ret i32 %3
}
```

## 074 — struct: a struct declared inside a function

```llvm
%Pair = type { i32, i32 }

define i32 @main() {
entry:
  %p = alloca %Pair, align 8
  store %Pair zeroinitializer, %Pair* %p, align 4
  %attr = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  store i32 4, i32* %attr, align 4
  %attr1 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  store i32 5, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 0
  %attr3 = load i32, i32* %attr2, align 4
  %attr4 = getelementptr inbounds %Pair, %Pair* %p, i32 0, i32 1
  %attr5 = load i32, i32* %attr4, align 4
  %0 = add i32 %attr3, %attr5
  ret i32 %0
}
```

## 075 — struct: a nested struct as a parameter and a copy

```llvm
%Rect = type { %Point, %Point }
%Point = type { i32, i32 }

define i32 @size(%Rect %0) {
entry:
  %r = alloca %Rect, align 8
  store %Rect %0, %Rect* %r, align 4
  %attr = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr1 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  %attr2 = load i32, i32* %attr1, align 4
  %attr3 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr4 = getelementptr inbounds %Point, %Point* %attr3, i32 0, i32 0
  %attr5 = load i32, i32* %attr4, align 4
  %1 = sub i32 %attr2, %attr5
  %attr6 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr7 = getelementptr inbounds %Point, %Point* %attr6, i32 0, i32 1
  %attr8 = load i32, i32* %attr7, align 4
  %attr9 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr10 = getelementptr inbounds %Point, %Point* %attr9, i32 0, i32 1
  %attr11 = load i32, i32* %attr10, align 4
  %2 = sub i32 %attr8, %attr11
  %3 = add i32 %1, %2
  ret i32 %3
}

define i32 @main() {
entry:
  %r = alloca %Rect, align 8
  store %Rect zeroinitializer, %Rect* %r, align 4
  %attr = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr1 = getelementptr inbounds %Point, %Point* %attr, i32 0, i32 0
  store i32 1, i32* %attr1, align 4
  %attr2 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 0
  %attr3 = getelementptr inbounds %Point, %Point* %attr2, i32 0, i32 1
  store i32 2, i32* %attr3, align 4
  %attr4 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr5 = getelementptr inbounds %Point, %Point* %attr4, i32 0, i32 0
  store i32 5, i32* %attr5, align 4
  %attr6 = getelementptr inbounds %Rect, %Rect* %r, i32 0, i32 1
  %attr7 = getelementptr inbounds %Point, %Point* %attr6, i32 0, i32 1
  store i32 8, i32* %attr7, align 4
  %c = alloca %Rect, align 8
  %r8 = load %Rect, %Rect* %r, align 4
  store %Rect %r8, %Rect* %c, align 4
  %c9 = load %Rect, %Rect* %c, align 4
  %0 = call i32 @size(%Rect %c9)
  ret i32 %0
}
```

