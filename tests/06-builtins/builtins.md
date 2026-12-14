# 06-builtins

## index

- 001 — sizeof: types, values, structs and template parameters
- 002 — typeof: the type name as text, also in a template

---

## 001 — sizeof: types, values, structs and template parameters

```ura
proto printf(fmt i8[], ...) i32

struct P:
    a i32
    b i64

template<T>:
    fn size() u64:
        return sizeof(T)

fn main() i32:
    x i16
    printf("%lu %lu %lu %lu\n", sizeof(i8), sizeof(i64), sizeof(P), sizeof(x))
    printf("%lu %lu %lu\n", size<i16>(), size<P>(), size<i32[]>())
    return 0
```

---

## 002 — typeof: the type name as text, also in a template

```ura
proto printf(fmt i8[], ...) i32

struct P:
    a i32

template<T>:
    fn name() i8[]:
        return typeof(T)

fn main() i32:
    x i16
    p P
    ps P[]
    printf("%s %s %s %s\n", typeof(x), typeof(P), typeof(p), typeof(ps))
    printf("%s %s %s\n", typeof(i32[]), typeof(1 as u8), name<f64>())
    return 0
```

