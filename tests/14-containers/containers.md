# 14-containers

## index

- 001 — map: put get contains size
- 002 — map: update overwrites value
- 003 — map: remove then reinsert
- 004 — map: miss get remove on empty and missing
- 005 — map: ascending fill then drain
- 006 — map: descending fill then drain
- 007 — map: remove every even key
- 008 — map: clear mid-life then refill
- 009 — map: String keys put get remove
- 010 — map: LCG random put get remove stress
- 011 — map: nested lookups after many rotations
- 012 — set: add contains size ignore dup
- 013 — set: remove missing and present
- 014 — set: String values
- 015 — set+map: cross-check membership
- 016 — map: zigzag insert 0..N-1 then N-1..0
- 017 — map: delete min repeatedly until empty
- 018 — map: delete max repeatedly until empty
- 019 — map: churn same keys (free-list reuse)
- 020 — map: bit-reverse insert order stress
- 021 — map: Map<String,String> roundtrip
- 022 — map: LCG 2000 ops then full verify
- 023 — set: LCG churn add/remove
- 024 — map: remove root path via successive mids
- 025 — map+set: adversarial mirror under LCG
- 026 — map: indexed literal with String keys and i32 keys
- 027 — map: assignment copies independently

---

## 001 — map: put get contains size

```ura
// stdout: 3 True False 20
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    m.put(1, 10)
    m.put(2, 20)
    m.put(3, 30)
    v i32 = 0
    match m.get(2):
        case some(x):
            v = x
        case none():
            return 1
    io::out($"{m.size()} {m.contains(1)} {m.contains(9)} {v}\n")
    return 0
```

---

## 002 — map: update overwrites value

```ura
// stdout: 1 99
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    m.put(5, 1)
    m.put(5, 99)
    v i32 = 0
    match m.get(5):
        case some(x):
            v = x
        case none():
            return 1
    io::out($"{m.size()} {v}\n")
    return 0
```

---

## 003 — map: remove then reinsert

```ura
// stdout: True False True 7
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    m.put(4, 40)
    gone bool = m.remove(4)
    again bool = m.remove(4)
    m.put(4, 7)
    v i32 = 0
    match m.get(4):
        case some(x):
            v = x
        case none():
            return 1
    io::out($"{gone} {again} {m.contains(4)} {v}\n")
    return 0
```

---

## 004 — map: miss get remove on empty and missing

```ura
// stdout: none False False True
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    hit bool = False
    match m.get(1):
        case some(_):
            hit = True
        case none():
    gone bool = m.remove(1)
    m.put(2, 2)
    m.clear()
    io::out($"none {hit} {gone} {m.isEmpty()}\n")
    return 0
```

---

## 005 — map: ascending fill then drain

```ura
// stdout: 100 0 True
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 100:
        m.put(i, i * 3)
        i += 1
    if m.size() != 100:
        return 1
    i = 0
    while i < 100:
        match m.get(i):
            case some(v):
                if v != i * 3:
                    return 2
            case none():
                return 3
        i += 1
    i = 0
    while i < 100:
        if not m.remove(i):
            return 4
        i += 1
    io::out($"100 {m.size()} {m.isEmpty()}\n")
    return 0
```

---

## 006 — map: descending fill then drain

```ura
// stdout: 80 0
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 79
    while i >= 0:
        m.put(i, i + 1)
        i -= 1
    if m.size() != 80:
        return 1
    i = 0
    while i < 80:
        match m.get(i):
            case some(v):
                if v != i + 1:
                    return 2
            case none():
                return 3
        i += 1
    i = 79
    while i >= 0:
        if not m.remove(i):
            return 4
        i -= 1
    io::out($"80 {m.size()}\n")
    return 0
```

---

## 007 — map: remove every even key

```ura
// stdout: 50 25 True False
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 50:
        m.put(i, i)
        i += 1
    i = 0
    while i < 50:
        if i % 2 == 0:
            m.remove(i)
        i += 1
    if m.size() != 25:
        return 1
    i = 1
    while i < 50:
        if not m.contains(i):
            return 2
        i += 2
    io::out($"50 25 {m.contains(49)} {m.contains(0)}\n")
    return 0
```

---

## 008 — map: clear mid-life then refill

