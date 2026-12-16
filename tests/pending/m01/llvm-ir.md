# m01 llvm ir

## 084 — tokenizer error: character with two letters

```stderr
error: a character holds one letter, not 2
at test.ura:5:14
  |
5 |     c char = 'ab'
  |              ^^^^
help: use "ab" for a string
error: aborting due to 1 error
1
```

## 105 — name error: a variable used before its declaration

```stderr
error: 'x' is used before its declaration, on line 6
at test.ura:5:13
  |
5 |     y i32 = x + 1
  |             ^
help: move the declaration above this line
error: aborting due to 1 error
1
```

## 106 — name error: a variable declared twice

```stderr
error: 'x' is already declared, on line 5
at test.ura:6:5
  |
6 |     x i32 = 2
  |     ^
help: use x = 2
error: aborting due to 1 error
1
```

## 107 — name error: unknown type

```stderr
error: unknown symbol 'Point'
at test.ura:5:7
  |
5 |     p Point
  |       ^^^^^
error: aborting due to 1 error
1
```

## 111 — name error: a function declared twice

```stderr
error: 'f' is already defined with these parameters
at test.ura:6:4
  |
6 | fn f() i32:
  |    ^
error: aborting due to 1 error
1
```

## 118 — tokenizer: character with two letters

```stderr
error: a character holds one letter, not 2
at test.ura:3:12
  |
3 |     c i8 = 'ab'
  |            ^^^^
help: use "ab" for a string
error: aborting due to 1 error
1
```

## 120 — functions: missing name

```stderr
error: expected a name after 'fn'
at test.ura:2:4
  |
2 | fn () i32:
  |    ^
help: use fn name() i32:
error: aborting due to 1 error
1
```

## 124 — functions: variadic not last

```stderr
error: '...' must be the last parameter
at test.ura:2:9
  |
2 | proto p(..., a i32) i32
  |         ^^^
error: aborting due to 1 error
1
```

## 125 — functions: unknown return type

```stderr
error: unknown symbol 'Foo'
at test.ura:2:8
  |
2 | fn f() Foo:
  |        ^^^
error: aborting due to 1 error
1
```

## 126 — functions: unknown parameter type

```stderr
error: unknown symbol 'Foo'
at test.ura:2:8
  |
2 | fn f(a Foo) i32:
  |        ^^^
error: aborting due to 1 error
1
```

## 127 — functions: parameter declared twice

```stderr
error: 'a' is already declared
at test.ura:2:13
  |
2 | fn f(a i32, a i32) i32:
  |             ^
error: aborting due to 1 error
1
```

## 128 — functions: defined twice

```stderr
error: 'f' is already defined with these parameters
at test.ura:5:4
  |
5 | fn f() i32:
  |    ^
error: aborting due to 1 error
1
```

## 129 — functions: overloaded on return type only

```stderr
error: 'f' can't be overloaded on its return type
at test.ura:5:4
  |
5 | fn f() i8:
  |    ^
error: aborting due to 1 error
1
```

## 132 — variables: unknown type

```stderr
error: unknown symbol 'Foo'
at test.ura:3:7
  |
3 |     x Foo
  |       ^^^
error: aborting due to 1 error
1
```

## 133 — variables: declared twice

```stderr
error: 'a' is already declared, on line 3
at test.ura:4:5
  |
4 |     a i32 = 2
  |     ^
help: use a = 2
error: aborting due to 1 error
1
```

## 134 — variables: used before its declaration

```stderr
error: 'a' is used before its declaration, on line 4
at test.ura:3:13
  |
3 |     b i32 = a
  |             ^
help: move the declaration above this line
error: aborting due to 1 error
1
```

## 137 — expressions: missing operand

```stderr
error: expected a value after '+'
at test.ura:3:15
  |
3 |     a i32 = 1 +
  |               ^
error: aborting due to 1 error
1
```

## 140 — expressions: assign to a literal

```stderr
error: can't assign to a value
at test.ura:4:5
  |
4 |     1 = a
  |     ^
error: aborting due to 1 error
1
```

## 141 — expressions: assign to a call

```stderr
error: can't assign to a value
at test.ura:6:5
  |
6 |     f() = 3
  |     ^
error: aborting due to 1 error
1
```

## 142 — expressions: compare a number and a string

```stderr
error: expected 'i32', found 'String'
at test.ura:4:13
  |
4 |     if a == "x":
  |             ^^^
error: aborting due to 1 error
1
```

## 150 — calls: trailing comma

```stderr
error: expected an argument after ','
at test.ura:6:16
  |
6 |     return f(1,)
  |                ^
error: aborting due to 1 error
1
```

## 152 — calls: use a void result

```stderr
error: expected 'i32', found 'void'
at test.ura:6:13
  |
6 |     x i32 = v()
  |             ^
error: aborting due to 1 error
1
```

## 154 — types: bool into i32

```stderr
error: expected 'i32', found 'bool'
at test.ura:3:13
  |
3 |     a i32 = True
  |             ^^^^
error: aborting due to 1 error
1
```

## 155 — types: number into bool

```stderr
error: expected 'bool', found 'i32'
at test.ura:3:14
  |
3 |     b bool = 1
  |              ^
error: aborting due to 1 error
1
```

## 169 — control flow: if without a condition

```stderr
error: expected a condition after 'if'
at test.ura:3:5
  |
3 |     if:
  |     ^^
error: aborting due to 1 error
1
```

## 175 — type: compound assignment/unary operator

```llvm
define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 -10, i32* %a, align 4
  %"$a" = load i32, i32* %a, align 4
  %ADD = add i32 %"$a", 2
  store i32 %ADD, i32* %a, align 4
  %"$a1" = load i32, i32* %a, align 4
  %MUL = mul i32 %"$a1", 4
  store i32 %MUL, i32* %a, align 4
  %"$a2" = load i32, i32* %a, align 4
  %DIV = sdiv i32 %"$a2", 2
  store i32 %DIV, i32* %a, align 4
  %"$a3" = load i32, i32* %a, align 4
  %SUB = sub i32 %"$a3", 2
  store i32 %SUB, i32* %a, align 4
  %"$a4" = load i32, i32* %a, align 4
  %MOD = srem i32 %"$a4", 3
  store i32 %MOD, i32* %a, align 4
  ret i32 0
}
```

## 179 — builtin: custom putchar via write: print dungeon tiles

```llvm
declare i64 @write(i32, i8*, i64)

define i32 @putchar(i8 %0) {
entry:
  %c = alloca i8, align 1
  %buf = alloca i8*, align 8
  %arr = alloca [2 x i8], align 1
  store i8 %0, i8* %c, align 1
  %"$c" = load i8, i8* %c, align 1
  %1 = insertvalue [2 x i8] undef, i8 %"$c", 0
  %2 = insertvalue [2 x i8] %1, i8 0, 1
  store [2 x i8] %2, [2 x i8]* %arr, align 1
  %3 = getelementptr inbounds [2 x i8], [2 x i8]* %arr, i32 0, i32 0
  store i8* %3, i8** %buf, align 8
  %"$buf" = load i8*, i8** %buf, align 8
  %call.write = call i64 @write(i32 1, i8* %"$buf", i64 1)
  ret i32 0
}

define i32 @main() {
entry:
  %call.putchar = call i32 @putchar(i8 68)
  %call.putchar1 = call i32 @putchar(i8 85)
  %call.putchar2 = call i32 @putchar(i8 78)
  %call.putchar3 = call i32 @putchar(i8 71)
  %call.putchar4 = call i32 @putchar(i8 69)
  %call.putchar5 = call i32 @putchar(i8 79)
  %call.putchar6 = call i32 @putchar(i8 78)
  %call.putchar7 = call i32 @putchar(i8 10)
  ret i32 0
}
```

## 193 — function: redeclaring a function

```stderr
error: 'dup' is already defined with these parameters
at test.ura:7:4
  |
7 | fn dup() i32:
  |    ^^^
error: aborting due to 1 error
1
```

## 195 — function: too many arguments

```stderr
error: 'add' takes 2 arguments, not 3
at test.ura:8:13
  |
8 |     x i32 = add(1, 2, 3)
  |             ^^^
help: fn add(a i32, b i32) i32
declared at test.ura:3
error: aborting due to 1 error
1
```

## 196 — function: an argument of the wrong type

```stderr
error: expected 'i8[]', found 'i32'
at test.ura:8:10
  |
8 |     show(42)
  |          ^^
help: fn show(s i8[])
declared at test.ura:3
error: aborting due to 1 error
1
```

## 197 — function: two parameters with the same name

```stderr
error: 'a' is already declared
at test.ura:4:15
  |
4 | fn add(a i32, a i32) i32:
  |               ^
error: aborting due to 1 error
1
```

## 202 — lexer: unterminated block comment

```stderr
error: unclosed comment
at test.ura:4:1
  |
4 | /* this comment never closes
  | ^^
help: add */ to close it
error: aborting due to 1 error
1
```

## 209 — lexer: a parameter missing its type

```stderr
error: parameter 'a' has no type
at test.ura:4:8
  |
4 | fn add(a, b i32) i32:
  |        ^
help: like: a i32
error: aborting due to 1 error
1
```

## 211 — lexer: if and while missing their colon

```stderr
error: expected ':' after the if condition
at test.ura:6:12
  |
6 |     if x > 0
  |            ^
help: use if x > 0:
error: aborting due to 1 error
1
```

## 212 — lexer: proto not followed by fn

