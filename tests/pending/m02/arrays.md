# m02

## index

- 016 — ref: write through a ref
- 017 — ref: read through a ref, then write
- 018 — ref: compound assignment through a ref
- 019 — ref: swap with ref parameters
- 020 — ref: a ref parameter changes the caller
- 021 — ref: p1 = p2 copies the value
- 022 — ref: p1 = &p2 rebinds
- 023 — ref: pass a ref parameter on to another function
- 024 — ref: a ref to a bool
- 025 — ref: a ref in a loop
- 026 — ref: take the address of a variable
- 033 — crazy: isNullable on array elements and chars
- 035 — crazy: a ref to an array element
- 042 — crazy: print a number in hex with as
- 043 — crazy: a string builder on a global buffer
- 044 — crazy: filter with as bool, not and isNullable

---

## 016 — ref: write through a ref

```ura
// stdout: a = 12
// expect: 12
use "@/core"
proto printf(fmt i8[], ...) i32

fn main() i32:
    a i32 = 10
    p &i32 = &a
    p = 12
    printf("a = %d\n", a)
    return a
```

---

## 017 — ref: read through a ref, then write

```ura
// stdout: p = 10, a = 15
// expect: 15
use "@/core"
proto printf(fmt i8[], ...) i32

fn main() i32:
    a i32 = 10
    p &i32 = &a
    printf("p = %d, ", p)
    p = p + 5
    printf("a = %d\n", a)
    return a
```

---

## 018 — ref: compound assignment through a ref

```ura
// expect: 24
use "@/core"
fn main() i32:
    a i32 = 10
    p &i32 = &a
    p += 2
    p *= 2
    return a
```

---

## 019 — ref: swap with ref parameters

```ura
// stdout: a = 2, b = 1
// expect: 21
use "@/core"
proto printf(fmt i8[], ...) i32

fn swap(x &i32, y &i32):
    t i32 = x
    x = y
    y = t

fn main() i32:
    a i32 = 1
    b i32 = 2
    swap(&a, &b)
    printf("a = %d, b = %d\n", a, b)
    return a * 10 + b
```

---

## 020 — ref: a ref parameter changes the caller

```ura
// expect: 3
use "@/core"
fn inc(c &i32):
    c += 1

fn main() i32:
    n i32 = 0
    inc(&n)
    inc(&n)
    inc(&n)
    return n
```

---

## 021 — ref: p1 = p2 copies the value

```ura
use "@/core"
proto printf(fmt i8[], ...) i32

fn main() i32:
    a i32 = 1
    b i32 = 2
    p1 &i32 = &a
    p2 &i32 = &b
    p1 = p2
    printf("a = %d, b = %d\n", a, b)
    return a
```

---

## 022 — ref: p1 = &p2 rebinds

```ura
// stdout: a = 1, b = 9
// expect: 9
use "@/core"
proto printf(fmt i8[], ...) i32

fn main() i32:
    a i32 = 1
    b i32 = 2
    p1 &i32 = &a
    p2 &i32 = &b
    p1 = &p2
    p1 = 9
    printf("a = %d, b = %d\n", a, b)
    return b
```

---

## 023 — ref: pass a ref parameter on to another function

```ura
// expect: 2
use "@/core"
fn add_one(p &i32):
    p += 1

fn add_two(p &i32):
    add_one(&p)
    add_one(&p)

fn main() i32:
    a i32 = 0
    add_two(&a)
    return a
```

---

## 024 — ref: a ref to a bool

```ura
// expect: 1
use "@/core"
fn main() i32:
    b bool = False
    p &bool = &b
    p = True
    if b:
        return 1
    return 0
```

---

## 025 — ref: a ref in a loop

```ura
// stdout: 1 2 3 4 5
// expect: 15
use "@/core"
proto printf(fmt i8[], ...) i32

fn main() i32:
    total i32 = 0
    p &i32 = &total
    i i32 = 1
    while i <= 5:
        printf("%d ", i)
        p += i
        i += 1
    printf("\n")
    return total
```

---

## 026 — ref: take the address of a variable

```ura
use "@/core"
fn main() i32:
    a i32 = 10
    p &i32 = &a
    return 0
```

---

## 033 — crazy: isNullable on array elements and chars

```ura
// expect: 33   (3 zeros * 10, plus 1, plus 2)
use "@/core"
fn count_zero(a i32[], n i32) i32:
    c i32 = 0
    i i32 = 0
    while i < n:
        if isZero(a[i]): c += 1
        i += 1
    return c

fn main() i32:
    a i32[] = [0, 5, 0, 0, 7]
    s i8[] = "ab"
    r i32 = count_zero(a, 5) * 10
    if isZero(s[2]): r += 1
    if !isZero(s[0]): r += 2
    return r
```

---

## 035 — crazy: a ref to an array element

```ura
// expect: 92   (10 + 22 + 60)
use "@/core"
fn inc(p &i32):
    p += 1

fn main() i32:
    a i32[] = [10, 20, 30]
    inc(&a[1])
    inc(&a[1])
    p &i32 = &a[2]
    p *= 2
    return a[0] + a[1] + a[2]
```

---

## 042 — crazy: print a number in hex with as

```ura
// stdout: 0000beef
// expect: 98   ('b')
use "@/core"
proto printf(fmt i8[], ...) i32

fn hex_digit(n i32) char:
    if n < 10: return (('0' as i32) + n) as char
    return (('a' as i32) + n - 10) as char

fn to_hex(n i32, out i8[]):
    i i32 = 7
    while i >= 0:
        out[i] = hex_digit(n % 16)
        n /= 16
        i -= 1
    out[8] = '\0'

buf i8[] = "........."
to_hex(48879, buf)
printf("%s\n", buf)
return buf[4] as i32
```

---

## 043 — crazy: a string builder on a global buffer

```ura
// stdout: x=1234, y=7
// expect: 12
use "@/core"
proto printf(fmt i8[], ...) i32

out i8[] = "                                "
len i32 = 0

fn put(c char):
    out[len] = c
    len += 1

fn put_num(n i32):
    if n >= 10: put_num(n / 10)
    put((('0' as i32) + n % 10) as char)

fn put_str(s i8[]):
    i i32 = 0
    while s[i] != '\0':
        put(s[i])
        i += 1

put_str("x=")
put_num(1234)
put_str(", y=")
put_num(7)
put('\0')
printf("%s\n", out)
return len
```

---

## 044 — crazy: filter with as bool, not and isNullable

```ura
// expect: 42   (4 odd, 2 even, zeros skipped)
use "@/core"
fn count_if(a i32[], n i32, odd bool) i32:
    c i32 = 0
    i i32 = 0
    while i < n:
        is_odd bool = (a[i] % 2) as bool
        if is_odd == odd and not isZero(a[i]): c += 1
        i += 1
    return c

a i32[] = [0, 1, 2, 3, 4, 5, -3, 0]
return count_if(a, 8, True) * 10 + count_if(a, 8, False)
```