```ura
// stdout: 0 3 30
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 40:
        m.put(i, i)
        i += 1
    m.clear()
    empty_sz i32 = m.size()
    m.put(10, 10)
    m.put(20, 20)
    m.put(30, 30)
    v i32 = 0
    match m.get(30):
        case some(x):
            v = x
        case none():
            return 1
    io::out($"{empty_sz} {m.size()} {v}\n")
    return 0
```

---

## 009 — map: String keys put get remove

```ura
// stdout: 2 2 False
// expect: 0
use "@/core"

fn main() i32:
    m Map<String, i32> = Map::new()
    m.put(String::new("ada"), 1)
    m.put(String::new("grace"), 2)
    m.put(String::new("linus"), 3)
    m.remove(String::new("ada"))
    v i32 = 0
    match m.get(String::new("grace")):
        case some(x):
            v = x
        case none():
            return 1
    has_ada bool = m.contains(String::new("ada"))
    io::out($"{m.size()} {v} {has_ada}\n")
    if v != 2:
        return 2
    return 0
```

---

## 010 — map: LCG random put get remove stress

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    seed u32 = 1
    n i32 = 0
    while n < 400:
        seed = seed * 1103515245 + 12345
        k i32 = (seed % 200) as i32
        seed = seed * 1103515245 + 12345
        op i32 = (seed % 3) as i32
        if op == 0:
            m.put(k, k * 7)
        else:
            if op == 1:
                match m.get(k):
                    case some(v):
                        if v != k * 7:
                            return 1
                    case none():
            else:
                m.remove(k)
        n += 1

    i i32 = 0
    while i < 200:
        if m.contains(i):
            match m.get(i):
                case some(v):
                    if v != i * 7:
                        return 2
                case none():
                    return 3
        i += 1

    m.clear()
    if not m.isEmpty():
        return 4
    io::out("ok\n")
    return 0
```

---

## 011 — map: nested lookups after many rotations

```ura
// stdout: 200 19900
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 200:
        m.put(i, i)
        i += 1

    i = 0
    while i < 200:
        if i % 3 == 0:
            m.remove(i)
            m.put(i, i)
        i += 1

    sum i32 = 0
    i = 0
    while i < 200:
        match m.get(i):
            case some(v):
                sum += v
            case none():
                return 1
        i += 1

    io::out($"{m.size()} {sum}\n")
    if sum != 19900:
        return 2
    return 0
```

---

## 012 — set: add contains size ignore dup

```ura
// stdout: 3 True False
// expect: 0
use "@/core"

fn main() i32:
    s Set<i32> = Set::new()
    s.add(1)
    s.add(2)
    s.add(3)
    s.add(2)
    io::out($"{s.size()} {s.contains(2)} {s.contains(9)}\n")
    return 0
```

---

## 013 — set: remove missing and present

```ura
// stdout: False True 1
// expect: 0
use "@/core"

fn main() i32:
    s Set<i32> = Set::new()
    s.add(10)
    s.add(20)
    miss bool = s.remove(99)
    hit bool = s.remove(10)
    io::out($"{miss} {hit} {s.size()}\n")
    return 0
```

---

## 014 — set: String values

```ura
// stdout: 1 True False
// expect: 0
use "@/core"

fn main() i32:
    s Set<String> = Set::new()
    a String = String::new("alpha")
    b String = String::new("beta")
    s.add(a)
    s.add(b)
    s.add(String::new("alpha"))
    s.remove(b)
    has_a bool = s.contains(String::new("alpha"))
    has_b bool = s.contains(String::new("beta"))
    io::out($"{s.size()} {has_a} {has_b}\n")
    return 0
```

---

## 015 — set+map: cross-check membership

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    s Set<i32> = Set::new()
    i i32 = 0
    while i < 60:
        m.put(i, i)
        s.add(i)
        i += 1
    i = 0
    while i < 60:
        if i % 2 == 0:
            m.remove(i)
            s.remove(i)
        i += 1
    i = 0
    while i < 60:
        in_m bool = m.contains(i)
        in_s bool = s.contains(i)
        if in_m != in_s:
            return 1
        if in_m and (i % 2 == 0):
            return 2
        if (not in_m) and (i % 2 == 1):
            return 3
        i += 1
    if m.size() != s.size():
        return 4
    if m.size() != 30:
        return 5
    io::out("ok\n")
    return 0
```

---

