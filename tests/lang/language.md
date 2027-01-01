# lang/language

## index

- 001 — enum: auto values start at 0 and count up
- 002 — enum: variants on one line, comma-separated
- 003 — enum: an explicit value resets the running counter
- 004 — enum: an enum-typed variable compared to a variant
- 005 — enum: an enum used as a struct field type
- 006 — enum: a variant used before the enum is declared
- 007 — enum: an enum must declare at least one variant
- 008 — enum: a variant name cannot be declared twice
- 009 — enum: an explicit variant value must be an integer
- 010 — enum: an unknown variant
- 011 — enum: a variant of another enum is a different type
- 012 — enum: a variant is not an i32 without a cast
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
- 027 — operator: + on two structs through &T params
- 028 — operator: a chain of + uses the result as a temporary
- 029 — operator: == and != return bool
- 030 — operator: += changes the left struct
- 031 — operator: the right operand may be another type
- 032 — operator: overloads are picked by the right operand type
- 033 — operator: < and >= on structs
- 034 — operator: used on ref parameters
- 035 — operator: a struct without the operator is an error
- 036 — operator: the right operand type must match
- 037 — operator: an operator inside a struct is an error
- 038 — operator: missing the operator symbol
- 039 — operator: += needs its own operator
- 040 — for: over a struct that has operator in
- 041 — for: over the result of a call
- 042 — for: break and continue
- 043 — for: nested loops
- 044 — for: the loop variable takes the type of the operator's x
- 045 — for: a non-iterable value is an error
- 046 — for: a name is needed after for
- 047 — for: in is needed after the name
- 048 — for: a struct without operator in is an error
- 049 — for: operator in needs i and x as refs
- 050 — operator: an undeclared right operand reports one error
- 051 — clean: locals are cleaned at the end of the block, in reverse
- 052 — clean: return unwinds every scope and keeps the returned local
- 053 — clean: continue and break clean the loop body locals
- 054 — clean: a call result that is not stored is cleaned at once
- 055 — clean: temporaries of operators die at the end of the statement
- 056 — clean: attributes are cleaned after the struct, in reverse
- 057 — clean: a struct without operator clean calls nothing
- 058 — clean: locals of a match branch
- 059 — clean: locals of a for body, and the iterated temporary after the loop
- 060 — clean: operator clean takes one &Struct
- 061 — copy: operator = builds a declared struct from another
- 062 — copy: operator = is used on reassignment
- 063 — copy: operator = from another type, on declaration and assignment
- 064 — copy: a call result is moved, not copied
- 065 — copy: a by-value argument is copied and cleaned by the callee
- 066 — copy: a struct with clean and no operator = can't be copied
- 067 — copy: a struct with clean and no operator = can't be passed by value
- 068 — copy: returning an attribute copies it
- 069 — copy: a plain struct is copied bit by bit
- 070 — static: a pub fn has no self, is called with ::, and statics compose
- 071 — static: calling a non-pub method with ::
- 072 — static: :: on a name that does not exist
- 073 — static: :: on a struct needs a call
- 074 — static: a pub variable is one value, shared and read with ::
- 075 — static: an instance method called with :: instead of .
- 076 — static: a pub fn called with . instead of ::
- 077 — static: pub may only be used inside a struct
- 078 — clean: globals and mod globals are cleaned when main ends
- 079 — clean: globals are cleaned on an early return from main
- 080 — clean: globals are cleaned when main falls off its end
- 081 — string: a String on malloc, copied, passed by ref and returned
- 082 — clean: the old value is cleaned when a variable is reassigned
- 083 — operator $: a struct turns into text, through another struct too
- 084 — operator $: a struct without it prints its attributes, a returned literal stays alive
- 085 — operator $: two that call each other never end
- 086 — format string: built-in types, char as a letter, structs through operator $
- 087 — operator []: returns an address, so an item is read and written through it
- 088 — operator []: a struct without it can't be indexed
- 089 — operator []: it must return an address
- 090 — template: operators on Array<T> inside the template, and a cast between arrays
- 091 — clean(x): cleans one value now and clears it, does nothing for plain types
- 092 — clean(x): needs a variable, an attribute or an item
- 093 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win
- 094 — struct: from a struct that doesn't exist
- 095 — struct: can't inherit itself
- 096 — struct: two structs that take from each other
- 097 — struct: dropping a child also cleans its parents, child first
- 098 — enum: match over an enum inside a function
- 099 — loop: for without a loop variable
- 100 — loop: for over a non-iterable
- 101 — spec: build each case, pass and return one, sizeof is tag + room
- 102 — spec: a spec inside a spec, room sized and aligned by the biggest case
- 103 — spec: a case with data built without its values
- 104 — spec: a case that does not exist
- 105 — spec: a case built with too few values
- 106 — spec: match names the data of each case, area of three shapes
- 107 — spec: a name writes into the value, match on a call, default, cases with no names
- 108 — spec: a match may leave cases out, they do nothing
- 109 — spec: a match on a case that does not exist
- 110 — spec: a match case with too few names
- 111 — spec: a match case with a value where a name goes
- 112 — spec: a find that returns some(at) or none instead of a null
- 113 — spec: a parse that returns ok(value) or error(text), the error passed up by hand
- 114 — spec: two cases with names in one branch
- 115 — spec: an Error with a String message in a case, cleaned when the value goes
- 116 — spec: reassign cleans the old case, a spec inside a spec, temporaries in a match
- 117 — spec: copying a spec whose case needs a clean
- 118 — spec: a case written without ()
- 119 — spec: a case built without ()
- 120 — spec: a return inside a match case leaves the function
- 121 — spec: a return inside a match inside a loop stops the loop
- 122 — spec: an error that reaches main is printed and main returns 1
- 123 — spec: one spec holds several kinds of error, match takes the one stored
- 124 — spec: a case without a matching match is an error
- 125 — spec: code after a return does not run, the caller matches the error
- 126 — spec: a case in a match written without ()
- 127 — spec: an error handled in the same function
- 128 — spec: an error passed up across two calls by hand
- 129 — spec: a function handles an error, then gives its caller a new one
- 130 — spec: a match inside a match, the inner one handles its error
- 131 — loop: continue: skip wall tiles '#', count open spaces
- 132 — loop: loop (infinite) with break + continue
- 133 — loop: for over Range::new in both directions
- 134 — loop: Range::new with a step
- 135 — loop: break and continue inside a for
- 136 — loop: array-for iterates elements by value
- 137 — loop: change array elements through an index
- 138 — loop: for over struct fields: an Array of rows and an Array of structs
- 139 — mod: an enum inside a module, read as mod::Enum::VARIANT
- 140 — mod: a pub static method on a struct inside a module
- 141 — unic: utf-8 char literals, printed as utf-8
- 142 — spec: none() is the empty slot in a list of numbers and letters
- 143 — spec: skip none(), count some() odds and evens
- 144 — format: values inside {} and ura::filename ura::line
- 145 — string: assign, size, push, pop and clear
- 146 — crazy: linked list over Array with i32 next links
- 147 — enum: a variant as an array index and in arithmetic
- 148 — crazy: binary tree recursion through i32 child links
- 149 — crazy: search a linked list, -1 when missing
- 150 — crazy: compound assignment through an i32 next link
- 151 — crazy: method and field chain on Array items
- 152 — crazy: bind, read and write through an i32 next link
- 153 — crazy: linked list walk returns sum plus last*10
- 154 — crazy: push-front list with Array and i32 head
- 155 — crazy: tree walk with a ref out-parameter
- 156 — crazy: print a linked list backwards with recursion
- 157 — crazy: binary search tree with i32 child links
- 158 — crazy: a linked list built in an Array loop
- 159 — string: empty, assign, size and at
- 160 — string: reverse mutates in place
- 161 — string: assign, push, pop, join and clear
- 162 — string: find, contains, startsWith and endsWith
- 163 — string: transforms: upper, lower, substr, trim, replace, repeat, reverse
- 164 — string: operators: + += == != < > against String and against a literal
- 165 — string: to<i32>, compare and chained transformations
- 166 — string: String::new empty literal int and at
- 167 — string: trim find ops transforms to<i32> typeof
- 168 — string: compare with == and continue drops temps
- 169 — operator: heap Buffer deep-copy = and clean
- 170 — operator: growable String2 join and clean
- 171 — operator: Hero deep-copy = and clean
- 172 — infer: Maybe::case from place type
- 173 — infer: a Maybe from RHS instance
- 174 — arena: bump alloc keeps old pointers
- 175 — @heap: region closed by @end uses the arena
- 176 — @run: Pool::thread().wait joins until each job finishes
- 177 — @run: Pool::thread job with a capture, then wait
- 178 — Pool: thread and process report worker size
- 179 — fn value: pass and call through fn(i32) i32
- 180 — type alias: Opt = Maybe<i32>, Strings from core
- 181 — handler: trailing app.get(path, req &Req) Res:
- 182 — match: a match used as a value
- 183 — match: a value match case can return
- 184 — match: a value match case can fatal
- 185 — match: a value match copies a String field
- 186 — @run: Pool::process().wait joins the child
- 187 — Pool: process() starts one worker
- 188 — Maybe: ? keeps a present i32 and falls back on none
- 189 — Maybe: ? copies a String fallback
- 190 — Maybe: ? keeps the same Maybe on the right
- 191 — Maybe: a chain of ? ends in the item type
- 192 — Maybe: ? skips the right side when the left is some
- 193 — Maybe: ? works through a type alias
- 194 — spec: ? uses the first case as the miss
- 195 — Maybe: ? falls back to a struct literal
- 196 — Maybe: ? reads an array item once
- 197 — spec: operator + on two specs
- 198 — spec: operator == and != on two specs
- 199 — spec: operator $ prints a spec
- 200 — spec: operator [] reads and writes through the address
- 201 — spec: operator += changes the left spec
- 202 — spec: a spec without the operator is an error
- 203 — spec: an operator inside a spec is an error
- 204 — spec: a template spec can declare operator ==
- 205 — spec: for over a spec that has operator in
- 206 — spec: indexed literal uses operator []=

---

## 001 — enum: auto values start at 0 and count up

```ura
proto printf(fmt i8[], ...) i32
enum Color:
    RED,
    GREEN,
    BLUE,

fn main() i32:
    printf("%d %d %d\n", Color::RED, Color::GREEN, Color::BLUE)
    return 0
```

---

## 002 — enum: variants on one line, comma-separated

```ura
proto printf(fmt i8[], ...) i32
enum Color: RED, GREEN, BLUE

fn main() i32:
    printf("%d%d%d\n", Color::RED, Color::GREEN, Color::BLUE)
    return 0
```

---

## 003 — enum: an explicit value resets the running counter

```ura
proto printf(fmt i8[], ...) i32
enum Dir:
    NORTH = 1,
    EAST,
    SOUTH,
    WEST,

fn main() i32:
    printf("%d%d%d%d\n", Dir::NORTH, Dir::EAST, Dir::SOUTH, Dir::WEST)
    return 0
```

---

## 004 — enum: an enum-typed variable compared to a variant

```ura
proto printf(fmt i8[], ...) i32
enum Color: RED, GREEN, BLUE

fn main() i32:
    c Color = Color::GREEN
    if c == Color::GREEN:
        printf("green\n")
    else:
        printf("other\n")
    return 0
```

---

## 005 — enum: an enum used as a struct field type

```ura
proto printf(fmt i8[], ...) i32
enum Kind: WARRIOR, MAGE, ROGUE

struct Hero:
    kind Kind
    hp i32

fn main() i32:
    h Hero
    h.kind = Kind::MAGE
    h.hp = 30
    printf("%d %d\n", h.kind, h.hp)
    return 0
```

---

## 006 — enum: a variant used before the enum is declared

```ura
proto printf(fmt i8[], ...) i32
fn first() Color:
    return Color::RED

enum Color: RED, GREEN, BLUE

fn main() i32:
    printf("%d\n", first())
    return 0
```

---

## 007 — enum: an enum must declare at least one variant

```ura
proto printf(fmt i8[], ...) i32
enum Nothing:

fn main() i32:
    return 0
```

