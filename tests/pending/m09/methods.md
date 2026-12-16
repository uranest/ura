# m09

## index

- 002 — method: calling a non-pub method with ::
- 003 — method: :: on a type that does not exist
- 007 — operator: adding two structs without an operator + overload
- 015 — operator: assigning a void result
- 016 — operator: a binary operator with mismatched scalar types
- 020 — operator: return unwinds every scope, and keeps the returned local
- 022 — operator: a temporary is destroyed at the end of its statement
- 024 — operator: bitwise operator overloads, and one returning a scalar
- 026 — operator: bitwise and shift overloads taking a ref parameter

---

## 002 — method: calling a non-pub method with ::

```ura
// error: 'Room::depth' needs a receiver; call it on a value, or declare it 'pub fn' to make it static
use "@/core"

struct Room:
    floor i32

    fn depth() i32:
        return self.floor

fn main() i32:
    io::out($"{Room::depth()}\n")
    return 0
```

---

## 003 — method: :: on a type that does not exist

```ura
// error: Unknown type 'Nope'
use "@/core"

fn main() i32:
    io::out($"{Nope::create()}\n")
    return 0
```

---

## 007 — operator: adding two structs without an operator + overload

```ura
// error: Struct Vec has no 'operator +' taking Vec; declare one inside the struct
use "@/core"
use "@/posix"

struct Vec:
    x i32
    y i32

fn main() i32:
    a Vec
    b Vec
    c Vec = a + b
    io::out($"{c.x}\n")
    return 0
```

---

## 015 — operator: assigning a void result

```ura
// error: Cannot assign void to Vec
use "@/core"

struct Vec:
    x i32

    fn show():
        io::out($"{self.x}\n")

fn main() i32:
    a Vec
    e Vec = a.show()
    return 0
```

---

## 016 — operator: a binary operator with mismatched scalar types

```ura
// error: Cannot use '+' with i32 and array
use "@/core"

fn main() i32:
    n i32 = 1
    s char[] = "hi"
    io::out($"{n + s}\n")
    return 0
```

---

## 020 — operator: return unwinds every scope, and keeps the returned local

```ura
// stdout: drop 10
// stdout: drop 1
// stdout: early 7
// stdout: g.id 99
// stdout: drop 99
// expect: 0
use "@/core"

struct Tag:
    id i32

    pub fn create(n i32) Tag:
        t Tag
        t.id = n
        return t

operator =(left &Tag, other &Tag) void:
    left.id = other.id

operator drop(value &Tag):
    io::out($"drop {value.id}\n")

fn early() i32:
    a Tag = Tag::create(1)
    if 1 < 2:
        b Tag = Tag::create(10)
        return 7
    return 0

fn giveback() Tag:
    t Tag = Tag::create(99)
    return t

fn main() i32:
    r i32 = early()
    io::out($"early {r}\n")
    g Tag = giveback()
    io::out($"g.id {g.id}\n")
    return 0
```

---

## 022 — operator: a temporary is destroyed at the end of its statement

```ura
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: DROP 1
// stdout: show 4
// stdout: DROP 4
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: DROP 3
// stdout: DROP 2
// stdout: DROP 1
// stdout: 3
// stdout: --
// stdout: 9
// stdout: DROP 9
// stdout: --
// stdout: 7
// stdout: end
// stdout: DROP 2
// stdout: DROP 1
// expect: 0
use "@/core"

struct Plain:
    x i32

    pub fn create(n i32) Plain:
        p Plain
        p.x = n
        return p

struct R:
    id i32

    pub fn create(n i32) R:
        r R
        r.id = n
        return r

    fn show():
        io::out($"show {self.id}\n")

operator =(left &R, other &R) void:
    left.id = other.id

operator +(left &R, other R) R:
    return R::create(left.id + other.id)

operator drop(value &R):
    io::out($"DROP {value.id}\n")

fn via_return(a R, b R) i32:
    return (a + b).id

fn main() i32:
    a R = R::create(1)
    b R = R::create(2)
    (a + b).show()
    io::out("--\n")
    io::out($"{(a + b).id}\n")
    io::out("--\n")
    // a chain makes two temporaries; both die, in reverse
    (a + b + a).show()
    io::out("--\n")
    i i32 = 0
    while i < 2:
        (a + b).show()
        i += 1
    io::out("--\n")
    // dropped before the ret, not after it
    io::out($"{via_return(a, b)}\n")
    io::out("--\n")
    io::out($"{R::create(9).id}\n")
    io::out("--\n")
    // a struct with no destructor is never recorded as a temporary
    io::out($"{Plain::create(7).x}\n")
    io::out("end\n")
    return 0
```

---

## 024 — operator: bitwise operator overloads, and one returning a scalar

```ura
// stdout: and 8  or 14  xor 6
// stdout: shl 48  shr 3
// stdout: dot 23
// expect: 0
use "@/core"

struct Flags:
    bits i32

    pub fn create(n i32) Flags:
        f Flags
        f.bits = n
        return f

operator &(left &Flags, other Flags) Flags:
    return Flags::create(left.bits & other.bits)

operator |(left &Flags, other Flags) Flags:
    return Flags::create(left.bits | other.bits)

operator ^(left &Flags, other Flags) Flags:
    return Flags::create(left.bits ^ other.bits)

operator <<(left &Flags, n i32) Flags:
    return Flags::create(left.bits << n)

operator >>(left &Flags, n i32) Flags:
    return Flags::create(left.bits >> n)

struct Vec2:
    x i32
    y i32

    pub fn create(a i32, b i32) Vec2:
        v Vec2
        v.x = a
        v.y = b
        return v

    // an overload may return something other than the struct

operator *(left &Vec2, other Vec2) i32:
    return left.x * other.x + left.y * other.y

fn main() i32:
    a Flags = Flags::create(12)
    b Flags = Flags::create(10)
    io::out($"and {(a & b).bits}  or {(a | b).bits}")
    io::out($"  xor {(a ^ b).bits}\n")
    io::out($"shl {(a << 2).bits}  shr {(a >> 2).bits}\n")

    p Vec2 = Vec2::create(2, 3)
    q Vec2 = Vec2::create(4, 5)
    io::out($"dot {p * q}\n")
    return 0
```

---

## 026 — operator: bitwise and shift overloads taking a ref parameter

```ura
// stdout: a & b:  8
// stdout: a | b:  14
// stdout: a ^ b:  6
// stdout: a << 2: 48
// stdout: a >> 1: 6
// expect: 0
use "@/core"

struct Flags:
    bits i32

operator = (left &Flags, n i32) void:
    left.bits = n

operator = (left &Flags, f &Flags) void:
    left.bits = f.bits

operator & (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits & f.bits
    return res

operator | (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits | f.bits
    return res

operator ^ (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits ^ f.bits
    return res

operator << (left &Flags, n i32) Flags:
    res Flags
    res.bits = left.bits << n
    return res

operator >> (left &Flags, n i32) Flags:
    res Flags
    res.bits = left.bits >> n
    return res

fn main() i32:
    a Flags
    a = 12

    b Flags
    b = 10

    band Flags = a & b
    io::out($"a & b:  {band.bits}\n")

    bor Flags = a | b
    io::out($"a | b:  {bor.bits}\n")

    bxor Flags = a ^ b
    io::out($"a ^ b:  {bxor.bits}\n")

    lsh Flags = a << 2
    io::out($"a << 2: {lsh.bits}\n")

    rsh Flags = a >> 1
    io::out($"a >> 1: {rsh.bits}\n")
    return 0
```
