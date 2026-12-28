# errors/parser

## index

- 021 — array: 1D i32 array: literal, index read, indexed write
- 022 — array: variable index and element arithmetic
- 023 — array: arrays of bool, char, f32
- 024 — function: single ref param: buff hero hp
- 025 — function: swap two weapon damage values via refs
- 026 — function: refs used in expression, return result
- 027 — function: compound ref assign through in a loop
- 028 — function: ref-to-value: ref passing a where value is expected
- 029 — ref: basic ref: bind to hp, ref write through
- 030 — ref: aliasing: two refs to same hp, both see mutations
- 031 — ref: compound ref assignment through in a loop
- 032 — ref: separate refs to different vars: hp ref ref and mp
- 033 — ref: multiply and subtract through refs: f64 shield, pay mana
- 034 — ref: chain of compound mutations ref through a
- 035 — ref: reference in conditional
- 036 — ref: a ref reads correctly through every operator + as a by-value arg
- 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works
- 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)
- 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops
- 040 — ref: = ref rebinds the pointer, = value writes through the referent
- 041 — ref: ref a == ref a is identity true, ref a == ref b is false
- 067 — logic: a lone && shows '&&' in the error
- 068 — logic: a lone and shows 'and' in the error
- 081 — array: indexing a non-array
- 082 — array: non-integer index
- 083 — array: unknown member
- 104 — expressions: compound assign on chars
- 105 — expressions: negate a string
- 106 — refs: ref to a ref
- 107 — refs: missing type after &
- 108 — refs: initialized with a value
- 109 — refs: address of an address
- 110 — null: assigned to a value
- 111 — null: compared with a value
- 112 — null: address of null
- 113 — arrays: missing comma between elements
- 114 — ref: a ref declaration cannot be bound to a plain value
- 115 — ref: a non-nullable value cannot be compared to null
- 116 — format: storing $"..." in i8[] is rejected
- 117 — from: 'from' as a parameter name is an error, not a crash
- 118 — spec: ? needs a spec on the left
- 119 — spec: ? rejects a fallback of another type
- 120 — spec: ? rejects a later case with no value
- 121 — spec: operator ? is rejected
- 122 — spec: ? with nothing on the right is an error

---

## 021 — array: 1D i32 array: literal, index read, indexed write

```ura
// stdout: a[0]=10 a[1]=20 a[2]=30
// stdout: after a[1]=99: 99
// expect: 0
use "@/core"

fn main() i32:
    a i32[] = [10, 20, 30]
    io::out($"a[0]={a[0]} a[1]={a[1]} a[2]={a[2]}\n")
    a[1] = 99
    io::out($"after a[1]=99: {a[1]}\n")
    return 0
```

---

## 022 — array: variable index and element arithmetic

```ura
// stdout: a[i]=20 a[i-1]=15
// stdout: a[0]+a[3]=25
// expect: 0
use "@/core"

fn main() i32:
    a i32[] = [5, 10, 15, 20]
    i i32 = 3
    io::out($"a[i]={a[i]} a[i-1]={a[i - 1]}\n")
    io::out($"a[0]+a[3]={a[0] + a[3]}\n")
    return 0
```

---

## 023 — array: arrays of bool, char, f32

```ura
// stdout: b[0]=True c[1]=b f[2]=3.000000
// expect: 0
use "@/core"

fn main() i32:
    b bool[]  = [True, False, True]
    c char[]  = ['a', 'b', 'c']
    f f32[] = [1.5, 2.5, 3.0]
    io::out($"b[0]={b[0]} c[1]={c[1]} f[2]={f[2]}\n")
    return 0
```

---

## 024 — function: single ref param: buff hero hp

```ura
// stdout: <100>
// expect: 0
use "@/core"

fn buff(hp &i32):
    hp = hp + 20

fn main() i32:
    hero_hp i32 = 80
    buff(&hero_hp)
    io::out($"<{hero_hp}>\n")
    return 0
```

---

## 025 — function: swap two weapon damage values via refs

```ura
// stdout: <15 30>
// expect: 0
use "@/core"

fn swap_weapons(a &i32, b &i32):
    temp i32 = a
    a = b
    b = temp

fn main() i32:
    sword  i32 = 30
    dagger i32 = 15
    swap_weapons(&sword, &dagger)
    io::out($"<{sword} {dagger}>\n")
    return 0
```

---

## 026 — function: refs used in expression, return result

```ura
// stdout: <50>
// expect: 0
use "@/core"

fn add_xp(a &i32, b &i32) i32:
    result i32 = a + b
    return result

fn main() i32:
    kill_xp  i32 = 30
    bonus_xp i32 = 20
    z        i32
    z = add_xp(&kill_xp, &bonus_xp)
    io::out($"<{z}>\n")
    return 0
```

---