---

## 008 — enum: a variant name cannot be declared twice

```ura
proto printf(fmt i8[], ...) i32
enum C:
    RED, GREEN, RED

fn main() i32:
    return 0
```

---

## 009 — enum: an explicit variant value must be an integer

```ura
proto printf(fmt i8[], ...) i32
enum C:
    A = hello

fn main() i32:
    return 0
```

---

## 010 — enum: an unknown variant

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B

fn main() i32:
    c C = C::Z
    return 0
```

---

## 011 — enum: a variant of another enum is a different type

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B
enum D: X, Y

fn main() i32:
    d D = C::A
    return 0
```

---

## 012 — enum: a variant is not an i32 without a cast

```ura
proto printf(fmt i8[], ...) i32
enum C: A, B

fn main() i32:
    n i32 = C::B
    return 0
```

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

---

## 027 — operator: + on two structs through &T params

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 028 — operator: a chain of + uses the result as a temporary

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b + a + b
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 029 — operator: == and != return bool

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator == (left &Vec, right &Vec) bool:
    return left.x == right.x and left.y == right.y

operator != (left &Vec, right &Vec) bool:
    return left.x != right.x or left.y != right.y

fn main() i32:
    a Vec
    b Vec
    a.x = 1
    b.x = 1
    if a == b:
        printf("equal\n")
    b.y = 5
    if a != b:
        printf("different\n")
    return 0
```

---

## 030 — operator: += changes the left struct

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator += (left &Vec, right &Vec):
    left.x = left.x + right.x
    left.y = left.y + right.y

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    a += b
    a += b
    printf("%d %d\n", a.x, a.y)
    return 0
```

---

## 031 — operator: the right operand may be another type

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator * (left &Vec, n i32) Vec:
    r Vec
    r.x = left.x * n
    r.y = left.y * n
    return r

fn main() i32:
    a Vec
    a.x = 3
    a.y = 4
    c Vec = a * 5
    printf("%d %d\n", c.x, c.y)
    return 0
```

---

## 032 — operator: overloads are picked by the right operand type

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

operator + (left &Vec, n i32) Vec:
    r Vec
    r.x = left.x + n
    r.y = left.y + n
    return r

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    c Vec = a + b
    d Vec = a + 100
    printf("%d %d | %d %d\n", c.x, c.y, d.x, d.y)
    return 0
```

---

## 033 — operator: < and >= on structs

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator < (left &Vec, right &Vec) bool:
    return left.x < right.x

operator >= (left &Vec, right &Vec) bool:
    return left.x >= right.x

fn main() i32:
    a Vec
    b Vec
    a.x = 1
    b.x = 2
    if a < b:
        printf("less\n")
    if a >= b:
        printf("not reached\n")
    return 0
```

---

## 034 — operator: used on ref parameters

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn sum(a &Vec, b &Vec) i32:
    c Vec = a + b
    return c.x + c.y

fn main() i32:
    a Vec
    a.x = 1
    a.y = 2
    b Vec
    b.x = 10
    b.y = 20
    printf("%d\n", sum(&a, &b))
    return 0
```

---

## 035 — operator: a struct without the operator is an error

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

fn main() i32:
    a Vec
    b Vec
    c Vec = a + b
    return 0
```

---

## 036 — operator: the right operand type must match

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator + (left &Vec, right &Vec) Vec:
    r Vec
    r.x = left.x + right.x
    r.y = left.y + right.y
    return r

fn main() i32:
    a Vec
    c Vec = a + 1
    return 0
```

---

## 037 — operator: an operator inside a struct is an error

```ura
struct Vec:
    x i32
    operator + (left &Vec, right &Vec) Vec:
        return left

fn main() i32:
    return 0
```

---

## 038 — operator: missing the operator symbol

```ura
struct Vec:
    x i32

operator (left &Vec) Vec:
    return left

fn main() i32:
    return 0
```

---

## 039 — operator: += needs its own operator

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator == (left &Vec, right &Vec) bool:
    return left.x == right.x

fn main() i32:
    a Vec
    b Vec
    a += b
    return 0
```

---

## 040 — for: over a struct that has operator in

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    r Range = new(0, 5)
    for a in r:
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 041 — for: over the result of a call

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a in new(3, 6):
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 042 — for: break and continue

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a in new(0, 10):
        if a == 2:
            continue
        if a == 5:
            break
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 043 — for: nested loops

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for i in new(0, 2):
        for j in new(0, 3):
            printf("%d%d ", i, j)
    printf("\n")
    return 0
```

---

## 044 — for: the loop variable takes the type of the operator's x

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i64) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    big i64 = 0
    for a in new(0, 4):
        big = big + a * 1000000000
    printf("%ld\n", big)
    return 0
```

---

## 045 — for: a non-iterable value is an error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    n i32 = 5
    for a in n:
        printf("%d ", a)
    return 0
```

---

## 046 — for: a name is needed after for

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for in new(0, 3):
        printf("x")
    return 0
```

---

## 047 — for: in is needed after the name

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a new(0, 3):
        printf("x")
    return 0
```

---

## 048 — for: a struct without operator in is an error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

fn main() i32:
    r Range = new(0, 3)
    for a in r:
        printf("x")
    return 0
```

---

## 049 — for: operator in needs i and x as refs

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x i32) bool:
    return False

fn main() i32:
    r Range = new(0, 3)
    for a in r:
        printf("x")
    return 0
```

---

## 050 — operator: an undeclared right operand reports one error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn new(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator + (left &Range, right &Range) Range:
    return left

fn main() i32:
    r Range = new(0, 3)
    c Range = r + zz
    return 0
```

---

## 051 — clean: locals are cleaned at the end of the block, in reverse

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    a Tag = new(1)
    b Tag = new(2)
    printf("body\n")
    return 0
```

---

## 052 — clean: return unwinds every scope and keeps the returned local

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn early() i32:
    a Tag = new(1)
    if 1 < 2:
        b Tag = new(10)
        return 7
    return 0

fn giveback() Tag:
    t Tag = new(99)
    return t

fn main() i32:
    r i32 = early()
    printf("early %d\n", r)
    g Tag = giveback()
    printf("g %d\n", g.id)
    return 0
```

---

## 053 — clean: continue and break clean the loop body locals

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    i i32 = 0
    while i < 3:
        h Tag = new(20 + i)
        i = i + 1
        if i == 2:
            continue
        if i == 3:
            break
        printf("loop %d\n", i)
    printf("end\n")
    return 0
```

---

## 054 — clean: a call result that is not stored is cleaned at once

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    new(5)
    printf("after\n")
    return 0
```

---

## 055 — clean: temporaries of operators die at the end of the statement

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

operator + (left &Tag, right &Tag) Tag:
    return new(left.id + right.id)

fn main() i32:
    a Tag = new(1)
    b Tag = new(2)
    (a + b).show()
    printf("--\n")
    (a + b + a).show()
    printf("end\n")
    return 0
```

---

## 056 — clean: attributes are cleaned after the struct, in reverse

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop tag %d\n", value.id)

struct Pair:
    first Tag
    second Tag
    n i32

operator clean (value &Pair):
    printf("drop pair %d\n", value.n)

fn main() i32:
    p Pair
    p.first.id = 1
    p.second.id = 2
    p.n = 7
    return 0
```

---

## 057 — clean: a struct without operator clean calls nothing

```ura
proto printf(fmt i8[], ...) i32

struct Plain:
    x i32

fn main() i32:
    p Plain
    p.x = 3
    printf("%d\n", p.x)
    return 0
```

---

## 058 — clean: locals of a match branch

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    n i32 = 2
    match n:
        case 2:
            a Tag = new(2)
            printf("case\n")
        default:
            b Tag = new(3)
    printf("end\n")
    return 0
```

---

## 059 — clean: locals of a for body, and the iterated temporary after the loop

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

operator in (value &Tag, i &i32, x &i32) bool:
    if i >= value.id:
        return False
    x = i
    i = i + 1
    return True

fn main() i32:
    for n in new(4):
        t Tag = new(n + 100)
        if n == 2:
            break
    printf("end\n")
    return 0
```

---

## 060 — clean: operator clean takes one &Struct

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag, other &Tag):
    printf("x\n")

fn main() i32:
    return 0
```

---

## 061 — copy: operator = builds a declared struct from another

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    tag i32

operator = (left &Vec, right &Vec):
    left.x = right.x
    left.tag = 99

fn main() i32:
    a Vec
    a.x = 5
    b Vec = a
    printf("decl %d %d\n", b.x, b.tag)
    return 0
```

---

## 062 — copy: operator = is used on reassignment

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    tag i32

operator = (left &Vec, right &Vec):
    left.x = right.x
    left.tag = 99

fn main() i32:
    a Vec
    a.x = 5
    c Vec
    c = a
    printf("assign %d %d\n", c.x, c.tag)
    return 0
```

---

## 063 — copy: operator = from another type, on declaration and assignment

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator = (left &Vec, n i32):
    left.x = n
    left.y = n * 2

fn main() i32:
    v Vec = 4
    printf("%d %d\n", v.x, v.y)
    v = 7
    printf("%d %d\n", v.x, v.y)
    return 0
```

---

## 064 — copy: a call result is moved, not copied

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    b Tag = new(1)
    printf("b %d\n", b.id)
    return 0
```

---

## 065 — copy: a by-value argument is copied and cleaned by the callee

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

fn take(t Tag) i32:
    printf("take %d\n", t.id)
    return t.id

fn main() i32:
    a Tag = new(1)
    n i32 = take(a)
    printf("after %d\n", n)
    m i32 = take(new(2))
    printf("end %d\n", m)
    return 0
```

---

## 066 — copy: a struct with clean and no operator = can't be copied

```ura
proto printf(fmt i8[], ...) i32

struct Buffer:
    size i32

operator clean (value &Buffer):
    printf("drop\n")

fn main() i32:
    a Buffer
    b Buffer = a
    return 0
```

---

## 067 — copy: a struct with clean and no operator = can't be passed by value

```ura
proto printf(fmt i8[], ...) i32

struct Buffer:
    size i32

operator clean (value &Buffer):
    printf("drop\n")

fn take(b Buffer) i32:
    return b.size

fn main() i32:
    a Buffer
    return take(a)
```

---

## 068 — copy: returning an attribute copies it

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn new(n i32) Tag:
    t Tag
    t.id = n
    return t

struct Holder:
    inner Tag

fn inner(h &Holder) Tag:
    return h.inner

fn main() i32:
    h Holder
    h.inner.id = 5
    t Tag = inner(&h)
    printf("got %d\n", t.id)
    return 0
```

---

## 069 — copy: a plain struct is copied bit by bit

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32

fn main() i32:
    a Vec
    a.x = 3
    b Vec = a
    b.x = 4
    printf("%d %d\n", a.x, b.x)
    return 0
```

---

## 070 — static: a pub fn has no self, is called with ::, and statics compose

```ura
proto printf(fmt i8[], ...) i32

struct Room:
    floor i32

    pub fn new(f i32) Room:
        r Room
        r.floor = f
        return r

    pub fn zero() Room:
        return Room::new(0)

    pub fn level(f i32) i32:
        return f * 10

    fn depth() i32:
        return self.floor

struct Tower:
    height i32

    pub fn new(h i32) Tower:
        t Tower
        t.height = h
        return t

fn main() i32:
    a Room = Room::new(3)
    b Tower = Tower::new(9)
    printf("room %d tower %d\n", a.floor, b.height)
    printf("zero %d\n", Room::zero().floor)
    printf("level %d\n", Room::level(4))
    printf("method %d\n", Room::new(5).depth())
    n i32 = Room::new(2).depth() + Tower::new(1).height
    printf("mixed %d\n", n)
    return 0
```

---

## 071 — static: calling a non-pub method with ::

```ura
proto printf(fmt i8[], ...) i32

struct Room:
    floor i32

    fn depth() i32:
        return self.floor

fn main() i32:
    printf("%d\n", Room::depth())
    return 0
