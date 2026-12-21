# 01-basics

## index

- 001 — variables: declare with a value
- 002 — variables: reassign
- 003 — variables: use another variable
- 004 — variables: compound assignment
- 005 — variables: declare variable
- 006 — array: declarations without a value start at zero
- 007 — bool: a bool variable
- 008 — bool: False skips the branch
- 009 — bool: a comparison stored in a bool, reassigned
- 010 — bool: bool parameters and return values
- 011 — bool: or between bool variables
- 012 — bool: a bool as a while condition
- 013 — bool: a bool default value is False
- 015 — char: print chars
- 016 — char: compare chars
- 017 — char: order of chars
- 018 — char: escaped chars
- 019 — char: reassign a char
- 020 — char: char parameter and return value
- 021 — char: a char decides a loop
- 022 — char: default value of a char is '\0'
- 023 — char: declaring char/i8 variable
- 024 — if: if / elif / else chain
- 025 — if: every comparison
- 026 — if: and / or
- 027 — if: body on the same line
- 028 — if: nested ifs
- 029 — if: no branch taken: code after the if runs
- 030 — if: recursion
- 031 — if: a variable declared in a block
- 032 — if: basic if
- 033 — if: basic if/elif/else chain
- 034 — if: ifs with comparision operators
- 035 — if: nested ifs
- 036 — if: logic operators and/or
- 037 — while: count to 10
- 038 — while: break
- 039 — while: continue
- 040 — while: nested loops
- 041 — while: break leaves only the inner loop
- 042 — while: continue in the inner loop
- 043 — while: return from inside a loop
- 044 — while: loop that never runs
- 045 — while: loop in a function, called from main
- 046 — while: basic while loop
- 047 — while: break
- 048 — while: continue
- 049 — while: nested whiles
- 050 — while: get crazy
- 051 — function: parameters and calls
- 052 — function: call before the definition
- 053 — function: nested calls
- 054 — function: a parameter is a copy
- 055 — function: call result in a variable
- 056 — function: void function and bare return
- 057 — function: function inside a function
- 058 — function: calling function before declaration
- 059 — function: math op on functions
- 060 — function: bare return in a void function
- 061 — proto: printf with a number
- 062 — proto: several extra arguments
- 063 — proto: exit from C
- 064 — proto: escapes
- 065 — proto: printf returns how many chars it wrote
- 066 — proto: printf in a loop
- 067 — proto: proto function
- 068 — proto: escaped characters
- 069 — global scope: a global variable changed by a function
- 070 — crazy: mutual recursion, used before it's declared
- 071 — crazy: gcd, printf with many arguments
- 072 — crazy: collatz: a parameter changed in a loop
- 073 — crazy: the 20th prime: continue, break, a bool function
- 074 — crazy: return from two nested loops
- 075 — crazy: operator precedence soup
- 076 — crazy: negative numbers: signed / and %
- 077 — crazy: ackermann: deep recursion, a call as an argument
- 078 — crazy: one name declared in sibling blocks
- 079 — crazy: script: a global counts recursive calls
- 080 — crazy: script: nested loops with continue and break at file level
- 081 — if: inline statement, else on the same line
- 082 — if: an if as the returned value
- 083 — if: an if value with elif
- 084 — if: an if used as a value needs an else
- 085 — while: inline loop body
- 086 — operator: arithmetic with precedence (2*3 + 20/4 - 1)
- 087 — operator: reassign an existing variable (2*10 + 3)
- 088 — operator: modulo
- 089 — operator: comparisons produce bools (with precedence)
- 090 — proto: a string passed to a fn with an i8[] param
- 091 — variables: unary minus on a variable and a parameter
- 092 — global scope: a top-level statement runs before main
- 093 — function: early bare return in a void function
- 094 — tokenizer: a block comment over two lines, /*/ does not close it
- 095 — calls: arguments over several lines
- 096 — variables: a number literal takes the type of its i8 target
- 097 — variables: a variable first set inside an if still starts at zero
- 098 — unsigned: a number that doesn't fit in u8
- 099 — bool: not on an i32
- 100 — tokenizer error: unknown character
- 101 — tokenizer error: unclosed string
- 102 — tokenizer error: unclosed character
- 103 — tokenizer error: unknown escape
- 104 — tokenizer error: unclosed comment
- 105 — tokenizer error: number too big for i32
- 106 — tokenizer: indentation that is not a multiple of 4 works
- 107 — tokenizer error: two errors in one file: both are shown
- 108 — parser error: missing : after a function header
- 109 — parser error: missing ( after a function name
- 110 — parser error: missing ) after the parameters
- 111 — parser error: a parameter with no type
- 112 — parser error: missing : after an if condition
- 113 — parser error: missing : after a while condition
- 114 — parser error: else with a condition
- 115 — parser error: elif without an if
- 116 — parser error: unclosed (
- 117 — parser error: unclosed ( in a call
- 118 — name error: undeclared variable
- 119 — name error: a typo in a variable name
- 120 — name error: undeclared function
- 121 — name error: a typo in a function name
- 122 — name error: wrong number of arguments
- 123 — name error: break outside a loop
- 124 — name error: continue outside a loop
- 125 — name error: calling a variable
- 126 — tokenizer: unexpected character
- 127 — tokenizer: unterminated character
- 128 — tokenizer: empty character
- 129 — tokenizer: integer too big for i32
- 130 — functions: unclosed parameters
- 131 — functions: parameter without a type
- 132 — functions: missing comma between parameters
- 133 — structs: dot on a non-struct
- 134 — variables: used outside its block
- 135 — variables: assigned without a declaration
- 136 — expressions: unclosed parenthesis
- 137 — expressions: unexpected parenthesis
- 138 — expressions: add a number and a string
- 139 — expressions: and on numbers
- 140 — calls: unknown function
- 141 — calls: too many arguments
- 142 — calls: wrong argument type
- 143 — calls: missing comma between arguments
- 144 — calls: unclosed call
- 145 — calls: call a variable
- 146 — types: string into i8
- 147 — types: number too big for i8
- 148 — types: wrong return type
- 149 — types: value returned from a void fn
- 150 — types: bare return in a fn with a type
- 151 — types: number as an if condition
- 152 — types: number as a while condition
- 153 — control flow: continue outside a loop
- 154 — control flow: elif without if
- 155 — control flow: else without if
- 156 — control flow: missing colon after if
- 157 — control flow: missing colon after elif
- 158 — control flow: missing colon after else
- 159 — control flow: missing colon after while
- 160 — control flow: else with a condition
- 161 — recovery: three analysis errors
- 162 — recovery: two syntax errors in two functions
- 163 — diagnostics: error past line 9
- 164 — function: bare return in a void function
- 165 — type: boolean type
- 166 — builtin: puts: simple messages, char comparison on hero grade
- 167 — builtin: proto printf: hello world with a format string
- 168 — function: return an integer literal
- 169 — function: declare a variable and return it
- 170 — function: function parameters and a direct call
- 171 — function: forward reference: call a function declared later
- 172 — function: a call used as an argument to another call
- 173 — function: a by-value parameter does not change the caller
- 174 — function: calling a function that does not exist
- 175 — function: a variadic call missing its required arguments
- 176 — lexer: unterminated string literal
- 177 — lexer: unterminated character literal
- 178 — lexer: an unexpected character
- 179 — lexer: as with no type after it
- 180 — lexer: a call with no closing parenthesis
- 181 — lexer: an unexpected token in an expression
- 182 — literal: bool literals: declare, zero-init, bool function, reassign
- 183 — float: a compound bitwise operator is rejected
- 184 — functions: return at top level
- 185 — operator: & between two values is bit and, alone it is an address
- 186 — function: a local function changes the variables of its parent, also nested and recursive
- 187 — function: a local function uses a parent struct and a function declared after main
- 188 — operator: all comparison ops on hero/enemy stats
- 189 — operator: compound assignment += -= *= /= %=
- 190 — operator: and / or with comparisons and precedence
- 191 — variable: hero stats: declare all common types
- 192 — variable: reassignment: hp loss, xp gain, mp drain
- 193 — variable: all primitive types in one place
- 194 — unsigned: u8 wraps, u32 divides and compares unsigned, u64, casts
- 195 — bool: not, with and / or and in if / elif
- 196 — float: 2.5f is an f32
- 197 — float: a negative literal into an f32 takes f32, like 2.5 does
- 198 — array: any integer type is an index, an unsigned one is zero-extended
- 199 — sizeof: takes a struct type name
- 200 — operator: logical ops: &&, ||, !, and, or, not
- 201 — operator: a comparison result is a bool, not an i32
- 202 — variable: redeclaring a variable in the same scope
- 203 — variable: using a name that was never declared
- 204 — variable: assigning to a name that was never declared
- 205 — variable: a variable does not outlive the block that declared it
- 206 — variable: redeclaring a global
- 207 — variable: a bool takes only True or False
- 208 — variable: assigning a string or a struct to an integer
- 209 — use: a package that doesn't exist
- 210 — variables: a variable with the name of a parameter
- 211 — operator: all arithmetic ops in dungeon combat context
- 212 — bool: i1 and bool are the same type
- 213 — operator: bitwise & | ^ << >> on scalars, compound forms, & stays a ref before a type, >> closes nested templates
- 214 — joined strings: two literals on two lines are one string
- 215 — joined strings: as a call argument
- 216 — joined strings: escapes and quotes inside
- 217 — operator: type mismatch between operands
- 218 — variable: a use before a shadowing declaration binds to the outer one
- 219 — variables: the type written before the name
- 220 — ref: &T and T[] are the same pointer, passed across with as
- 221 — literal: underscores in an integer
- 222 — literal: spaces in an integer
- 223 — joined numbers: digits on later lines are one number

---

## 001 — variables: declare with a value

```ura
// expect: 10
fn main() i32:
    a i32 = 10
    return a
```

---

## 002 — variables: reassign

```ura
// expect: 20
fn main() i32:
    a i32 = 10
    a = 20
    return a
```

---

## 003 — variables: use another variable

```ura
// expect: 30
fn main() i32:
    a i32 = 10
    b i32 = a * 2
    a = a + b
    return a
```

---

## 004 — variables: compound assignment

```ura
// expect: 21
fn main() i32:
    a i32 = 10
    b i32 = a * 2
    a = a + b
    a += 5
    a -= 3
    a *= 2
    a /= 4
    a %= 5
    return a + b
```

---

## 005 — variables: declare variable

```ura
fn main() i32:
    a i32 = 10
    a = 20
    return 0
```

---

## 006 — array: declarations without a value start at zero

```ura
// expect: 0
fn main() i32:
    x i32
    b bool
    c char
    if b or c != '\0':
        return 1
    return x
```

---

## 007 — bool: a bool variable

```ura
// expect: 1
fn main() i32:
    flag bool = True
    if flag:
        return 1
    return 0
```

---

## 008 — bool: False skips the branch

```ura
// expect: 0
fn main() i32:
    flag bool = False
    if flag:
        return 1
    return 0
```

---

## 009 — bool: a comparison stored in a bool, reassigned

```ura
// expect: 2
fn main() i32:
    a i32 = 5
    big bool = a > 3
    n i32 = 0
    if big:
        n += 1
    big = a > 9
    if big:
        n += 10
    big = False
    if big:
        n += 100
    if big == False:
        n += 1
    return n
```

---

## 010 — bool: bool parameters and return values

```ura
// expect: 3
fn is_even(n i32) bool:
    return n % 2 == 0

fn both(a bool, b bool) bool:
    return a and b

fn main() i32:
    n i32 = 0
    if is_even(4):
        n += 1
    if both(is_even(2), is_even(6)):
        n += 2
    if both(is_even(2), is_even(7)):
        n += 10
    return n
```

---

## 011 — bool: or between bool variables

```ura
// expect: 5
fn main() i32:
    a bool = False
    b bool = True
    n i32 = 0
    if a or b:
        n += 5
    if a and b:
        n += 50
    return n
```

---

## 012 — bool: a bool as a while condition

```ura
// expect: 4
fn main() i32:
    i i32 = 0
    going bool = True
    while going:
        i += 1
        going = i < 4
    return i
```

---

## 013 — bool: a bool default value is False

```ura
// expect: 7
fn main() i32:
    flag bool
    if flag:
        return 1
    return 7
```

---

## 015 — char: print chars

```ura
// stdout: a b
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    c1 char = 'a'
    c2 i8 = 'b'
    printf("%c %c\n", c1, c2)
    return 0
```

---

## 016 — char: compare chars

```ura
// expect: 2
fn main() i32:
    c char = 'x'
    n i32 = 0
    if c == 'x':
        n += 1
    if c != 'y':
        n += 1
    if c == 'z':
        n += 10
    return n
```

---

## 017 — char: order of chars

```ura
// expect: 3
fn main() i32:
    c char = 'm'
    n i32 = 0
    if c > 'a':
        n += 1
    if c < 'z':
        n += 1
    if c >= 'm' and c <= 'm':
        n += 1
    return n
```

---

## 018 — char: escaped chars

```ura
// stdout: [
// stdout: ]
// stdout: [	]
// stdout: ['] [\]
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    nl char = '\n'
    tab char = '\t'
    printf("[%c]\n", nl)
    printf("[%c]\n", tab)
    printf("[%c] [%c]\n", '\'', '\\')
    return 0
```

---

## 019 — char: reassign a char

```ura
// stdout: q
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    c char = 'p'
    c = 'q'
    printf("%c\n", c)
    return 0
```

---

## 020 — char: char parameter and return value

```ura
// stdout: Y N
// expect: 0
proto printf(fmt i8[], ...) i32

fn answer(yes bool) char:
    if yes:
        return 'Y'
    return 'N'

fn show(c char):
    printf("%c", c)

fn main() i32:
    show(answer(True))
    printf(" ")
    show(answer(False))
    printf("\n")
    return 0
```

---

## 021 — char: a char decides a loop

```ura
// expect: 4
fn main() i32:
    c char = 'a'
    n i32 = 0
    while c != 'e':
        n += 1
        if n == 1:
            c = 'b'
        elif n == 2:
            c = 'c'
        elif n == 3:
            c = 'd'
        else:
            c = 'e'
    return n
```

---

## 022 — char: default value of a char is '\0'

```ura
// expect: 1
fn main() i32:
    c char
    if c == '\0':
        return 1
    return 0
```

---

## 023 — char: declaring char/i8 variable

```ura
proto exit(code i32)

fn main() i32:
    c1 char = 'a'
    c2 i8 = 'b'
```

---

## 024 — if: if / elif / else chain

```ura
// expect: 123
fn grade(n i32) i32:
    if n < 10:
        return 1
    elif n < 20:
        return 2
    else:
        return 3

fn main() i32:
    return grade(5) * 100 + grade(15) * 10 + grade(25)
```

---

## 025 — if: every comparison

```ura
// expect: 6
fn main() i32:
    a i32 = 5
    n i32 = 0
    if a == 5:
        n += 1
    if a != 4:
        n += 1
    if a < 6:
        n += 1
    if a <= 5:
        n += 1
    if a > 4:
        n += 1
    if a >= 5:
        n += 1
    if a > 5:
        n += 100
    return n
```

---

## 026 — if: and / or

```ura
// expect: 11
fn main() i32:
    a i32 = 5
    n i32 = 0
    if a > 1 and a < 10:
        n += 1
    if a < 1 or a == 5:
        n += 10
    if a < 1 and a == 5:
        n += 100
    return n
```

---

## 027 — if: body on the same line

```ura
// expect: 3
fn main() i32:
    a i32 = 5
    n i32 = 0
    if a > 3: n += 1
    if a > 9: n += 10
    if a == 5: n += 2
    return n
```

---

## 028 — if: nested ifs

```ura
// expect: 1
fn main() i32:
    a i32 = 5
    b i32 = 7
    if a == 5:
        if b == 7:
            return 1
        return 2
    return 3
```

---

## 029 — if: no branch taken: code after the if runs

```ura
// expect: 9
fn main() i32:
    a i32 = 1
    if a == 2:
        a = 100
    elif a == 3:
        a = 200
    return a + 8
```

---

## 030 — if: recursion

```ura
fn fact(n i32) i32:
    if n <= 1:
        return 1
    return n * fact(n - 1)

fn main() i32:
    return fact(5)
```

---

## 031 — if: a variable declared in a block

```ura
// expect: 3
fn main() i32:
    a i32 = 1
    if a == 1:
        b i32 = 2
        a = a + b
    return a
```

---

## 032 — if: basic if

```ura
fn main() i32:
    a i32 = 0
    if a < 1:
        return 1
    return 2
```

---

## 033 — if: basic if/elif/else chain

```ura
fn main() i32:
    a i32 = 0
    if a < 1:
        return 1
    elif a < 2:
        return 2
    else:
        return 3
    return a
```

---

## 034 — if: ifs with comparision operators

```ura
fn main() i32:
    a i32 = 5
    n i32 = 0
    if a > 3: n = n + 1
    if a > 5: n = n + 10
    if a < 6: n = n + 1
    if a < 5: n = n + 10
    if a >= 5: n = n + 1
    if a >= 6: n = n + 10
    if a <= 5: n = n + 1
    if a <= 4: n = n + 10
    if a == 5: n = n + 1
    if a == 4: n = n + 10
    if a != 4: n = n + 1
    if a != 5: n = n + 10
    return n
```

---

## 035 — if: nested ifs

```ura
fn main() i32:
    a i32 = 5
    b i32 = 7
    if a == 5:
        if b == 7: return 1
        return 2
    return 3
```

---

## 036 — if: logic operators and/or

```ura
fn main() i32:
    a i32 = 5
    if a > 1 and a < 10:
        return 1
    return 0
```

---

## 037 — while: count to 10

```ura
// expect: 10
fn main() i32:
    a i32 = 0
    while a < 10:
        a += 1
    return a
```

---

## 038 — while: break

```ura
// expect: 3
fn main() i32:
    a i32 = 0
    while a < 10:
        if a == 3:
            break
        a += 1
    return a
```

---

## 039 — while: continue

```ura
// expect: 25   (1 + 3 + 5 + 7 + 9)
fn main() i32:
    i i32 = 0
    sum i32 = 0
    while i < 10:
        i += 1
        if i % 2 == 0:
            continue
        sum += i
    return sum
```

---

## 040 — while: nested loops

```ura
// expect: 12   (3 x 4)
fn main() i32:
    i i32 = 0
    c i32 = 0
    while i < 3:
        j i32 = 0
        while j < 4:
            c += 1
            j += 1
        i += 1
    return c
```

---

## 041 — while: break leaves only the inner loop

```ura
// expect: 3
fn main() i32:
    i i32 = 0
    c i32 = 0
    while i < 3:
        while c < 100:
            c += 1
            break
        i += 1
    return c
```

---

## 042 — while: continue in the inner loop

```ura
// expect: 6   (j = 1 and j = 3, three times)
fn main() i32:
    i i32 = 0
    c i32 = 0
    while i < 3:
        j i32 = 0
        while j < 4:
            j += 1
            if j % 2 == 0:
                continue
            c += 1
        i += 1
    return c
```

---

## 043 — while: return from inside a loop

```ura
// expect: 7
fn main() i32:
    i i32 = 0
    while i < 100:
        if i == 7:
            return i
        i += 1
    return 0
```

---

## 044 — while: loop that never runs

```ura
// expect: 5
fn main() i32:
    a i32 = 5
    while a < 0:
        a = 100
    return a
```

---

## 045 — while: loop in a function, called from main

```ura
// expect: 55   (1 + 2 + ... + 10)
fn sum_to(n i32) i32:
    total i32 = 0
    i i32 = 1
    while i <= n:
        total += i
        i += 1
    return total

fn main() i32:
    return sum_to(10)
```

---

## 046 — while: basic while loop

```ura
fn main() i32:
    a i32 = 0
    while a < 10:
        a = a + 1
    return a
```

---

## 047 — while: break

```ura
fn main() i32:
    a i32 = 0
    while a < 10:
        if a == 3:
            break
        a = a + 1
    return a
```

---

## 048 — while: continue

```ura
fn main() i32:
    a i32 = 0
    while a < 10:
        if a == 3:
            a = a + 2
            continue
        a = a + 1
    return a
```

---

## 049 — while: nested whiles

```ura
// break leaves only the innermost loop
// expect: 3
fn main() i32:
    i i32 = 0
    c i32 = 0
    while i < 3:
        while True: c = c + 1 break
        i = i + 1
    return c
```

---

## 050 — while: get crazy

```ura
fn main() i32:
    i i32 = 0
    c i32 = 0
    while i < 3:
        j i32 = 0
        while j < 4:
            c = c + 1
            j = j + 1
        i = i + 1
    return c
```

---

## 051 — function: parameters and calls

```ura
// expect: 25
fn square(x i32) i32:
    return x * x

fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    return add(square(3), square(4))
```

---

## 052 — function: call before the definition

```ura
// expect: 18
fn main() i32:
    return later(2)

fn later(n i32) i32:
    return n * 9
```

---

## 053 — function: nested calls

```ura
// expect: 3
fn inc(x i32) i32:
    return x + 1

fn main() i32:
    return inc(inc(inc(0)))
```

---

## 054 — function: a parameter is a copy

```ura
// expect: 56
fn bump(x i32) i32:
    x += 1
    return x

fn main() i32:
    a i32 = 5
    b i32 = bump(a)
    return a * 10 + b
```

---

## 055 — function: call result in a variable

```ura
// expect: 14
fn twice(n i32) i32:
    return n * 2

fn main() i32:
    a i32 = twice(3)
    b i32 = twice(a) + 2
    return b
```

---

## 056 — function: void function and bare return

```ura
// expect: 4
fn nothing():
    return

fn main() i32:
    nothing()
    return 4
```

---

## 057 — function: function inside a function

```ura
// expect: 7
fn main() i32:
    fn help() i32:
        return 7
    return help()
```

---

## 058 — function: calling function before declaration

```ura
fn main() i32:
    return later()

fn later() i32:
    return 9
```

---

## 059 — function: math op on functions

```ura
fn square(x i32) i32:
    return x * x

fn main() i32:
    return square(3) + square(4)
```

---

## 060 — function: bare return in a void function

```ura
fn foo(a i32):
    return

fn foo(a bool):
    return

fn main() i32:
    foo(1)
    foo(True)
    return 7
```

---

## 061 — proto: printf with a number

```ura
// stdout: hello 42
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    printf("hello %d\n", 42)
    return 0
```

---

## 062 — proto: several extra arguments

```ura
// stdout: 1 + 2 = 3
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    a i32 = 1
    b i32 = 2
    printf("%d + %d = %d\n", a, b, a + b)
    return 0
```

---

## 063 — proto: exit from C

```ura
// expect: 10
proto exit(code i32)

fn main() i32:
    exit(10)
    return 0
```

---

## 064 — proto: escapes

```ura
// stdout: a	b
// stdout: "quoted" \ done
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    printf("a\tb\n")
    printf("\"quoted\" \\ done\n")
    return 0
```

---

## 065 — proto: printf returns how many chars it wrote

```ura
// stdout: abc
// expect: 3
proto printf(fmt i8[], ...) i32

fn main() i32:
    return printf("abc")
```

---

## 066 — proto: printf in a loop

```ura
// stdout: 0 1 2
// expect: 0
proto printf(fmt i8[], ...) i32

fn main() i32:
    i i32 = 0
    while i < 3:
        printf("%d", i)
        if i < 2:
            printf(" ")
        i += 1
    printf("\n")
    return 0
```

---

## 067 — proto: proto function

```ura
proto exit(code i32)

fn main() i32:
    exit(10)
```

---

## 068 — proto: escaped characters

```ura
proto printf(s i8[], ...)

fn main() i32:
    printf("tab\there\n")
    return 0
```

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

## 070 — crazy: mutual recursion, used before it's declared

```ura
// expect: 3
fn is_even(n i32) bool:
    if n == 0: return True
    return is_odd(n - 1)

fn is_odd(n i32) bool:
    if n == 0: return False
    return is_even(n - 1)

fn main() i32:
    r i32 = 0
    if is_even(10): r += 1
    if is_odd(7): r += 2
    if is_even(3): r += 4
    return r
```

---

## 071 — crazy: gcd, printf with many arguments

```ura
// stdout: 12 1 4
// expect: 13
proto printf(fmt i8[], ...) i32

fn gcd(a i32, b i32) i32:
    if b == 0: return a
    return gcd(b, a % b)

fn main() i32:
    x i32 = gcd(84, 36)
    y i32 = gcd(17, 5)
    printf("%d %d %d\n", x, y, gcd(x, 4))
    return x + y
```

---

## 072 — crazy: collatz: a parameter changed in a loop

```ura
// expect: 111
fn steps(n i32) i32:
    c i32 = 0
    while n != 1:
        if n % 2 == 0:
            n /= 2
        else:
            n = n * 3 + 1
        c += 1
    return c

fn main() i32:
    return steps(27)
```

---

## 073 — crazy: the 20th prime: continue, break, a bool function

```ura
// expect: 71
fn is_prime(n i32) bool:
    if n < 2: return False
    d i32 = 2
    while d * d <= n:
        if n % d == 0: return False
        d += 1
    return True

fn main() i32:
    count i32 = 0
    n i32 = 0
    while n < 100:
        n += 1
        if is_prime(n) == False: continue
        count += 1
        if count == 20: break
    return n
```

---

## 074 — crazy: return from two nested loops

```ura
// expect: 67
fn main() i32:
    i i32 = 1
    while i < 20:
        j i32 = i
        while j < 20:
            if i * j == 42 and i + j == 13:
                return i * 10 + j
            j += 1
        i += 1
    return 0
```

---

## 075 — crazy: operator precedence soup

```ura
// expect: 217   (a 5, b 0, c 5, d 2: 5*40 + 0*7 + 5*3 + 2)
fn main() i32:
    a i32 = 1 + 2 * 3 - 4 / 2 % 3
    b i32 = (1 + 2) * (3 - 4 / 2) % 3
    c i32 = 10 - 3 - 2
    d i32 = 100 / 10 / 5
    return a * 40 + b * 7 + c * 3 + d
```

---

## 076 — crazy: negative numbers: signed / and %

```ura
// expect: 98   (-3 - 1 - 3 + 5, plus 100)
fn main() i32:
    a i32 = -7 / 2
    b i32 = -7 % 3
    c i32 = 0 - a * b
    d i32 = -(-5)
    return a + b + c + d + 100
```

---

## 077 — crazy: ackermann: deep recursion, a call as an argument

```ura
// expect: 61
fn ack(m i32, n i32) i32:
    if m == 0: return n + 1
    if n == 0: return ack(m - 1, 1)
    return ack(m - 1, ack(m, n - 1))

fn main() i32:
    return ack(3, 3)
```

---

## 078 — crazy: one name declared in sibling blocks

```ura
// expect: 130   (10 + 20 + 0 + 100)
fn main() i32:
    x i32 = 1
    r i32 = 0
    if x == 1:
        y i32 = 10
        r += y
    if x == 1:
        y i32 = 20
        r += y
    i i32 = 0
    while i < 2:
        z i32 = i * 100
        r += z
        i += 1
    return r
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

---

## 081 — if: inline statement, else on the same line

```ura
// expect: 100
fn main() i32:
    x i32 = 5
    y i32 = 0
    if x == 30: y = 0 else: y = 100
    return y
```

---

## 082 — if: an if as the returned value

```ura
// expect: 12
fn main() i32:
    b i32 = 10
    return if b == 10: 12 else: 15
```

---

## 083 — if: an if value with elif

```ura
// expect: 2
fn main() i32:
    a i32 = 0
    b i32 = 1
    x i32 = if a == 1: 1 elif b == 1: 2 else: 3
    return x
```

---

## 084 — if: an if used as a value needs an else

```ura
// error: an if used as a value needs an else
fn main() i32:
    a i32 = 1
    x i32 = if a == 1: 1
    return x
```

---

## 085 — while: inline loop body

```ura
// expect: 7
fn main() i32:
    n i32 = 5
    while n > 0: n -= 1
    return n + 7
```

---

## 086 — operator: arithmetic with precedence (2*3 + 20/4 - 1)

```ura
// expect: 10

fn main() i32:
    return 2 * 3 + 20 / 4 - 1
```

---

## 087 — operator: reassign an existing variable (2*10 + 3)

```ura
// expect: 23

fn main() i32:
    a i32 = 2
    a = a * 10 + 3
    return a
```

---

## 088 — operator: modulo

```ura
// expect: 2

fn main() i32:
    return 17 % 5
```

---

## 089 — operator: comparisons produce bools (with precedence)

```ura
// expect: 3

fn main() i32:
    a i32 = 5
    b i32 = 9
    t bool = a < b
    u bool = a == 5
    v bool = b != a
    w bool = b >= 9
    x bool = a <= 4
    y bool = a > b
    z bool = a is 5
    m bool = a + 1 < b * 2
    return 3
```

---

## 090 — proto: a string passed to a fn with an i8[] param

```ura
// stdout: hi ura
// expect: 0
proto printf(fmt i8[], ...) i32

fn greet(name i8[]):
    printf("hi %s\n", name)

fn main() i32:
    greet("ura")
    return 0
```

---

## 091 — variables: unary minus on a variable and a parameter

```ura
// expect: 12   (neg(-5) + 7)
fn neg(n i32) i32:
    return -n

fn main() i32:
    a i32 = 5
    b i32 = -a
    return neg(b) + -(-7)
```

---

## 092 — global scope: a top-level statement runs before main

```ura
// expect: 15
count i32 = 10
count += 5

fn main() i32:
    return count
```

---

## 093 — function: early bare return in a void function

```ura
// expect: 3
total i32 = 0

fn add_small(n i32):
    if n > 2:
        return
    total += n

fn main() i32:
    add_small(1)
    add_small(5)
    add_small(2)
    return total
```

---

## 094 — tokenizer: a block comment over two lines, /*/ does not close it

