# builtins ucg

## 001 — sizeof: types, values, structs and template parameters

```ucg
struct P(a i32, b i64)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare x i16
    t0 = array "%lu %lu %lu %lu\n"
    t1 = sizeof i8
    t2 = sizeof i64
    t3 = sizeof P
    t4 = sizeof i16
    t5 = call printf(t0, t1, t2, t3, t4)
    t6 = array "%lu %lu %lu\n"
    t7 = call size<i16>()
    t8 = call size<P>()
    t9 = call size<i32[]>()
    t10 = call printf(t6, t7, t8, t9)
    return 0 i32
end
fn size<i16>() u64:
    t0 = sizeof i16
    return t0
end
fn size<P>() u64:
    t0 = sizeof P
    return t0
end
fn size<i32[]>() u64:
    t0 = sizeof i32[]
    return t0
end
```

## 002 — typeof: the type name as text, also in a template

```ucg
struct P(a i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare x i16
    declare p P
    declare ps P[]
    t0 = array "%s %s %s %s\n"
    t1 = array "i16"
    t2 = array "P"
    t3 = array "P"
    t4 = array "P[]"
    t5 = call printf(t0, t1, t2, t3, t4)
    t6 = array "%s %s %s\n"
    t7 = array "i32[]"
    t8 = array "u8"
    t9 = call name<f64>()
    t10 = call printf(t6, t7, t8, t9)
    return 0 i32
end
fn name<f64>() i8[]:
    t0 = array "f64"
    return t0
end
```

