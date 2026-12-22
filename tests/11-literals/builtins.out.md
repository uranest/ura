# builtins out

## 001 — literal: a literal that does not fit its target type

```stdout
```
```stderr
error: 300 doesn't fit in i8
at test.ura:4:16
  |
4 |     small i8 = 300
  |                ^^^
help: i8 goes from -128 to 127
aborting due to 1 error
```
```status
1
```

## 002 — literal: underscores in floats and unsigned

```stdout
1000.000500 120000000000.000000 1000
```
```stderr
```
```status
0
```

## 003 — literal: spaces in floats and unsigned

```stdout
1000.500000 1000
```
```stderr
```
```status
0
```