```ura
// expect: 5
/*/ this comment opens with slash star slash
   and goes on until here */
fn main() i32:
    return 5
```

---

## 095 — calls: arguments over several lines

```ura
// expect: 6
fn add(a i32, b i32, c i32) i32:
    return a + b + c

fn main() i32:
    return add(
        1,
        2,
    3)
```

---

## 096 — variables: a number literal takes the type of its i8 target

```ura
// expect: 1
fn main() i32:
    c i8 = 5
    if c == 5:
        return 1
    return 0
```

---

## 097 — variables: a variable first set inside an if still starts at zero

```ura
// expect: 13
fn main() i32:
    a i32 = 10
    b i32
    c i32
    if a > 50:
        c = 7
    if a > 5:
        b = 3
    return a + b + c
```

---

## 098 — unsigned: a number that doesn't fit in u8

```ura
fn main() i32:
    x u8 = 256
    return 0
```

---

## 099 — bool: not on an i32

```ura
fn main() i32:
    x i32 = 5
    return not x
```

---

## 100 — tokenizer error: unknown character

```ura
// error: unknown character '`'
// help: remove it
fn main() i32:
    x i32 = 5 ` 3
    return x
```

---

## 101 — tokenizer error: unclosed string

```ura
// error: unclosed string
// help: add " at the end
fn main() i32:
    s i8[] = "abc
    return 0
```