```

---

## 072 — static: :: on a name that does not exist

```ura
proto printf(fmt i8[], ...) i32

fn main() i32:
    printf("%d\n", Nope::new())
    return 0
```

---

## 073 — static: :: on a struct needs a call

```ura
proto printf(fmt i8[], ...) i32

struct Room:
    floor i32

fn main() i32:
    printf("%d\n", Room::floor)
    return 0
```

---

## 074 — static: a pub variable is one value, shared and read with ::

```ura
proto printf(fmt i8[], ...) i32

struct Counter:
    n i32

    pub total i32 = 1

    fn bump():
        total += self.n

fn main() i32:
    a Counter
    b Counter
    a.n = 2
    b.n = 3
    a.bump()
    b.bump()
    Counter::total += 4
    printf("%d\n", Counter::total)
    return 0
```

---

## 075 — static: an instance method called with :: instead of .

```ura
proto printf(fmt i8[], ...) i32

struct Counter:
    n i32

    fn bump():
        self.n += 1

fn main() i32:
    c Counter
    c.n = 0
    Counter::bump()
    return 0
```

---

## 076 — static: a pub fn called with . instead of ::

```ura
proto printf(fmt i8[], ...) i32

struct Maker:
    n i32

    pub fn new() Maker:
        m Maker
        m.n = 1
        return m

fn main() i32:
    m Maker
    m.n = 0
    m.new()
    return 0
```

---

## 077 — static: pub may only be used inside a struct

```ura
proto printf(fmt i8[], ...) i32

pub fn helper():
    return

fn main() i32:
    helper()
    return 0
```

---

## 078 — clean: globals and mod globals are cleaned when main ends

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop %d\n", value.id)

mod app:
    t Tag

a Tag
b Tag

fn make(id i32) Tag:
    t Tag
    t.id = id
    return t

fn main() i32:
    a.id = 1
    b.id = 2
    app::t.id = 3
    local Tag = make(9)
    printf("run\n")
    return 0
```

---

## 079 — clean: globals are cleaned on an early return from main

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop %d\n", value.id)

mod app:
    t Tag

g Tag

fn stop(n i32):
    local Tag
    local.id = n
    printf("stop %d\n", n)

fn main() i32:
    g.id = 1
    app::t.id = 2
    stop(7)
    if g.id == 1:
        printf("early\n")
        return 1
    return 0
```

---

## 080 — clean: globals are cleaned when main falls off its end

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop %d\n", value.id)

g Tag

fn main() i32:
    g.id = 5
    printf("end\n")
```

---

## 081 — string: a String on malloc, copied, passed by ref and returned

```ura
// stdout: ura Ura 3
// stdout: hello ura
// stdout: hello
// expect: 0
proto printf(fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto free(ptr i8[])
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]

struct String:
    data i8[]
    size u64

// text to String
operator = (left &String, right i8[]):
    left.size = strlen(right)
    left.data = malloc(left.size + 1)
    memcpy(left.data, right, left.size + 1)

// copy of a String
operator = (left &String, right &String):
    left = right.data

operator clean (value &String):
    free(value.data)

fn greet(name &String) String:
    hello String = "hello"
    printf("%s %s\n", hello.data, name.data)
    return hello

fn main() i32:
    name String = "ura"
    copy String = name
    copy.data[0] = 'U'
    printf("%s %s %d\n", name.data, copy.data, copy.size)

    back String = greet(&name)
    printf("%s\n", back.data)
    return 0
```

---

## 082 — clean: the old value is cleaned when a variable is reassigned

```ura
// stdout: drop 1
// stdout: end
// stdout: drop 2
// expect: 0
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn make(id i32) Tag:
    t Tag
    t.id = id
    return t

fn main() i32:
    tag Tag = make(1)
    tag = make(2)
    printf("end\n")
    return 0
```

---

## 083 — operator $: a struct turns into text, through another struct too

```ura
// stdout: again
// stdout: a point
// stdout: again and a point
// stdout: 5
// expect: 0
proto printf(fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto free(ptr i8[])
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]

struct String:
    data i8[]
    size u64

// text to String
operator = (left &String, right i8[]):
	if left.data != []:
		free(left.data)
		left.size = 0
    left.size = strlen(right)
    left.data = malloc(left.size + 1)
    memcpy(left.data, right, left.size + 1)

// copy of a String
operator = (left &String, right &String):
    left = right.data

operator clean (value &String):
    free(value.data)

operator $ (value &String) i8[]:
    return value.data

struct Point:
    x i32

// Point to String, then String to i8[]
operator $ (value &Point) String:
    text String = "a point"
    return text

fn main() i32:
    name String = "ura"
    name = "again"
    p Point
    printf("%s\n", $(name))
    printf("%s\n", $(p))
    printf("%s and %s\n", $name, $p)
    printf("%s\n", $(5))
    return 0
```

---

## 084 — operator $: a struct without it prints its attributes, a returned literal stays alive

```ura
// stdout: Point{x: 1, y: 2}
// stdout: User{name: abc, grade: A, active: True, scores: [..], home: &Point}
// stdout: Node{value: 5, next: &Node}
// stdout: Box{tag: my tag, id: 7}
// stdout: make runs once
// stdout: Line{start: Point{x: 0, y: 0}, end_at: Point{x: 3, y: 4}}
// expect: 0
proto printf(fmt i8[], ...) i32

fn text(line i8[]):
    printf("%s", line)

struct Point:
    x i32
    y i32

struct Line:
    start Point
    end_at Point

struct User:
    name i8[]
    grade char
    active bool
    scores i32[]
    home &Point

struct Node:
    value i32
    next &Node

struct Tag:
    id i32

operator $ (value &Tag) i8[]:
    return "my tag"

struct Box:
    tag Tag
    id i32

fn make() Line:
    text("make runs once\n")
    line Line
    line.end_at.x = 3
    line.end_at.y = 4
    return line

fn main() i32:
    point Point
    point.x = 1
    point.y = 2
    text($"{point}\n")

    user User
    user.name = "abc"
    user.grade = 'A'
    user.active = True
    user.home = &point
    text($"{user}\n")

    node Node
    node.value = 5
    text($"{node}\n")

    box Box
    box.id = 7
    text($"{box}\n")

    text($"{make()}\n")
    return 0
```

---

## 085 — operator $: two that call each other never end

```ura
// error: operator $ of 'Point' comes back to itself
proto printf(fmt i8[], ...) i32

struct Point:
    x i32

struct Line:
    x i32

operator $ (value &Point) Line:
    line Line
    return line

operator $ (value &Line) Point:
    point Point
    return point

fn main() i32:
    p Point
    printf("%s\n", $p)
    return 0
```

---

## 086 — format string: built-in types, char as a letter, structs through operator $

```ura
// stdout: char A, i8 65, bool True False
// stdout: float 1.500000, u64 18000000000000000000, {brace}
// stdout: point (3, 4), math 7, text ura
// expect: 0
proto printf(fmt i8[], ...) i32

struct Point:
    name i8[]

operator $ (value &Point) i8[]:
    return value.name

fn main() i32:
    letter char = 'A'
    number i8 = 65
    ok bool = True
    ratio f32 = 1.5
    large u64 = 18000000000000000000
    name i8[] = "ura"
    point Point
    point.name = "(3, 4)"

    printf($"char {letter}, i8 {number}, bool {ok} {not ok}\n")
    printf($"float {ratio}, u64 {large}, \{brace\}\n")
    printf($"point {point}, math {1 + 2 * 3}, text {name}\n")
    return 0
```

---

## 087 — operator []: returns an address, so an item is read and written through it

```ura
// stdout: 5 8 5
// expect: 0
proto printf(fmt i8[], ...) i32
proto calloc(count u64, size u64) i32[]
proto free(ptr i32[])

struct Bag:
    data i32[]

operator [] (list &Bag, index i32) &i32:
    return &list.data[index]

fn main() i32:
    bag Bag
    bag.data = calloc(10, 4)

    bag[0] = 5
    bag[1] = bag[0] + 2
    bag[1] += 1
    first &i32 = &bag[0]
    printf($"{bag[0]} {bag[1]} {first}\n")
    free(bag.data)
    return 0
```

---

## 088 — operator []: a struct without it can't be indexed

```ura
// error: 'Bag' has no operator '[]' that takes 'i32'
struct Bag:
    n i32

fn main() i32:
    bag Bag
    bag[0] = 1
    return 0
```

---

## 089 — operator []: it must return an address

```ura
// error: operator [] of 'Bag' must take &Bag and return '&'
proto printf(fmt i8[], ...) i32

struct Bag:
    n i32

operator [] (list &Bag, index i32) i32:
    return list.n

fn main() i32:
    bag Bag
    printf("%d\n", bag[0])
    return 0
```

---

## 090 — template: operators on Array<T> inside the template, and a cast between arrays

```ura
// stdout: 100 1 2 3 4 5 6 7 8 9 
// stdout: size 10, room 12
// expect: 0
proto printf(fmt i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[])
proto memcpy(dest i8[], source i8[], size u64) i8[]

template<T>:
    struct Array:
        data T[]
        size i32
        room i32

        fn push(value T):
            if self.size == self.room:
                self.grow()
            self.data[self.size] = value
            self.size += 1

        fn grow():
            self.room = self.room * 2 + 4
            grown T[] = calloc(self.room as u64, sizeof(T)) as T[]
            used u64 = self.size as u64 * sizeof(T)
            if used > 0:
                memcpy(grown as i8[], self.data as i8[], used)
            free(self.data as i8[])
            self.data = grown

    operator [] (list &Array<T>, index i32) &T:
        return &list.data[index]

    operator in (list &Array<T>, i &i32, item &T) bool:
        if i >= list.size:
            return False
        item = list.data[i]
        i = i + 1
        return True

    operator clean (list &Array<T>):
        free(list.data as i8[])

fn main() i32:
    list Array<i32>
    i i32 = 0
    while i < 10:
        list.push(i)
        i += 1

    list[0] += 100
    for x in list:
        printf($"{x} ")
    printf($"\nsize {list.size}, room {list.room}\n")
    return 0
```

---

## 091 — clean(x): cleans one value now and clears it, does nothing for plain types

```ura
// stdout: drop 1
// stdout: dropped
// stdout: drop 0
// expect: 0
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("drop %d\n", value.id)

fn main() i32:
    tag Tag
    tag.id = 1
    clean(tag)
    printf("dropped\n")

    number i32 = 5
    clean(number)
    return 0
```

---

## 092 — clean(x): needs a variable, an attribute or an item

```ura
// error: clean takes a variable, an attribute or an item
fn main() i32:
    clean(1)
    return 0
```

---

## 093 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```ura
proto printf(fmt i8[], ...) i32

template<T>:
    struct Pair:
        first T
        second T

        fn set(a T, b T):
            self.first = a
            self.second = b

struct Named:
    label i8[]

    fn name() i8[]:
        return self.label

    fn kind() i8[]:
        return "plain"

struct Text from Pair<char> and Named:
    words i32

    fn set(a char, b char):
        self.first = a
        self.second = b
        self.words += 2

struct Title from Text:
    size i32

    fn kind() i8[]:
        return "title"

fn main() i32:
    text Text
    text.label = "greeting"
    printf($"{text.name()} {text.words} ")
    text.set('h', 'i')
    printf($"{text.words}\n")

    title Title
    title.label = "title"
    title.set('h', 'i')
    printf($"{title.kind()} {title.words} {title.words}\n")
    printf($"{title.first}{title.second} {text.second}\n")
    return 0
```

---

## 094 — struct: from a struct that doesn't exist

```ura
struct Box from Nothing:
    n i32

fn main() i32:
    return 0
```

---

## 095 — struct: can't inherit itself

```ura
struct Box from Box:
    n i32

fn main() i32:
    return 0
```

---

## 096 — struct: two structs that take from each other

```ura
struct A from B:
    x i32

struct B from A:
    y i32

fn main() i32:
    return 0
```

---

## 097 — struct: dropping a child also cleans its parents, child first

```ura
proto printf(fmt i8[], ...) i32