```stderr
error: expected '(' after the function name
at test.ura:4:9
  |
4 | proto x i32
  |         ^^^
help: use proto x() i32
error: aborting due to 1 error
1
```

## 213 — lexer: a struct declaration missing its name

```stderr
error: expected a struct name after 'struct'
at test.ura:4:7
  |
4 | struct:
  |       ^
help: use struct Name:
error: aborting due to 1 error
1
```

## 215 — lexer: member access with no member name after .

```stderr
error: expected an attribute or method name after '.'
at test.ura:11:6
   |
11 |     p.
   |      ^
error: aborting due to 1 error
1
```

## 220 — operator: all arithmetic ops in dungeon combat context

```llvm
%"Array<i8>" = type { i8*, i32, i32 }
%String = type { i8*, i32, i32 }

@str = private unnamed_addr constant [21 x i8] c"atk + def:       %d\0A\00", align 1
@str.1 = private unnamed_addr constant [21 x i8] c"atk - def:       %d\0A\00", align 1
@str.2 = private unnamed_addr constant [21 x i8] c"kills * 50:      %d\0A\00", align 1
@str.3 = private unnamed_addr constant [33 x i8] c"runtime error: Division by zero\0A\00", align 1
@str.4 = private unnamed_addr constant [21 x i8] c"total / count:   %d\0A\00", align 1
@str.5 = private unnamed_addr constant [33 x i8] c"runtime error: Division by zero\0A\00", align 1
@str.6 = private unnamed_addr constant [22 x i8] c"atk %% xp_cap:    %d\0A\00", align 1
@str.7 = private unnamed_addr constant [21 x i8] c"10 + 5:          %d\0A\00", align 1
@str.8 = private unnamed_addr constant [21 x i8] c"base_atk + atk:  %d\0A\00", align 1
@str.9 = private unnamed_addr constant [21 x i8] c"2 + 3 * 4:       %d\0A\00", align 1
@str.10 = private unnamed_addr constant [21 x i8] c"(2 + 3) * 4:     %d\0A\00", align 1
@str.11 = private unnamed_addr constant [10 x i8] c"add:  %f\0A\00", align 1
@str.12 = private unnamed_addr constant [10 x i8] c"sub:  %f\0A\00", align 1
@str.13 = private unnamed_addr constant [10 x i8] c"mul:  %f\0A\00", align 1
@str.14 = private unnamed_addr constant [33 x i8] c"runtime error: Division by zero\0A\00", align 1
@str.15 = private unnamed_addr constant [10 x i8] c"div:  %f\0A\00", align 1
@str.16 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@str.17 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.18 = private unnamed_addr constant [10 x i8] c"lt:   %s\0A\00", align 1
@str.19 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@str.20 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.21 = private unnamed_addr constant [10 x i8] c"gt:   %s\0A\00", align 1
@str.22 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@str.23 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.24 = private unnamed_addr constant [10 x i8] c"lte:  %s\0A\00", align 1
@str.25 = private unnamed_addr constant [5 x i8] c"True\00", align 1
@str.26 = private unnamed_addr constant [6 x i8] c"False\00", align 1
@str.27 = private unnamed_addr constant [10 x i8] c"gte:  %s\0A\00", align 1
@str.28 = private unnamed_addr constant [17 x i8] c"clamp(0.52): %f\0A\00", align 1
@str.29 = private unnamed_addr constant [17 x i8] c"clamp(0.01): %f\0A\00", align 1

define i8* @"new<i8>"(i32 %0) {
entry:
  %count = alloca i32, align 4
  store i32 %0, i32* %count, align 4
  %"$count" = load i32, i32* %count, align 4
  %MUL = mul i32 %"$count", ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32)
  %AS = sext i32 %MUL to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  ret i8* %call.calloc
}

define void @"copy<i8>"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %"$dst" = load i8*, i8** %dst, align 8
  %"$src" = load i8*, i8** %src, align 8
  %"$count" = load i32, i32* %count, align 4
  %MUL = mul i32 %"$count", ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32)
  %AS = sext i32 %MUL to i64
  %MUL1 = mul i64 %AS, sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64)
  %call.memcpy = call i8* @memcpy(i8* %"$dst", i8* %"$src", i64 %MUL1)
  ret void
}

define void @"free<i8>"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %"$data" = load i8*, i8** %data, align 8
  call void @free(i8* %"$data")
  ret void
}

define void @"Array<i8>.clear"(%"Array<i8>"* %0) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*self" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.cap" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self", i32 0, i32 2
  %"$*self.cap" = load i32, i32* %"*self.cap", align 4
  %EQ = icmp eq i32 %"$*self.cap", 0
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  %"*self1" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self1", i32 0, i32 1
  store i32 0, i32* %"*self.count", align 4
  br label %endif

endif:                                            ; preds = %if0.then, %if0
  br label %while1

while1:                                           ; preds = %while1.then, %endif
  %"*self2" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count3" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self2", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count3", align 4
  %GT = icmp sgt i32 %"$*self.count", 0
  br i1 %GT, label %while1.then, label %endloop

while1.then:                                      ; preds = %while1
  %"*self4" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count5" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self4", i32 0, i32 1
  %"$*self.count6" = load i32, i32* %"*self.count5", align 4
  %SUB = sub i32 %"$*self.count6", 1
  store i32 %SUB, i32* %"*self.count5", align 4
  %"*self7" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.data" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self7", i32 0, i32 0
  %"*self8" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count9" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self8", i32 0, i32 1
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count10" = load i32, i32* %"*self.count9", align 4
  %"*self.data[]" = getelementptr inbounds i8, i8* %"$*self.data", i32 %"$*self.count10"
  store i8 0, i8* %"*self.data[]", align 1
  br label %while1

endloop:                                          ; preds = %while1
  ret void
}

define void @"Array<i8>.drop"(%"Array<i8>"* %0) {
entry:
  %value = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %value, align 8
  %"*value" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  call void @"Array<i8>.clear"(%"Array<i8>"* %"*value")
  br label %if2

if2:                                              ; preds = %entry
  %"*value1" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  %"*value.cap" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*value1", i32 0, i32 2
  %"$*value.cap" = load i32, i32* %"*value.cap", align 4
  %GT = icmp sgt i32 %"$*value.cap", 0
  br i1 %GT, label %if2.then, label %endif

if2.then:                                         ; preds = %if2
  %"*value2" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  %"*value.data" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*value2", i32 0, i32 0
  %"$*value.data" = load i8*, i8** %"*value.data", align 8
  call void @"free<i8>"(i8* %"$*value.data")
  br label %endif

endif:                                            ; preds = %if2.then, %if2
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %cap = alloca i32, align 4
  %bigger = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %cap, align 4
  br label %if3

if3:                                              ; preds = %entry
  %"*self" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self", i32 0, i32 1
  %"$cap" = load i32, i32* %cap, align 4
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  %LT = icmp slt i32 %"$cap", %"$*self.count"
  br i1 %LT, label %if3.then, label %endif

if3.then:                                         ; preds = %if3
  %"*self3" = load %String*, %String** %self, align 8
  %"*self.count4" = getelementptr inbounds %String, %String* %"*self3", i32 0, i32 1
  %"$*self.count5" = load i32, i32* %"*self.count4", align 4
  store i32 %"$*self.count5", i32* %cap, align 4
  br label %endif

endif:                                            ; preds = %if3.then, %if3
  br label %if4

if4:                                              ; preds = %endif
  %"*self6" = load %String*, %String** %self, align 8
  %"*self.cap" = getelementptr inbounds %String, %String* %"*self6", i32 0, i32 2
  %"$cap7" = load i32, i32* %cap, align 4
  %"$*self.cap" = load i32, i32* %"*self.cap", align 4
  %LE = icmp sle i32 %"$cap7", %"$*self.cap"
  br i1 %LE, label %if4.then, label %endif1

if4.then:                                         ; preds = %if4
  ret void

endif1:                                           ; preds = %if4
  %"$cap8" = load i32, i32* %cap, align 4
  %"call.new<i8>" = call i8* @"new<i8>"(i32 %"$cap8")
  store i8* %"call.new<i8>", i8** %bigger, align 8
  %"*self9" = load %String*, %String** %self, align 8
  %"*self.data" = getelementptr inbounds %String, %String* %"*self9", i32 0, i32 0
  %"*self10" = load %String*, %String** %self, align 8
  %"*self.count11" = getelementptr inbounds %String, %String* %"*self10", i32 0, i32 1
  %"$bigger" = load i8*, i8** %bigger, align 8
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count12" = load i32, i32* %"*self.count11", align 4
  call void @"copy<i8>"(i8* %"$bigger", i8* %"$*self.data", i32 %"$*self.count12")
  br label %if5

if5:                                              ; preds = %endif1
  %"*self13" = load %String*, %String** %self, align 8
  %"*self.cap14" = getelementptr inbounds %String, %String* %"*self13", i32 0, i32 2
  %"$*self.cap15" = load i32, i32* %"*self.cap14", align 4
  %GT = icmp sgt i32 %"$*self.cap15", 0
  br i1 %GT, label %if5.then, label %endif2

if5.then:                                         ; preds = %if5
  %"*self16" = load %String*, %String** %self, align 8
  %"*self.data17" = getelementptr inbounds %String, %String* %"*self16", i32 0, i32 0
  %"$*self.data18" = load i8*, i8** %"*self.data17", align 8
  call void @"free<i8>"(i8* %"$*self.data18")
  br label %endif2

endif2:                                           ; preds = %if5.then, %if5
  %"*self19" = load %String*, %String** %self, align 8
  %"*self.data20" = getelementptr inbounds %String, %String* %"*self19", i32 0, i32 0
  %"$bigger21" = load i8*, i8** %bigger, align 8
  store i8* %"$bigger21", i8** %"*self.data20", align 8
  %"*self22" = load %String*, %String** %self, align 8
  %"*self.cap23" = getelementptr inbounds %String, %String* %"*self22", i32 0, i32 2
  %"$cap24" = load i32, i32* %cap, align 4
  store i32 %"$cap24", i32* %"*self.cap23", align 4
  ret void
}

define i32 @String.len(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %"*self" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  ret i32 %"$*self.count"
}

define i8* @String.chars(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %"*self" = load %String*, %String** %self, align 8
  %"*self1" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self1", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  %ADD = add i32 %"$*self.count", 1
  call void @String.reserve(%String* %"*self", i32 %ADD)
  %"*self2" = load %String*, %String** %self, align 8
  %"*self.data" = getelementptr inbounds %String, %String* %"*self2", i32 0, i32 0
  %"*self3" = load %String*, %String** %self, align 8
  %"*self.count4" = getelementptr inbounds %String, %String* %"*self3", i32 0, i32 1
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count5" = load i32, i32* %"*self.count4", align 4
  %"*self.data[]" = getelementptr inbounds i8, i8* %"$*self.data", i32 %"$*self.count5"
  store i8 0, i8* %"*self.data[]", align 1
  %"*self6" = load %String*, %String** %self, align 8
  %"*self.data7" = getelementptr inbounds %String, %String* %"*self6", i32 0, i32 0
  %"$*self.data8" = load i8*, i8** %"*self.data7", align 8
  ret i8* %"$*self.data8"
}

declare i64 @write(i32, i8*, i64)

define void @"io::out"(%String %0) {
entry:
  %text = alloca %String, align 8
  store %String %0, %String* %text, align 8
  %call.String.chars = call i8* @String.chars(%String* %text)
  %call.String.len = call i32 @String.len(%String* %text)
  %AS = sext i32 %call.String.len to i64
  %call.write = call i64 @write(i32 1, i8* %call.String.chars, i64 %AS)
  %1 = bitcast %String* %text to %"Array<i8>"*
  call void @"Array<i8>.drop"(%"Array<i8>"* %1)
  ret void
}

define i32 @base_atk() {
entry:
  ret i32 10
}

define float @clamp(float %0) {
entry:
  %t = alloca float, align 4
  store float %0, float* %t, align 4
  br label %if6

if6:                                              ; preds = %entry
  %"$t" = load float, float* %t, align 4
  %LT = fcmp olt float %"$t", 0x3FA99999A0000000
  br i1 %LT, label %if6.then, label %endif

if6.then:                                         ; preds = %if6
  ret float 0x3FA99999A0000000

endif:                                            ; preds = %if6
  %"$t1" = load float, float* %t, align 4
  ret float %"$t1"
}

define i32 @main() {
entry:
  %atk = alloca i32, align 4
  %def = alloca i32, align 4
  %kills = alloca i32, align 4
  %total = alloca i32, align 4
  %count = alloca i32, align 4
  %xp_cap = alloca i32, align 4
  %format.size = alloca i32, align 4
  %format.text = alloca i8*, align 8
  %format.size15 = alloca i32, align 4
  %format.text20 = alloca i8*, align 8
  %format.size28 = alloca i32, align 4
  %format.text33 = alloca i8*, align 8
  %format.size41 = alloca i32, align 4
  %format.text46 = alloca i8*, align 8
  %format.size57 = alloca i32, align 4
  %format.text62 = alloca i8*, align 8
  %format.size70 = alloca i32, align 4
  %format.text75 = alloca i8*, align 8
  %format.size85 = alloca i32, align 4
  %format.text90 = alloca i8*, align 8
  %format.size98 = alloca i32, align 4
  %format.text103 = alloca i8*, align 8
  %format.size111 = alloca i32, align 4
  %format.text116 = alloca i8*, align 8
  %a = alloca float, align 4
  %b = alloca float, align 4
  %format.size125 = alloca i32, align 4
  %format.text131 = alloca i8*, align 8
  %format.size142 = alloca i32, align 4
  %format.text148 = alloca i8*, align 8
  %format.size159 = alloca i32, align 4
  %format.text165 = alloca i8*, align 8
  %format.size178 = alloca i32, align 4
  %format.text184 = alloca i8*, align 8
  %format.size194 = alloca i32, align 4
  %bool.text = alloca i8*, align 8
  %format.text199 = alloca i8*, align 8
  %format.size210 = alloca i32, align 4
  %bool.text211 = alloca i8*, align 8
  %format.text217 = alloca i8*, align 8
  %format.size228 = alloca i32, align 4
  %bool.text229 = alloca i8*, align 8
  %format.text235 = alloca i8*, align 8
  %format.size246 = alloca i32, align 4
  %bool.text247 = alloca i8*, align 8
  %format.text253 = alloca i8*, align 8
  %t = alloca float, align 4
  %format.size262 = alloca i32, align 4
  %format.text268 = alloca i8*, align 8
  %format.size277 = alloca i32, align 4
  %format.text283 = alloca i8*, align 8
  store i32 25, i32* %atk, align 4
  store i32 8, i32* %def, align 4
  store i32 3, i32* %kills, align 4
  store i32 100, i32* %total, align 4
  store i32 4, i32* %count, align 4
  store i32 70, i32* %xp_cap, align 4
  %"$atk" = load i32, i32* %atk, align 4
  %"$def" = load i32, i32* %def, align 4
  %ADD = add i32 %"$atk", %"$def"
  %call.snprintf = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str, i32 0, i32 0), i32 %ADD)
  store i32 %call.snprintf, i32* %format.size, align 4
  %"$format.size" = load i32, i32* %format.size, align 4
  %ADD7 = add i32 %"$format.size", 1
  %AS = sext i32 %ADD7 to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc, i8** %format.text, align 8
  %"$format.text" = load i8*, i8** %format.text, align 8
  %call.snprintf8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text", i64 %AS, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str, i32 0, i32 0), i32 %ADD)
  %"$format.size9" = load i32, i32* %format.size, align 4
  %ADD10 = add i32 %"$format.size9", 1
  %"$format.text11" = load i8*, i8** %format.text, align 8
  %"$format.size12" = load i32, i32* %format.size, align 4
  %0 = insertvalue %String zeroinitializer, i8* %"$format.text11", 0
  %1 = insertvalue %String %0, i32 %"$format.size12", 1
  %2 = insertvalue %String %1, i32 %ADD10, 2
  call void @"io::out"(%String %2)
  %"$atk13" = load i32, i32* %atk, align 4
  %"$def14" = load i32, i32* %def, align 4
  %SUB = sub i32 %"$atk13", %"$def14"
  %call.snprintf16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.1, i32 0, i32 0), i32 %SUB)
  store i32 %call.snprintf16, i32* %format.size15, align 4
  %"$format.size17" = load i32, i32* %format.size15, align 4
  %ADD18 = add i32 %"$format.size17", 1
  %AS19 = sext i32 %ADD18 to i64
  %call.calloc21 = call i8* @calloc(i64 %AS19, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc21, i8** %format.text20, align 8
  %"$format.text22" = load i8*, i8** %format.text20, align 8
  %call.snprintf23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text22", i64 %AS19, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.1, i32 0, i32 0), i32 %SUB)
  %"$format.size24" = load i32, i32* %format.size15, align 4
  %ADD25 = add i32 %"$format.size24", 1
  %"$format.text26" = load i8*, i8** %format.text20, align 8
  %"$format.size27" = load i32, i32* %format.size15, align 4
  %3 = insertvalue %String zeroinitializer, i8* %"$format.text26", 0
  %4 = insertvalue %String %3, i32 %"$format.size27", 1
  %5 = insertvalue %String %4, i32 %ADD25, 2
  call void @"io::out"(%String %5)
  %"$kills" = load i32, i32* %kills, align 4
  %MUL = mul i32 %"$kills", 50
  %call.snprintf29 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.2, i32 0, i32 0), i32 %MUL)
  store i32 %call.snprintf29, i32* %format.size28, align 4
  %"$format.size30" = load i32, i32* %format.size28, align 4
  %ADD31 = add i32 %"$format.size30", 1
  %AS32 = sext i32 %ADD31 to i64
  %call.calloc34 = call i8* @calloc(i64 %AS32, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc34, i8** %format.text33, align 8
  %"$format.text35" = load i8*, i8** %format.text33, align 8
  %call.snprintf36 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text35", i64 %AS32, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.2, i32 0, i32 0), i32 %MUL)
  %"$format.size37" = load i32, i32* %format.size28, align 4
  %ADD38 = add i32 %"$format.size37", 1
  %"$format.text39" = load i8*, i8** %format.text33, align 8
  %"$format.size40" = load i32, i32* %format.size28, align 4
  %6 = insertvalue %String zeroinitializer, i8* %"$format.text39", 0
  %7 = insertvalue %String %6, i32 %"$format.size40", 1
  %8 = insertvalue %String %7, i32 %ADD38, 2
  call void @"io::out"(%String %8)
  %"$total" = load i32, i32* %total, align 4
  %"$count" = load i32, i32* %count, align 4
  br label %if7

if7:                                              ; preds = %entry
  %EQ = icmp eq i32 %"$count", 0
  br i1 %EQ, label %if7.then, label %endif

if7.then:                                         ; preds = %if7
  %call.dprintf = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str.3, i32 0, i32 0))
  call void @exit(i32 1)
  br label %endif

endif:                                            ; preds = %if7.then, %if7
  %DIV = sdiv i32 %"$total", %"$count"
  %call.snprintf42 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.4, i32 0, i32 0), i32 %DIV)
  store i32 %call.snprintf42, i32* %format.size41, align 4
  %"$format.size43" = load i32, i32* %format.size41, align 4
  %ADD44 = add i32 %"$format.size43", 1
  %AS45 = sext i32 %ADD44 to i64
  %call.calloc47 = call i8* @calloc(i64 %AS45, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc47, i8** %format.text46, align 8
  %"$format.text48" = load i8*, i8** %format.text46, align 8
  %call.snprintf49 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text48", i64 %AS45, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.4, i32 0, i32 0), i32 %DIV)
  %"$format.size50" = load i32, i32* %format.size41, align 4
  %ADD51 = add i32 %"$format.size50", 1
  %"$format.text52" = load i8*, i8** %format.text46, align 8
  %"$format.size53" = load i32, i32* %format.size41, align 4
  %9 = insertvalue %String zeroinitializer, i8* %"$format.text52", 0
  %10 = insertvalue %String %9, i32 %"$format.size53", 1
  %11 = insertvalue %String %10, i32 %ADD51, 2
  call void @"io::out"(%String %11)
  %"$atk54" = load i32, i32* %atk, align 4
  %"$xp_cap" = load i32, i32* %xp_cap, align 4
  br label %if8

if8:                                              ; preds = %endif
  %EQ55 = icmp eq i32 %"$xp_cap", 0
  br i1 %EQ55, label %if8.then, label %endif1

if8.then:                                         ; preds = %if8
  %call.dprintf56 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str.5, i32 0, i32 0))
  call void @exit(i32 1)
  br label %endif1

endif1:                                           ; preds = %if8.then, %if8
  %MOD = srem i32 %"$atk54", %"$xp_cap"
  %call.snprintf58 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([22 x i8], [22 x i8]* @str.6, i32 0, i32 0), i32 %MOD)
  store i32 %call.snprintf58, i32* %format.size57, align 4
  %"$format.size59" = load i32, i32* %format.size57, align 4
  %ADD60 = add i32 %"$format.size59", 1
  %AS61 = sext i32 %ADD60 to i64
  %call.calloc63 = call i8* @calloc(i64 %AS61, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc63, i8** %format.text62, align 8
  %"$format.text64" = load i8*, i8** %format.text62, align 8
  %call.snprintf65 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text64", i64 %AS61, i8* getelementptr inbounds ([22 x i8], [22 x i8]* @str.6, i32 0, i32 0), i32 %MOD)
  %"$format.size66" = load i32, i32* %format.size57, align 4
  %ADD67 = add i32 %"$format.size66", 1
  %"$format.text68" = load i8*, i8** %format.text62, align 8
  %"$format.size69" = load i32, i32* %format.size57, align 4
  %12 = insertvalue %String zeroinitializer, i8* %"$format.text68", 0
  %13 = insertvalue %String %12, i32 %"$format.size69", 1
  %14 = insertvalue %String %13, i32 %ADD67, 2
  call void @"io::out"(%String %14)
  %call.snprintf71 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.7, i32 0, i32 0), i32 15)
  store i32 %call.snprintf71, i32* %format.size70, align 4
  %"$format.size72" = load i32, i32* %format.size70, align 4
  %ADD73 = add i32 %"$format.size72", 1
  %AS74 = sext i32 %ADD73 to i64
  %call.calloc76 = call i8* @calloc(i64 %AS74, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc76, i8** %format.text75, align 8
  %"$format.text77" = load i8*, i8** %format.text75, align 8
  %call.snprintf78 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text77", i64 %AS74, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.7, i32 0, i32 0), i32 15)
  %"$format.size79" = load i32, i32* %format.size70, align 4
  %ADD80 = add i32 %"$format.size79", 1
  %"$format.text81" = load i8*, i8** %format.text75, align 8
  %"$format.size82" = load i32, i32* %format.size70, align 4
  %15 = insertvalue %String zeroinitializer, i8* %"$format.text81", 0
  %16 = insertvalue %String %15, i32 %"$format.size82", 1
  %17 = insertvalue %String %16, i32 %ADD80, 2
  call void @"io::out"(%String %17)
  %call.base_atk = call i32 @base_atk()
  %"$atk83" = load i32, i32* %atk, align 4
  %ADD84 = add i32 %call.base_atk, %"$atk83"
  %call.snprintf86 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.8, i32 0, i32 0), i32 %ADD84)
  store i32 %call.snprintf86, i32* %format.size85, align 4
  %"$format.size87" = load i32, i32* %format.size85, align 4
  %ADD88 = add i32 %"$format.size87", 1
  %AS89 = sext i32 %ADD88 to i64
  %call.calloc91 = call i8* @calloc(i64 %AS89, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc91, i8** %format.text90, align 8
  %"$format.text92" = load i8*, i8** %format.text90, align 8
  %call.snprintf93 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text92", i64 %AS89, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.8, i32 0, i32 0), i32 %ADD84)
  %"$format.size94" = load i32, i32* %format.size85, align 4
  %ADD95 = add i32 %"$format.size94", 1
  %"$format.text96" = load i8*, i8** %format.text90, align 8
  %"$format.size97" = load i32, i32* %format.size85, align 4
  %18 = insertvalue %String zeroinitializer, i8* %"$format.text96", 0
  %19 = insertvalue %String %18, i32 %"$format.size97", 1
  %20 = insertvalue %String %19, i32 %ADD95, 2
  call void @"io::out"(%String %20)
  %call.snprintf99 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.9, i32 0, i32 0), i32 14)
  store i32 %call.snprintf99, i32* %format.size98, align 4
  %"$format.size100" = load i32, i32* %format.size98, align 4
  %ADD101 = add i32 %"$format.size100", 1
  %AS102 = sext i32 %ADD101 to i64
  %call.calloc104 = call i8* @calloc(i64 %AS102, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc104, i8** %format.text103, align 8
  %"$format.text105" = load i8*, i8** %format.text103, align 8
  %call.snprintf106 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text105", i64 %AS102, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.9, i32 0, i32 0), i32 14)
  %"$format.size107" = load i32, i32* %format.size98, align 4
  %ADD108 = add i32 %"$format.size107", 1
  %"$format.text109" = load i8*, i8** %format.text103, align 8
  %"$format.size110" = load i32, i32* %format.size98, align 4
  %21 = insertvalue %String zeroinitializer, i8* %"$format.text109", 0
  %22 = insertvalue %String %21, i32 %"$format.size110", 1
  %23 = insertvalue %String %22, i32 %ADD108, 2
  call void @"io::out"(%String %23)
  %call.snprintf112 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.10, i32 0, i32 0), i32 20)
  store i32 %call.snprintf112, i32* %format.size111, align 4
  %"$format.size113" = load i32, i32* %format.size111, align 4
  %ADD114 = add i32 %"$format.size113", 1
  %AS115 = sext i32 %ADD114 to i64
  %call.calloc117 = call i8* @calloc(i64 %AS115, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc117, i8** %format.text116, align 8
  %"$format.text118" = load i8*, i8** %format.text116, align 8
  %call.snprintf119 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text118", i64 %AS115, i8* getelementptr inbounds ([21 x i8], [21 x i8]* @str.10, i32 0, i32 0), i32 20)
  %"$format.size120" = load i32, i32* %format.size111, align 4
  %ADD121 = add i32 %"$format.size120", 1
  %"$format.text122" = load i8*, i8** %format.text116, align 8
  %"$format.size123" = load i32, i32* %format.size111, align 4
  %24 = insertvalue %String zeroinitializer, i8* %"$format.text122", 0
  %25 = insertvalue %String %24, i32 %"$format.size123", 1
  %26 = insertvalue %String %25, i32 %ADD121, 2
  call void @"io::out"(%String %26)
  store float 1.500000e+00, float* %a, align 4
  store float 0x3FD3333340000000, float* %b, align 4
  %"$a" = load float, float* %a, align 4
  %"$b" = load float, float* %b, align 4
  %ADD124 = fadd float %"$a", %"$b"
  %AS126 = fpext float %ADD124 to double
  %call.snprintf127 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.11, i32 0, i32 0), double %AS126)
  store i32 %call.snprintf127, i32* %format.size125, align 4
  %"$format.size128" = load i32, i32* %format.size125, align 4
  %ADD129 = add i32 %"$format.size128", 1
  %AS130 = sext i32 %ADD129 to i64
  %call.calloc132 = call i8* @calloc(i64 %AS130, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc132, i8** %format.text131, align 8
  %"$format.text133" = load i8*, i8** %format.text131, align 8
  %call.snprintf134 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text133", i64 %AS130, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.11, i32 0, i32 0), double %AS126)
  %"$format.size135" = load i32, i32* %format.size125, align 4
  %ADD136 = add i32 %"$format.size135", 1
  %"$format.text137" = load i8*, i8** %format.text131, align 8
  %"$format.size138" = load i32, i32* %format.size125, align 4
  %27 = insertvalue %String zeroinitializer, i8* %"$format.text137", 0
  %28 = insertvalue %String %27, i32 %"$format.size138", 1
  %29 = insertvalue %String %28, i32 %ADD136, 2
  call void @"io::out"(%String %29)
  %"$a139" = load float, float* %a, align 4
  %"$b140" = load float, float* %b, align 4
  %SUB141 = fsub float %"$a139", %"$b140"
  %AS143 = fpext float %SUB141 to double
  %call.snprintf144 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.12, i32 0, i32 0), double %AS143)
  store i32 %call.snprintf144, i32* %format.size142, align 4
  %"$format.size145" = load i32, i32* %format.size142, align 4
  %ADD146 = add i32 %"$format.size145", 1
  %AS147 = sext i32 %ADD146 to i64
  %call.calloc149 = call i8* @calloc(i64 %AS147, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc149, i8** %format.text148, align 8
  %"$format.text150" = load i8*, i8** %format.text148, align 8
  %call.snprintf151 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text150", i64 %AS147, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.12, i32 0, i32 0), double %AS143)
  %"$format.size152" = load i32, i32* %format.size142, align 4
  %ADD153 = add i32 %"$format.size152", 1
  %"$format.text154" = load i8*, i8** %format.text148, align 8
  %"$format.size155" = load i32, i32* %format.size142, align 4
  %30 = insertvalue %String zeroinitializer, i8* %"$format.text154", 0
  %31 = insertvalue %String %30, i32 %"$format.size155", 1
  %32 = insertvalue %String %31, i32 %ADD153, 2
  call void @"io::out"(%String %32)
  %"$a156" = load float, float* %a, align 4
  %"$b157" = load float, float* %b, align 4
  %MUL158 = fmul float %"$a156", %"$b157"
  %AS160 = fpext float %MUL158 to double
  %call.snprintf161 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.13, i32 0, i32 0), double %AS160)
  store i32 %call.snprintf161, i32* %format.size159, align 4
  %"$format.size162" = load i32, i32* %format.size159, align 4
  %ADD163 = add i32 %"$format.size162", 1
  %AS164 = sext i32 %ADD163 to i64
  %call.calloc166 = call i8* @calloc(i64 %AS164, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc166, i8** %format.text165, align 8
  %"$format.text167" = load i8*, i8** %format.text165, align 8
  %call.snprintf168 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text167", i64 %AS164, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.13, i32 0, i32 0), double %AS160)
  %"$format.size169" = load i32, i32* %format.size159, align 4
  %ADD170 = add i32 %"$format.size169", 1
  %"$format.text171" = load i8*, i8** %format.text165, align 8
  %"$format.size172" = load i32, i32* %format.size159, align 4
  %33 = insertvalue %String zeroinitializer, i8* %"$format.text171", 0
  %34 = insertvalue %String %33, i32 %"$format.size172", 1
  %35 = insertvalue %String %34, i32 %ADD170, 2
  call void @"io::out"(%String %35)
  %"$a173" = load float, float* %a, align 4
  %"$b174" = load float, float* %b, align 4
  br label %if9

if9:                                              ; preds = %endif1
  %EQ175 = fcmp oeq float %"$b174", 0.000000e+00
  br i1 %EQ175, label %if9.then, label %endif2

if9.then:                                         ; preds = %if9
  %call.dprintf176 = call i32 (i32, i8*, ...) @dprintf(i32 2, i8* getelementptr inbounds ([33 x i8], [33 x i8]* @str.14, i32 0, i32 0))
  call void @exit(i32 1)
  br label %endif2

endif2:                                           ; preds = %if9.then, %if9
  %DIV177 = fdiv float %"$a173", %"$b174"
  %AS179 = fpext float %DIV177 to double
  %call.snprintf180 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.15, i32 0, i32 0), double %AS179)
  store i32 %call.snprintf180, i32* %format.size178, align 4
  %"$format.size181" = load i32, i32* %format.size178, align 4
  %ADD182 = add i32 %"$format.size181", 1
  %AS183 = sext i32 %ADD182 to i64
  %call.calloc185 = call i8* @calloc(i64 %AS183, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc185, i8** %format.text184, align 8
  %"$format.text186" = load i8*, i8** %format.text184, align 8
  %call.snprintf187 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text186", i64 %AS183, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.15, i32 0, i32 0), double %AS179)
  %"$format.size188" = load i32, i32* %format.size178, align 4
  %ADD189 = add i32 %"$format.size188", 1
  %"$format.text190" = load i8*, i8** %format.text184, align 8
  %"$format.size191" = load i32, i32* %format.size178, align 4
  %36 = insertvalue %String zeroinitializer, i8* %"$format.text190", 0
  %37 = insertvalue %String %36, i32 %"$format.size191", 1
  %38 = insertvalue %String %37, i32 %ADD189, 2
  call void @"io::out"(%String %38)
  %"$a192" = load float, float* %a, align 4
  %"$b193" = load float, float* %b, align 4
  %LT = fcmp olt float %"$a192", %"$b193"
  store i32 0, i32* %format.size194, align 4
  store i8* null, i8** %bool.text, align 8
  br label %if10

if10:                                             ; preds = %endif2
  br i1 %LT, label %if10.then, label %else11

if10.then:                                        ; preds = %if10
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.16, i32 0, i32 0), i8** %bool.text, align 8
  br label %endif3

else11:                                           ; preds = %if10
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.17, i32 0, i32 0), i8** %bool.text, align 8
  br label %endif3

endif3:                                           ; preds = %else11, %if10.then
  %"$bool.text" = load i8*, i8** %bool.text, align 8
  %call.snprintf195 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.18, i32 0, i32 0), i8* %"$bool.text")
  store i32 %call.snprintf195, i32* %format.size194, align 4
  %"$format.size196" = load i32, i32* %format.size194, align 4
  %ADD197 = add i32 %"$format.size196", 1
  %AS198 = sext i32 %ADD197 to i64
  %call.calloc200 = call i8* @calloc(i64 %AS198, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc200, i8** %format.text199, align 8
  %"$format.text201" = load i8*, i8** %format.text199, align 8
  %"$bool.text202" = load i8*, i8** %bool.text, align 8
  %call.snprintf203 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text201", i64 %AS198, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.18, i32 0, i32 0), i8* %"$bool.text202")
  %"$format.size204" = load i32, i32* %format.size194, align 4
  %ADD205 = add i32 %"$format.size204", 1
  %"$format.text206" = load i8*, i8** %format.text199, align 8
  %"$format.size207" = load i32, i32* %format.size194, align 4
  %39 = insertvalue %String zeroinitializer, i8* %"$format.text206", 0
  %40 = insertvalue %String %39, i32 %"$format.size207", 1
  %41 = insertvalue %String %40, i32 %ADD205, 2
  call void @"io::out"(%String %41)
  %"$a208" = load float, float* %a, align 4
  %"$b209" = load float, float* %b, align 4
  %GT = fcmp ogt float %"$a208", %"$b209"
  store i32 0, i32* %format.size210, align 4
  store i8* null, i8** %bool.text211, align 8
  br label %if12

if12:                                             ; preds = %endif3
  br i1 %GT, label %if12.then, label %else13

if12.then:                                        ; preds = %if12
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.19, i32 0, i32 0), i8** %bool.text211, align 8
  br label %endif4

else13:                                           ; preds = %if12
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.20, i32 0, i32 0), i8** %bool.text211, align 8
  br label %endif4

endif4:                                           ; preds = %else13, %if12.then
  %"$bool.text212" = load i8*, i8** %bool.text211, align 8
  %call.snprintf213 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.21, i32 0, i32 0), i8* %"$bool.text212")
  store i32 %call.snprintf213, i32* %format.size210, align 4
  %"$format.size214" = load i32, i32* %format.size210, align 4
  %ADD215 = add i32 %"$format.size214", 1
  %AS216 = sext i32 %ADD215 to i64
  %call.calloc218 = call i8* @calloc(i64 %AS216, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc218, i8** %format.text217, align 8
  %"$format.text219" = load i8*, i8** %format.text217, align 8
  %"$bool.text220" = load i8*, i8** %bool.text211, align 8
  %call.snprintf221 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text219", i64 %AS216, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.21, i32 0, i32 0), i8* %"$bool.text220")
  %"$format.size222" = load i32, i32* %format.size210, align 4
  %ADD223 = add i32 %"$format.size222", 1
  %"$format.text224" = load i8*, i8** %format.text217, align 8
  %"$format.size225" = load i32, i32* %format.size210, align 4
  %42 = insertvalue %String zeroinitializer, i8* %"$format.text224", 0
  %43 = insertvalue %String %42, i32 %"$format.size225", 1
  %44 = insertvalue %String %43, i32 %ADD223, 2
  call void @"io::out"(%String %44)
  %"$a226" = load float, float* %a, align 4
  %"$b227" = load float, float* %b, align 4
  %LE = fcmp ole float %"$a226", %"$b227"
  store i32 0, i32* %format.size228, align 4
  store i8* null, i8** %bool.text229, align 8
  br label %if14

if14:                                             ; preds = %endif4
  br i1 %LE, label %if14.then, label %else15

if14.then:                                        ; preds = %if14
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.22, i32 0, i32 0), i8** %bool.text229, align 8
  br label %endif5

else15:                                           ; preds = %if14
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.23, i32 0, i32 0), i8** %bool.text229, align 8
  br label %endif5

endif5:                                           ; preds = %else15, %if14.then
  %"$bool.text230" = load i8*, i8** %bool.text229, align 8
  %call.snprintf231 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.24, i32 0, i32 0), i8* %"$bool.text230")
  store i32 %call.snprintf231, i32* %format.size228, align 4
  %"$format.size232" = load i32, i32* %format.size228, align 4
  %ADD233 = add i32 %"$format.size232", 1
  %AS234 = sext i32 %ADD233 to i64
  %call.calloc236 = call i8* @calloc(i64 %AS234, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc236, i8** %format.text235, align 8
  %"$format.text237" = load i8*, i8** %format.text235, align 8
  %"$bool.text238" = load i8*, i8** %bool.text229, align 8
  %call.snprintf239 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text237", i64 %AS234, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.24, i32 0, i32 0), i8* %"$bool.text238")
  %"$format.size240" = load i32, i32* %format.size228, align 4
  %ADD241 = add i32 %"$format.size240", 1
  %"$format.text242" = load i8*, i8** %format.text235, align 8
  %"$format.size243" = load i32, i32* %format.size228, align 4
  %45 = insertvalue %String zeroinitializer, i8* %"$format.text242", 0
  %46 = insertvalue %String %45, i32 %"$format.size243", 1
  %47 = insertvalue %String %46, i32 %ADD241, 2
  call void @"io::out"(%String %47)
  %"$a244" = load float, float* %a, align 4
  %"$b245" = load float, float* %b, align 4
  %GE = fcmp oge float %"$a244", %"$b245"
  store i32 0, i32* %format.size246, align 4
  store i8* null, i8** %bool.text247, align 8
  br label %if16

if16:                                             ; preds = %endif5
  br i1 %GE, label %if16.then, label %else17

if16.then:                                        ; preds = %if16
  store i8* getelementptr inbounds ([5 x i8], [5 x i8]* @str.25, i32 0, i32 0), i8** %bool.text247, align 8
  br label %endif6

else17:                                           ; preds = %if16
  store i8* getelementptr inbounds ([6 x i8], [6 x i8]* @str.26, i32 0, i32 0), i8** %bool.text247, align 8
  br label %endif6

endif6:                                           ; preds = %else17, %if16.then
  %"$bool.text248" = load i8*, i8** %bool.text247, align 8
  %call.snprintf249 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.27, i32 0, i32 0), i8* %"$bool.text248")
  store i32 %call.snprintf249, i32* %format.size246, align 4
  %"$format.size250" = load i32, i32* %format.size246, align 4
  %ADD251 = add i32 %"$format.size250", 1
  %AS252 = sext i32 %ADD251 to i64
  %call.calloc254 = call i8* @calloc(i64 %AS252, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc254, i8** %format.text253, align 8
  %"$format.text255" = load i8*, i8** %format.text253, align 8
  %"$bool.text256" = load i8*, i8** %bool.text247, align 8
  %call.snprintf257 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text255", i64 %AS252, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.27, i32 0, i32 0), i8* %"$bool.text256")
  %"$format.size258" = load i32, i32* %format.size246, align 4
  %ADD259 = add i32 %"$format.size258", 1
  %"$format.text260" = load i8*, i8** %format.text253, align 8
  %"$format.size261" = load i32, i32* %format.size246, align 4
  %48 = insertvalue %String zeroinitializer, i8* %"$format.text260", 0
  %49 = insertvalue %String %48, i32 %"$format.size261", 1
  %50 = insertvalue %String %49, i32 %ADD259, 2
  call void @"io::out"(%String %50)
  store float 0x3FE0A3D700000000, float* %t, align 4
  %"$t" = load float, float* %t, align 4
  %call.clamp = call float @clamp(float %"$t")
  %AS263 = fpext float %call.clamp to double
  %call.snprintf264 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.28, i32 0, i32 0), double %AS263)
  store i32 %call.snprintf264, i32* %format.size262, align 4
  %"$format.size265" = load i32, i32* %format.size262, align 4
  %ADD266 = add i32 %"$format.size265", 1
  %AS267 = sext i32 %ADD266 to i64
  %call.calloc269 = call i8* @calloc(i64 %AS267, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc269, i8** %format.text268, align 8
  %"$format.text270" = load i8*, i8** %format.text268, align 8
  %call.snprintf271 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text270", i64 %AS267, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.28, i32 0, i32 0), double %AS263)
  %"$format.size272" = load i32, i32* %format.size262, align 4
  %ADD273 = add i32 %"$format.size272", 1
  %"$format.text274" = load i8*, i8** %format.text268, align 8
  %"$format.size275" = load i32, i32* %format.size262, align 4
  %51 = insertvalue %String zeroinitializer, i8* %"$format.text274", 0
  %52 = insertvalue %String %51, i32 %"$format.size275", 1
  %53 = insertvalue %String %52, i32 %ADD273, 2
  call void @"io::out"(%String %53)
  %call.clamp276 = call float @clamp(float 0x3F847AE140000000)
  %AS278 = fpext float %call.clamp276 to double
  %call.snprintf279 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.29, i32 0, i32 0), double %AS278)
  store i32 %call.snprintf279, i32* %format.size277, align 4
  %"$format.size280" = load i32, i32* %format.size277, align 4
  %ADD281 = add i32 %"$format.size280", 1
  %AS282 = sext i32 %ADD281 to i64
  %call.calloc284 = call i8* @calloc(i64 %AS282, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc284, i8** %format.text283, align 8
  %"$format.text285" = load i8*, i8** %format.text283, align 8
  %call.snprintf286 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text285", i64 %AS282, i8* getelementptr inbounds ([17 x i8], [17 x i8]* @str.29, i32 0, i32 0), double %AS278)
  %"$format.size287" = load i32, i32* %format.size277, align 4
  %ADD288 = add i32 %"$format.size287", 1
  %"$format.text289" = load i8*, i8** %format.text283, align 8
  %"$format.size290" = load i32, i32* %format.size277, align 4
  %54 = insertvalue %String zeroinitializer, i8* %"$format.text289", 0
  %55 = insertvalue %String %54, i32 %"$format.size290", 1
  %56 = insertvalue %String %55, i32 %ADD288, 2
  call void @"io::out"(%String %56)
  ret i32 0
}

declare i8* @calloc(i64, i64)

declare i8* @memcpy(i8*, i8*, i64)

declare void @free(i8*)

declare i32 @snprintf(i8*, i64, i8*, ...)

declare i32 @dprintf(i32, i8*, ...)

declare void @exit(i32)
```