---

## 102 — tokenizer error: unclosed character

```ura
// error: unclosed character
// help: add ' after the character
fn main() i32:
    c char = 'a
    return 0
```

---

## 103 — tokenizer error: unknown escape

```ura
// error: unknown escape '\q'
// help: the escapes are \n \t \r \0 \\ \" \'
fn main() i32:
    s i8[] = "a\qb"
    return 0
```

---

## 104 — tokenizer error: unclosed comment

```ura
// error: unclosed comment
// help: add */ to close it
fn main() i32:
    /* this never ends
    return 0
```

---

## 105 — tokenizer error: number too big for i32

```ura
// error: 99999999999 doesn't fit in i32
// help: i32 goes from -2147483648 to 2147483647
fn main() i32:
    x i32 = 99999999999
    return 0
```

---

## 106 — tokenizer: indentation that is not a multiple of 4 works

```ura
// expect: 7
fn main() i32:
   a i32 = 7
   if a == 7:
         return a
   return 0
```

---

## 107 — tokenizer error: two errors in one file: both are shown

```ura
// error: unknown character '`'
// error: unknown character '@'
fn main() i32:
    x i32 = 5 ` 3
    y i32 = 2 @ 1
    return 0
```

---

## 108 — parser error: missing : after a function header

```ura
// error: expected ':' after the function header
// help: use fn main() i32:
fn main() i32
    return 0
```

