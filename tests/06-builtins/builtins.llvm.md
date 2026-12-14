# builtins llvm

## 001 — sizeof: types, values, structs and template parameters

```llvm
%P = type { i32, i64 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  store i16 0, i16* %x, align 2
  %0 = alloca [17 x i8], align 1
  %1 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 1
  store i8 108, i8* %2, align 1
  %3 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 2
  store i8 117, i8* %3, align 1
  %4 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 3
  store i8 32, i8* %4, align 1
  %5 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 4
  store i8 37, i8* %5, align 1
  %6 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 5
  store i8 108, i8* %6, align 1
  %7 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 6
  store i8 117, i8* %7, align 1
  %8 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 7
  store i8 32, i8* %8, align 1
  %9 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 8
  store i8 37, i8* %9, align 1
  %10 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 9
  store i8 108, i8* %10, align 1
  %11 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 10
  store i8 117, i8* %11, align 1
  %12 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 11
  store i8 32, i8* %12, align 1
  %13 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 12
  store i8 37, i8* %13, align 1
  %14 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 13
  store i8 108, i8* %14, align 1
  %15 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 14
  store i8 117, i8* %15, align 1
  %16 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 15
  store i8 10, i8* %16, align 1
  %17 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 16
  store i8 0, i8* %17, align 1
  %18 = getelementptr inbounds [17 x i8], [17 x i8]* %0, i32 0, i32 0
  %19 = call i32 (i8*, ...) @printf(i8* %18, i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i64 ptrtoint (%P* getelementptr (%P, %P* null, i32 1) to i64), i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64))
  %20 = alloca [13 x i8], align 1
  %21 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 0
  store i8 37, i8* %21, align 1
  %22 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 1
  store i8 108, i8* %22, align 1
  %23 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 2
  store i8 117, i8* %23, align 1
  %24 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 3
  store i8 32, i8* %24, align 1
  %25 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 4
  store i8 37, i8* %25, align 1
  %26 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 5
  store i8 108, i8* %26, align 1
  %27 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 6
  store i8 117, i8* %27, align 1
  %28 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 7
  store i8 32, i8* %28, align 1
  %29 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 8
  store i8 37, i8* %29, align 1
  %30 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 9
  store i8 108, i8* %30, align 1
  %31 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 10
  store i8 117, i8* %31, align 1
  %32 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 11
  store i8 10, i8* %32, align 1
  %33 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 12
  store i8 0, i8* %33, align 1
  %34 = getelementptr inbounds [13 x i8], [13 x i8]* %20, i32 0, i32 0
  %35 = call i64 @"size<i16>"()
  %36 = call i64 @"size<P>"()
  %37 = call i64 @"size<i32[]>"()
  %38 = call i32 (i8*, ...) @printf(i8* %34, i64 %35, i64 %36, i64 %37)
  ret i32 0
}

define i64 @"size<i16>"() {
entry:
  ret i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64)
}

define i64 @"size<P>"() {
entry:
  ret i64 ptrtoint (%P* getelementptr (%P, %P* null, i32 1) to i64)
}

define i64 @"size<i32[]>"() {
entry:
  ret i64 ptrtoint (i1** getelementptr (i1*, i1** null, i32 1) to i64)
}
```

## 002 — typeof: the type name as text, also in a template

