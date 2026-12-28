# lang/libc

## index

- 001 — dungeon: floor14a

---

## 001 — dungeon: floor14a

```ura
// stdout: hi
// stdout: length: 7
// expect: 0
// dungeon/floor14a.ura
proto strlen(s i8[]) u64
proto write(fd i32, ptr i8[], len u64) i64
proto printf(fmt i8[], ...) i32

fn main() i32:
    n i32 = strlen("dungeon") as i32
    write(1, "hi\n", 3)
    printf("length: %d\n", n)
    return 0
```