---

## 109 — parser error: missing ( after a function name

```ura
// error: expected '(' after the function name
// help: use fn main() i32:
fn main i32:
    return 0
```

---

## 110 — parser error: missing ) after the parameters

```ura
// error: expected ')' after the parameters
// help: use fn add(a i32, b i32) i32:
fn add(a i32, b i32 i32:
    return a + b

fn main() i32:
    return 0
```

---

## 111 — parser error: a parameter with no type

```ura
// error: parameter 'a' has no type
// help: use a i32
fn twice(a) i32:
    return a * 2

fn main() i32:
    return 0
```

---

## 112 — parser error: missing : after an if condition

```ura
// error: expected ':' after the if condition
// help: use if x > 1:
fn main() i32:
    x i32 = 2
    if x > 1
        return 1
    return 0
```

---

## 113 — parser error: missing : after a while condition

```ura
// error: expected ':' after the while condition
// help: use while i < 3:
fn main() i32:
    i i32 = 0
    while i < 3
        i += 1
    return i
```

---

## 114 — parser error: else with a condition

```ura
// error: else has no condition
// help: use elif x > 1:
fn main() i32:
    x i32 = 2
    if x == 0:
        return 0
    else x > 1:
        return 1
    return 2
```

---

## 115 — parser error: elif without an if

