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
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [13 x i8] c"Fresh start\0A\00"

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
  %floor = alloca i32, align 4
  store i32 1, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %0 = icmp eq i32 %floor1, 1
  br i1 %0, label %then, label %end

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.1, i32 0, i32 0))
  br label %end

end:                                              ; preds = %then, %entry
  ret i32 0
}
```

## 008 — if: if-else: alive or dead check

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [15 x i8] c"Hero is alive\0A\00"
@str.2 = private global [17 x i8] c"Hero has fallen\0A\00"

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
  %hp = alloca i32, align 4
  store i32 0, i32* %hp, align 4
  %hp1 = load i32, i32* %hp, align 4
  %0 = icmp sgt i32 %hp1, 0
  br i1 %0, label %then, label %else

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.1, i32 0, i32 0))
  br label %end

else:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.2, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then
  ret i32 0
}
```

## 009 — if: if-elif-else: floor difficulty rating

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [6 x i8] c"Easy\0A\00"
@str.2 = private global [8 x i8] c"Normal\0A\00"
@str.3 = private global [6 x i8] c"Hard\0A\00"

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
  %floor = alloca i32, align 4
  store i32 6, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %0 = icmp slt i32 %floor1, 3
  br i1 %0, label %then, label %elif

then:                                             ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.1, i32 0, i32 0))
  br label %end

elif:                                             ; preds = %entry
  %floor2 = load i32, i32* %floor, align 4
  %1 = icmp slt i32 %floor2, 7
  br i1 %1, label %then3, label %else

then3:                                            ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str.2, i32 0, i32 0))
  br label %end

else:                                             ; preds = %elif
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.3, i32 0, i32 0))
  br label %end

end:                                              ; preds = %else, %then3, %then
  ret i32 0
}
```

## 010 — function: void fn: announce dungeon floor

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [20 x i8] c"=== Entering floor \00"
@str.2 = private global [6 x i8] c" ===\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [7 x i8] c"BOSS: \00"
@str.4 = private global [11 x i8] c" appears!\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@str.5 = private global [14 x i8] c"The Lich King\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define void @announce_floor(i32 %0) {
entry:
  %floor = alloca i32, align 4
  store i32 %0, i32* %floor, align 4
  %floor1 = load i32, i32* %floor, align 4
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([20 x i8], [20 x i8]* @str.1, i32 0, i32 0), i32 %floor1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([20 x i8], [20 x i8]* @str.1, i32 0, i32 0), i32 %floor1, i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define void @announce_boss(i8* %0) {
entry:
  %name = alloca i8*, align 8
  store i8* %0, i8** %name, align 8
  %name1 = load i8*, i8** %name, align 8
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.4, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @str.3, i32 0, i32 0), i8* %name1, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret void
}

define i32 @main() {
entry:
  call void @announce_floor(i32 1)
  call void @announce_floor(i32 5)
  call void @announce_boss(i8* getelementptr inbounds ([14 x i8], [14 x i8]* @str.5, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 011 — function: fn with return value + single-line fns

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [16 x i8] c"Floor 3 bonus: \00"
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [16 x i8] c"Hero alive:    \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.5 = private global [16 x i8] c"Boss floor:    \00"
@str.6 = private global [2 x i8] c"\0A\00"
@4 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@5 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@6 = private unnamed_addr constant [6 x i8] c"False\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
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
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.1, i32 0, i32 0), i32 %bonus1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.1, i32 0, i32 0), i32 %bonus1, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %6 = call i1 @is_alive(i32 80)
  %7 = select i1 %6, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.3, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.3, i32 0, i32 0), i8* %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  %13 = call i1 @is_boss_floor(i32 10)
  %14 = select i1 %13, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @6, i32 0, i32 0)
  %15 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.5, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  %16 = add i32 %15, 1
  %17 = sext i32 %16 to i64
  %18 = call i8* @malloc(i64 %17)
  %19 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %18, i64 %17, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @4, i32 0, i32 0), i8* getelementptr inbounds ([16 x i8], [16 x i8]* @str.5, i32 0, i32 0), i8* %14, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  call void @io.out(i8* %18)
  call void @free(i8* %18)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 012 — function: multi-fn: clamp, damage, is_dead

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [11 x i8] c"Orc takes \00"
@str.2 = private global [9 x i8] c" damage\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%d%s\00", align 1
@str.3 = private global [11 x i8] c"Orc dead: \00"
@str.4 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%s%s\00", align 1
@2 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@3 = private unnamed_addr constant [6 x i8] c"False\00", align 1

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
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
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.1, i32 0, i32 0), i32 %d1, i8* getelementptr inbounds ([9 x i8], [9 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  %d2 = load i32, i32* %d, align 4
  %6 = sub i32 %d2, 60
  %7 = call i1 @is_dead(i32 %6)
  %8 = select i1 %7, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @2, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @3, i32 0, i32 0)
  %9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  %10 = add i32 %9, 1
  %11 = sext i32 %10 to i64
  %12 = call i8* @malloc(i64 %11)
  %13 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %12, i64 %11, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0), i8* %8, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.4, i32 0, i32 0))
  call void @io.out(i8* %12)
  call void @free(i8* %12)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 013 — function: value parameters: take_damage

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %result1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %result1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 014 — function: a bare return in a void function

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [15 x i8] c"floor cleared\0A\00"
@str.2 = private global [6 x i8] c"down\0A\00"
@str.3 = private global [10 x i8] c"still up\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define void @announce() {
entry:
  call void @io.out(i8* getelementptr inbounds ([15 x i8], [15 x i8]* @str.1, i32 0, i32 0))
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
  call void @io.out(i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.2, i32 0, i32 0))
  ret void

end:                                              ; preds = %entry
  call void @io.out(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.3, i32 0, i32 0))
  ret void
}

define i32 @main() {
entry:
  call void @announce()
  call void @guard(i32 0)
  call void @guard(i32 5)
  ret i32 0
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
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [4 x i8] c"hi\0A\00"

declare i32 @dprintf(i32, i8*, ...)

define void @io.out(i8* %0) {
entry:
  %text = alloca i8*, align 8
  store i8* %0, i8** %text, align 8
  %text1 = load i8*, i8** %text, align 8
  %1 = call i32 (i32, i8*, ...) @dprintf(i32 1, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i8* %text1)
  ret void
}

define void @greet() {
entry:
  call void @io.out(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0))
  ret void
}

define i32 @main() {
entry:
  call void @greet()
  ret i32 0
}
```