struct Base:
    id i32

operator clean (self &Base):
    printf("clean Base %d\n", self.id)

struct Kid from Base:
    n i32

operator clean (self &Kid):
    printf("clean Kid %d\n", self.n)

struct Baby from Kid:
    m i32

struct Plain from Base:
    p i32

fn main() i32:
    k Baby
    k.id = 7
    k.n = 8
    k.m = 9
    p Plain
    p.id = 1
    return 0
```

---

## 098 — enum: match over an enum inside a function

```ura
// stdout: 1 -1
// expect: 0
use "@/core"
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
    io::out($"{describe(Signal::HIGH)} {describe(Signal::FLOAT)}\n")
    return 0
```

---

## 099 — loop: for without a loop variable

```ura
// error: expected a name after 'for'
use "@/core"
fn main() i32:
    for in Range::new(0, 5):
        io::out($"{1}")
    return 0
```

---

## 100 — loop: for over a non-iterable

```ura
// error: can't loop over 'i32'
use "@/core"
fn main() i32:
    x i32 = 5
    for i in x:
        io::out($"{i}")
    return 0
```

---

## 101 — spec: build each case, pass and return one, sizeof is tag + room

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn keep(s Shape) Shape:
    return s

fn main() i32:
    a Shape = Shape::circle(2.0)
    b Shape = keep(Shape::rect(3.0, 4.0))
    c Shape = Shape::empty()
    return sizeof(Shape) as i32
```

---

## 102 — spec: a spec inside a spec, room sized and aligned by the biggest case

```ura
spec Inner:
    num(n i64)
    none()

spec Outer:
    wrap(i Inner, tag i8)
    other(x f64)

fn main() i32:
    o Outer = Outer::wrap(Inner::num(5), 3)
    return sizeof(Outer) as i32
```

---

## 103 — spec: a case with data built without its values

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    a Shape = Shape::circle()
    return 0
```

---

## 104 — spec: a case that does not exist

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    a Shape = Shape::square(1.0)
    return 0
```

---

## 105 — spec: a case built with too few values

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    a Shape = Shape::rect(1.0)
    return 0
```

---

## 106 — spec: match names the data of each case, area of three shapes

```ura
use "@/core"

spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn area(s Shape) f32:
    match s:
        case circle(r):
            return 3.14 * r * r
        case rect(w, h):
            return w * h
        case empty():
            return 0.0

fn main() i32:
    a Shape = Shape::circle(2.0)
    b Shape = Shape::rect(3.0, 4.0)
    c Shape = Shape::empty()
    io::out($"{area(a)} {area(b)} {area(c)}\n")
    return 0
```

---

## 107 — spec: a name writes into the value, match on a call, default, cases with no names

```ura
proto printf(fmt i8[], ...) i32

spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn make(n i32) Shape:
    if n == 0:
        return Shape::empty()
    return Shape::rect(n as f32, 2.0)

fn grow(s &Shape):
    match s:
        case circle(r):
            r = r * 2.0
        default:
            printf("not a circle\n")

fn main() i32:
    a Shape = Shape::circle(1.5)
    grow(&a)
    match a:
        case circle(r):
            printf("grown %f\n", r as f64)
        case rect(), empty():
            printf("other\n")
    match make(3):
        case rect(w, h):
            printf("rect %f %f\n", w as f64, h as f64)
        case circle(), empty():
            printf("no\n")
    count i32 = 0
    i i32 = 0
    while i < 4:
        match make(i):
            case empty():
                count += 10
            default:
                count += 1
        i += 1
    return count
```

---

## 108 — spec: a match may leave cases out, they do nothing

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    s Shape = Shape::empty()
    match s:
        case circle(r):
            return 1
        case rect(w, h):
            return 2
    return 0
```

---

## 109 — spec: a match on a case that does not exist

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    s Shape = Shape::empty()
    match s:
        case square():
            return 1
        default:
            return 2
    return 0
```

---

## 110 — spec: a match case with too few names

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    s Shape = Shape::empty()
    match s:
        case rect(w):
            return 1
        default:
            return 2
    return 0
```

---

## 111 — spec: a match case with a value where a name goes

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    s Shape = Shape::empty()
    match s:
        case circle(5):
            return 1
        default:
            return 2
    return 0
```

---

## 112 — spec: a find that returns some(at) or none instead of a null

```ura
// stdout: found 30 at 2
// stdout: 99 is not there
// expect: 0
proto printf(fmt i8[], ...) i32

// no null: "maybe a number" is a spec
spec MaybeIndex:
    some(at i32)
    none()

fn find(list i32[], size i32, wanted i32) MaybeIndex:
    i i32 = 0
    while i < size:
        if list[i] == wanted:
            return MaybeIndex::some(i)
        i += 1
    return MaybeIndex::none()

fn main() i32:
    list i32[] = [10, 20, 30, 40]
    match find(list, 4, 30):
        case some(at):
            printf("found %d at %d\n", list[at], at)
        case none():
            printf("not there\n")
    match find(list, 4, 99):
        case some(at):
            printf("found at %d\n", at)
        case none():
            printf("99 is not there\n")
    return 0
```

---

## 113 — spec: a parse that returns ok(value) or error(text), the error passed up by hand

```ura
// stdout: 42 + 8 = 50
// stdout: error: '4x' is not a number
// stdout: total 50
// expect: 0
proto printf(fmt i8[], ...) i32

// an error is a value: the caller must match it to reach the number
spec Parsed:
    ok(value i32)
    error(text i8[])

fn parse(text i8[]) Parsed:
    value i32 = 0
    i i32 = 0
    while text[i] != '\0':
        c char = text[i]
        if c < '0' or c > '9':
            return Parsed::error(text)
        value = value * 10 + (c - '0') as i32
        i += 1
    return Parsed::ok(value)

// passes an error up by hand (later: ? does it in one character)
fn add(a i8[], b i8[]) Parsed:
    left i32 = 0
    match parse(a):
        case ok(value):
            left = value
        case error(text):
            return Parsed::error(text)
    match parse(b):
        case ok(value):
            return Parsed::ok(left + value)
        case error(text):
            return Parsed::error(text)

fn main() i32:
    total i32 = 0
    match add("42", "8"):
        case ok(value):
            printf("42 + 8 = %d\n", value)
            total += value
        case error(text):
            printf("error: '%s' is not a number\n", text)
    match add("1", "4x"):
        case ok(value):
            total += value
        case error(text):
            printf("error: '%s' is not a number\n", text)
    printf("total %d\n", total)
    return 0
```

---

## 114 — spec: two cases with names in one branch

```ura
spec Shape:
    circle(radius f32)
    rect(w f32, h f32)
    empty()

fn main() i32:
    s Shape = Shape::empty()
    match s:
        case circle(r), rect(w, h):
            return 1
        default:
            return 2
    return 0
```

---

## 115 — spec: an Error with a String message in a case, cleaned when the value goes

```ura
use "@/core"

struct Error:
    code i32
    message String

spec Age:
    ok(value i32)
    error(e Error)

fn parse_age(text i8[]) Age:
    if text[0] == '\0':
        return Age::error({code: 1, message: "empty"})
    value i32 = 0
    i i32 = 0
    while text[i] != '\0':
        c char = text[i]
        if c < '0' or c > '9':
            return Age::error({code: 2, message: "not a number"})
        value = value * 10 + (c - '0') as i32
        i += 1
    if value > 150:
        return Age::error({code: 3, message: "too old"})
    return Age::ok(value)

fn show(text i8[]):
    match parse_age(text):
        case ok(value):
            io::out($"'{text}' -> age {value}\n")
        case error(e):
            io::out($"'{text}' -> error {e.code}: {e.message}\n")

fn main() i32:
    show("42")
    show("")
    show("4x")
    show("200")
    return 0
```

---

## 116 — spec: reassign cleans the old case, a spec inside a spec, temporaries in a match

```ura
use "@/core"

struct Error:
    code i32
    message String

spec Age:
    ok(value i32)
    error(e Error)

spec Twice:
    one(a Age)
    two(a Age, b Age)
    nothing()

fn bad(text i8[]) Age:
    return Age::error({code: 7, message: text})

fn keep(a Age) i32:
    match a:
        case ok(v):
            return v
        case error(e):
            return e.code

fn main() i32:
    a Age = bad("first")
    a = bad("second")
    a = Age::ok(3)
    total i32 = keep(bad("third"))
    t Twice = Twice::two(bad("x"), Age::ok(5))
    match t:
        case two(x, y):
            total += keep(Age::ok(100))
        default:
            total += 0
    return total
```

---

## 117 — spec: copying a spec whose case needs a clean

```ura
use "@/core"

struct Error:
    message String

spec Age:
    ok(value i32)
    error(e Error)

fn main() i32:
    a Age = Age::ok(1)
    b Age = a
    return 0
```

---

## 118 — spec: a case written without ()

```ura
spec Shape:
    circle(radius f32)
    empty

fn main() i32:
    return 0
```

---

## 119 — spec: a case built without ()

```ura
spec Shape:
    circle(radius f32)
    empty()

fn main() i32:
    a Shape = Shape::empty
    return 0
```

---

## 120 — spec: a return inside a match case leaves the function

```ura
// stdout: ret = 5
// expect: 0
use "@/core"

spec Pick:
    ok(value i32)
    error(message i8[])

fn get() Pick:
    return Pick::ok(5)

fn pick() i32:
    match get():
        case ok(value):
            return value
        case error(message):
            return 0
    return -1

fn main() i32:
    io::out($"ret = {pick()}\n")
    return 0
```

---

## 121 — spec: a return inside a match inside a loop stops the loop

```ura
// stdout: 1
// stdout: 2
// stdout: stop at 3
// expect: 0
use "@/core"

spec Step:
    go(value i32)
    stop(at i32)

fn step(i i32) Step:
    if i == 3:
        return Step::stop(i)
    return Step::go(i)

fn run() i32:
    i i32 = 1
    while i < 10:
        match step(i):
            case go(value):
                io::out($"{value}\n")
            case stop(at):
                io::out($"stop at {at}\n")
                return at
        i += 1
    return 0

fn main() i32:
    run()
    return 0
```

---

## 122 — spec: an error that reaches main is printed and main returns 1

```ura
// stderr: no file
// expect: 1
use "@/core"

spec Opened:
    ok(fd i32)
    error(message i8[])

fn open(path i8[]) Opened:
    return Opened::error("no file\n")

fn main() i32:
    match open("a.txt"):
        case ok(fd):
            io::out("opened\n")
        case error(message):
            io::err(message)
            return 1
    return 0
```

---

## 123 — spec: one spec holds several kinds of error, match takes the one stored

```ura
// stdout: code 42
// stdout: after
// expect: 0
use "@/core"

spec Failed:
    ok()
    message(text i8[])
    code(number i32)

fn fail() Failed:
    return Failed::code(42)

fn main() i32:
    match fail():
        case ok():
            io::out("ok\n")
        case message(text):
            io::out($"error {text}\n")
        case code(number):
            io::out($"code {number}\n")
    io::out("after\n")
    return 0
```

---

## 124 — spec: a case without a matching match is an error

```ura
// error: 'case' without a matching 'match'
use "@/core"
fn main() i32:
    case ok(value):
        io::out("x\n")
    return 0
```

---

## 125 — spec: code after a return does not run, the caller matches the error

```ura
// stdout: caught: x
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn boom() Done:
    return Done::error("x")
    io::out("dead\n")

fn main() i32:
    match boom():
        case ok():
            io::out("fine\n")
        case error(text):
            io::out($"caught: {text}\n")
    return 0
```

---

## 126 — spec: a case in a match written without ()

```ura
spec Done:
    ok()
    error(text i8[])

fn main() i32:
    d Done = Done::ok()
    match d:
        case ok:
            return 1
    return 0
```

---

## 127 — spec: an error handled in the same function

```ura
// stdout: caught: boom
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn boom() Done:
    return Done::error("boom")

fn main() i32:
    match boom():
        case ok():
            io::out("fine\n")
        case error(text):
            io::out($"caught: {text}\n")
    return 0
