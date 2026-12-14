# builtins ucg

## 001 — dungeon: floor14a

```ucg
proto strlen(s i8[]) u64
proto write(fd i32, ptr i8[], len u64) i64
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare n i32
    t0 = array "dungeon"
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    n = t2
    t3 = array "hi\n"
    t4 = call write(1 i32, t3, 3 u64)
    t5 = array "length: %d\n"
    t6 = load n
    t7 = call printf(t5, t6)
    return 0 i32
end
```

