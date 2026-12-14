# builtins llvm

## 001 — sizeof: types, values, structs and template parameters

```llvm
%P = type { i32, i64 }

@str = private global [17 x i8] c"%lu %lu %lu %lu\0A\00"
@str.1 = private global [13 x i8] c"%lu %lu %lu\0A\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  store i16 0, i16* %x, align 2
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str, i32 0, i32 0), i64 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i64), i64 ptrtoint (i64* getelementptr (i64, i64* null, i32 1) to i64), i64 ptrtoint (%P* getelementptr (%P, %P* null, i32 1) to i64), i64 ptrtoint (i16* getelementptr (i16, i16* null, i32 1) to i64))
  %1 = call i64 @"size<i16>"()
  %2 = call i64 @"size<P>"()
  %3 = call i64 @"size<i32[]>"()
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.1, i32 0, i32 0), i64 %1, i64 %2, i64 %3)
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

@str = private global [13 x i8] c"%s %s %s %s\0A\00"
@str.1 = private global [4 x i8] c"i16\00"
@str.2 = private global [2 x i8] c"P\00"
@str.3 = private global [2 x i8] c"P\00"
@str.4 = private global [4 x i8] c"P[]\00"
@str.5 = private global [10 x i8] c"%s %s %s\0A\00"
@str.6 = private global [6 x i8] c"i32[]\00"
@str.7 = private global [3 x i8] c"u8\00"
@str.8 = private global [4 x i8] c"f64\00"

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %x = alloca i16, align 2
  store i16 0, i16* %x, align 2
  %p = alloca %P, align 8
  store %P zeroinitializer, %P* %p, align 4
  %ps = alloca %P*, align 8
  store %P* null, %P** %ps, align 8
  %0 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.2, i32 0, i32 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.3, i32 0, i32 0), i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.4, i32 0, i32 0))
  %1 = call i8* @"name<f64>"()
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.5, i32 0, i32 0), i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.6, i32 0, i32 0), i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str.7, i32 0, i32 0), i8* %1)
  ret i32 0
}

define i8* @"name<f64>"() {
entry:
  ret i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.8, i32 0, i32 0)
}
```