## 019 — literal: char literals: declare, print, escapes, in a function

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [1 x i8] zeroinitializer
@str.2 = private global [2 x i8] c"\0A\00"
@0 = private unnamed_addr constant [7 x i8] c"%s%c%s\00", align 1
@str.3 = private global [3 x i8] c"!\0A\00"
@str.4 = private global [1 x i8] zeroinitializer
@str.5 = private global [2 x i8] c"\0A\00"
@1 = private unnamed_addr constant [7 x i8] c"%s%c%s\00", align 1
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
  %1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  %2 = add i32 %1, 1
  %3 = sext i32 %2 to i64
  %4 = call i8* @malloc(i64 %3)
  %5 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %4, i64 %3, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.1, i32 0, i32 0), i32 %0, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %4)
  call void @free(i8* %4)
  call void @io.out(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.3, i32 0, i32 0))
  %6 = call i8 @grade()
  %7 = sext i8 %6 to i32
  %8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  %9 = add i32 %8, 1
  %10 = sext i32 %9 to i64
  %11 = call i8* @malloc(i64 %10)
  %12 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %11, i64 %10, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @1, i32 0, i32 0), i8* getelementptr inbounds ([1 x i8], [1 x i8]* @str.4, i32 0, i32 0), i32 %7, i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.5, i32 0, i32 0))
  call void @io.out(i8* %11)
  call void @free(i8* %11)
  call void @io.out(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.6, i32 0, i32 0))
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
```

## 020 — loop: basic while: count enemy kills

```llvm
@str = private global [3 x i8] c"%s\00"
@str.1 = private global [2 x i8] c"<\00"
@str.2 = private global [3 x i8] c">\0A\00"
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
  %2 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  %3 = add i32 %2, 1
  %4 = sext i32 %3 to i64
  %5 = call i8* @malloc(i64 %4)
  %6 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %5, i64 %4, i8* getelementptr inbounds ([7 x i8], [7 x i8]* @0, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0), i32 %kills3, i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.2, i32 0, i32 0))
  call void @io.out(i8* %5)
  call void @free(i8* %5)
  ret i32 0
}

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i8* @malloc(i64)

declare void @free(i8*)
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
@str = private global [5 x i8] c"%.*s\00"

declare i32 @dprintf(i32, i8*, ...)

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
  %3 = call i32 (i32, i8*, ...) @dprintf(i32 %fd1, i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str, i32 0, i32 0), i32 %size2, i8* %data3)
  ret void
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
```

## 127 — lexer: a newline inside a string is an error, join two strings instead

```llvm
```

## 128 — operator: calling .clean() yourself is rejected

```llvm
```

## 129 — structs: method called on the type

```llvm
```

## 130 — struct: from a struct that doesn't exist

```llvm
```

## 131 — ref: a reference function must return a reference, not a bare value

```llvm
```

## 132 — struct: an unknown type as a parameter

```llvm
```

