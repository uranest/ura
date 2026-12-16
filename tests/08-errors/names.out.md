# names out

## 042 — method: a method reads self

```stdout
room hall on floor 2
```
```stderr
```
```status
0
```

## 043 — method: a method mutates through self, and the caller sees it

```stdout
floor = 5
```
```stderr
```
```status
0
```

## 044 — method: a method with a return value

```stdout
depth = 40
```
```stderr
```
```status
0
```

## 045 — method: a method calling a sibling method declared below it

```stdout
floor 10
```
```stderr
```
```status
0
```

## 046 — method: two structs may declare the same method name

```stdout
room on floor 1
tower of height 9
```
```stderr
```
```status
0
```

## 047 — method: a method on a nested struct field

```stdout
entry depth 3
```
```stderr
```
```status
0
```

## 048 — method: chaining a field access onto a call

```stdout
static 7
plain  3
```
```stderr
```
```status
0
```

## 049 — struct: declare a struct and a local: named type, alloca, zero-init

```stdout
ok
```
```stderr
```
```status
0
```

## 050 — struct: a field whose type is another struct

```stdout
ok
```
```stderr
```
```status
0
```

## 051 — struct: forward reference: a field type declared later in the file

```stdout
ok
```
```stderr
```
```status
0
```

## 052 — struct: a struct declared inside a function body

```stdout
ok
```
```stderr
```
```status
0
```

## 053 — struct: a struct declared inside an if block

```stdout
ok
```
```stderr
```
```status
0
```

## 054 — struct: an array-of-struct field is a fat pointer to the named type

```stdout
ok
```
```stderr
```
```status
0
```

## 055 — struct: a struct nested inside another struct's body

```stdout
ok
```
```stderr
```
```status
0
```

## 056 — struct: self reference through an array stays finite

```stdout
ok
```
```stderr
```
```status
0
```

## 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types

```stdout
ok
```
```stderr
```
```status
0
```

## 058 — struct: the same struct name in three nested scopes: innermost wins

```stdout
ok
```
```stderr
```
```status
0
```

## 059 — struct: read and write a field

```stdout
armory on floor 3
floor now 13
```
```stderr
```
```status
0
```

## 060 — struct: nested field access through a struct field

```stdout
keep entry gate floor 1
```
```stderr
```
```status
0
```

## 061 — struct: 'stack' and 'heap' are ordinary identifiers

```stdout
5 7
```
```stderr
```
```status
0
```

## 062 — struct: a 'ref?' field may refer to its own struct

```stdout
1
```
```stderr
```
```status
0
```

## 063 — struct: struct assignment copies by value

```stdout
hall 9 / hall 2
```
```stderr
```
```status
0
```

## 064 — struct: a struct as a by-value parameter

```stdout
room hall@2
```
```stderr
```
```status
0
```

## 065 — struct: a 'ref' struct parameter mutates the caller's struct

```stdout
after 3
```
```stderr
```
```status
0
```

## 066 — struct: returning a struct: the create() constructor convention

```stdout
made 4
```
```stderr
```
```status
0
```

