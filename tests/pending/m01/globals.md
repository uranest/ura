# m01

## index

- 069 — global scope: a global variable changed by a function
- 079 — crazy: script: a global counts recursive calls
- 080 — crazy: script: nested loops with continue and break at file level

---

## 069 — global scope: a global variable changed by a function

```ura
// expect: 4
count i32 = 0

fn tick():
    count += 1

fn main() i32:
    i i32 = 0
    while i < 4:
        tick()
        i += 1
    return count
```

---

## 079 — crazy: script: a global counts recursive calls

```ura
// stdout: 55 177
// expect: 177
proto printf(fmt i8[], ...) i32

calls i32 = 0

fn fib(n i32) i32:
    calls += 1
    if n < 2: return n
    return fib(n - 1) + fib(n - 2)

r i32 = fib(10)
printf("%d %d\n", r, calls)
return calls
```

---

## 080 — crazy: script: nested loops with continue and break at file level

```ura
// expect: 37
found i32 = -1
i i32 = 0
while i < 10:
    i += 1
    if i % 2 == 0: continue
    j i32 = 0
    while j < 10:
        if i * j == 21:
            found = i * 10 + j
            break
        j += 1
    if found != -1: break
return found
```
