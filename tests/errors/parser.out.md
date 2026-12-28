# parser out

## 021 — array: 1D i32 array: literal, index read, indexed write

```stdout
a[0]=10 a[1]=20 a[2]=30
after a[1]=99: 99
```
```stderr
```
```status
0
```

## 022 — array: variable index and element arithmetic

```stdout
a[i]=20 a[i-1]=15
a[0]+a[3]=25
```
```stderr
```
```status
0
```

## 023 — array: arrays of bool, char, f32

```stdout
b[0]=True c[1]=b f[2]=3.000000
```
```stderr
```
```status
0
```

## 024 — function: single ref param: buff hero hp

```stdout
<100>
```
```stderr
```
```status
0
```

## 025 — function: swap two weapon damage values via refs

```stdout
<15 30>
```
```stderr
```
```status
0
```

## 026 — function: refs used in expression, return result

```stdout
<50>
```
```stderr
```
```status
0
```

## 027 — function: compound ref assign through in a loop

```stdout
<5>
```
```stderr
```
```status
0
```

## 028 — function: ref-to-value: ref passing a where value is expected

```stdout
HP: 75
```
```stderr
```
```status
0
```

## 029 — ref: basic ref: bind to hp, ref write through

```stdout
<0>
```
```stderr
```
```status
0
```

## 030 — ref: aliasing: two refs to same hp, both see mutations

```stdout
<70>
```
```stderr
```
```status
0
```

## 031 — ref: compound ref assignment through in a loop

```stdout
<200>
```
```stderr
```
```status
0
```

## 032 — ref: separate refs to different vars: hp ref ref and mp

```stdout
HP after hit:   70
MP after spell: 30
```
```stderr
```
```status
0
```

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

```stdout
<20 55>
```
```stderr
```
```status
0
```

## 034 — ref: chain of compound mutations ref through a

```stdout
<270>
```
```stderr
```
```status
0
```

## 035 — ref: reference in conditional

```stdout
healthy
```
```stderr
```
```status
0
```

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

```stdout
15
7
24
True
True
8
24
-12
-13
24
```
```stderr
```
```status
0
```

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

```stdout
42
7
```
```stderr
```
```status
0
```

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

```stdout
6
```
```stderr
```
```status
0
```

## 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops

```stdout
3
2
False
True
True
False
23
16
5
20
False
True
False
```
```stderr
```
```status
0
```

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

```stdout
99 99 88
```
```stderr
```
```status
0
```

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

```stdout
True False
```
```stderr
```
```status
0
```

## 067 — logic: a lone && shows '&&' in the error

```stdout
```
```stderr
error: unexpected '&&'
at test.ura:2:14
  |
2 |     b bool = &&
  |              ^^
aborting due to 1 error
```
```status
1
```

## 068 — logic: a lone and shows 'and' in the error

```stdout
```
```stderr
error: unexpected 'and'
at test.ura:2:14
  |
2 |     b bool = and
  |              ^^^
aborting due to 1 error
```
```status
1
```

## 081 — array: indexing a non-array

```stdout
```
```stderr
error: can't index 'i32'
at test.ura:5:17
  |
5 |     io::out($"{a[0]}")
  |                 ^
aborting due to 1 error
```
```status
1
```

## 082 — array: non-integer index

```stdout
```
```stderr
error: the index must be an integer, not 'f64'
at test.ura:5:17
  |
5 |     io::out($"{a[1.5]}")
  |                 ^
aborting due to 1 error
```
```status
1
```

## 083 — array: unknown member

```stdout
```
```stderr
error: 'i32[]' has no attributes
at test.ura:5:17
  |
5 |     io::out($"{a.size}")
  |                 ^
aborting due to 1 error
```
```status
1
```

## 104 — expressions: compound assign on chars

```stdout
```
```stderr
error: can't apply '+=' to 'i8[]' and 'i32'
at test.ura:5:7
  |
5 |     s += 1
  |       ^^
aborting due to 1 error
```
```status
1
```

## 105 — expressions: negate a string

```stdout
```
```stderr
error: can't apply '-' to 'i8[]'
at test.ura:4:14
  |
4 |     s i8[] = -"a"
  |              ^
aborting due to 1 error
```
```status
1
```

## 106 — refs: ref to a ref

```stdout
```
```stderr
error: a ref can't point to a ref
at test.ura:4:7
  |
4 |     p &&i32 = &a
  |       ^^
help: write one &: &i32
aborting due to 1 error
```
```status
1
```

## 107 — refs: missing type after &

```stdout
```
```stderr
error: unexpected '='
at test.ura:4:9
  |
4 |     p & = &a
  |         ^
aborting due to 1 error
```
```status
1
```

## 108 — refs: initialized with a value