## 229 — operator: type mismatch between operands

```stderr
error: 'twice' is a function, not a value
at test.ura:7:12
  |
7 |     return twice + 1
  |            ^^^^^
help: call it: twice(...)
error: aborting due to 1 error
1
```

## 230 — operator: a comparison result is a bool, not an i32

```stderr
error: expected 'i32', found 'bool'
at test.ura:6:15
  |
6 |     n i32 = a < 9
  |               ^
error: aborting due to 1 error
1
```

## 234 — variable: a use before a shadowing declaration binds to the outer one

```llvm
%"Array<i8>" = type { i8*, i32, i32 }
%String = type { i8*, i32, i32 }

@str = private unnamed_addr constant [10 x i8] c"outer %d\0A\00", align 1
@str.1 = private unnamed_addr constant [10 x i8] c"inner %d\0A\00", align 1
@str.2 = private unnamed_addr constant [10 x i8] c"after %d\0A\00", align 1
@str.3 = private unnamed_addr constant [11 x i8] c"loop y %d\0A\00", align 1
@str.4 = private unnamed_addr constant [13 x i8] c"shadow y %d\0A\00", align 1

define i8* @"new<i8>"(i32 %0) {
entry:
  %count = alloca i32, align 4
  store i32 %0, i32* %count, align 4
  %"$count" = load i32, i32* %count, align 4
  %MUL = mul i32 %"$count", ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32)
  %AS = sext i32 %MUL to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  ret i8* %call.calloc
}

define void @"copy<i8>"(i8* %0, i8* %1, i32 %2) {
entry:
  %dst = alloca i8*, align 8
  %src = alloca i8*, align 8
  %count = alloca i32, align 4
  store i8* %0, i8** %dst, align 8
  store i8* %1, i8** %src, align 8
  store i32 %2, i32* %count, align 4
  %"$dst" = load i8*, i8** %dst, align 8
  %"$src" = load i8*, i8** %src, align 8
  %"$count" = load i32, i32* %count, align 4
  %MUL = mul i32 %"$count", ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32)
  %AS = sext i32 %MUL to i64
  %MUL1 = mul i64 %AS, sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64)
  %call.memcpy = call i8* @memcpy(i8* %"$dst", i8* %"$src", i64 %MUL1)
  ret void
}

define void @"free<i8>"(i8* %0) {
entry:
  %data = alloca i8*, align 8
  store i8* %0, i8** %data, align 8
  %"$data" = load i8*, i8** %data, align 8
  call void @free(i8* %"$data")
  ret void
}

define void @"Array<i8>.clear"(%"Array<i8>"* %0) {
entry:
  %self = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %self, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*self" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.cap" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self", i32 0, i32 2
  %"$*self.cap" = load i32, i32* %"*self.cap", align 4
  %EQ = icmp eq i32 %"$*self.cap", 0
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  %"*self1" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self1", i32 0, i32 1
  store i32 0, i32* %"*self.count", align 4
  br label %endif

endif:                                            ; preds = %if0.then, %if0
  br label %while1

while1:                                           ; preds = %while1.then, %endif
  %"*self2" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count3" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self2", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count3", align 4
  %GT = icmp sgt i32 %"$*self.count", 0
  br i1 %GT, label %while1.then, label %endloop

while1.then:                                      ; preds = %while1
  %"*self4" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count5" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self4", i32 0, i32 1
  %"$*self.count6" = load i32, i32* %"*self.count5", align 4
  %SUB = sub i32 %"$*self.count6", 1
  store i32 %SUB, i32* %"*self.count5", align 4
  %"*self7" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.data" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self7", i32 0, i32 0
  %"*self8" = load %"Array<i8>"*, %"Array<i8>"** %self, align 8
  %"*self.count9" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*self8", i32 0, i32 1
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count10" = load i32, i32* %"*self.count9", align 4
  %"*self.data[]" = getelementptr inbounds i8, i8* %"$*self.data", i32 %"$*self.count10"
  store i8 0, i8* %"*self.data[]", align 1
  br label %while1

endloop:                                          ; preds = %while1
  ret void
}

define void @"Array<i8>.drop"(%"Array<i8>"* %0) {
entry:
  %value = alloca %"Array<i8>"*, align 8
  store %"Array<i8>"* %0, %"Array<i8>"** %value, align 8
  %"*value" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  call void @"Array<i8>.clear"(%"Array<i8>"* %"*value")
  br label %if2

if2:                                              ; preds = %entry
  %"*value1" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  %"*value.cap" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*value1", i32 0, i32 2
  %"$*value.cap" = load i32, i32* %"*value.cap", align 4
  %GT = icmp sgt i32 %"$*value.cap", 0
  br i1 %GT, label %if2.then, label %endif

if2.then:                                         ; preds = %if2
  %"*value2" = load %"Array<i8>"*, %"Array<i8>"** %value, align 8
  %"*value.data" = getelementptr inbounds %"Array<i8>", %"Array<i8>"* %"*value2", i32 0, i32 0
  %"$*value.data" = load i8*, i8** %"*value.data", align 8
  call void @"free<i8>"(i8* %"$*value.data")
  br label %endif

endif:                                            ; preds = %if2.then, %if2
  ret void
}

define void @String.reserve(%String* %0, i32 %1) {
entry:
  %self = alloca %String*, align 8
  %cap = alloca i32, align 4
  %bigger = alloca i8*, align 8
  store %String* %0, %String** %self, align 8
  store i32 %1, i32* %cap, align 4
  br label %if3

if3:                                              ; preds = %entry
  %"*self" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self", i32 0, i32 1
  %"$cap" = load i32, i32* %cap, align 4
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  %LT = icmp slt i32 %"$cap", %"$*self.count"
  br i1 %LT, label %if3.then, label %endif

if3.then:                                         ; preds = %if3
  %"*self3" = load %String*, %String** %self, align 8
  %"*self.count4" = getelementptr inbounds %String, %String* %"*self3", i32 0, i32 1
  %"$*self.count5" = load i32, i32* %"*self.count4", align 4
  store i32 %"$*self.count5", i32* %cap, align 4
  br label %endif

endif:                                            ; preds = %if3.then, %if3
  br label %if4

if4:                                              ; preds = %endif
  %"*self6" = load %String*, %String** %self, align 8
  %"*self.cap" = getelementptr inbounds %String, %String* %"*self6", i32 0, i32 2
  %"$cap7" = load i32, i32* %cap, align 4
  %"$*self.cap" = load i32, i32* %"*self.cap", align 4
  %LE = icmp sle i32 %"$cap7", %"$*self.cap"
  br i1 %LE, label %if4.then, label %endif1

if4.then:                                         ; preds = %if4
  ret void

endif1:                                           ; preds = %if4
  %"$cap8" = load i32, i32* %cap, align 4
  %"call.new<i8>" = call i8* @"new<i8>"(i32 %"$cap8")
  store i8* %"call.new<i8>", i8** %bigger, align 8
  %"*self9" = load %String*, %String** %self, align 8
  %"*self.data" = getelementptr inbounds %String, %String* %"*self9", i32 0, i32 0
  %"*self10" = load %String*, %String** %self, align 8
  %"*self.count11" = getelementptr inbounds %String, %String* %"*self10", i32 0, i32 1
  %"$bigger" = load i8*, i8** %bigger, align 8
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count12" = load i32, i32* %"*self.count11", align 4
  call void @"copy<i8>"(i8* %"$bigger", i8* %"$*self.data", i32 %"$*self.count12")
  br label %if5

if5:                                              ; preds = %endif1
  %"*self13" = load %String*, %String** %self, align 8
  %"*self.cap14" = getelementptr inbounds %String, %String* %"*self13", i32 0, i32 2
  %"$*self.cap15" = load i32, i32* %"*self.cap14", align 4
  %GT = icmp sgt i32 %"$*self.cap15", 0
  br i1 %GT, label %if5.then, label %endif2

if5.then:                                         ; preds = %if5
  %"*self16" = load %String*, %String** %self, align 8
  %"*self.data17" = getelementptr inbounds %String, %String* %"*self16", i32 0, i32 0
  %"$*self.data18" = load i8*, i8** %"*self.data17", align 8
  call void @"free<i8>"(i8* %"$*self.data18")
  br label %endif2

endif2:                                           ; preds = %if5.then, %if5
  %"*self19" = load %String*, %String** %self, align 8
  %"*self.data20" = getelementptr inbounds %String, %String* %"*self19", i32 0, i32 0
  %"$bigger21" = load i8*, i8** %bigger, align 8
  store i8* %"$bigger21", i8** %"*self.data20", align 8
  %"*self22" = load %String*, %String** %self, align 8
  %"*self.cap23" = getelementptr inbounds %String, %String* %"*self22", i32 0, i32 2
  %"$cap24" = load i32, i32* %cap, align 4
  store i32 %"$cap24", i32* %"*self.cap23", align 4
  ret void
}

define i32 @String.len(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %"*self" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  ret i32 %"$*self.count"
}

define i8* @String.chars(%String* %0) {
entry:
  %self = alloca %String*, align 8
  store %String* %0, %String** %self, align 8
  %"*self" = load %String*, %String** %self, align 8
  %"*self1" = load %String*, %String** %self, align 8
  %"*self.count" = getelementptr inbounds %String, %String* %"*self1", i32 0, i32 1
  %"$*self.count" = load i32, i32* %"*self.count", align 4
  %ADD = add i32 %"$*self.count", 1
  call void @String.reserve(%String* %"*self", i32 %ADD)
  %"*self2" = load %String*, %String** %self, align 8
  %"*self.data" = getelementptr inbounds %String, %String* %"*self2", i32 0, i32 0
  %"*self3" = load %String*, %String** %self, align 8
  %"*self.count4" = getelementptr inbounds %String, %String* %"*self3", i32 0, i32 1
  %"$*self.data" = load i8*, i8** %"*self.data", align 8
  %"$*self.count5" = load i32, i32* %"*self.count4", align 4
  %"*self.data[]" = getelementptr inbounds i8, i8* %"$*self.data", i32 %"$*self.count5"
  store i8 0, i8* %"*self.data[]", align 1
  %"*self6" = load %String*, %String** %self, align 8
  %"*self.data7" = getelementptr inbounds %String, %String* %"*self6", i32 0, i32 0
  %"$*self.data8" = load i8*, i8** %"*self.data7", align 8
  ret i8* %"$*self.data8"
}

declare i64 @write(i32, i8*, i64)

define void @"io::out"(%String %0) {
entry:
  %text = alloca %String, align 8
  store %String %0, %String* %text, align 8
  %call.String.chars = call i8* @String.chars(%String* %text)
  %call.String.len = call i32 @String.len(%String* %text)
  %AS = sext i32 %call.String.len to i64
  %call.write = call i64 @write(i32 1, i8* %call.String.chars, i64 %AS)
  %1 = bitcast %String* %text to %"Array<i8>"*
  call void @"Array<i8>.drop"(%"Array<i8>"* %1)
  ret void
}

define i32 @pick(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, i32* %n, align 4
  %"$n" = load i32, i32* %n, align 4
  %MUL = mul i32 %"$n", 2
  ret i32 %MUL
}

define i32 @main() {
entry:
  %x = alloca i32, align 4
  %format.size = alloca i32, align 4
  %format.text = alloca i8*, align 8
  %x6 = alloca i32, align 4
  %format.size7 = alloca i32, align 4
  %format.text13 = alloca i8*, align 8
  %format.size21 = alloca i32, align 4
  %format.text27 = alloca i8*, align 8
  %y = alloca i32, align 4
  %format.size35 = alloca i32, align 4
  %format.text41 = alloca i8*, align 8
  %y49 = alloca i32, align 4
  %format.size50 = alloca i32, align 4
  %format.text56 = alloca i8*, align 8
  store i32 1, i32* %x, align 4
  br label %if6

if6:                                              ; preds = %entry
  br i1 true, label %if6.then, label %endif

if6.then:                                         ; preds = %if6
  %"$x" = load i32, i32* %x, align 4
  %call.snprintf = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$x")
  store i32 %call.snprintf, i32* %format.size, align 4
  %"$format.size" = load i32, i32* %format.size, align 4
  %ADD = add i32 %"$format.size", 1
  %AS = sext i32 %ADD to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc, i8** %format.text, align 8
  %"$format.text" = load i8*, i8** %format.text, align 8
  %call.snprintf1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text", i64 %AS, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$x")
  %"$format.size2" = load i32, i32* %format.size, align 4
  %ADD3 = add i32 %"$format.size2", 1
  %"$format.text4" = load i8*, i8** %format.text, align 8
  %"$format.size5" = load i32, i32* %format.size, align 4
  %0 = insertvalue %String zeroinitializer, i8* %"$format.text4", 0
  %1 = insertvalue %String %0, i32 %"$format.size5", 1
  %2 = insertvalue %String %1, i32 %ADD3, 2
  call void @"io::out"(%String %2)
  store i32 2, i32* %x6, align 4
  %"$x8" = load i32, i32* %x6, align 4
  %call.snprintf9 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), i32 %"$x8")
  store i32 %call.snprintf9, i32* %format.size7, align 4
  %"$format.size10" = load i32, i32* %format.size7, align 4
  %ADD11 = add i32 %"$format.size10", 1
  %AS12 = sext i32 %ADD11 to i64
  %call.calloc14 = call i8* @calloc(i64 %AS12, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc14, i8** %format.text13, align 8
  %"$format.text15" = load i8*, i8** %format.text13, align 8
  %call.snprintf16 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text15", i64 %AS12, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.1, i32 0, i32 0), i32 %"$x8")
  %"$format.size17" = load i32, i32* %format.size7, align 4
  %ADD18 = add i32 %"$format.size17", 1
  %"$format.text19" = load i8*, i8** %format.text13, align 8
  %"$format.size20" = load i32, i32* %format.size7, align 4
  %3 = insertvalue %String zeroinitializer, i8* %"$format.text19", 0
  %4 = insertvalue %String %3, i32 %"$format.size20", 1
  %5 = insertvalue %String %4, i32 %ADD18, 2
  call void @"io::out"(%String %5)
  br label %endif

endif:                                            ; preds = %if6.then, %if6
  %"$x22" = load i32, i32* %x, align 4
  %call.snprintf23 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %"$x22")
  store i32 %call.snprintf23, i32* %format.size21, align 4
  %"$format.size24" = load i32, i32* %format.size21, align 4
  %ADD25 = add i32 %"$format.size24", 1
  %AS26 = sext i32 %ADD25 to i64
  %call.calloc28 = call i8* @calloc(i64 %AS26, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc28, i8** %format.text27, align 8
  %"$format.text29" = load i8*, i8** %format.text27, align 8
  %call.snprintf30 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text29", i64 %AS26, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str.2, i32 0, i32 0), i32 %"$x22")
  %"$format.size31" = load i32, i32* %format.size21, align 4
  %ADD32 = add i32 %"$format.size31", 1
  %"$format.text33" = load i8*, i8** %format.text27, align 8
  %"$format.size34" = load i32, i32* %format.size21, align 4
  %6 = insertvalue %String zeroinitializer, i8* %"$format.text33", 0
  %7 = insertvalue %String %6, i32 %"$format.size34", 1
  %8 = insertvalue %String %7, i32 %ADD32, 2
  call void @"io::out"(%String %8)
  %call.pick = call i32 @pick(i32 3)
  store i32 %call.pick, i32* %y, align 4
  br label %while7

while7:                                           ; preds = %endif
  %"$y" = load i32, i32* %y, align 4
  %GT = icmp sgt i32 %"$y", 0
  br i1 %GT, label %while7.then, label %endloop

while7.then:                                      ; preds = %while7
  %"$y36" = load i32, i32* %y, align 4
  %call.snprintf37 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0), i32 %"$y36")
  store i32 %call.snprintf37, i32* %format.size35, align 4
  %"$format.size38" = load i32, i32* %format.size35, align 4
  %ADD39 = add i32 %"$format.size38", 1
  %AS40 = sext i32 %ADD39 to i64
  %call.calloc42 = call i8* @calloc(i64 %AS40, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc42, i8** %format.text41, align 8
  %"$format.text43" = load i8*, i8** %format.text41, align 8
  %call.snprintf44 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text43", i64 %AS40, i8* getelementptr inbounds ([11 x i8], [11 x i8]* @str.3, i32 0, i32 0), i32 %"$y36")
  %"$format.size45" = load i32, i32* %format.size35, align 4
  %ADD46 = add i32 %"$format.size45", 1
  %"$format.text47" = load i8*, i8** %format.text41, align 8
  %"$format.size48" = load i32, i32* %format.size35, align 4
  %9 = insertvalue %String zeroinitializer, i8* %"$format.text47", 0
  %10 = insertvalue %String %9, i32 %"$format.size48", 1
  %11 = insertvalue %String %10, i32 %ADD46, 2
  call void @"io::out"(%String %11)
  store i32 0, i32* %y49, align 4
  %"$y51" = load i32, i32* %y49, align 4
  %call.snprintf52 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.4, i32 0, i32 0), i32 %"$y51")
  store i32 %call.snprintf52, i32* %format.size50, align 4
  %"$format.size53" = load i32, i32* %format.size50, align 4
  %ADD54 = add i32 %"$format.size53", 1
  %AS55 = sext i32 %ADD54 to i64
  %call.calloc57 = call i8* @calloc(i64 %AS55, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc57, i8** %format.text56, align 8
  %"$format.text58" = load i8*, i8** %format.text56, align 8
  %call.snprintf59 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text58", i64 %AS55, i8* getelementptr inbounds ([13 x i8], [13 x i8]* @str.4, i32 0, i32 0), i32 %"$y51")
  %"$format.size60" = load i32, i32* %format.size50, align 4
  %ADD61 = add i32 %"$format.size60", 1
  %"$format.text62" = load i8*, i8** %format.text56, align 8
  %"$format.size63" = load i32, i32* %format.size50, align 4
  %12 = insertvalue %String zeroinitializer, i8* %"$format.text62", 0
  %13 = insertvalue %String %12, i32 %"$format.size63", 1
  %14 = insertvalue %String %13, i32 %ADD61, 2
  call void @"io::out"(%String %14)
  br label %endloop

endloop:                                          ; preds = %while7.then, %while7
  ret i32 0
}

declare i8* @calloc(i64, i64)

declare i8* @memcpy(i8*, i8*, i64)

declare void @free(i8*)

declare i32 @snprintf(i8*, i64, i8*, ...)
```