## 027 — function: compound ref assign through in a loop

```ura
// stdout: <5>
// expect: 0
use "@/core"

fn tick(kills &i32):
    kills += 1

fn main() i32:
    kills i32 = 0
    i     i32 = 0
    while i < 5:
        tick(&kills)
        i = i + 1
    io::out($"<{kills}>\n")
    return 0
```

---

## 028 — function: ref-to-value: ref passing a where value is expected

```ura
// stdout: HP: 75
// expect: 0
use "@/core"

fn show_hp(hp i32):
    io::out($"HP: {hp}\n")

fn main() i32:
    hero_hp i32 = 75
    r &i32 = &hero_hp
    show_hp(r)
    return 0
```

---

## 029 — ref: basic ref: bind to hp, ref write through

```ura
// stdout: <0>
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 100
    r &i32 = &hp
    r = 0
    io::out($"<{hp}>\n")
    return 0
```

---

## 030 — ref: aliasing: two refs to same hp, both see mutations

```ura
// stdout: <70>
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 100
    a &i32 = &hp
    b &i32 = &hp
    a = 80
    b = b - 10
    io::out($"<{hp}>\n")
    return 0
```

---

## 031 — ref: compound ref assignment through in a loop

```ura
// stdout: <200>
// expect: 0
use "@/core"

fn main() i32:
    xp      i32 = 0
    xp_gain i32 = 50
    r &i32 = &xp
    i       i32 = 0
    while i < 4:
        r += xp_gain
        i = i + 1
    io::out($"<{xp}>\n")
    return 0
```

---

## 032 — ref: separate refs to different vars: hp ref ref and mp

```ura
// stdout: HP after hit:   70
// stdout: MP after spell: 30
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 100
    mp i32 = 50

    shield &i32 = &hp
    shield = shield - 30
    io::out($"HP after hit:   {hp}\n")

    mana &i32 = &mp
    mana = mana - 20
    io::out($"MP after spell: {mp}\n")
    return 0
```

---

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

```ura
// stdout: <20 55>
// expect: 0
use "@/core"

fn main() i32:
    shield i32 = 10
    mp     i32 = 80

    s &i32 = &shield
    m &i32 = &mp
    s *= 2
    m -= 25

    io::out($"<{shield} {mp}>\n")
    return 0
```

---

## 034 — ref: chain of compound mutations ref through a

```ura
// stdout: <270>
// expect: 0
use "@/core"

fn main() i32:
    score i32 = 0
    r &i32 = &score
    r += 100
    r += 50
    r *= 2
    r -= 30
    io::out($"<{score}>\n")
    return 0
```

---

## 035 — ref: reference in conditional

```ura
// stdout: healthy
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 75
    r &i32 = &hp
    if r > 50:
        io::out("healthy\n")
    else:
        io::out("critical\n")
    return 0
```

---

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

```ura
// stdout: 15
// stdout: 7
// stdout: 24
// stdout: True
// stdout: True
// stdout: 8
// stdout: 24
// stdout: -12
// stdout: -13
// stdout: 24
// expect: 0
use "@/core"

fn twice(n i32) i32:
    return n * 2

fn main() i32:
    x i32 = 12
    r &i32 = &x
    io::out($"{r + 3}\n")
    io::out($"{r - 5}\n")
    io::out($"{r * 2}\n")
    io::out($"{r > 10}\n")
    io::out($"{r == 12}\n")
    io::out($"{r & 10}\n")
    io::out($"{r << 1}\n")
    io::out($"{-r}\n")
    io::out($"{~r}\n")
    io::out($"{twice(r)}\n")
    return 0
```

---

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

```ura
// stdout: 42
// stdout: 7
// expect: 0
use "@/core"

fn main() i32:
    x i32 = 42
    m &i32 = &x
    io::out($"{m}\n")
    m = 7
    io::out($"{x}\n")
    return 0
```

---

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

```ura
// stdout: 6
// expect: 0
use "@/core"

fn main() i32:
    x i32 = 5
    fn bump(n &i32):
        n = n + 1
    bump(&x)
    io::out($"{x}\n")
    return 0
```

---

## 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops

```ura
// stdout: 3
// stdout: 2
// stdout: False
// stdout: True
// stdout: True
// stdout: False
// stdout: 23
// stdout: 16
// stdout: 5
// stdout: 20
// stdout: False
// stdout: True
// stdout: False
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 20
    r &i32 = &a
    io::out($"{r / 6}\n")
    io::out($"{r % 6}\n")
    io::out($"{r != 20}\n")
    io::out($"{r < 25}\n")
    io::out($"{r <= 20}\n")
    io::out($"{r >= 21}\n")
    io::out($"{r | 3}\n")
    io::out($"{r ^ 4}\n")
    io::out($"{r >> 2}\n")
    io::out($"{r as i64}\n")
    flag bool = True
    b &bool = &flag
    io::out($"{b and False}\n")
    io::out($"{b or False}\n")
    io::out($"{not b}\n")
    return 0
```