## 016 — map: zigzag insert 0..N-1 then N-1..0

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    n i32 = 300
    i i32 = 0
    while i < n:
        m.put(i, i)
        i += 1
    i = n - 1
    while i >= 0:
        m.put(i, i * 2)
        i -= 1
    if m.size() != n:
        return 1
    i = 0
    while i < n:
        match m.get(i):
            case some(v):
                if v != i * 2:
                    return 2
            case none():
                return 3
        i += 1
    io::out("ok\n")
    return 0
```

---

## 017 — map: delete min repeatedly until empty

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 250:
        m.put(i, i)
        i += 1
    expect i32 = 0
    while not m.isEmpty():
        if not m.contains(expect):
            return 1
        if not m.remove(expect):
            return 2
        expect += 1
    if expect != 250:
        return 3
    io::out("ok\n")
    return 0
```

---

## 018 — map: delete max repeatedly until empty

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 250:
        m.put(i, i)
        i += 1
    expect i32 = 249
    while not m.isEmpty():
        if not m.contains(expect):
            return 1
        if not m.remove(expect):
            return 2
        expect -= 1
    if expect != -1:
        return 3
    io::out("ok\n")
    return 0
```

---

## 019 — map: churn same keys (free-list reuse)

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    round i32 = 0
    while round < 40:
        k i32 = 0
        while k < 30:
            m.put(k, round * 100 + k)
            k += 1
        k = 0
        while k < 30:
            if k % 2 == 0:
                m.remove(k)
            k += 1
        k = 0
        while k < 30:
            if k % 2 == 0:
                if m.contains(k):
                    return 1
            else:
                match m.get(k):
                    case some(v):
                        if v != round * 100 + k:
                            return 2
                    case none():
                        return 3
            k += 1
        round += 1
    m.clear()
    if not m.isEmpty():
        return 4
    io::out("ok\n")
    return 0
```

---

## 020 — map: bit-reverse insert order stress

```ura
// stdout: ok
// expect: 0
use "@/core"

fn brev(x i32) i32:
    r i32 = 0
    i i32 = 0
    while i < 8:
        r = (r << 1) | (x & 1)
        x = x >> 1
        i += 1
    return r

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 0
    while i < 256:
        k i32 = brev(i)
        m.put(k, k)
        i += 1
    if m.size() != 256:
        return 1
    i = 0
    while i < 256:
        if not m.contains(i):
            return 2
        i += 1
    i = 0
    while i < 256:
        if i % 5 == 0:
            m.remove(i)
        i += 1
    i = 0
    while i < 256:
        has bool = m.contains(i)
        if i % 5 == 0:
            if has:
                return 3
        else:
            if not has:
                return 4
        i += 1
    io::out("ok\n")
    return 0
```

---

## 021 — map: Map<String,String> roundtrip

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<String, String> = Map::new()
    m.put(String::new("one"), String::new("alpha"))
    m.put(String::new("two"), String::new("beta"))
    m.put(String::new("three"), String::new("gamma"))
    m.put(String::new("two"), String::new("BETA"))

    match m.get(String::new("two")):
        case some(v):
            if v != String::new("BETA"):
                return 1
        case none():
            return 2

    if not m.remove(String::new("one")):
        return 3
    if m.contains(String::new("one")):
        return 4
    if m.size() != 2:
        return 5
    io::out("ok\n")
    return 0
```

---

## 022 — map: LCG 2000 ops then full verify

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    truth Array<i32>
    i i32 = 0
    while i < 300:
        truth.push(-1)
        i += 1

    seed u32 = 42
    n i32 = 0
    while n < 2000:
        seed = seed * 1103515245 + 12345
        k i32 = (seed % 300) as i32
        seed = seed * 1103515245 + 12345
        op i32 = (seed % 5) as i32
        if op == 0 or op == 1:
            m.put(k, k + 1000)
            truth[k] = k + 1000
        else:
            if op == 2 or op == 3:
                m.remove(k)
                truth[k] = -1
            else:
                match m.get(k):
                    case some(v):
                        if truth[k] < 0 or v != truth[k]:
                            return 1
                    case none():
                        if truth[k] >= 0:
                            return 2
        n += 1

    live i32 = 0
    i = 0
    while i < 300:
        if truth[i] >= 0:
            live += 1
            match m.get(i):
                case some(v):
                    if v != truth[i]:
                        return 3
                case none():
                    return 4
        else:
            if m.contains(i):
                return 5
        i += 1
    if m.size() != live:
        return 6
    io::out("ok\n")
    return 0
```