## 235 — variable: redeclaring a variable in the same scope

```stderr
error: 'a' is already declared, on line 5
at test.ura:6:5
  |
6 |     a i32 = 2
  |     ^
help: use a = 2
error: aborting due to 1 error
1
```

## 236 — variable: using a name that was never declared

```stderr
error: undeclared variable 'y'
at test.ura:6:16
  |
6 |     io::out($"{y}\n")
  |                ^
help: did you mean 'x'?
error: aborting due to 1 error
1
```

## 237 — variable: assigning to a name that was never declared

```stderr
error: undeclared variable 'score'
at test.ura:5:5
  |
5 |     score = 100
  |     ^^^^^
help: declare it first, like: score i32 = 0
error: undeclared variable 'score'
at test.ura:6:16
  |
6 |     io::out($"{score}\n")
  |                ^^^^^
help: declare it first, like: score i32 = 0
error: aborting due to 2 errors
1
```

## 238 — variable: a variable does not outlive the block that declared it

```stderr
error: undeclared variable 'y'
at test.ura:8:16
  |
8 |     io::out($"{y}\n")
  |                ^
help: did you mean 'x'?
error: aborting due to 1 error
1
```

## 239 — variable: redeclaring a global

```stderr
error: 'score' is already declared, on line 4
at test.ura:5:1
  |
5 | score i32 = 10
  | ^^^^^
help: use score = 10
error: aborting due to 1 error
1
```