```

---

## 128 — spec: an error passed up across two calls by hand

```ura
// stdout: caught: from deep
// stdout: after
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn deep() Done:
    return Done::error("from deep")

// passes the error up: match it, return it
fn middle() Done:
    match deep():
        case error(text):
            return Done::error(text)
    return Done::ok()

fn main() i32:
    match middle():
        case error(text):
            io::out($"caught: {text}\n")
    io::out("after\n")
    return 0
```

---

## 129 — spec: a function handles an error, then gives its caller a new one

```ura
// stdout: mid: first
// stdout: main: second
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn first() Done:
    return Done::error("first")

fn middle() Done:
    match first():
        case error(text):
            io::out($"mid: {text}\n")
            return Done::error("second")
    return Done::ok()

fn main() i32:
    match middle():
        case error(text):
            io::out($"main: {text}\n")
    return 0
```

---

## 130 — spec: a match inside a match, the inner one handles its error

```ura
// stdout: inner: inner
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn fail(text i8[]) Done:
    return Done::error(text)

fn main() i32:
    match fail("outer"):
        case error(outer):
            match fail("inner"):
                case error(text):
                    io::out($"inner: {text}\n")
    return 0
```

---

## 131 — loop: continue: skip wall tiles '#', count open spaces

```ura
// stdout: Open tiles: 6
// expect: 0
use "@/core"

fn main() i32:
    tiles String = "#.#.."
                   "#.@.#"
    open i32 = 0
    i    i32 = 0
    while i < tiles.size:
        if tiles[i] == '#':
            i = i + 1
            continue
        open = open + 1
        i = i + 1
    io::out($"Open tiles: {open}\n")
    return 0
```

---

## 132 — loop: loop (infinite) with break + continue

```ura
// stdout: 1 2 4 5 
// expect: 0
use "@/core"

fn main() i32:
    i i32 = 0
    while True:
        i = i + 1
        if i == 3:
            continue
        if i == 6:
            break
        io::out($"{i} ")
    io::out("\n")
    return 0
```

---

## 133 — loop: for over Range::new in both directions

```ura
// stdout: 0 1 2 3 4 | 5 4 3 2 1 
// expect: 0
use "@/core"

fn main() i32:
    for i in Range::new(0, 5):
        io::out($"{i} ")
    io::out("| ")
    for i in Range::new(5, 0):
        io::out($"{i} ")
    io::out("\n")
    return 0
```

---

## 134 — loop: Range::new with a step

```ura
// stdout: 0 3 6 9 
// stdout: 10 7 4 1 
// stdout: 0 4 8 12 16 
// stdout: 0 
// expect: 0
use "@/core"

fn main() i32:
    for i in Range::new(0, 10, 3):
        io::out($"{i} ")
    io::out("\n")
    for i in Range::new(10, 0, -3):
        io::out($"{i} ")
    io::out("\n")
    n i32 = 4
    for i in Range::new(0, 20, n):
        io::out($"{i} ")
    io::out("\n")
    // a step wider than the span yields the start only
    for i in Range::new(0, 3, 10):
        io::out($"{i} ")
    io::out("\n")
    return 0
```

---

## 135 — loop: break and continue inside a for

```ura
// stdout: break:    0 1 2 3 
// stdout: continue: 1 3 5 7 
// stdout: nested:   00 01 10 11 20 21 
// expect: 0
use "@/core"

fn main() i32:
    io::out("break:    ")
    for i in Range::new(0, 10):
        if i == 4:
            break
        io::out($"{i} ")

    io::out("\ncontinue: ")
    for i in Range::new(0, 8):
        if i % 2 == 0:
            continue
        io::out($"{i} ")

    // break leaves only the inner for
    io::out("\nnested:   ")
    for i in Range::new(0, 3):
        for j in Range::new(0, 3):
            if j == 2:
                break
            io::out($"{i}{j} ")
    io::out("\n")
    return 0
```

---

## 136 — loop: array-for iterates elements by value

```ura
// stdout: sum = 60
// expect: 0
use "@/core"

fn main() i32:
    nums Array<i32> = [10, 20, 30]
    total i32 = 0
    for x in nums:
        total = total + x
    io::out($"sum = {total}\n")
    return 0
```

---

## 137 — loop: change array elements through an index

```ura
// stdout: 2 4 6 8
// expect: 0
use "@/core"

fn main() i32:
    nums Array<i32> = [1, 2, 3, 4]
    for i in Range::new(0, nums.size()):
        nums[i] = nums[i] * 2
    for x in nums:
        io::out($"{x} ")
    io::out("\n")
    return 0
```

---

## 138 — loop: for over struct fields: an Array of rows and an Array of structs

```ura
// stdout: 0 0 0
// stdout: 0 0 9
// stdout: 0 1 2
// stdout: 0 10 20
// expect: 0
use "@/core"

struct Room:
    floor i32

struct World:
    grid  Array<Array<i32>>
    rooms Array<Room>

    pub fn new() World:
        w World
        w.grid.push([0, 0, 0], [0, 0, 9])
        for i in Range::new(0, 3):
            r Room
            r.floor = i
            w.rooms.push(r)
        return w

    // nested for over a 2D field
    fn show_grid():
        for row in self.grid:
            for v in row:
                io::out($"{v} ")
            io::out("\n")

    // read the rooms, change them through an index, read them again
    fn bump():
        for r in self.rooms:
            io::out($"{r.floor} ")
        io::out("\n")
        for i in Range::new(0, self.rooms.size()):
            self.rooms[i].floor = self.rooms[i].floor * 10
        for r in self.rooms:
            io::out($"{r.floor} ")
        io::out("\n")

fn main() i32:
    w World = World::new()
    w.show_grid()
    w.bump()
    return 0
```

---

## 139 — mod: an enum inside a module, read as mod::Enum::VARIANT

```ura
// stdout: 0 2
// expect: 0
use "@/core"
mod col:
    enum Color:
        RED, GREEN, BLUE

fn main() i32:
    io::out($"{col::Color::RED} {col::Color::BLUE}\n")
    return 0
```

---

## 140 — mod: a pub static method on a struct inside a module

```ura
// stdout: 3
// expect: 0
use "@/core"
mod g:
    struct Point:
        x i32
        pub fn new(v i32) Point:
            p Point
            p.x = v
            return p

fn main() i32:
    p g::Point = g::Point::new(3)
    io::out($"{p.x}\n")
    return 0
```

---

## 141 — unic: utf-8 char literals, printed as utf-8

```ura
// stdout: a é 浦 🌊 🐚 🐙
// stdout: 233 28006 127754
// expect: 0
use "@/core"
fn main() i32:
    a unic = 'a'
    e unic = 'é'
    bay unic = '浦'
    wave unic = '🌊'
    shell unic = '🐚'
    octopus unic = '🐙'
    io::out($"{a} {e} {bay} {wave} {shell} {octopus}\n")
    io::out($"{e as i32} {bay as i32} {wave as i32}\n")
    return 0
```

---

## 142 — spec: none() is the empty slot in a list of numbers and letters

```ura
// expect: 33
spec Num:
    some(n i32)
    none()

spec Letter:
    some(c i8)
    none()

fn count_none(a Num[], n i32) i32:
    c i32 = 0
    i i32 = 0
    while i < n:
        match a[i]:
            case none(): c += 1
            case some(n):
        i += 1
    return c

fn main() i32:
    a Num[] = [Num::none(), Num::some(5), Num::none(), Num::none(), Num::some(7)]
    s Letter[] = [Letter::some('a'), Letter::some('b'), Letter::none()]
    r i32 = count_none(a, 5) * 10
    match s[2]:
        case none(): r += 1
        case some(c):
    match s[0]:
        case some(c): r += 2
        case none():
    return r
```

---

## 143 — spec: skip none(), count some() odds and evens

```ura
// expect: 42
spec Num:
    some(n i32)
    none()

fn count_if(a Num[], n i32, odd bool) i32:
    c i32 = 0
    i i32 = 0
    while i < n:
        match a[i]:
            case none():
            case some(n):
                is_odd bool = (n % 2) as bool
                if is_odd == odd: c += 1
        i += 1
    return c

fn main() i32:
    a Num[] = [Num::none(), Num::some(1), Num::some(2), Num::some(3), Num::some(4), Num::some(5), Num::some(-3), Num::none()]
    return count_if(a, 8, True) * 10 + count_if(a, 8, False)
```

---

## 144 — format: values inside {} and ura::filename ura::line

```ura
// stdout: test.ura:8 hp 10 2.500000 True c
// stdout: name: ura, 浦
// expect: 0
use "@/core"
fn main() i32:
    hp i32 = 10
    name String = "ura"
    s String = $"{ura::filename}:{ura::line} hp {hp} {2.5f} {hp == 10} {'c'}"
    io::out($"{s}\n")
    bay unic = '浦'
    io::out($"name: {name}, {bay}\n")
    return 0
```

---

## 145 — string: assign, size, push, pop and clear

```ura
// stdout: 0 True
// stdout: hello 5 False
// stdout: hello! 6
// stdout: hello 5
// stdout: 0 True
// expect: 0
use "@/core"

fn main() i32:
    s String
    io::out($"{s.size()} {s.isEmpty()}\n")

    s = "hello"
    io::out($"{s} {s.size()} {s.isEmpty()}\n")

    s.push('!')
    io::out($"{s} {s.size()}\n")

    s.pop()
    io::out($"{s} {s.size()}\n")

    s.clear()
    io::out($"{s.size()} {s.isEmpty()}\n")
    return 0
```

---

## 146 — crazy: linked list over Array with i32 next links

```ura
// stdout: sum=60
// expect: 0
use "@/core"

struct Node:
    value i32
    next i32

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 10, next: 1}, {value: 20, next: 2}, {value: 30, next: -1})
    cur i32 = 0
    sum i32 = 0
    while cur >= 0:
        sum += nodes[cur].value
        cur = nodes[cur].next
    io::out($"sum={sum}\n")
    return 0
```

---

## 147 — enum: a variant as an array index and in arithmetic

```ura
// stdout: 14 2
// expect: 0
use "@/core"
enum Slot: HEAD, BODY, LEGS

fn main() i32:
    gear Array<i32>
    gear.push(0, 0, 0)
    gear[Slot::HEAD as i32] = 5
    gear[Slot::LEGS as i32] = 9
    io::out($"{gear[Slot::HEAD as i32] + gear[Slot::LEGS as i32]} {Slot::LEGS - Slot::HEAD}\n")
    return 0
```

---

## 148 — crazy: binary tree recursion through i32 child links

```ura
// expect: 103
use "@/core"

struct Tree:
    value i32
    left i32
    right i32

fn sum(nodes &Array<Tree>, at i32) i32:
    if at < 0: return 0
    t &Tree = &nodes[at]
    return t.value + sum(&nodes, t.left) + sum(&nodes, t.right)

fn depth(nodes &Array<Tree>, at i32) i32:
    if at < 0: return 0
    t &Tree = &nodes[at]
    l i32 = depth(&nodes, t.left)
    r i32 = depth(&nodes, t.right)
    if l > r: return l + 1
    return r + 1

fn main() i32:
    nodes Array<Tree>
    nodes.push({value: 1, left: 1, right: 2}, {value: 2, left: 3, right: -1}, {value: 3, left: -1, right: -1}, {value: 4, left: -1, right: -1})
    return sum(&nodes, 0) * 10 + depth(&nodes, 0)
```

---

## 149 — crazy: search a linked list, -1 when missing

```ura
// expect: 121
use "@/core"

struct Node:
    value i32
    next i32

fn find(nodes &Array<Node>, head i32, v i32) i32:
    i i32 = 0
    cur i32 = head
    while cur >= 0:
        if nodes[cur].value == v: return i
        cur = nodes[cur].next
        i += 1
    return -1

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 5, next: 1}, {value: 8, next: 2}, {value: 13, next: -1})
    r i32 = find(&nodes, 0, 13) * 10 + find(&nodes, 0, 8)
    if find(&nodes, 0, 99) == -1: r += 100
    return r