---

## 023 — set: LCG churn add/remove

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    s Set<i32> = Set::new()
    flag Array<bool>
    i i32 = 0
    while i < 120:
        flag.push(False)
        i += 1

    seed u32 = 7
    n i32 = 0
    while n < 1500:
        seed = seed * 1103515245 + 12345
        k i32 = (seed % 120) as i32
        seed = seed * 1103515245 + 12345
        if (seed % 2) as i32 == 0:
            s.add(k)
            flag[k] = True
        else:
            s.remove(k)
            flag[k] = False
        n += 1

    live i32 = 0
    i = 0
    while i < 120:
        if flag[i] != s.contains(i):
            return 1
        if flag[i]:
            live += 1
        i += 1
    if s.size() != live:
        return 2
    io::out("ok\n")
    return 0
```

---

## 024 — map: remove root path via successive mids

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    i i32 = 1
    while i <= 127:
        m.put(i, i)
        i += 1

    order Array<i32> = [
        64, 32, 96, 16, 48, 80, 112, 8, 24, 40, 56, 72, 88, 104, 120,
        4, 12, 20, 28, 36, 44, 52, 60, 68, 76, 84, 92, 100, 108, 116, 124,
        2, 6, 10, 14, 18, 22, 26, 30, 34, 38, 42, 46, 50, 54, 58, 62,
        66, 70, 74, 78, 82, 86, 90, 94, 98, 102, 106, 110, 114, 118, 122, 126,
        1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31,
        33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63,
        65, 67, 69, 71, 73, 75, 77, 79, 81, 83, 85, 87, 89, 91, 93, 95,
        97, 99, 101, 103, 105, 107, 109, 111, 113, 115, 117, 119, 121, 123, 125, 127
    ]

    j i32 = 0
    while j < order.size():
        k i32 = order[j]
        if not m.remove(k):
            return 1
        if m.contains(k):
            return 2
        j += 1

    if not m.isEmpty():
        return 3
    io::out("ok\n")
    return 0
```

---

## 025 — map+set: adversarial mirror under LCG

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    m Map<i32, i32> = Map::new()
    s Set<i32> = Set::new()
    seed u32 = 99
    n i32 = 0
    while n < 1800:
        seed = seed * 1103515245 + 12345
        k i32 = (seed % 180) as i32
        seed = seed * 1103515245 + 12345
        op i32 = (seed % 4) as i32
        if op == 0:
            m.put(k, k)
            s.add(k)
        else:
            if op == 1:
                m.remove(k)
                s.remove(k)
            else:
                if op == 2:
                    m.put(k, k * 3)
                    s.add(k)
                else:
                    if m.contains(k) != s.contains(k):
                        return 1
        n += 1

    i i32 = 0
    while i < 180:
        if m.contains(i) != s.contains(i):
            return 2
        i += 1
    if m.size() != s.size():
        return 3
    io::out("ok\n")
    return 0
```

---

## 026 — map: indexed literal with String keys and i32 keys

```ura
// stdout: https 443
// stdout: entries: 2
// stdout: grace 2
// expect: 0
use "@/core"

fn main() i32:
    ports Map<String, i32> = [
        ["http"] = 80,
        ["https"] = 443
    ]
    match ports.get("https"):
        case some(n):
            io::out($"https {n}\n")
        case none():
            io::out("missing\n")
    io::out($"entries: {ports.size()}\n")

    ages Map<i32, String> = [
        [36] = "ada",
        [45] = "grace"
    ]
    match ages.get(45):
        case some(name):
            io::out($"{name.chars()} {ages.size()}\n")
        case none():
            io::out("missing\n")
    return 0
```

---

## 027 — map: assignment copies independently

```ura
// stdout: 2 36
// stdout: 3 1
// stdout: 3
// expect: 0
use "@/core"

fn main() i32:
    src Map<String, i32> = Map::new()
    src.put("ada", 36)
    src.put("grace", 45)

    dst Map<String, i32> = src
    src.put("ada", 1)
    src.put("hopper", 3)

    n i32 = 0
    match dst.get("ada"):
        case some(v):
            n = v
        case none():
            return 1
    io::out($"{dst.size()} {n}\n")

    match src.get("ada"):
        case some(v):
            n = v
        case none():
            return 2
    io::out($"{src.size()} {n}\n")

    dst = src
    io::out($"{dst.size()}\n")
    return 0
```