```ura
// error: elif without an if before it
// help: use if x == 1:
fn main() i32:
    x i32 = 1
    elif x == 1:
        return 1
    return 0
```

---

## 116 — parser error: unclosed (

```ura
// error: expected ')' to close this '('
// help: use x i32 = (1 + 2)
fn main() i32:
    x i32 = (1 + 2
    return x
```

---

## 117 — parser error: unclosed ( in a call

```ura
// error: expected ')' to close the call to 'add'
// help: use return add(1, 2)
fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    return add(1, 2
```

---

## 118 — name error: undeclared variable

```ura
// error: undeclared variable 'y'
// help: declare it first, like: y i32 = 0
fn main() i32:
    x i32 = 1
    return y
```

---

## 119 — name error: a typo in a variable name

```ura
// error: undeclared variable 'cuont'
// help: did you mean 'count'?
fn main() i32:
    count i32 = 3
    return cuont
```

---

## 120 — name error: undeclared function

```ura
// error: no function named 'foo'
fn main() i32:
    return foo()
```

---

## 121 — name error: a typo in a function name

```ura
// error: no function named 'ad'
// help: did you mean 'add'?
fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    return ad(1, 2)
```

---

## 122 — name error: wrong number of arguments

```ura
// error: 'add' takes 2 arguments, not 1
// help: fn add(a i32, b i32) i32
fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    return add(1)
```

---

## 123 — name error: break outside a loop

```ura
// error: break outside a loop or match
// help: break only works inside a while or a match
fn main() i32:
    break
    return 0
```

---

## 124 — name error: continue outside a loop

```ura
// error: continue outside a loop
// help: continue only works inside a while
fn main() i32:
    if True:
        continue
    return 0
```

---

## 125 — name error: calling a variable

```ura
// error: 'x' is a variable, not a function
fn main() i32:
    x i32 = 1
    return x()
```

---

## 126 — tokenizer: unexpected character

```ura
fn main() i32:
    x i32 = 5 `
    return x
```

---

## 127 — tokenizer: unterminated character

```ura
fn main() i32:
    c i8 = 'a
    return 0
```

---

## 128 — tokenizer: empty character

```ura
// expect: 0
fn main() i32:
    c i8 = ''
    if c == '\0':
        return 0
    return 1
```

---

## 129 — tokenizer: integer too big for i32

```ura
fn main() i32:
    x i32 = 99999999999
    return x
