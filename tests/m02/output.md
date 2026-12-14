# m02 output

## 001 — array: literal and indexing

```stdout
```
```stderr
```
```status
10
```

## 002 — array: write through an index

```stdout
```
```stderr
```
```status
9
```

## 003 — array: index from a variable

```stdout
```
```stderr
```
```status
9
```

## 004 — array: index from an expression

```stdout
```
```stderr
```
```status
8
```

## 005 — array: literal made of variables

```stdout
```
```stderr
```
```status
16
```

## 006 — array: compound assignment on an element

```stdout
```
```stderr
```
```status
18
```

## 007 — array: loop over an array

```stdout
3 1 4 1 5
```
```stderr
```
```status
14
```

## 008 — array: an array passed to a function

```stdout
```
```stderr
```
```status
6
```

## 009 — array: a function writes into the caller's array

```stdout
```
```stderr
```
```status
7
```

## 010 — array: a string is a writable i8[]

```stdout
xbc
```
```stderr
```
```status
1
```

## 011 — array: an array of bools

```stdout
```
```stderr
```
```status
2
```

## 012 — proto: a string in a variable

```stdout
<abcdef>
```
```stderr
```
```status
0
```

## 014 — proto: proto variadic function

```stdout
<abcdef>
```
```stderr
```
```status
0
```

## 015 — proto: chars type

```stdout
```
```stderr
```
```status
0
```

## 027 — crazy: fibonacci with a memo array

```stdout
```
```stderr
```
```status
109
```

## 028 — crazy: upper-case a string in place

```stdout
HELLO, URA
```
```stderr
```
```status
10
```

## 029 — crazy: not and ! on bools, in a loop

```stdout
```
```stderr
```
```status
12
```

## 030 — crazy: count trues with as, then a cast that wraps

```stdout
```
```stderr
```
```status
6
```

## 031 — crazy: caesar cipher: char arithmetic with as

```stdout
khoor, zruog | hello, world
```
```stderr
```
```status
104
```

## 032 — crazy: print the alphabet with a char counter

```stdout
abcde
```
```stderr
```
```status
102
```

## 034 — crazy: transpose a 3x3 matrix stored flat

```stdout
```
```stderr
```
```status
154
```

## 036 — crazy: an array literal made of calls

```stdout
```
```stderr
```
```status
50
```

## 037 — crazy: elif chain on one line each, with not / and / or

```stdout
```
```stderr
```
```status
31
```

## 038 — crazy: reverse a string, palindromes, a while on one line

```stdout
gnal aru
```
```stderr
```
```status
83
```

## 039 — crazy: sieve of eratosthenes on a bool array

```stdout
```
```stderr
```
```status
77
```

## 040 — crazy: atoi: parse numbers from strings

```stdout
```
```stderr
```
```status
85
```

## 041 — crazy: itoa: write a number's digits into a buffer

```stdout
9071
```
```stderr
```
```status
57
```

## 016 — ref: write through a ref

```stdout
a = 12
```
```stderr
```
```status
12
```

## 017 — ref: read through a ref, then write

```stdout
p = 10, a = 15
```
```stderr
```
```status
15
```

## 018 — ref: compound assignment through a ref

```stdout
```
```stderr
```
```status
24
```

## 019 — ref: swap with ref parameters

```stdout
a = 2, b = 1
```
```stderr
```
```status
21
```

## 020 — ref: a ref parameter changes the caller

```stdout
```
```stderr
```
```status
3
```

## 021 — ref: p1 = p2 copies the value

```stdout
a = 2, b = 2
```
```stderr
```
```status
2
```

## 022 — ref: p1 = &p2 rebinds

```stdout
a = 1, b = 9
```
```stderr
```
```status
9
```

## 023 — ref: pass a ref parameter on to another function

```stdout
```
```stderr
```
```status
2
```

## 024 — ref: a ref to a bool

```stdout
```
```stderr
```
```status
1
```

## 025 — ref: a ref in a loop

```stdout
1 2 3 4 5 
```
```stderr
```
```status
15
```

## 026 — ref: take the address of a variable

```stdout
```
```stderr
```
```status
0
```

## 035 — crazy: a ref to an array element

```stdout
```
```stderr
```
```status
92
```

## 042 — crazy: print a number in hex with as

```stdout
0000beef
```
```stderr
```
```status
98
```

## 043 — crazy: a string builder on a global buffer

```stdout
x=1234, y=7
```
```stderr
```
```status
12
```

