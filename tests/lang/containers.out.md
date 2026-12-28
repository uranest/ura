# containers out

## 001 — map: put get contains size

```stdout
3 True False 20
```
```stderr
```
```status
0
```

## 002 — map: update overwrites value

```stdout
1 99
```
```stderr
```
```status
0
```

## 003 — map: remove then reinsert

```stdout
True False True 7
```
```stderr
```
```status
0
```

## 004 — map: miss get remove on empty and missing

```stdout
none False False True
```
```stderr
```
```status
0
```

## 005 — map: ascending fill then drain

```stdout
100 0 True
```
```stderr
```
```status
0
```

## 006 — map: descending fill then drain

```stdout
80 0
```
```stderr
```
```status
0
```

## 007 — map: remove every even key

```stdout
50 25 True False
```
```stderr
```
```status
0
```

## 008 — map: clear mid-life then refill

```stdout
0 3 30
```
```stderr
```
```status
0
```

## 009 — map: String keys put get remove

```stdout
2 2 False
```
```stderr
```
```status
0
```

## 010 — map: LCG random put get remove stress

```stdout
ok
```
```stderr
```
```status
0
```

## 011 — map: nested lookups after many rotations

```stdout
200 19900
```
```stderr
```
```status
0
```

## 012 — set: add contains size ignore dup

```stdout
3 True False
```
```stderr
```
```status
0
```

## 013 — set: remove missing and present

```stdout
False True 1
```
```stderr
```
```status
0
```

## 014 — set: String values

```stdout
1 True False
```
```stderr
```
```status
0
```

## 015 — set+map: cross-check membership

```stdout
ok
```
```stderr
```
```status
0
```

## 016 — map: zigzag insert 0..N-1 then N-1..0

```stdout
ok
```
```stderr
```
```status
0
```

## 017 — map: delete min repeatedly until empty

```stdout
ok
```
```stderr
```
```status
0
```

## 018 — map: delete max repeatedly until empty

```stdout
ok
```
```stderr
```
```status
0
```

## 019 — map: churn same keys (free-list reuse)

```stdout
ok
```
```stderr
```
```status
0
```

## 020 — map: bit-reverse insert order stress

```stdout
ok
```
```stderr
```
```status
0
```

## 021 — map: Map<String,String> roundtrip

```stdout
ok
```
```stderr
```
```status
0
```

## 022 — map: LCG 2000 ops then full verify

```stdout
ok
```
```stderr
```
```status
0
```

## 023 — set: LCG churn add/remove

```stdout
ok
```
```stderr
```
```status
0
```

## 024 — map: remove root path via successive mids

```stdout
ok
```
```stderr
```
```status
0
```

## 025 — map+set: adversarial mirror under LCG

```stdout
ok
```
```stderr
```
```status
0
```

## 026 — map: indexed literal with String keys and i32 keys

```stdout
https 443
entries: 2
grace 2
```
```stderr
```
```status
0
```

## 027 — map: assignment copies independently

```stdout
2 36
3 1
3
```
```stderr
```
```status
0
```