```

---

## 130 — functions: unclosed parameters

```ura
fn add(a i32:
    return a

fn main() i32:
    return 0
```

---

## 131 — functions: parameter without a type

```ura
fn f(a) i32:
    return 0

fn main() i32:
    return 0
```

---

## 132 — functions: missing comma between parameters

```ura
fn f(a i32 b i32) i32:
    return a

fn main() i32:
    return 0
```

---

## 133 — structs: dot on a non-struct

```ura
fn main() i32:
    a i32 = 1
    return a.b
```

---

## 134 — variables: used outside its block

```ura
fn main() i32:
    if True:
        x i32 = 1
    return x
```

---

## 135 — variables: assigned without a declaration

```ura
fn main() i32:
    x = 5
    return 0
```

---

## 136 — expressions: unclosed parenthesis

```ura
fn main() i32:
    a i32 = (1 + 2
    return a
```

---

## 137 — expressions: unexpected parenthesis

```ura
fn main() i32:
    a i32 = 1 + 2)
    return a
```

---

## 138 — expressions: add a number and a string

```ura
fn main() i32:
    return 1 + "a"
```

---

## 139 — expressions: and on numbers

```ura
fn main() i32:
    if 1 and 2:
        return 1
    return 0
```

---

## 140 — calls: unknown function

```ura
fn main() i32:
    return zz()
```

---

## 141 — calls: too many arguments

```ura
fn f(a i32) i32:
    return a

fn main() i32:
    return f(1, 2)
```

---

## 142 — calls: wrong argument type

```ura
fn f(a i32) i32:
    return a

fn main() i32:
    return f("a")
```

---

## 143 — calls: missing comma between arguments

```ura
fn f(a i32, b i32) i32:
    return a

fn main() i32:
    return f(1 2)
```

---

## 144 — calls: unclosed call

```ura
fn f(a i32, b i32) i32:
    return a

fn main() i32:
    x i32 = f(1, 2
    return x
```

---

## 145 — calls: call a variable

```ura
fn main() i32:
    a i32 = 1
    return a()
```

---

## 146 — types: string into i8

```ura
fn main() i32:
    x i8 = "a"
    return 0
```

---

## 147 — types: number too big for i8

```ura
fn main() i32:
    x i8 = 300
    return 0
```

---

## 148 — types: wrong return type

```ura
fn f() i32:
    return "a"

fn main() i32:
    return 0
```

---

## 149 — types: value returned from a void fn

```ura
fn f():
    return 1

fn main() i32:
    return 0
```

---

## 150 — types: bare return in a fn with a type

```ura
fn f() i32:
    return

fn main() i32:
    return 0
```

---

## 151 — types: number as an if condition

```ura
fn main() i32:
    if 5:
        return 1
    return 0
```

---

## 152 — types: number as a while condition

```ura
fn main() i32:
    a i32 = 3
    while a:
        a -= 1
    return a
```

---

## 153 — control flow: continue outside a loop

```ura
fn main() i32:
    continue
    return 0
```

---

## 154 — control flow: elif without if

```ura
fn main() i32:
    elif True:
        return 1
    return 0
```

---

## 155 — control flow: else without if

```ura
fn main() i32:
    else:
        return 1
    return 0
```

---

## 156 — control flow: missing colon after if

```ura
fn main() i32:
    a i32 = 2
    if a > 1
        return 1
    return 0
```

---

## 157 — control flow: missing colon after elif

```ura
fn main() i32:
    a i32 = 2
    if a > 1:
        return 1
    elif a > 0
        return 2
    return 0
```

---

## 158 — control flow: missing colon after else

```ura
fn main() i32:
    a i32 = 2
    if a > 1:
        return 1
    else
        return 2
```

---

## 159 — control flow: missing colon after while

```ura
fn main() i32:
    a i32 = 2
    while a > 0
        a -= 1
    return a
```

---

## 160 — control flow: else with a condition

```ura
fn main() i32:
    a i32 = 2
    if a > 1:
        return 1
    else a > 0:
        return 2
    return 0
```

---

## 161 — recovery: three analysis errors

```ura
fn main() i32:
    a i32 = zz
    b i32 = u.x
    return yy()
```

---

## 162 — recovery: two syntax errors in two functions

```ura
fn f() i32
    return 1

fn g() i32:
    return (2

fn main() i32:
    return 0
```

---

## 163 — diagnostics: error past line 9

```ura
fn main() i32:
    a i32 = 1
    b i32 = 2
    c i32 = 3
    d i32 = 4
    e i32 = 5
    f i32 = 6
    g i32 = 7
    h i32 = 8
    i i32 = 9
    return zz
```

---

## 164 — function: bare return in a void function

```ura
fn foo(a i32):
   return

fn foo(a bool):
   return

fn main() i32:
   foo(1)
   foo(True)
   return 7
```

---

## 165 — type: boolean type

```ura
fn main() i32:
   flag bool = True
   if flag:
      return 1
   return 0
```

---

## 166 — builtin: puts: simple messages, char comparison on hero grade

```ura
// stdout: S-rank hero — unstoppable
// expect: 0

proto puts(str char[]) i32

fn is_s_rank(grade char) bool:
    return grade == 'S'

fn main() i32:
    grade char = 'S'
    if is_s_rank(grade):
        puts("S-rank hero — unstoppable")
    else:
        puts("keep training")
    return 0
```

---

## 167 — builtin: proto printf: hello world with a format string

```ura
// stdout: hello ura 42
// expect: 0

proto printf(fmt char[], ...) i32

fn main() i32:
    s char[] = "ura"
    printf("hello %s %d\n", s, 42)
    return 0
```

---

## 168 — function: return an integer literal

```ura
// expect: 42

fn main() i32:
    return 42
```

---

## 169 — function: declare a variable and return it

```ura
// expect: 7

fn main() i32:
    a i32 = 7
    return a
```

---

## 170 — function: function parameters and a direct call

```ura
// expect: 42

fn add(a i32, b i32) i32:
    return a + b
fn main() i32:
    return add(40, 2)
```

---

## 171 — function: forward reference: call a function declared later

```ura
// expect: 42

fn main() i32:
    return dbl(21)
fn dbl(n i32) i32:
    return n + n
```

---

## 172 — function: a call used as an argument to another call

```ura
// expect: 28

fn square(n i32) i32:
    return n * n
fn add(a i32, b i32) i32:
    return a + b
fn main() i32:
    return add(square(5), 3)
```

---

## 173 — function: a by-value parameter does not change the caller

```ura
// expect: 5

fn inc(n i32) i32:
    n = n + 1
    return n
fn main() i32:
    n i32 = 5
    inc(n)
    return n
```

---

## 174 — function: calling a function that does not exist

```ura
// error: no function named 'bar'

fn main() i32:
    return bar(3)
```

---

## 175 — function: a variadic call missing its required arguments

```ura
// error: Wrong number of arguments to 'printf'

proto printf(fmt char[], ...) i32

fn main() i32:
    printf()
    return 0
```

---

## 176 — lexer: unterminated string literal

```ura
// error: unclosed string

fn main() i32:
    output("hello)
    return 0
```

---

## 177 — lexer: unterminated character literal

```ura
// error: unclosed character

fn main() i32:
    c char = 'a
    return 0
```

---

## 178 — lexer: an unexpected character

```ura
// error: unknown character '#'

fn main() i32:
    a i32 = 5 # 1
    return 0
```

---

## 179 — lexer: as with no type after it

```ura
// error: Expected a type

fn main() i32:
    a i32 = 5 as
    return 0
```

---

## 180 — lexer: a call with no closing parenthesis

```ura
// error: expected ')' to close the call to 'add'

fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    x i32 = add(1, 2
    return 0
```

---

## 181 — lexer: an unexpected token in an expression

```ura
// error: unexpected '*'

fn main() i32:
    x i32 = *
    return 0
```

---

## 182 — literal: bool literals: declare, zero-init, bool function, reassign

```ura
// expect: 9

fn flag() bool:
    return True

fn main() i32:
    b bool = flag()
    c bool = False
    d bool
    c = True
    return 9
```

---

## 183 — float: a compound bitwise operator is rejected

```ura
fn main() i32:
    a f64 = 1.5
    a &= 2.0
    return 0
```

---

## 184 — functions: return at top level

```ura
return 1

fn main() i32:
    return 0
```

---

## 185 — operator: & between two values is bit and, alone it is an address

```ura
// stdout: and 1, or 21, xor 20
// stdout: addr 1
// stdout: nested 1
// expect: 1
proto printf(fmt i8[], ...) i32

fn read(n &i32) i32:
    return n

fn main() i32:
    a i32 = 17
    b i32 = 5
    c i32 = a & b
    printf($"and {c}, or {a | b}, xor {a ^ b}\n")
    &a
    printf($"addr {read(&b) & 3}\n")
    printf($"nested {a & b & 3}\n")
    return a & b
```

---

## 186 — function: a local function changes the variables of its parent, also nested and recursive

```ura
proto printf(fmt i8[], ...) i32

fn main() i32:
    count i32 = 0
    fn bump(n i32):
        count += n
        if n > 1:
            bump(n - 1)
    fn twice() i32:
        fn inner() i32:
            return count * 2
        return inner()
    bump(3)
    printf("%d %d\n", count, twice())
    return 0
```

---

## 187 — function: a local function uses a parent struct and a function declared after main

```ura
proto printf(fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[])

struct Tag:
    id i32
    data i8[]

operator clean (value &Tag):
    printf("clean %d\n", value.id)
    free(value.data)

fn main() i32:
    t Tag
    t.id = 5
    t.data = calloc(8, 1)
    total i32 = 0
    fn add(n i32) i32:
        t.id += n
        total += t.id
        return total
    show()
    printf("%d %d\n", add(1), add(2))
    return 0

fn show():
    printf("show\n")
```

---

## 188 — operator: all comparison ops on hero/enemy stats

```ura
// stdout: hero_hp == min_hp: True
// stdout: hero_hp != orc_hp: True
// stdout: orc_hp < hero_hp:  True
// stdout: orc_hp > hero_hp:  False
// stdout: orc_hp <= 60:      True
// stdout: hero_hp >= 100:    True
// stdout: strong enemy
// stdout: hero is at full health and winning
// expect: 0
use "@/core"

fn enemy_atk() i32:
    return 18

fn main() i32:
    hero_hp  i32 = 100
    orc_hp   i32 = 60
    min_hp   i32 = 100

    io::out($"hero_hp == min_hp: {hero_hp == min_hp}\n")   // True
    io::out($"hero_hp != orc_hp: {hero_hp != orc_hp}\n")   // True
    io::out($"orc_hp < hero_hp:  {orc_hp < hero_hp}\n")   // True
    io::out($"orc_hp > hero_hp:  {orc_hp > hero_hp}\n")   // False
    io::out($"orc_hp <= 60:      {orc_hp <= 60}\n")   // True
    io::out($"hero_hp >= 100:    {hero_hp >= 100}\n")   // True

    // comparison with fn call
    if enemy_atk() > 15:
        io::out("strong enemy\n")
    else:
        io::out("weak enemy\n")

    // chained via if
    if hero_hp == 100 and orc_hp < hero_hp:
        io::out("hero is at full health and winning\n")
    return 0
```

---

## 189 — operator: compound assignment += -= *= /= %=

```ura
// stdout: 15
// stdout: 12
// stdout: 48
// stdout: 8
// stdout: 3
// expect: 0
use "@/core"

fn main() i32:
    x i32 = 10
    x += 5
    io::out($"{x}\n")
    x -= 3
    io::out($"{x}\n")
    x *= 4
    io::out($"{x}\n")
    x /= 6
    io::out($"{x}\n")
    x %= 5
    io::out($"{x}\n")
    return 0
```

---

## 190 — operator: and / or with comparisons and precedence

```ura
// stdout: True
// stdout: True
// stdout: False
// stdout: True
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 5
    b i32 = 9
    io::out($"{a < b and b == 9}\n")
    io::out($"{a > b or b == 9}\n")
    io::out($"{a < b and a > b}\n")
    io::out($"{a < b or a > b}\n")
    return 0
```

---

## 191 — variable: hero stats: declare all common types

```ura
// stdout: === Aldric enters the dungeon ===
// stdout: HP: 100 | MP: 50 | Speed: 1.500000
// stdout: Alive: True
// expect: 0
use "@/core"

fn main() i32:
    name  char[] = "Aldric"
    hp    i32   = 100
    mp    i32   = 50
    alive bool  = True
    speed f32 = 1.5
    io::out($"=== {name} enters the dungeon ===\n")
    io::out($"HP: {hp} | MP: {mp} | Speed: {speed}\n")
    io::out($"Alive: {alive}\n")
    return 0
```

---

## 192 — variable: reassignment: hp loss, xp gain, mp drain

```ura
// stdout: After combat:
// stdout: HP: 88
// stdout: MP: 40
// stdout: XP: 50
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 100
    mp i32 = 50
    xp i32 = 0

    hp = hp - 12
    mp -= 10
    xp += 50

    io::out("After combat:\n")
    io::out($"HP: {hp}\n")
    io::out($"MP: {mp}\n")
    io::out($"XP: {xp}\n")
    return 0
```

---

## 193 — variable: all primitive types in one place

```ura
// stdout: name:  Aldric
// stdout: hp:    100
// stdout: xp:    999999
// stdout: level: 12
// stdout: grade: S
// stdout: alive: True
// stdout: ratio: 0.850000
// expect: 0
use "@/core"

fn main() i32:
    name   char[] = "Aldric"
    hp     i32   = 100
    xp     i64  = 999999 as i64
    level  i16 = 12 as i16
    grade  char  = 'S'
    alive  bool  = True
    ratio  f32 = 0.85

    io::out($"name:  {name}\n")
    io::out($"hp:    {hp}\n")
    io::out($"xp:    {xp}\n")
    io::out($"level: {level}\n")
    io::out($"grade: {grade}\n")
    io::out($"alive: {alive}\n")
    io::out($"ratio: {ratio}\n")
    return 0
```

---

## 194 — unsigned: u8 wraps, u32 divides and compares unsigned, u64, casts

```ura
use "@/core"
fn main() i32:
    small u8 = 250
    small += 10
    big u32 = 4000000000
    half u32 = big / 2
    wide u64 = 18000000000
    io::out($"{typeof(small)} {small} {big} {half} {big > 100} {wide}\n")
    io::out($"{sizeof(u16)} {big as f64} {-1 as u8}\n")
    return 0
```

---

## 195 — bool: not, with and / or and in if / elif

```ura
use "@/core"
fn main() i32:
    x i32 = 5
    big bool = not (x < 3)
    if not big or x == 0:
        io::out("no\n")
    elif not (x > 10) and big:
        io::out($"yes {not big}\n")
    return 0
```

---

## 196 — float: 2.5f is an f32

```ura
// stdout: -2.500000 -1.000000 0.500000
use "@/core"
fn main() i32:
    a f32 = -2.5f
    b f32 = 1.5f + a
    c f32 = 0.5
    io::out($"{a} {b} {c}\n")
    return 0
```

---

## 197 — float: a negative literal into an f32 takes f32, like 2.5 does

```ura
// expect: 0
use "@/core"
fn main() i32:
    a f32 = -2.5
    return 0
```

---

## 198 — array: any integer type is an index, an unsigned one is zero-extended

```ura
// stdout: 30 20 10 40
// expect: 0
use "@/core"
fn main() i32:
    a i32[] = [10, 20, 30, 40]
    i u64 = 2
    j u8 = 1
    k i64 = 0
    big u8 = 3
    io::out($"{a[i]} {a[j]} {a[k]} {a[big]}\n")
    return 0
```

---

## 199 — sizeof: takes a struct type name

```ura
// stdout: 8
// expect: 0
use "@/core"
struct Pair:
    a i32
    b i32

fn main() i32:
    io::out($"{sizeof(Pair)}\n")
    return 0
```

---

## 200 — operator: logical ops: &&, ||, !, and, or, not

```ura
// stdout: can_proceed: True
// stdout: escape:      False
// stdout: blocked:     False
// stdout: hero fights
// stdout: hero advances
// stdout: !!alive: True
// expect: 0
use "@/core"

fn is_alive(hp i32) bool:
    return hp > 0

fn has_key(keys i32) bool:
    return keys > 0

fn main() i32:
    hp       i32  = 60
    keys     i32  = 1
    exhausted bool = False

    // &&
    can_proceed bool = is_alive(hp) && has_key(keys) && !exhausted
    io::out($"can_proceed: {can_proceed}\n")   // True

    // ||
    escape bool = hp < 10 || keys == 0
    io::out($"escape:      {escape}\n")   // False

    // !
    blocked bool = !can_proceed
    io::out($"blocked:     {blocked}\n")   // False

    // and / or / not keywords
    if is_alive(hp) and not exhausted:
        io::out("hero fights\n")

    if hp < 10 or keys == 0:
        io::out("hero retreats\n")
    else:
        io::out("hero advances\n")

    // f64 negation
    alive bool = is_alive(hp)
    io::out($"!!alive: {!(!alive)}\n")   // True
    return 0
```

---

## 201 — operator: a comparison result is a bool, not an i32

```ura
// error: expected 'i32', found 'bool'
use "@/core"

fn main() i32:
    a i32 = 5
    n i32 = a < 9
    return 0
```

---

## 202 — variable: redeclaring a variable in the same scope

```ura
// error: 'a' is already declared, on line 5
use "@/core"

fn main() i32:
    a i32 = 1
    a i32 = 2
    return a
```

---

## 203 — variable: using a name that was never declared

```ura
// error: undeclared variable 'y'
use "@/core"

fn main() i32:
    x i32 = 5
    io::out($"{y}\n")
    return 0
```

---

## 204 — variable: assigning to a name that was never declared

```ura
// error: undeclared variable 'score'
use "@/core"

fn main() i32:
    score = 100
    io::out($"{score}\n")
    return 0
```

---

## 205 — variable: a variable does not outlive the block that declared it

```ura
// error: undeclared variable 'y'
use "@/core"

fn main() i32:
    x i32 = 1
    if x > 0:
        y i32 = 5
    io::out($"{y}\n")
    return 0
```

---

## 206 — variable: redeclaring a global

```ura
// error: 'score' is already declared, on line 4
use "@/core"

score i32 = 0
score i32 = 10

fn main() i32:
    io::out($"{score}\n")
    return 0
```

---

## 207 — variable: a bool takes only True or False

```ura
// error: expected 'bool', found 'i32'
use "@/core"

fn main() i32:
    b bool = 5
    return 0
```

---

## 208 — variable: assigning a string or a struct to an integer

```ura
// error: expected 'i32', found 'i8[]'
use "@/core"

struct Point:
    x i32

fn main() i32:
    a i32 = "hello"
    p Point
    b i32 = p
    io::out($"{a}{b}\n")
    return 0
```

---

## 209 — use: a package that doesn't exist

```ura
// error: can't find '@/nothing'
use "@/core"
use "@/nothing"

fn main() i32:
    return 0
```

---

## 210 — variables: a variable with the name of a parameter

```ura
// error: 'r' is already declared, on line 3
use "@/core"
fn f(r i32) i32:
    r i32 = 2
    return r

fn main() i32:
    return f(1)
```

---

## 211 — operator: all arithmetic ops in dungeon combat context

```ura
// stdout: atk + def:       33
// stdout: atk - def:       17
// stdout: kills * 50:      150
// stdout: total / count:   25
// stdout: atk % xp_cap:    25
// stdout: 10 + 5:          15
// stdout: base_atk + atk:  35
// stdout: 2 + 3 * 4:       14
// stdout: (2 + 3) * 4:     20
// stdout: add:  1.800000
// stdout: sub:  1.200000
// stdout: mul:  0.450000
// stdout: div:  5.000000
// stdout: lt:   False
// stdout: gt:   True
// stdout: lte:  False
// stdout: gte:  True
// stdout: clamp(0.52): 0.520000
// stdout: clamp(0.01): 0.050000
// expect: 0
use "@/core"

fn base_atk() i32:
    return 10

fn clamp(t f32) f32:
    if t < 0.05:
        return 0.05
    return t

fn main() i32:
    atk     i32 = 25
    def     i32 = 8
    kills   i32 = 3
    total   i32 = 100
    count   i32 = 4
    xp_cap  i32 = 70

    // var + var
    io::out($"atk + def:       {atk + def}\n")
    // var - var
    io::out($"atk - def:       {atk - def}\n")
    // var * var
    io::out($"kills * 50:      {kills * 50}\n")
    // var / var
    io::out($"total / count:   {total / count}\n")
    // var % var
    io::out($"atk % xp_cap:    {atk % xp_cap}\n")
    // val + val
    io::out($"10 + 5:          {10 + 5}\n")
    // fn + var
    io::out($"base_atk + atk:  {base_atk() + atk}\n")
    // chained with precedence
    io::out($"2 + 3 * 4:       {2 + 3 * 4}\n")
    io::out($"(2 + 3) * 4:     {(2 + 3) * 4}\n")

    a f32 = 1.5
    b f32 = 0.3

    io::out($"add:  {a + b}\n")  // 1.8
    io::out($"sub:  {a - b}\n")  // 1.2
    io::out($"mul:  {a * b}\n")  // 0.45
    io::out($"div:  {a / b}\n")  // 5.0

    io::out($"lt:   {a < b}\n")  // 0 (false)
    io::out($"gt:   {a > b}\n")  // 1 (true)
    io::out($"lte:  {a <= b}\n")  // 0
    io::out($"gte:  {a >= b}\n")  // 1

    t f32 = 0.8 - 0.28
    io::out($"clamp(0.52): {clamp(t)}\n")  // 0.52
    io::out($"clamp(0.01): {clamp(0.01)}\n")  // 0.05
    return 0
```

---

## 212 — bool: i1 and bool are the same type

```ura
// expect: 2
use "@/core"
fn main() i32:
    a i1 = True
    b bool = a
    if b:
        return 2
    return 0
```

---

## 213 — operator: bitwise & | ^ << >> on scalars, compound forms, & stays a ref before a type, >> closes nested templates

```ura
// stdout: 2 7 5 16 -4
// stdout: 15
// stdout: 6 6 True
// stdout: 9 1
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 6
    b i32 = 3
    io::out($"{a & b} {a | b} {a ^ b} {1 << 4} {-16 >> 2}\n")
    u u32 = 4294967280
    io::out($"{u >> 28}\n")
    c i32 = 1
    c <<= 3
    c |= 1
    c &= 13
    c ^= 4
    c >>= 1
    io::out($"{c} {1 + 2 << 1} {a & b == 2}\n")
    r &i32 = &a
    r = 9
    grid Array<Array<i32>>
    io::out($"{a} {grid.size() + 1}\n")
    return 0
```

---

## 214 — joined strings: two literals on two lines are one string

```ura
// stdout: hello world
// stdout: hello again
// stdout: line 13
// expect: 0
use "@/core"
fn main() i32:
    a String = "hello "
        "world\n"
    io::out($"{a}")
    b String = "hello "
        "again\n"
    io::out($"{b}")
    io::out($"line {ura::line}\n")
    return 0
```

---

## 215 — joined strings: as a call argument

```ura
// stdout: one two
// stdout: three
// expect: 0
use "@/core"
fn show(text String):
    io::out($"{text}")

fn main() i32:
    show("one "
        "two\n"
        "three\n")
    return 0
```

---

## 216 — joined strings: escapes and quotes inside

```ura
// stdout: name: "ura"
// stdout: 	tab
// expect: 0
use "@/core"
fn main() i32:
    io::out("name: \"ura\"\n"
        "\ttab\n")
    return 0
```

---

## 217 — operator: type mismatch between operands

```ura
// error: 'twice' is a fn, not a value
use "@/core"

fn twice(n i32) i32:
    return n + n
fn main() i32:
    return twice + 1
```

---

## 218 — variable: a use before a shadowing declaration binds to the outer one

```ura
// stdout: outer 1
// stdout: inner 2
// stdout: after 1
// stdout: loop y 6
// stdout: shadow y 0
// expect: 0
use "@/core"

fn pick(n i32) i32:
    return n * 2

fn main() i32:
    x i32 = 1
    if 1 < 2:
        // resolves to the OUTER x, even though an inner x follows
        io::out($"outer {x}\n")
        x i32 = 2
        io::out($"inner {x}\n")
    io::out($"after {x}\n")

    y i32 = pick(3)
    while y > 0:
        io::out($"loop y {y}\n")
        y i32 = 0
        io::out($"shadow y {y}\n")
        break
    return 0
```

---

## 219 — variables: the type written before the name

```ura
// error: the type goes after the name
use "@/core"
struct Point:
    x i32

fn main() i32:
    i32 x = 1
    i8[] s = "ab"
    Point p
    p.x = x
    return p.x
```

---

## 220 — ref: &T and T[] are the same pointer, passed across with as

```ura
// stdin: hi
// stdout: hi
// stdout: 7
// expect: 0
use "@/core"

proto read(fd i32, text i8[], count i64) i64

fn first(values &i32) i32:
    return values

fn main() i32:
    c char
    line String
    while read(0, &c as i8[], 1) == 1 and c != '\n':
        line.push(c)
    io::out($"{line}\n")
    numbers i32[] = [7, 8]
    io::out($"{first(numbers as &i32)}\n")
    return 0
```

---

## 221 — literal: underscores in an integer

```ura
// expect: 0
use "@/core"

fn main() i32:
    n i32 = 100_000_000
    if n != 100000000:
        return 1
    m i32 = 1_000
    if m != 1000:
        return 2
    io::out($"{n} {m}\n")
    return 0
```

---

## 222 — literal: spaces in an integer

```ura
// expect: 0
use "@/core"

fn main() i32:
    n i32 = 100 000 000
    if n != 100000000:
        return 1
    m i32 = 1 000
    if m != 1000:
        return 2
    io::out($"{n} {m}\n")
    return 0
```

---

## 223 — joined numbers: digits on later lines are one number

```ura
// stdout: 123456789101
// stdout: 1000000
// expect: 0
use "@/core"

fn main() i32:
    n i64 = 123
        456
        789
        101
    m i32 = 1_000
        000
    io::out($"{n}\n")
    io::out($"{m}\n")
    if n != 123456789101:
        return 1
    if m != 1000000:
        return 2
    return 0
```

