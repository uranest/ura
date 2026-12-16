# m12 llvm ir

## 001 — nullable: comparing a never-null value to null is rejected

```stderr
error: 's1' is never null, so this comparison is always the same
at test.ura:6:8
  |
6 |     if s1 != null:
  |        ^^
error: aborting due to 1 error
1
```

## 002 — nullable: a char[] (C string) can be null, an i32 can't

```stderr
error: 'i32' can't be null
at test.ura:8:13
  |
8 |     n i32 = null
  |             ^^^^
help: null fits a ref (&T) or an array (T[])
error: aborting due to 1 error
1
```

