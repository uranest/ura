# builtins llvm

## 001 — dungeon: floor14a

```llvm
declare i64 @strlen(i8*)

declare i64 @write(i32, i8*, i64)

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %n = alloca i32, align 4
  %0 = alloca [8 x i8], align 1
  %1 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 0
  store i8 100, i8* %1, align 1
  %2 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 1
  store i8 117, i8* %2, align 1
  %3 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 2
  store i8 110, i8* %3, align 1
  %4 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 3
  store i8 103, i8* %4, align 1
  %5 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 4
  store i8 101, i8* %5, align 1
  %6 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 5
  store i8 111, i8* %6, align 1
  %7 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 6
  store i8 110, i8* %7, align 1
  %8 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 7
  store i8 0, i8* %8, align 1
  %9 = getelementptr inbounds [8 x i8], [8 x i8]* %0, i32 0, i32 0
  %10 = call i64 @strlen(i8* %9)
  %11 = trunc i64 %10 to i32
  store i32 %11, i32* %n, align 4
  %12 = alloca [4 x i8], align 1
  %13 = getelementptr inbounds [4 x i8], [4 x i8]* %12, i32 0, i32 0
  store i8 104, i8* %13, align 1
  %14 = getelementptr inbounds [4 x i8], [4 x i8]* %12, i32 0, i32 1
  store i8 105, i8* %14, align 1
  %15 = getelementptr inbounds [4 x i8], [4 x i8]* %12, i32 0, i32 2
  store i8 10, i8* %15, align 1
  %16 = getelementptr inbounds [4 x i8], [4 x i8]* %12, i32 0, i32 3
  store i8 0, i8* %16, align 1
  %17 = getelementptr inbounds [4 x i8], [4 x i8]* %12, i32 0, i32 0
  %18 = call i64 @write(i32 1, i8* %17, i64 3)
  %19 = alloca [12 x i8], align 1
  %20 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 0
  store i8 108, i8* %20, align 1
  %21 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 1
  store i8 101, i8* %21, align 1
  %22 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 2
  store i8 110, i8* %22, align 1
  %23 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 3
  store i8 103, i8* %23, align 1
  %24 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 4
  store i8 116, i8* %24, align 1
  %25 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 5
  store i8 104, i8* %25, align 1
  %26 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 6
  store i8 58, i8* %26, align 1
  %27 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 7
  store i8 32, i8* %27, align 1
  %28 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 8
  store i8 37, i8* %28, align 1
  %29 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 9
  store i8 100, i8* %29, align 1
  %30 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 10
  store i8 10, i8* %30, align 1
  %31 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 11
  store i8 0, i8* %31, align 1
  %32 = getelementptr inbounds [12 x i8], [12 x i8]* %19, i32 0, i32 0
  %n1 = load i32, i32* %n, align 4
  %33 = call i32 (i8*, ...) @printf(i8* %32, i32 %n1)
  ret i32 0
}
```