## 240 — variable: a bool takes only True or False

```stderr
error: expected 'bool', found 'i32'
at test.ura:5:14
  |
5 |     b bool = 5
  |              ^
error: aborting due to 1 error
1
```

## 241 — variable: assigning a string or a struct to an integer

```stderr
error: expected 'i32', found 'String'
at test.ura:8:13
  |
8 |     a i32 = "hello"
  |             ^^^^^^^
error: expected 'i32', found 'Point'
at test.ura:10:13
   |
10 |     b i32 = p
   |             ^
error: aborting due to 2 errors
1
```

## 246 — bool: i1 and bool are the same type

```llvm
define i32 @main() {
entry:
  %a = alloca i1, align 1
  %b = alloca i1, align 1
  store i1 true, i1* %a, align 1
  %"$a" = load i1, i1* %a, align 1
  store i1 %"$a", i1* %b, align 1
  br label %if0

if0:                                              ; preds = %entry
  %"$b" = load i1, i1* %b, align 1
  br i1 %"$b", label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  ret i32 2

endif:                                            ; preds = %if0
  ret i32 0
}
```

## 251 — variables: a variable with the name of a parameter

```stderr
error: 'r' is already declared, on line 2
at test.ura:3:5
  |
3 |     r i32 = 2
  |     ^
help: use r = 2
error: aborting due to 1 error
1
```

## 254 — variables: the type written before the name

```stderr
error: the type goes after the name
at test.ura:6:5
  |
6 |     i32 x = 1
  |     ^^^
help: use x i32 = 1
error: the type goes after the name
at test.ura:7:5
  |
7 |     i8[] s = "ab"
  |     ^^^^
help: use s i8[] = "ab"
error: the type goes after the name
at test.ura:8:5
  |
8 |     Point p
  |     ^^^^^
help: use p Point
error: aborting due to 3 errors
1
```

