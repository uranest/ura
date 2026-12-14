# m07

## index

- 027 — operator: + on two structs through &T params
- 028 — operator: a chain of + uses the result as a temporary
- 029 — operator: == and != return bool
- 030 — operator: += changes the left struct
- 031 — operator: the right operand may be another type
- 032 — operator: overloads are picked by the right operand type
- 033 — operator: < and >= on structs
- 034 — operator: used on ref parameters
- 035 — operator: a struct without the operator is an error
- 036 — operator: the right operand type must match
- 037 — operator: an operator inside a struct is an error
- 038 — operator: missing the operator symbol
- 039 — operator: += needs its own operator
- 050 — operator: an undeclared right operand reports one error

---

## 027 — operator: + on two structs through &T params

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 028 — operator: a chain of + uses the result as a temporary

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b + a + b
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 029 — operator: == and != return bool

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator == (left &Vec, right &Vec) bool:
    return left.x == right.x and left.y == right.y

operator != (left &Vec, right &Vec) bool:
    return left.x != right.x or left.y != right.y

fn main() i32:
    a Vec
    b Vec
    a.x = 1
    b.x = 1
    if a == b:
        printf("equal\n")
    b.y = 5
    if a != b:
        printf("different\n")
    return 0
```

---

## 030 — operator: += changes the left struct

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator += (left &Vec, right &Vec):
    left.x = left.x + right.x
    left.y = left.y + right.y

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    a += b
    a += b
    printf("%d %d\n", a.x, a.y)
    return 0
```

---

## 031 — operator: the right operand may be another type

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator * (left &Vec, n i32) Vec:
    r Vec
    r.x = left.x * n
    r.y = left.y * n
    return r

fn main() i32:
    a Vec
    a.x = 3
    a.y = 4
    c Vec = a * 5
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 032 — operator: overloads are picked by the right operand type

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

operator + (left &Vec, n i32) Vec:
    r Vec
    r.x = left.x + n
    r.y = left.y + n
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b
    d Vec = a + 100
    printf("%d %d | %d %d\n", c.x, c.y, d.x, d.y)
    return 0
```

---

## 033 — operator: < and >= on structs

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator < (left &Vec, right &Vec) bool:
    return left.x < right.x

operator >= (left &Vec, right &Vec) bool:
    return left.x >= right.x

fn main() i32:
    a Vec
    b Vec
    a.x = 1
    b.x = 2
    if a < b:
        printf("less\n")
    if a >= b:
        printf("not reached\n")
    return 0
```

---

## 034 — operator: used on ref parameters

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn sum(a &Vec, b &Vec) i32:
    c Vec = a + b
    return c.x + c.y

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    printf("%d\n", sum(&a, &b))
    return 0
```

---

## 035 — operator: a struct without the operator is an error

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

fn main() i32:
    a Vec
    b Vec
    c Vec = a + b
    return 0
```

---

## 036 — operator: the right operand type must match

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    c Vec = a + 1
    return 0
```

---

## 037 — operator: an operator inside a struct is an error

```ura
struct Vec:
    x i32
    operator + (left &Vec, right &Vec) Vec:
        return left

fn main() i32:
    return 0
```

---

## 038 — operator: missing the operator symbol

```ura
struct Vec:
    x i32

operator (left &Vec) Vec:
    return left

fn main() i32:
    return 0
```

---

## 039 — operator: += needs its own operator

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator == (left &Vec, right &Vec) bool:
    return left.x == right.x

fn main() i32:
    a Vec
    b Vec
    a += b
    return 0
```

---

## 050 — operator: an undeclared right operand reports one error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator + (left &Range, right &Range) Range:
    return left

fn main() i32:
    r Range = create(0, 3)
    c Range = r + zz
    return 0
```