```stdout
```
```stderr
error: expected '&i32', found 'i32'
at test.ura:4:14
  |
4 |     p &i32 = a
  |              ^
help: pass its address: &a
aborting due to 1 error
```
```status
1
```

## 109 — refs: address of an address

```stdout
```
```stderr
error: unexpected '&&'
at test.ura:4:14
  |
4 |     p &i32 = &&a
  |              ^^
aborting due to 1 error
```
```status
1
```

## 110 — null: assigned to a value

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:3:13
  |
3 |     x i32 = null
  |             ^^^^
help: declare it first, like: null i32 = 0
aborting due to 1 error
```
```status
1
```

## 111 — null: compared with a value

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:4:19
  |
4 |     b bool = a == null
  |                   ^^^^
help: declare it first, like: null i32 = 0
aborting due to 1 error
```
```status
1
```

## 112 — null: address of null

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:3:15
  |
3 |     p &i32 = &null
  |               ^^^^
help: declare it first, like: null i32 = 0
aborting due to 1 error
```
```status
1
```

## 113 — arrays: missing comma between elements

```stdout
```
```stderr
error: expected ']' after the items
at test.ura:3:18
  |
3 |     x i32[] = [1 2]
  |                  ^
help: use x i32[] = [1] 2]
error: unexpected ']'
at test.ura:3:19
  |
3 |     x i32[] = [1 2]
  |                   ^
aborting due to 2 errors
```
```status
1
```

## 114 — ref: a ref declaration cannot be bound to a plain value

```stdout
```
```stderr
error: expected '&i32', found 'i32'
at test.ura:4:14
  |
4 |     m &i32 = 5
  |              ^
aborting due to 1 error
```
```status
1
```

## 115 — ref: a non-nullable value cannot be compared to null

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:5:21
  |
5 |     io::out($"{x == null}\n")
  |                     ^^^^
help: declare it first, like: null i32 = 0
aborting due to 1 error
```
```status
1
```

## 116 — format: storing $"..." in i8[] is rejected

```stdout
```
```stderr
error: storing $"..." in i8[] frees the text
at test.ura:4:14
  |
4 |     s i8[] = $"hi {1}"
  |              ^
help: store it in a String
aborting due to 1 error
```
```status
1
```

## 117 — from: 'from' as a parameter name is an error, not a crash

```stdout
```
```stderr
error: 'from' is a keyword, not a name
at test.ura:2:10
  |
2 | fn slide(from i32) i32:
  |          ^^^^
help: rename it, like: start   'from' only goes in: struct Dog from Animal:
aborting due to 1 error
```
```status
1
```

## 118 — spec: ? needs a spec on the left

```stdout
```
```stderr
error: '?' needs a spec on the left, found 'i32'
at test.ura:5:15
  |
5 |     n i32 = 1 ? 2
  |               ^
help: write it like: got ? fallback
aborting due to 1 error
```
```status
1
```

## 119 — spec: ? rejects a fallback of another type

```stdout
```
```stderr
error: can't apply '?' to 'Maybe<i32>' and 'i8[]'
at test.ura:5:32
  |
5 |     n i32 = Maybe<i32>::none() ? "no"
  |                                ^
help: the fallback must be the later case value, or the same spec
aborting due to 1 error
```
```status
1
```

## 120 — spec: ? rejects a later case with no value

```stdout
```
```stderr
error: '?' needs each later case to hold one value
at test.ura:7:24
  |
7 |     n i32 = Flag::on() ? 1
  |                        ^
help: keep the same spec on the right
aborting due to 1 error
```
```status
1
```

## 121 — spec: operator ? is rejected

```stdout
```
```stderr
error: expected an operator after 'operator'
at test.ura:4:1
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  | ^^^^^^^^
help: write one, like: operator + (left &Vec, right &Vec) Vec:
error: expected '(' after the function name
at test.ura:4:10
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |          ^
help: use operator() ? (left Maybe<i32>, right i32) i32:
error: expected ':' after the function header
at test.ura:4:10
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |          ^
help: use operator: ? (left Maybe<i32>, right i32) i32:
error: expected ')' to close the group
at test.ura:4:28
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |                            ^
help: use operator ? (left Maybe<i32>), right i32) i32:
error: unexpected ','
at test.ura:4:28
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |                            ^
error: unexpected ')'
at test.ura:4:39
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |                                       ^
error: unexpected ':'
at test.ura:4:44
  |
4 | operator ? (left Maybe<i32>, right i32) i32:
  |                                            ^
aborting due to 7 errors
```
```status
1
```

## 122 — spec: ? with nothing on the right is an error

```stdout
```
```stderr
error: expected a value after '?'
at test.ura:5:32
  |
5 |     n i32 = Maybe<i32>::none() ?
  |                                ^
aborting due to 1 error
```
```status
1
```

