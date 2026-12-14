# m07

## index

- 013 — match: over an enum inside a function
- 014 — match: a single-value case matches
- 015 — match: a case with several values
- 016 — match: default runs when nothing matches
- 017 — match: break leaves the match early
- 018 — match: break exits the match, not the enclosing loop
- 019 — match: continue applies to the loop, skipping the rest of the iteration
- 020 — match: a case needs at least one value
- 021 — match: case value type must match the subject
- 022 — match: a case with no enclosing match
- 023 — match: a default with no enclosing match
- 024 — match: default must be the last branch
- 025 — match: the subject must be an integer or an enum
- 026 — match: the subject is evaluated once

---

## 013 — match: over an enum inside a function

```ura
proto printf(fmt i8[], ...) i32
enum Signal: LOW, HIGH, FLOAT

fn describe(s Signal) i32:
    match s:
        case Signal::LOW:
            return 0
        case Signal::HIGH:
            return 1
        default:
            return -1
    return -2

fn main() i32:
    printf("%d %d\n", describe(Signal::HIGH), describe(Signal::FLOAT))
    return 0
```

---

## 014 — match: a single-value case matches

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 1
    match a:
        case 1:
            printf("one\n")
        default:
            printf("other\n")
    return 0
```

---

## 015 — match: a case with several values

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 3
    match a:
        case 1, 2, 3:
            printf("small\n")
        default:
            printf("big\n")
    return 0
```

---

## 016 — match: default runs when nothing matches

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 99
    match a:
        case 1:
            printf("one\n")
        default:
            printf("fallback\n")
    return 0
```

---

## 017 — match: break leaves the match early

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 1
    match a:
        case 1:
            printf("before\n")
            break
            printf("after\n")
    return 0
```

---

## 018 — match: break exits the match, not the enclosing loop

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    i i32 = 0
    while i < 3:
        i = i + 1
        match i:
            case 2:
                break
        printf("%d\n", i)
    return 0
```

---

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    i i32 = 0
    while i < 3:
        i = i + 1
        match i:
            case 2:
                continue
        printf("%d\n", i)
    return 0
```

---

## 020 — match: a case needs at least one value

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 1
    match a:
        case:
            printf("x\n")
    return 0
```

---

## 021 — match: case value type must match the subject

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 1
    match a:
        case "x":
            printf("x\n")
    return 0
```

---

## 022 — match: a case with no enclosing match

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    case 1:
        printf("x\n")
    return 0
```

---

## 023 — match: a default with no enclosing match

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    default:
        printf("x\n")
    return 0
```

---

## 024 — match: default must be the last branch

```ura
proto printf(fmt i8[], ...) i32
fn main() i32:
    a i32 = 1
    match a:
        default:
            printf("d\n")
        case 1:
            printf("x\n")
    return 0
```

---

## 025 — match: the subject must be an integer or an enum

```ura
proto printf(fmt i8[], ...) i32

fn main() i32:
    a f64 = 1.5
    match a:
        case 1:
            printf("x\n")
    return 0
```

---

## 026 — match: the subject is evaluated once

```ura
proto printf(fmt i8[], ...) i32
fn next() i32:
    printf("next\n")
    return 2

fn main() i32:
    match next():
        case 1:
            printf("one\n")
        case 2:
            printf("two\n")
        default:
            printf("other\n")
    return 0
```