```llvm
%P = type { i32 }

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  store i16 0, i16* %x, align 2
  %p = alloca %P, align 8
  store %P zeroinitializer, %P* %p, align 4
  %ps = alloca %P*, align 8
  store %P* null, %P** %ps, align 8
  %0 = alloca [13 x i8], align 1
  %1 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 0
  store i8 37, i8* %1, align 1
  %2 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 1
  store i8 115, i8* %2, align 1
  %3 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 2
  store i8 32, i8* %3, align 1
  %4 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 3
  store i8 37, i8* %4, align 1
  %5 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 4
  store i8 115, i8* %5, align 1
  %6 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 5
  store i8 32, i8* %6, align 1
  %7 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 6
  store i8 37, i8* %7, align 1
  %8 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 7
  store i8 115, i8* %8, align 1
  %9 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 8
  store i8 32, i8* %9, align 1
  %10 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 9
  store i8 37, i8* %10, align 1
  %11 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 10
  store i8 115, i8* %11, align 1
  %12 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 11
  store i8 10, i8* %12, align 1
  %13 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 12
  store i8 0, i8* %13, align 1
  %14 = getelementptr inbounds [13 x i8], [13 x i8]* %0, i32 0, i32 0
  %15 = alloca [4 x i8], align 1
  %16 = getelementptr inbounds [4 x i8], [4 x i8]* %15, i32 0, i32 0
  store i8 105, i8* %16, align 1
  %17 = getelementptr inbounds [4 x i8], [4 x i8]* %15, i32 0, i32 1
  store i8 49, i8* %17, align 1
  %18 = getelementptr inbounds [4 x i8], [4 x i8]* %15, i32 0, i32 2
  store i8 54, i8* %18, align 1
  %19 = getelementptr inbounds [4 x i8], [4 x i8]* %15, i32 0, i32 3
  store i8 0, i8* %19, align 1
  %20 = getelementptr inbounds [4 x i8], [4 x i8]* %15, i32 0, i32 0
  %21 = alloca [2 x i8], align 1
  %22 = getelementptr inbounds [2 x i8], [2 x i8]* %21, i32 0, i32 0
  store i8 80, i8* %22, align 1
  %23 = getelementptr inbounds [2 x i8], [2 x i8]* %21, i32 0, i32 1
  store i8 0, i8* %23, align 1
  %24 = getelementptr inbounds [2 x i8], [2 x i8]* %21, i32 0, i32 0
  %25 = alloca [2 x i8], align 1
  %26 = getelementptr inbounds [2 x i8], [2 x i8]* %25, i32 0, i32 0
  store i8 80, i8* %26, align 1
  %27 = getelementptr inbounds [2 x i8], [2 x i8]* %25, i32 0, i32 1
  store i8 0, i8* %27, align 1
  %28 = getelementptr inbounds [2 x i8], [2 x i8]* %25, i32 0, i32 0
  %29 = alloca [4 x i8], align 1
  %30 = getelementptr inbounds [4 x i8], [4 x i8]* %29, i32 0, i32 0
  store i8 80, i8* %30, align 1
  %31 = getelementptr inbounds [4 x i8], [4 x i8]* %29, i32 0, i32 1
  store i8 91, i8* %31, align 1
  %32 = getelementptr inbounds [4 x i8], [4 x i8]* %29, i32 0, i32 2
  store i8 93, i8* %32, align 1
  %33 = getelementptr inbounds [4 x i8], [4 x i8]* %29, i32 0, i32 3
  store i8 0, i8* %33, align 1
  %34 = getelementptr inbounds [4 x i8], [4 x i8]* %29, i32 0, i32 0
  %35 = call i32 (i8*, ...) @printf(i8* %14, i8* %20, i8* %24, i8* %28, i8* %34)
  %36 = alloca [10 x i8], align 1
  %37 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 0
  store i8 37, i8* %37, align 1
  %38 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 1
  store i8 115, i8* %38, align 1
  %39 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 2
  store i8 32, i8* %39, align 1
  %40 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 3
  store i8 37, i8* %40, align 1
  %41 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 4
  store i8 115, i8* %41, align 1
  %42 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 5
  store i8 32, i8* %42, align 1
  %43 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 6
  store i8 37, i8* %43, align 1
  %44 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 7
  store i8 115, i8* %44, align 1
  %45 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 8
  store i8 10, i8* %45, align 1
  %46 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 9
  store i8 0, i8* %46, align 1
  %47 = getelementptr inbounds [10 x i8], [10 x i8]* %36, i32 0, i32 0
  %48 = alloca [6 x i8], align 1
  %49 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 0
  store i8 105, i8* %49, align 1
  %50 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 1
  store i8 51, i8* %50, align 1
  %51 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 2
  store i8 50, i8* %51, align 1
  %52 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 3
  store i8 91, i8* %52, align 1
  %53 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 4
  store i8 93, i8* %53, align 1
  %54 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 5
  store i8 0, i8* %54, align 1
  %55 = getelementptr inbounds [6 x i8], [6 x i8]* %48, i32 0, i32 0
  %56 = alloca [3 x i8], align 1
  %57 = getelementptr inbounds [3 x i8], [3 x i8]* %56, i32 0, i32 0
  store i8 117, i8* %57, align 1
  %58 = getelementptr inbounds [3 x i8], [3 x i8]* %56, i32 0, i32 1
  store i8 56, i8* %58, align 1
  %59 = getelementptr inbounds [3 x i8], [3 x i8]* %56, i32 0, i32 2
  store i8 0, i8* %59, align 1
  %60 = getelementptr inbounds [3 x i8], [3 x i8]* %56, i32 0, i32 0
  %61 = call i8* @"name<f64>"()
  %62 = call i32 (i8*, ...) @printf(i8* %47, i8* %55, i8* %60, i8* %61)
  ret i32 0
}

define i8* @"name<f64>"() {
entry:
  %0 = alloca [4 x i8], align 1
  %1 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  store i8 102, i8* %1, align 1
  %2 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 1
  store i8 54, i8* %2, align 1
  %3 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 2
  store i8 52, i8* %3, align 1
  %4 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 3
  store i8 0, i8* %4, align 1
  %5 = getelementptr inbounds [4 x i8], [4 x i8]* %0, i32 0, i32 0
  ret i8* %5
}
```