```

---

## 150 — crazy: compound assignment through an i32 next link

```ura
// expect: 14
use "@/core"

struct Node:
    value i32
    next i32

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 0, next: 1}, {value: 0, next: -1})
    nodes[nodes[0].next].value += 5
    nodes[nodes[0].next].value *= 3
    nodes[1].value -= 1
    return nodes[1].value
```

---

## 151 — crazy: method and field chain on Array items

```ura
// stdout: worth 5
// stdout: worth 7
// stdout: worth 9
// stdout: chained field 9
// expect: 0
use "@/core"

struct Item:
    worth i32
    next i32

    fn show():
        io::out($"worth {self.worth}\n")

fn main() i32:
    items Array<Item>
    items.push({worth: 5, next: 1}, {worth: 7, next: 2}, {worth: 9, next: -1})
    items[0].show()
    items[items[0].next].show()
    items[items[1].next].show()
    io::out($"chained field {items[2].worth}\n")
    return 0
```

---

## 152 — crazy: bind, read and write through an i32 next link

```ura
// stdout: 20 3 20
// expect: 0
use "@/core"

struct Node:
    value i32
    next i32

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 1, next: 1}, {value: 2, next: 2}, {value: 3, next: -1})
    nodes[nodes[0].next].value = 20
    io::out($"{nodes[1].value} {nodes[2].value} {nodes[1].value}\n")
    return 0
```

---

## 153 — crazy: linked list walk returns sum plus last*10

```ura
// expect: 36
use "@/core"

struct Node:
    value i32
    next i32

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 1, next: 1}, {value: 2, next: 2}, {value: 3, next: -1})
    cur i32 = 0
    sum i32 = 0
    while cur >= 0:
        sum += nodes[cur].value
        cur = nodes[cur].next
    return sum + nodes[2].value * 10
```

---

## 154 — crazy: push-front list with Array and i32 head

```ura
// stdout: 2 1
// expect: 0
use "@/core"

struct Node:
    content i32
    next i32

struct Lst:
    nodes Array<Node>
    head i32

fn push(lst &Lst, content i32):
    node Node = {content: content, next: lst.head}
    lst.nodes.push(node)
    lst.head = lst.nodes.size() - 1

fn main() i32:
    lst Lst
    lst.head = -1
    push(&lst, 1)
    push(&lst, 2)
    cur i32 = lst.head
    first bool = True
    while cur >= 0:
        if not first:
            io::out(" ")
        first = False
        io::out($"{lst.nodes[cur].content}")
        cur = lst.nodes[cur].next
    io::out("\n")
    return 0
```

---

## 155 — crazy: tree walk with a ref out-parameter

```ura
// expect: 183
use "@/core"

struct Tree:
    value i32
    left i32
    right i32

fn walk(nodes &Array<Tree>, at i32, count &i32) i32:
    if at < 0: return 0
    count += 1
    t &Tree = &nodes[at]
    return t.value + walk(&nodes, t.left, &count) + walk(&nodes, t.right, &count)

fn main() i32:
    nodes Array<Tree>
    nodes.push({value: 5, left: 1, right: -1}, {value: 6, left: -1, right: 2}, {value: 7, left: -1, right: -1})
    n i32 = 0
    s i32 = walk(&nodes, 0, &n)
    return s * 10 + n
```

---

## 156 — crazy: print a linked list backwards with recursion

```ura
// stdout: 321
// expect: 6
use "@/core"

struct Node:
    value i32
    next i32

fn print_rev(nodes &Array<Node>, at i32):
    if at < 0: return
    print_rev(&nodes, nodes[at].next)
    io::out($"{nodes[at].value}")

fn main() i32:
    nodes Array<Node>
    nodes.push({value: 1, next: 1}, {value: 2, next: 2}, {value: 3, next: -1})
    print_rev(&nodes, 0)
    io::out("\n")
    return nodes[0].value + nodes[1].value + nodes[2].value
```

---

## 157 — crazy: binary search tree with i32 child links

```ura
// expect: 213
use "@/core"

struct Tree:
    value i32
    left i32
    right i32

fn insert(nodes &Array<Tree>, root i32, t i32):
    if nodes[t].value < nodes[root].value:
        if nodes[root].left < 0: nodes[root].left = t
        else: insert(&nodes, nodes[root].left, t)
    else:
        if nodes[root].right < 0: nodes[root].right = t
        else: insert(&nodes, nodes[root].right, t)

fn sum(nodes &Array<Tree>, at i32) i32:
    if at < 0: return 0
    return nodes[at].value + sum(&nodes, nodes[at].left) + sum(&nodes, nodes[at].right)

fn depth(nodes &Array<Tree>, at i32) i32:
    if at < 0: return 0
    l i32 = depth(&nodes, nodes[at].left)
    r i32 = depth(&nodes, nodes[at].right)
    if l > r: return l + 1
    return r + 1

fn main() i32:
    nodes Array<Tree>
    nodes.push({value: 50, left: -1, right: -1}, {value: 30, left: -1, right: -1}, {value: 70, left: -1, right: -1}, {value: 20, left: -1, right: -1}, {value: 40, left: -1, right: -1})
    insert(&nodes, 0, 1)
    insert(&nodes, 0, 2)
    insert(&nodes, 0, 3)
    insert(&nodes, 0, 4)
    return sum(&nodes, 0) + depth(&nodes, 0)
```

---

## 158 — crazy: a linked list built in an Array loop

```ura
// expect: 33
use "@/core"
struct Node:
    value i32
    next i32
fn length(nodes &Array<Node>, at i32) i32:
    if at < 0: return 0
    return 1 + length(&nodes, nodes[at].next)
fn main() i32:
    nodes Array<Node>
    i i32 = 0
    while i < 3:
        nxt i32 = -1
        if i < 2: nxt = i + 1
        nodes.push({value: (i + 1) * 10, next: nxt})
        i += 1
    third i32 = nodes[nodes[nodes[0].next].next].value
    return length(&nodes, 0) + third
```

---

## 159 — string: empty, assign, size and at

```ura
// stdout: 0 True
// stdout: hello 5 False
// stdout: h o 0 0
// expect: 0
use "@/core"
fn main() i32:
    s1 String
    io::out($"{s1.size()} {s1.isEmpty()}\n")
    s2 String = "hello"
    io::out($"{s2} {s2.size()} {s2.isEmpty()}\n")
    io::out($"{s2.at(0)} {s2.at(4)} {s2.at(-1) as i32} {s2.at(99) as i32}\n")
    return 0
```

---

## 160 — string: reverse mutates in place

```ura
// stdout: olleh
// expect: 0
use "@/core"
fn main() i32:
    s String = "hello"
    s.reverse()
    io::out($"{s}\n")
    return 0
```

---

## 161 — string: assign, push, pop, join and clear

```ura
// stdout: abc 3
// stdout: hello world this is a longer string
// stdout: 0 True
// stdout: XYZ 3
// stdout: Z XY 2
// stdout: 0 0
// stdout: hello world
// stdout: 0 True
// expect: 0
use "@/core"

fn main() i32:
    s String = ""
    s = "abc"
    io::out($"{s} {s.size()}\n")

    s = "hello world this is a longer string"
    io::out($"{s}\n")

    s = ""
    io::out($"{s.size()} {s.isEmpty()}\n")

    s2 String = ""
    s2.push('X', 'Y', 'Z')
    io::out($"{s2} {s2.size()}\n")

    c char = s2.pop()
    io::out($"{c} {s2} {s2.size()}\n")

    s2.pop()
    s2.pop()
    c2 char = s2.pop()
    io::out($"{c2 as i32} {s2.size()}\n")

    s3 String = "hello"
    s3.join(" world")
    io::out($"{s3}\n")

    s3.clear()
    io::out($"{s3.size()} {s3.isEmpty()}\n")
    return 0
```

---

## 162 — string: find, contains, startsWith and endsWith

```ura
// stdout: 6
// stdout: 0
// stdout: -1
// stdout: 0
// stdout: 10
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: True
// stdout: True
// stdout: False
// stdout: True
// stdout: -1
// stdout: False
// stdout: True
// stdout: True
// expect: 0
use "@/core"

fn main() i32:
    s String = "hello world"

    io::out($"{s.find("world")}\n")
    io::out($"{s.find("hello")}\n")
    io::out($"{s.find("xyz")}\n")
    io::out($"{s.find("")}\n")
    io::out($"{s.find("d")}\n")

    io::out($"{s.contains("world")}\n")
    io::out($"{s.contains("xyz")}\n")

    io::out($"{s.startsWith("hello")}\n")
    io::out($"{s.startsWith("world")}\n")
    io::out($"{s.startsWith("")}\n")

    io::out($"{s.endsWith("world")}\n")
    io::out($"{s.endsWith("hello")}\n")
    io::out($"{s.endsWith("d")}\n")

    empty String = ""
    io::out($"{empty.find("x")}\n")
    io::out($"{empty.contains("x")}\n")
    io::out($"{empty.startsWith("")}\n")
    io::out($"{empty.endsWith("")}\n")
    return 0
```

---

## 163 — string: transforms: upper, lower, substr, trim, replace, repeat, reverse

```ura
// stdout: HELLO WORLD
// stdout: hello world
// stdout: World
// stdout: Hello
// stdout: Hello World
// stdout: 0
// stdout: hello
// stdout: hello
// stdout: 0
// stdout: qux bar qux baz
// stdout: foo bar foo baz
// stdout: foo bar foo baz
// stdout: ababab
// stdout: 0
// stdout: edcba
// stdout: a
// expect: 0
use "@/core"

fn main() i32:
    s String = String::new("Hello World")

    u String = s.upper()
    io::out($"{u}\n")

    l String = s.lower()
    io::out($"{l}\n")

    sub String = s.substr(6, 5)
    io::out($"{sub}\n")

    sub2 String = s.substr(0, 5)
    io::out($"{sub2}\n")

    sub3 String = s.substr(0, 100)
    io::out($"{sub3}\n")

    sub4 String = s.substr(-1, 5)
    io::out($"{sub4.size()}\n")

    t1 String = String::new("   hello   ")
    t2 String = t1.trim()
    io::out($"{t2}\n")

    t3 String = String::new("hello")
    t4 String = t3.trim()
    io::out($"{t4}\n")

    t5 String = String::new("   ")
    t6 String = t5.trim()
    io::out($"{t6.size()}\n")

    r1 String = String::new("foo bar foo baz")
    r2 String = r1.replace("foo", "qux")
    io::out($"{r2}\n")

    r3 String = r1.replace("xyz", "qux")
    io::out($"{r3}\n")

    r4 String = r1.replace("", "qux")
    io::out($"{r4}\n")

    rep String = String::new("ab")
    rep2 String = rep.repeat(3)
    io::out($"{rep2}\n")

    rep3 String = rep.repeat(0)
    io::out($"{rep3.size()}\n")

    rev String = String::new("abcde")
    rev2 String = rev
    rev2.reverse()
    io::out($"{rev2}\n")

    rev3 String = String::new("a")
    rev4 String = rev3
    rev4.reverse()
    io::out($"{rev4}\n")
    return 0
```

---

## 164 — string: operators: + += == != < > against String and against a literal

```ura
// stdout: hello world
// stdout: hello there
// stdout: hello world
// stdout: testing
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: True
// stdout: False
// stdout: abc True
// expect: 0
use "@/core"

fn main() i32:
    a String = String::new("hello")
    b String = String::new(" world")
    c String = a + b
    io::out($"{c}\n")

    d String = a + " there"
    io::out($"{d}\n")

    a += b
    io::out($"{a}\n")

    e String = String::new("test")
    e += "ing"
    io::out($"{e}\n")

    x String = String::new("abc")
    y String = String::new("abc")
    z String = String::new("xyz")

    io::out($"{x == y}\n")
    io::out($"{x == z}\n")
    io::out($"{x != z}\n")
    io::out($"{x != y}\n")
    io::out($"{x < z}\n")
    io::out($"{z < x}\n")
    io::out($"{z > x}\n")
    io::out($"{x > z}\n")

    io::out($"{x == "abc"}\n")
    io::out($"{x == "xyz"}\n")
    io::out($"{x != "xyz"}\n")
    io::out($"{x != "abc"}\n")

    f String = String::new("")
    g String = String::new("")
    f = y
    io::out($"{f} {f == y}\n")
    return 0
