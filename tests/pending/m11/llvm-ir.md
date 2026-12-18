# m11 llvm ir

---

## 033 — operator: divide by zero prints file:line and exits 1

```llvm
@str = private unnamed_addr constant [33 x i8] c"runtime error: Division by zero\0A\00", align 1

define i32 @main() {
entry:
  %b = alloca i32, align 4
  %a = alloca i32, align 4
  %c = alloca i32, align 4
  store i32 0, i32* %b, align 4
  store i32 10, i32* %a, align 4
  store i32 0, i32* %c, align 4
  %"$a" = load i32, i32* %a, align 4
  %"$b" = load i32, i32* %b, align 4
  br label %if0

if0:                                              ; preds = %entry
  %EQ = icmp eq i32 %"$b", 0
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  %call.dprintf = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str, i32 0, i32 0))
  call void @exit(i32 1)
  br label %endif

endif:                                            ; preds = %if0.then, %if0
  %DIV = sdiv i32 %"$a", %"$b"
  store i32 %DIV, i32* %c, align 4
  ret i32 0
}

declare i32 @dprintf(i32, i8*, ...)

declare void @exit(i32)
```

---

## 034 — operator: f32 division by zero traps (not inf)

```llvm
@str = private unnamed_addr constant [33 x i8] c"runtime error: Division by zero\0A\00", align 1

define i32 @main() {
entry:
  %b = alloca float, align 4
  %a = alloca float, align 4
  %c = alloca float, align 4
  store float 0.000000e+00, float* %b, align 4
  store float 1.000000e+01, float* %a, align 4
  store float 0.000000e+00, float* %c, align 4
  %"$a" = load float, float* %a, align 4
  %"$b" = load float, float* %b, align 4
  br label %if0

if0:                                              ; preds = %entry
  %EQ = fcmp oeq float %"$b", 0.000000e+00
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  %call.dprintf = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str, i32 0, i32 0))
  call void @exit(i32 1)
  br label %endif

endif:                                            ; preds = %if0.then, %if0
  %DIV = fdiv float %"$a", %"$b"
  store float %DIV, float* %c, align 4
  ret i32 0
}

declare i32 @dprintf(i32, i8*, ...)

declare void @exit(i32)
```
