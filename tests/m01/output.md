# m01 output

## 001 — variables: declare with a value

```stdout
```
```stderr
```
```status
10
```

## 002 — variables: reassign

```stdout
```
```stderr
```
```status
20
```

## 003 — variables: use another variable

```stdout
```
```stderr
```
```status
30
```

## 004 — variables: compound assignment

```stdout
```
```stderr
```
```status
21
```

## 005 — variables: declare variable

```stdout
```
```stderr
```
```status
0
```

## 006 — array: declarations without a value start at zero

```stdout
```
```stderr
```
```status
0
```

## 007 — bool: a bool variable

```stdout
```
```stderr
```
```status
1
```

## 008 — bool: False skips the branch

```stdout
```
```stderr
```
```status
0
```

## 009 — bool: a comparison stored in a bool, reassigned

```stdout
```
```stderr
```
```status
2
```

## 010 — bool: bool parameters and return values

```stdout
```
```stderr
```
```status
3
```

## 011 — bool: or between bool variables

```stdout
```
```stderr
```
```status
5
```

## 012 — bool: a bool as a while condition

```stdout
```
```stderr
```
```status
4
```

## 013 — bool: a bool default value is False

```stdout
```
```stderr
```
```status
7
```

## 015 — char: print chars

```stdout
a b
```
```stderr
```
```status
0
```

## 016 — char: compare chars

```stdout
```
```stderr
```
```status
2
```

## 017 — char: order of chars

```stdout
```
```stderr
```
```status
3
```

## 018 — char: escaped chars

```stdout
[
]
[	]
['] [\]
```
```stderr
```
```status
0
```

## 019 — char: reassign a char

```stdout
q
```
```stderr
```
```status
0
```

## 020 — char: char parameter and return value

```stdout
Y N
```
```stderr
```
```status
0
```

## 021 — char: a char decides a loop

```stdout
```
```stderr
```
```status
4
```

## 022 — char: default value of a char is '\0'

```stdout
```
```stderr
```
```status
1
```

## 023 — char: declaring char/i8 variable

```stdout
```
```stderr
```
```status
0
```

## 024 — if: if / elif / else chain

```stdout
```
```stderr
```
```status
123
```

## 025 — if: every comparison

```stdout
```
```stderr
```
```status
6
```

## 026 — if: and / or

```stdout
```
```stderr
```
```status
11
```

## 027 — if: body on the same line

```stdout
```
```stderr
```
```status
3
```

## 028 — if: nested ifs

```stdout
```
```stderr
```
```status
1
```

## 029 — if: no branch taken: code after the if runs

```stdout
```
```stderr
```
```status
9
```

## 030 — if: recursion

```stdout
```
```stderr
```
```status
120
```

## 031 — if: a variable declared in a block

```stdout
```
```stderr
```
```status
3
```

## 032 — if: basic if

```stdout
```
```stderr
```
```status
1
```

## 033 — if: basic if/elif/else chain

```stdout
```
```stderr
```
```status
1
```

## 034 — if: ifs with comparision operators

```stdout
```
```stderr
```
```status
6
```

## 035 — if: nested ifs

```stdout
```
```stderr
```
```status
1
```

## 036 — if: logic operators and/or

```stdout
```
```stderr
```
```status
1
```

## 037 — while: count to 10

```stdout
```
```stderr
```
```status
10
```

## 038 — while: break

```stdout
```
```stderr
```
```status
3
```

## 039 — while: continue

```stdout
```
```stderr
```
```status
25
```

## 040 — while: nested loops

```stdout
```
```stderr
```
```status
12
```

## 041 — while: break leaves only the inner loop

```stdout
```
```stderr
```
```status
3
```

## 042 — while: continue in the inner loop

```stdout
```
```stderr
```
```status
6
```

## 043 — while: return from inside a loop

```stdout
```
```stderr
```
```status
7
```

## 044 — while: loop that never runs

```stdout
```
```stderr
```
```status
5
```

## 045 — while: loop in a function, called from main

```stdout
```
```stderr
```
```status
55
```

## 046 — while: basic while loop

```stdout
```
```stderr
```
```status
10
```

## 047 — while: break

```stdout
```
```stderr
```
```status
3
```

## 048 — while: continue

```stdout
```
```stderr
```
```status
10
```

## 049 — while: nested whiles