```

---

## 165 — string: to<i32>, compare and chained transformations

```ura
// stdout: 12345
// stdout: -99
// stdout: 0
// stdout: -1
// stdout: 1
// stdout: 0
// stdout: DLROW OLLEH
// stdout: 24
// stdout: 1000000
// stdout: -2000000
// expect: 0
use "@/core"

fn main() i32:
    s1 String = String::new("12345")
    io::out($"{s1.to<i32>()}\n")

    s2 String = String::new("-99")
    io::out($"{s2.to<i32>()}\n")

    s3 String = String::new("0")
    io::out($"{s3.to<i32>()}\n")

    a String = String::new("apple")
    b String = String::new("banana")
    io::out($"{a.compare(&b)}\n")
    io::out($"{b.compare(&a)}\n")
    io::out($"{a.compare(&a)}\n")

    s String = String::new("Hello World")
    r String = s.upper()
    r2 String = r
    r2.reverse()
    io::out($"{r2}\n")

    big String = String::new("aaaa")
    i i32 = 0
    while i < 5:
        big.join("bbbb")
        i += 1
    io::out($"{big.size()}\n")

    n1 String = String::new(1000000)
    io::out($"{n1}\n")

    n2 String = String::new(-2000000)
    io::out($"{n2}\n")
    return 0
```

---

## 166 — string: String::new empty literal int and at

```ura
// stdout: 0 True
// stdout: hello 5 False
// stdout: 0 True
// stdout: 42
// stdout: -123
// stdout: 0
// stdout: h o 0 0
// stdout: hello
// expect: 0
use "@/core"

fn main() i32:
    s1 String = String::new("")
    io::out($"{s1.size()} {s1.isEmpty()}\n")

    s2 String = String::new("hello")
    io::out($"{s2} {s2.size()} {s2.isEmpty()}\n")

    s3 String = String::new("")
    io::out($"{s3.size()} {s3.isEmpty()}\n")

    s4 String = String::new(42)
    io::out($"{s4}\n")

    s5 String = String::new(-123)
    io::out($"{s5}\n")

    s6 String = String::new(0)
    io::out($"{s6}\n")

    io::out($"{s2.at(0)} {s2.at(4)} {s2.at(-1) as i32} {s2.at(99) as i32}\n")
    io::out($"{s2}\n")
    return 0
```

---

## 167 — string: trim find ops transforms to<i32> typeof

```ura
// stdout: [Hello World] 11
// stdout: HELLO WORLD hello world dlroW olleH
// stdout: 6 True True True -1
// stdout: Hello ura ell Hello uraHello ura
// stdout: abc-abd! True True True 8
// stdout: 43 String
// expect: 0
use "@/core"

fn main() i32:
    s String = "  Hello World  "
    t String = s.trim()
    io::out($"[{t}] {t.size()}\n")
    u String = t.upper()
    l String = t.lower()
    rev String = t
    rev.reverse()
    io::out($"{u} {l} {rev}\n")
    io::out($"{t.find("World")} {t.contains("lo W")} {t.startsWith("Hell")} {t.endsWith("ld")} {t.find("xyz")}\n")
    r String = t.replace("World", "ura")
    io::out($"{r} {r.substr(1, 3)} {r.repeat(2)}\n")
    a String = "abc"
    b String = "abd"
    c String = a + "-" + b
    c += "!"
    io::out($"{c} {a < b} {a == "abc"} {a != b} {c.size()}\n")
    n String = "42"
    io::out($"{n.to<i32>() + 1} {typeof(n)}\n")
    return 0
```

---

## 168 — string: compare with == and continue drops temps

```ura
// stdout: 1120
// stdout: test
// expect: 0
use "@/core"

fn kind(s String) i32:
    if s == "hello" or s == "test":
        return 1
    if s == "stop":
        return 2
    return 0

fn main() i32:
    name String = String::new("test")
    io::out($"{kind(String::new("hello"))}{kind(name)}{kind(String::new("stop"))}{kind(String::new("x"))}\n")
    i i32 = 0
    while i < 3:
        i += 1
        tmp String = String::new("abc")
        if tmp == "abc":
            continue
        io::out("never\n")
    io::out($"{name}\n")
    return 0
```

---

## 169 — operator: heap Buffer deep-copy = and clean

```ura
// stdout: b1: hello
// stdout: b2: world
// expect: 0
use "@/core"

struct Buffer:
    value i8[]

    pub fn new() Buffer:
        b Buffer
        b.value = cstd::calloc(64, 1)
        return b

operator clean(value &Buffer):
    cstd::free(value.value)
    value.value = []

operator = (left &Buffer, s i8[]):
    left.value = cstd::calloc(64, 1)
    cstd::strcpy(left.value, s)

operator = (left &Buffer, b &Buffer):
    left.value = cstd::calloc(64, 1)
    cstd::strcpy(left.value, b.value)

fn main() i32:
    b1 Buffer = Buffer::new()
    b1 = "hello"

    b2 Buffer = Buffer::new()
    b2 = b1

    cstd::strcpy(b2.value, "world")

    io::out($"b1: {b1.value}\n")
    io::out($"b2: {b2.value}\n")
    return 0
```

---

## 170 — operator: growable String2 join and clean

```ura
// stdout: s0:    1x2345 (6)
// stdout: s1:    6x789 (5)
// stdout: s0+s1: 1x23456x789 (11)
// expect: 0
use "@/core"

struct String2:
    value i8[]
    count i32
    size  i32

    pub fn new() String2:
        s String2
        s.size  = 10
        s.value = cstd::calloc(10, 1)
        return s

    fn grow(want i32):
        if self.size >= want:
            return
        if self.size == 0:
            self.size = 10
        while self.size < want:
            self.size *= 2
        bigger i8[] = cstd::calloc(self.size as u64, 1)
        if self.count > 0:
            cstd::strcpy(bigger, self.value)
        cstd::free(self.value)
        self.value = bigger

    fn assign(str i8[]):
        len i32 = cstd::strlen(str) as i32
        self.grow(len + 1)
        cstd::bzero(self.value, self.size as u64)
        cstd::strcpy(self.value, str)
        self.count = len

    fn join(str i8[]):
        len i32 = cstd::strlen(str) as i32
        self.grow(self.count + len + 1)
        cstd::strcat(self.value, str)
        self.count += len

operator clean(value &String2):
    cstd::free(value.value)
    value.value = []

operator = (left &String2, str i8[]):
    left.assign(str)

operator = (left &String2, v &String2):
    left.assign(v.value)

fn add(v &String2, w &String2) String2:
    res String2 = String2::new()
    res = v
    res.join(w.value)
    return res

fn main() i32:
    s0 String2 = String2::new()
    s0 = "1x2345"

    s1 String2 = String2::new()
    s1 = "6x789"

    s2 String2 = String2::new()
    s2 = add(&s0, &s1)

    io::out($"s0:    {s0.value} ({s0.count})\n")
    io::out($"s1:    {s1.value} ({s1.count})\n")
    io::out($"s0+s1: {s2.value} ({s2.count})\n")
    return 0
```

---

## 171 — operator: Hero deep-copy = and clean

```ura
// stdout: The Bold Aldric enters!
// stdout: The Grim Borin enters!
// stdout: The Grim Borin enters!
// stdout: The Quick Cass enters!
// expect: 0
use "@/core"

struct Hero:
    name  i8[]
    title i8[]

    pub fn new() Hero:
        h Hero
        h.name  = cstd::calloc(32, 1)
        h.title = cstd::calloc(32, 1)
        return h

    fn setup(name i8[], title i8[]):
        cstd::strcpy(self.name,  name)
        cstd::strcpy(self.title, title)

    fn announce():
        io::out($"{self.title} {self.name} enters!\n")

operator = (left &Hero, other &Hero):
    left.name  = cstd::calloc(32, 1)
    left.title = cstd::calloc(32, 1)
    cstd::strcpy(left.name,  other.name)
    cstd::strcpy(left.title, other.title)

operator clean(value &Hero):
    cstd::free(value.name)
    cstd::free(value.title)
    value.name = []
    value.title = []

fn main() i32:
    hero Hero = Hero::new()
    hero.setup("Aldric", "The Bold")
    hero.announce()

    other Hero = Hero::new()
    other.setup("Borin", "The Grim")
    hero = other
    hero.announce()

    other.setup("Cass", "The Quick")
    hero.announce()
    other.announce()
    return 0
```

---

## 172 — infer: Maybe::case from place type

```ura
// stdout: a=5
// stdout: b=none
// stdout: 7
// expect: 0
use "@/core"

fn take(m Maybe<i32>) i32:
    return m ? 0

fn make() Maybe<i32>:
    return Maybe::some(7)

fn main() i32:
    a Maybe<i32> = Maybe::some(5)
    b Maybe<i32> = Maybe::none()
    match a:
        case some(n):
            io::out($"a={n}\n")
        case none():
            io::out("a=none\n")
    match b:
        case some(n):
            io::out($"b={n}\n")
        case none():
            io::out("b=none\n")
    io::out($"{take(Maybe::some(7))}\n")
    m Maybe<i32> = make()
    return 0
```

---

## 173 — infer: a Maybe from RHS instance

```ura
// stdout: 5
// expect: 0
use "@/core"

fn main() i32:
    a Maybe = Maybe<i32>::some(5)
    io::out($"{a ? 0}\n")
    return 0
```

---

## 174 — arena: bump alloc keeps old pointers

```ura
// stdout: AB
// stdout: C
// expect: 0
use "@/core"
fn main() i32:
    a Heap = Heap::arena(64)
    p i8[] = a.alloc(3)
    p[0] = ('A' as i8)
    p[1] = ('B' as i8)
    p[2] = 0 as i8
    q i8[] = a.alloc(2)
    q[0] = ('C' as i8)
    q[1] = 0 as i8
    io::out($"{p}\n")
    io::out($"{q}\n")
    return 0
```

---

## 175 — @heap: region closed by @end uses the arena

```ura
// stdout: 1
// expect: 0
use "@/core"
fn main() i32:
    a Heap = Heap::arena()
    @heap a:
    xs Array<i32>
    xs.push(7)
    io::out($"{xs.size()}\n")
    @end
    return 0
```

---

## 176 — @run: Pool::thread().wait joins until each job finishes

```ura
// stdout: one
// stdout: two
// stdout: three
// stdout: four
// expect: 0
use "@/core"
fn main() i32:
    pool Pool = match Pool::thread(2):
                case fail(why): io::fatal(why)
                case ok(got): got
    @run pool:
    io::out("one\n")
    @end
    pool.wait()
    io::out("two\n")
    @run pool:
    io::out("three\n")
    @end
    pool.wait()
    io::out("four\n")
    return 0
```

---

## 177 — @run: Pool::thread job with a capture, then wait

```ura
// stdout: 1
// expect: 0
use "@/core"
fn main() i32:
    n i32 = 0
    pool Pool = match Pool::thread(2):
                case fail(why): io::fatal(why)
                case ok(got): got
    @run pool:
    n += 1
    @end
    pool.wait()
    io::out($"{n}\n")
    return 0
```

---

## 178 — Pool: thread and process report worker size

```ura
// stdout: t=4 p=2
// expect: 0
use "@/core"
fn main() i32:
    t Pool = match Pool::thread(4):
             case fail(why): io::fatal(why)
             case ok(got): got
    p Pool = match Pool::process(2):
             case fail(why): io::fatal(why)
             case ok(got): got
    io::out($"t={t.size()} p={p.size()}\n")
    return 0
```

---

## 179 — fn value: pass and call through fn(i32) i32

```ura
// stdout: 9
// stdout: 16
// expect: 0
use "@/core"
fn square(x i32) i32:
    return x * x

fn apply(f fn(i32) i32, x i32) i32:
    return f(x)

