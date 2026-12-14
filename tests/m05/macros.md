# m05

## index

- 001 — macro: @if/@elif/@else selects the matching platform branch
- 002 — macro: or joins two platform checks
- 003 — macro: a non-matching branch is dropped before parsing
- 004 — macro: a platform-gated top-level declaration
- 005 — macro: @if selects a return inside a function
- 006 — macro: @if inside a struct picks an attribute
- 030 — macro: has() is false for a library that is not there
- 031 — macro: @error stops the build with a message
- 032 — macro: @if on something it can't check

---

## 001 — macro: @if/@elif/@else selects the matching platform branch

```ura
// stdout: unix
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os == "macos":
        printf("unix\n")
    @elif os == "linux":
        printf("unix\n")
    @else:
        printf("other\n")
    return 0
```

---

## 002 — macro: or joins two platform checks

```ura
// stdout: posix
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os == "macos" or os == "linux":
        printf("posix\n")
    @else:
        printf("windows\n")
    return 0
```

---

## 003 — macro: a non-matching branch is dropped before parsing

```ura
// stdout: kept
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if os == "plan9":
        undefined_that_would_error()
    @else:
        printf("kept\n")
    return 0
```

---

## 004 — macro: a platform-gated top-level declaration

```ura
// stdout: 7
// expect: 0
proto printf(fmt i8[], ...) i32
@if os == "macos" or os == "linux":
    n i32 = 7
@else:
    n i32 = 8

fn main() i32:
    printf("%d\n", n)
    return 0
```

---

## 005 — macro: @if selects a return inside a function

```ura
// stdout: 1
// expect: 0
proto printf(fmt i8[], ...) i32
fn tag() i32:
    @if os == "macos":
        return 1
    @elif os == "linux":
        return 1
    @else:
        return 0

fn main() i32:
    printf("%d\n", tag())
    return 0
```

---

## 006 — macro: @if inside a struct picks an attribute

```ura
// stdout: 4
// expect: 0
proto printf(fmt i8[], ...) i32
struct Box:
    @if os == "linux":
        w i32
    @else:
        w i64

fn main() i32:
    b Box
    b.w = 4
    printf("%d\n", b.w)
    return 0
```

---

## 030 — macro: has() is false for a library that is not there

```ura
// stdout: no nothing
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    @if has("nothing_like_this"):
        printf("has nothing\n")
    @else:
        printf("no nothing\n")
    return 0
```

---

## 031 — macro: @error stops the build with a message

```ura
// error: nothing_like_this is not installed
@if not has("nothing_like_this"):
    @error "nothing_like_this is not installed" "linux: sudo apt install libnothing-dev"

fn main() i32:
    return 0
```

---

## 032 — macro: @if on something it can't check

```ura
// error: @if checks os, arch and has("lib")
@if version == 2:
    x i32 = 1

fn main() i32:
    return 0
```