```stdout
```
```stderr
```
```status
3
```

## 050 — while: get crazy

```stdout
```
```stderr
```
```status
12
```

## 051 — function: parameters and calls

```stdout
```
```stderr
```
```status
25
```

## 052 — function: call before the definition

```stdout
```
```stderr
```
```status
18
```

## 053 — function: nested calls

```stdout
```
```stderr
```
```status
3
```

## 054 — function: a parameter is a copy

```stdout
```
```stderr
```
```status
56
```

## 055 — function: call result in a variable

```stdout
```
```stderr
```
```status
14
```

## 056 — function: void function and bare return

```stdout
```
```stderr
```
```status
4
```

## 057 — function: function inside a function

```stdout
```
```stderr
```
```status
7
```

## 058 — function: calling function before declaration

```stdout
```
```stderr
```
```status
9
```

## 059 — function: math op on functions

```stdout
```
```stderr
```
```status
25
```

## 060 — function: bare return in a void function

```stdout
```
```stderr
```
```status
7
```

## 061 — proto: printf with a number

```stdout
hello 42
```
```stderr
```
```status
0
```

## 062 — proto: several extra arguments

```stdout
1 + 2 = 3
```
```stderr
```
```status
0
```

## 063 — proto: exit from C

```stdout
```
```stderr
```
```status
10
```

## 064 — proto: escapes

```stdout
a	b
"quoted" \ done
```
```stderr
```
```status
0
```

## 065 — proto: printf returns how many chars it wrote

```stdout
abc
```
```stderr
```
```status
3
```

## 066 — proto: printf in a loop

```stdout
0 1 2
```
```stderr
```
```status
0
```

## 067 — proto: proto function

```stdout
```
```stderr
```
```status
10
```

## 068 — proto: escaped characters

```stdout
tab	here
```
```stderr
```
```status
0
```

## 069 — global scope: a global variable changed by a function

```stdout
```
```stderr
error: can't find @/core
at test.ura:2:5
  |
2 | use "@/core"
  |     ^^^^^^^^
help: check the path
error: aborting due to 1 error
```
```status
1
```

## 070 — crazy: mutual recursion, used before it's declared

```stdout
```
```stderr
```
```status
3
```

## 071 — crazy: gcd, printf with many arguments

```stdout
12 1 4
```
```stderr
```
```status
13
```

## 072 — crazy: collatz: a parameter changed in a loop

```stdout
```
```stderr
```
```status
111
```

## 073 — crazy: the 20th prime: continue, break, a bool function

```stdout
```
```stderr
```
```status
71
```

## 074 — crazy: return from two nested loops

```stdout
```
```stderr
```
```status
67
```

## 075 — crazy: operator precedence soup

```stdout
```
```stderr
```
```status
217
```

## 076 — crazy: negative numbers: signed / and %

```stdout
```
```stderr
```
```status
98
```

## 077 — crazy: ackermann: deep recursion, a call as an argument

```stdout
```
```stderr
```
```status
61
```

## 078 — crazy: one name declared in sibling blocks

```stdout
```
```stderr
```
```status
130
```

## 079 — crazy: script: a global counts recursive calls

```stdout
```
```stderr
error: can't find @/core
at test.ura:3:5
  |
3 | use "@/core"
  |     ^^^^^^^^
help: check the path
error: aborting due to 1 error
```
```status
1
```

## 080 — crazy: script: nested loops with continue and break at file level

```stdout
```
```stderr
error: can't find @/core
at test.ura:2:5
  |
2 | use "@/core"
  |     ^^^^^^^^
help: check the path
error: aborting due to 1 error
```
```status
1
```

## 081 — if: inline statement, else on the same line

```stdout
```
```stderr
```
```status
100
```

## 082 — if: an if as the returned value

```stdout
```
```stderr
```
```status
12
```

## 083 — if: an if value with elif

```stdout
```
```stderr
```
```status
2
```

## 084 — if: an if used as a value needs an else

```stdout
```
```stderr
error: an if used as a value needs an else
at test.ura:4:13
  |
4 |     x i32 = if a == 1: 1
  |             ^^
help: add an else branch, like: if a: 1 else: 2
aborting due to 1 error
```
```status
1
```

## 085 — while: inline loop body

```stdout
```
```stderr
```
```status
7
```