---

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

```ura
// stdout: 99 99 88
// expect: 0
use "@/core"
fn main() i32:
    x i32 = 10
    y i32 = 20
    cur &i32 = &x
    cur = 99
    io::out($"{x} ")
    cur = &y
    cur = 88
    io::out($"{x} {y}\n")
    return 0
```

---

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

```ura
// stdout: True False
// expect: 0
use "@/core"
struct N:
    v i32

fn main() i32:
    a N
    b N
    io::out($"{&a == &a} {&a == &b}\n")
    return 0
```

---

## 067 — logic: a lone && shows '&&' in the error

```ura
fn main() i32:
    b bool = &&
    return 0
```

---

## 068 — logic: a lone and shows 'and' in the error

```ura
fn main() i32:
    b bool = and
    return 0
```

---

## 081 — array: indexing a non-array

```ura
// error: can't index 'i32'
use "@/core"
fn main() i32:
    a i32 = 5
    io::out($"{a[0]}")
    return 0
```

---

## 082 — array: non-integer index

```ura
// error: the index must be an integer, not 'f64'
use "@/core"
fn main() i32:
    a i32[] = [1, 2, 3]
    io::out($"{a[1.5]}")
    return 0
```

---

## 083 — array: unknown member

```ura
// error: 'i32[]' has no attributes
use "@/core"
fn main() i32:
    a i32[] = [1, 2, 3]
    io::out($"{a.size}")
    return 0
```

---

## 104 — expressions: compound assign on chars

```ura
// error: can't apply '+=' to 'i8[]' and 'i32'
use "@/core"
fn main() i32:
    s i8[] = "a"
    s += 1
    return 0
```

---

## 105 — expressions: negate a string

```ura
// error: can't apply '-' to 'i8[]'
use "@/core"
fn main() i32:
    s i8[] = -"a"
    return 0
```

---

## 106 — refs: ref to a ref

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    p &&i32 = &a
    return 0
```

---

## 107 — refs: missing type after &

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    p & = &a
    return 0
```

---

## 108 — refs: initialized with a value

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    p &i32 = a
    return 0
```

---

## 109 — refs: address of an address

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    p &i32 = &&a
    return 0
```

---

## 110 — null: assigned to a value

```ura
use "@/core"
fn main() i32:
    x i32 = null
    return x
```

---

## 111 — null: compared with a value

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    b bool = a == null
    return 0
```

---

## 112 — null: address of null

```ura
use "@/core"
fn main() i32:
    p &i32 = &null
    return 0
```

---

## 113 — arrays: missing comma between elements

```ura
use "@/core"
fn main() i32:
    x i32[] = [1 2]
    return 0
```

---

## 114 — ref: a ref declaration cannot be bound to a plain value

```ura
// error: A reference must be bound to a variable (ref x)
use "@/core"
fn main() i32:
    m &i32 = 5
    io::out($"{m}\n")
    return 0
```

---

## 115 — ref: a non-nullable value cannot be compared to null

```ura
// error: Only arrays and pointers can be null, not i32
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"{x == null}\n")
    return 0
```

---

## 116 — format: storing $"..." in i8[] is rejected

```ura
// error: storing $"..." in i8[] frees the text
use "@/core"
fn main() i32:
    s i8[] = $"hi {1}"
    return 0
```

---

## 117 — from: 'from' as a parameter name is an error, not a crash

```ura
// error: 'from' is a keyword, not a name
fn slide(from i32) i32:
    return 0

fn main() i32:
    return 0
```

---

## 118 — spec: ? needs a spec on the left

```ura
// error: '?' needs a spec on the left, found 'i32'
use "@/core"

fn main() i32:
    n i32 = 1 ? 2
    return n
```

---

## 119 — spec: ? rejects a fallback of another type

```ura
// error: can't apply '?' to 'Maybe<i32>' and 'i8[]'
use "@/core"

fn main() i32:
    n i32 = Maybe<i32>::none() ? "no"
    return n
```

---

## 120 — spec: ? rejects a later case with no value

```ura
// error: '?' needs each later case to hold one value
spec Flag:
    on()
    off()

fn main() i32:
    n i32 = Flag::on() ? 1
    return n
```

---

## 121 — spec: operator ? is rejected

```ura
// error: expected an operator after 'operator'
use "@/core"

operator ? (left Maybe<i32>, right i32) i32:
    return right

fn main() i32:
    return 0
```

---

## 122 — spec: ? with nothing on the right is an error

```ura
// error: expected a value after '?'
use "@/core"

fn main() i32:
    n i32 = Maybe<i32>::none() ?
    return n
```

