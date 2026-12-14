# builtins llvm

## 001 — dungeon: floor14a

```llvm
@str = private global [8 x i8] c"dungeon\00"
@str.1 = private global [4 x i8] c"hi\0A\00"
@str.2 = private global [12 x i8] c"length: %d\0A\00"

declare i64 @strlen(i8*)

declare i64 @write(i32, i8*, i64)

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %n = alloca i32, align 4
  %0 = call i64 @strlen(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @str, i32 0, i32 0))
  %1 = trunc i64 %0 to i32
  store i32 %1, i32* %n, align 4
  %2 = call i64 @write(i32 1, i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str.1, i32 0, i32 0), i64 3)
  %n1 = load i32, i32* %n, align 4
  %3 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([12 x i8], [12 x i8]* @str.2, i32 0, i32 0), i32 %n1)
  ret i32 0
}
```