fn main() i32:
    g fn(i32) i32 = square
    io::out($"{apply(square, 3)}\n")
    io::out($"{g(4)}\n")
    return 0
```

---

## 180 — type alias: Opt = Maybe<i32>, Strings from core

```ura
// stdout: a=5
// stdout: b=none
// stdout: hi
// expect: 0
use "@/core"

type Opt = Maybe<i32>

fn main() i32:
    a Opt = Opt::some(5)
    b Opt = Opt::none()
    match a:
        case some(n):
            io::out($"a={n}\n")
        case none():
    match b:
        case some(n):
            io::out($"b={n}\n")
        case none():
            io::out("b=none\n")
    s Strings
    s.push(String::new("hi"))
    io::out($"{s[0]}\n")
    return 0
```

---

## 181 — handler: trailing app.get(path, req &Req) Res:

```ura
// stdout: 200 hello
// expect: 0
use "@/core"

struct Req:
    path String

struct Res:
    data String
    status i32

struct App:
    port i32

    fn get(path String, h fn(&Req) Res):
        r Req = {path: path}
        out Res = h(&r)
        io::out($"{out.status} {out.data}\n")

fn main() i32:
    app App
    app.get("/hello", req &Req) Res:
        return {data: "hello", status: 200}
    return 0
```

---

## 182 — match: a match used as a value

```ura
// stdout: 7
// expect: 0
use "@/core"

fn main() i32:
    n i32 = Maybe<i32>::some(7) ? 0
    io::out($"{n}\n")
    return 0
```

---

## 183 — match: a value match case can return

```ura
// expect: 1
use "@/core"

fn main() i32:
    n i32 = match Maybe<i32>::none():
            case some(v): v
            case none(): return 1
    io::out($"{n}\n")
    return 0
```

---

## 184 — match: a value match case can fatal

```ura
// leaks: ok
// expect: 1
use "@/core"

fn halt() i32:
    exit(1)
    return 1

fn main() i32:
    n i32 = Maybe<i32>::none() ? halt()
    io::out($"{n}\n")
    return 0
```

---

## 185 — match: a value match copies a String field

```ura
// stdout: dprintf...
// stdout: none
// expect: 0
use "@/core"

struct Token:
    text String

fn node_text(t &Token) String:
    hold Maybe<&Token> = Maybe::some(&t)
    return match hold:
           case some(item): item.text
           case none(): String::new("")

fn set_text(t &Token, text String):
    hold Maybe<&Token> = Maybe::some(&t)
    match hold:
        case some(item): item.text = text
        case none(): return

fn main() i32:
    t Token
    t.text = "dprintf"
    set_text(&t, $"{node_text(&t)}...")
    io::out($"{t.text}\n")
    none String = match Maybe<&Token>::none():
                  case some(item): item.text
                  case none(): String::new("none")
    io::out($"{none}\n")
    return 0
```

---

## 186 — @run: Pool::process().wait joins the child

```ura
// stdout: job
// expect: 0
use "@/core"
fn main() i32:
    pool Pool = match Pool::process(2):
                case fail(why): io::fatal(why)
                case ok(got): got
    @run pool:
    io::out("job\n")
    @end
    pool.wait()
    return 0
```

---

## 187 — Pool: process() starts one worker

```ura
// stdout: 1
// expect: 0
use "@/core"
fn main() i32:
    p Pool = match Pool::process():
             case fail(why): io::fatal(why)
             case ok(got): got
    io::out($"{p.size()}\n")
    return 0
```

---

## 188 — Maybe: ? keeps a present i32 and falls back on none

```ura
// stdout: 4
// stdout: 7
// expect: 0
use "@/core"

fn main() i32:
    a i32 = Maybe<i32>::some(4) ? 0
    b i32 = Maybe<i32>::none() ? 7
    io::out($"{a}\n")
    io::out($"{b}\n")
    return 0
```

---

## 189 — Maybe: ? copies a String fallback

```ura
// stdout: .
// stdout: home
// stdout: 
// expect: 0
use "@/core"

fn main() i32:
    missing String = Maybe<String>::none() ? "."
    kept String = Maybe<String>::some("home") ? "."
    empty String = Maybe<String>::some("") ? "no"
    io::out($"{missing}\n")
    io::out($"{kept}\n")
    io::out($"{empty}\n")
    return 0
```

---

## 190 — Maybe: ? keeps the same Maybe on the right

```ura
// stdout: 3
// expect: 0
use "@/core"

fn main() i32:
    found Maybe<i32> = Maybe<i32>::none() ? Maybe<i32>::some(3)
    io::out($"{found ? 0}\n")
    return 0
```

---

## 191 — Maybe: a chain of ? ends in the item type

```ura
// stdout: 5
// stdout: 2
// expect: 0
use "@/core"

fn main() i32:
    a i32 = Maybe<i32>::none() ? Maybe<i32>::none() ? 5
    b i32 = Maybe<i32>::none() ? Maybe<i32>::some(2) ? 9
    io::out($"{a}\n")
    io::out($"{b}\n")
    return 0
```

---

## 192 — Maybe: ? skips the right side when the left is some

```ura
// stdout: 1
// expect: 0
use "@/core"

fn mark() i32:
    io::out("called\n")
    return 9

fn main() i32:
    n i32 = Maybe<i32>::some(1) ? mark()
    io::out($"{n}\n")
    return 0
```

---

## 193 — Maybe: ? works through a type alias

```ura
// stdout: 2
// expect: 0
use "@/core"

type Opt = Maybe<i32>

fn main() i32:
    n i32 = Opt::none() ? 2
    io::out($"{n}\n")
    return 0
```

---

## 194 — spec: ? uses the first case as the miss

```ura
// stdout: 3
// stdout: 21
// stdout: 8
// expect: 0
use "@/core"

spec Age:
    none()
    ok(years i32)

fn main() i32:
    missing i32 = Age::none() ? 3
    found i32 = Age::ok(21) ? 3
    held Age = Age::none() ? Age::ok(8)
    io::out($"{missing}\n")
    io::out($"{found}\n")
    match held:
        case ok(years):
            io::out($"{years}\n")
        case none():
            io::out("none\n")
    return 0
```

---

## 195 — Maybe: ? falls back to a struct literal

```ura
// stdout: 0
// stdout: 4
// stdout: text
// expect: 0
use "@/core"

struct Col:
    kind String
    need bool

operator = (left &Col, right &Col):
    left.kind = right.kind
    left.need = right.need

fn main() i32:
    cols Map<String, Col>
    missing Col = cols.get("id") ? {}
    io::out($"{missing.kind.size}\n")
    cols.put("id", {kind: "text", need: True})
    found Col = cols.get("id") ? {}
    io::out($"{found.kind.size}\n")
    something String = "text"
    named Col = cols.get("gone") ? {kind: something, need: True}
    io::out($"{named.kind}\n")
    return 0
```

---

## 196 — Maybe: ? reads an array item once

```ura
// stdout: 4
// stdout: 7
// expect: 0
use "@/core"

fn main() i32:
    xs Array<Maybe<i32>>
    xs.push(Maybe::some(4), Maybe<i32>::none())
    io::out($"{xs[0] ? 0}\n")
    io::out($"{xs[1] ? 7}\n")
    return 0
```

---

## 197 — spec: operator + on two specs

```ura
// stdout: 3 7
// expect: 0
proto printf(fmt i8[], ...) i32

spec Pair:
    both(x i32, y i32)

operator + (left &Pair, right &Pair) Pair:
    match left:
        case both(x, y):
            match right:
                case both(a, b):
                    return Pair::both(x + a, y + b)
    return Pair::both(0, 0)

fn main() i32:
    a Pair = Pair::both(1, 2)
    b Pair = Pair::both(2, 5)
    c Pair = a + b
    match c:
        case both(x, y):
            printf("%d %d\n", x, y)
    return 0
```

---

## 198 — spec: operator == and != on two specs

```ura
// stdout: equal
// stdout: different
// expect: 0
proto printf(fmt i8[], ...) i32

spec Pair:
    both(x i32, y i32)

operator == (left &Pair, right &Pair) bool:
    match left:
        case both(x, y):
            match right:
                case both(a, b):
                    return x == a and y == b
    return False

operator != (left &Pair, right &Pair) bool:
    return (left == right) == False

fn main() i32:
    a Pair = Pair::both(1, 2)
    b Pair = Pair::both(1, 2)
    if a == b:
        printf("equal\n")
    b = Pair::both(1, 9)
    if a != b:
        printf("different\n")
    return 0
```

---

## 199 — spec: operator $ prints a spec

```ura
// stdout: 1,2
// expect: 0
proto printf(fmt i8[], ...) i32

spec Pair:
    both(x i32, y i32)

operator $ (value &Pair) i8[]:
    return "1,2"

fn main() i32:
    a Pair = Pair::both(1, 2)
    printf("%s\n", $"{a}")
    return 0
```

---

## 200 — spec: operator [] reads and writes through the address

```ura
// stdout: 5 8
// expect: 0
proto printf(fmt i8[], ...) i32

spec Slot:
    some(n i32)

operator [] (slot &Slot, i i32) &i32:
    match slot:
        case some(n):
            return &n
    n i32 = 0
    return &n

fn main() i32:
    a Slot = Slot::some(5)
    printf("%d ", a[0])
    a[0] = 8
    printf("%d\n", a[0])
    return 0
```

---

## 201 — spec: operator += changes the left spec

```ura
// stdout: 4 6
// expect: 0
proto printf(fmt i8[], ...) i32

spec Pair:
    both(x i32, y i32)

operator += (left &Pair, right &Pair):
    match left:
        case both(x, y):
            match right:
                case both(a, b):
                    x = x + a
                    y = y + b

fn main() i32:
    a Pair = Pair::both(1, 2)
    b Pair = Pair::both(3, 4)
    a += b
    match a:
        case both(x, y):
            printf("%d %d\n", x, y)
    return 0
```

---

## 202 — spec: a spec without the operator is an error

```ura
// error: 'Pair' has no operator '+' that takes 'Pair'
spec Pair:
    both(x i32, y i32)

fn main() i32:
    a Pair = Pair::both(1, 2)
    b Pair = Pair::both(3, 4)
    c Pair = a + b
    return 0
```

---

## 203 — spec: an operator inside a spec is an error

```ura
// error: 'operator' must be declared outside the spec
spec Pair:
    both(x i32, y i32)
    operator == (left &Pair, right &Pair) bool:
        return True

fn main() i32:
    return 0
```

---

## 204 — spec: a template spec can declare operator ==

```ura
// stdout: same
// expect: 0
proto printf(fmt i8[], ...) i32

template<T>:
    spec Slot:
        empty()
        some(value T)

    operator == (left &Slot<T>, right &Slot<T>) bool:
        match left:
            case empty():
                match right:
                    case empty():
                        return True
                    case some(b):
                        return False
            case some(a):
                match right:
                    case empty():
                        return False
                    case some(b):
                        return a == b
        return False

fn main() i32:
    a Slot<i32> = Slot::some(4)
    b Slot<i32> = Slot::some(4)
    if a == b:
        printf("same\n")
    return 0
```

---

## 205 — spec: for over a spec that has operator in

```ura
// stdout: 1
// stdout: 2
// stdout: 3
// expect: 0
proto printf(fmt i8[], ...) i32

spec Count:
    upto(n i32)

operator in (count &Count, i &i32, item &i32) bool:
    match count:
        case upto(n):
            if i >= n:
                return False
            item = i + 1
            i = i + 1
            return True
    return False

fn main() i32:
    c Count = Count::upto(3)
    for x in c:
        printf("%d\n", x)
    return 0
```

---

## 206 — spec: indexed literal uses operator []=

```ura
// stdout: 10
// expect: 0
proto printf(fmt i8[], ...) i32

spec Slot:
    some(n i32)

operator []= (slot &Slot, i i32, value i32):
    match slot:
        case some(n):
            n = value

fn main() i32:
    a Slot = [
        [0] = 10
    ]
    match a:
        case some(n):
            printf("%d\n", n)
    return 0
```

