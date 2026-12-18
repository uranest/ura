# names ucg

## 042 — method: a method reads self

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.describe(self &Room) void:
    t0 = array "room "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array " on floor "
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = array "\n"
    t9 = format "%s%s%s%d%s", t0, t3, t4, t7, t8
    call io.out(t9)
    free t9
    return
end
fn main() i32:
    declare r Room
    t0 = attr r, 0 i32
    t1 = array "hall"
    t0 = t1
    t2 = attr r, 1 i32
    t2 = 2 i32
    t3 = ref r
    call Room.describe(t3)
    return 0 i32
end
```

## 043 — method: a method mutates through self, and the caller sees it

```ucg
struct Room(floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.climb(self &Room, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = add t4, t5
    t1 = t6
    return
end
fn main() i32:
    declare r Room
    t0 = attr r, 0 i32
    t0 = 2 i32
    t1 = ref r
    call Room.climb(t1, 3 i32)
    t2 = array "floor = "
    t3 = attr r, 0 i32
    t4 = load t3
    t5 = array "\n"
    t6 = format "%s%d%s", t2, t4, t5
    call io.out(t6)
    free t6
    return 0 i32
end
```

## 044 — method: a method with a return value

```ucg
struct Room(floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.depth(self &Room) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = mul t2, 10 i32
    return t3
end
fn main() i32:
    declare r Room
    t0 = attr r, 0 i32
    t0 = 4 i32
    t1 = array "depth = "
    t2 = ref r
    t3 = call Room.depth(t2)
    t4 = array "\n"
    t5 = format "%s%d%s", t1, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 045 — method: a method calling a sibling method declared below it

```ucg
struct Room(floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.show(self &Room) void:
    t0 = array "floor "
    t1 = load self
    t2 = ref t1
    t3 = call Room.twice(t2)
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn Room.twice(self &Room) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = mul t2, 2 i32
    return t3
end
fn main() i32:
    declare r Room
    t0 = attr r, 0 i32
    t0 = 5 i32
    t1 = ref r
    call Room.show(t1)
    return 0 i32
end
```

## 046 — method: two structs may declare the same method name

```ucg
struct Room(floor i32)
struct Tower(height i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.describe(self &Room) void:
    t0 = array "room on floor "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn Tower.describe(self &Tower) void:
    t0 = array "tower of height "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    declare r Room
    t0 = attr r, 0 i32
    t0 = 1 i32
    declare t Tower
    t1 = attr t, 0 i32
    t1 = 9 i32
    t2 = ref r
    call Room.describe(t2)
    t3 = ref t
    call Tower.describe(t3)
    return 0 i32
end
```

## 047 — method: a method on a nested struct field

```ucg
struct Room(floor i32)
struct Dungeon(entry Room)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.depth(self &Room) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn main() i32:
    declare d Dungeon
    t0 = attr d, 0 i32
    t1 = attr t0, 0 i32
    t1 = 3 i32
    t2 = array "entry depth "
    t3 = attr d, 0 i32
    t4 = ref t3
    t5 = call Room.depth(t4)
    t6 = array "\n"
    t7 = format "%s%d%s", t2, t5, t6
    call io.out(t7)
    free t7
    return 0 i32
end
```

## 048 — method: chaining a field access onto a call

```ucg
struct Room(floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Room.create(f i32) Room:
    declare r Room
    t0 = attr r, 0 i32
    t1 = load f
    t0 = t1
    t2 = load r
    return t2
end
fn make(f i32) Room:
    declare r Room
    t0 = attr r, 0 i32
    t1 = load f
    t0 = t1
    t2 = load r
    return t2
end
fn main() i32:
    t0 = array "static "
    t1 = call Room.create(7 i32)
    declare create.value Room
    create.value = t1
    t2 = attr create.value, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    t6 = array "plain  "
    t7 = call make(3 i32)
    declare make.value Room
    make.value = t7
    t8 = attr make.value, 0 i32
    t9 = load t8
    t10 = array "\n"
    t11 = format "%s%d%s", t6, t9, t10
    call io.out(t11)
    free t11
    return 0 i32
end
```

## 049 — struct: declare a struct and a local: named type, alloca, zero-init

```ucg
struct Player(name i8[], hp i32, mp i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare p Player
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 050 — struct: a field whose type is another struct

```ucg
struct Room(name i8[], floor i32)
struct Dungeon(name i8[], entry Room)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare d Dungeon
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 051 — struct: forward reference: a field type declared later in the file

```ucg
struct Room(name i8[], floor i32)
struct Dungeon(name i8[], entry Room)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare d Dungeon
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 052 — struct: a struct declared inside a function body

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    struct Local(x i32, y i32)
    declare l Local
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 053 — struct: a struct declared inside an if block

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare n i32
    n = 1 i32
    if:
        t0 = load n
        t1 = eq t0, 1 i32
    then t1:
        struct Inner(x i32)
        declare i Inner
        t2 = array "ok\n"
        call io.out(t2)
    end
    return 0 i32
end
```

## 054 — struct: an array-of-struct field is a fat pointer to the named type

```ucg
struct Room(floor i32)
struct Tree(label i8[], kids Room[])
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare t Tree
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 055 — struct: a struct nested inside another struct's body

```ucg
struct Outer(name i8[], hp i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare o Outer
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 056 — struct: self reference through an array stays finite

```ucg
struct Tree(label i8[], kids Tree[])
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare t Tree
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    t0 = array "ok\n"
    call io.out(t0)
    return 0 i32
end
```

## 058 — struct: the same struct name in three nested scopes: innermost wins

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    struct Local(x i32, y i32)
    declare l0 Local
    declare n i32
    n = 1 i32
    if:
        t0 = load n
        t1 = eq t0, 1 i32
    then t1:
        struct Local(z i8[])
        declare l3 Local
    end
    declare l Local
    t2 = array "ok\n"
    call io.out(t2)
    return 0 i32
end
```

## 059 — struct: read and write a field

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare p Room
    t0 = attr p, 0 i32
    t1 = array "armory"
    t0 = t1
    t2 = attr p, 1 i32
    t2 = 3 i32
    t3 = array ""
    t4 = attr p, 0 i32
    t5 = load t4
    t6 = array " on floor "
    t7 = attr p, 1 i32
    t8 = load t7
    t9 = array "\n"
    t10 = format "%s%s%s%d%s", t3, t5, t6, t8, t9
    call io.out(t10)
    free t10
    t11 = attr p, 1 i32
    t12 = attr p, 1 i32
    t13 = load t12
    t14 = add t13, 10 i32
    t11 = t14
    t15 = array "floor now "
    t16 = attr p, 1 i32
    t17 = load t16
    t18 = array "\n"
    t19 = format "%s%d%s", t15, t17, t18
    call io.out(t19)
    free t19
    return 0 i32
end
```

## 060 — struct: nested field access through a struct field

```ucg
struct Room(name i8[], floor i32)
struct Dungeon(name i8[], entry Room)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare d Dungeon
    t0 = attr d, 0 i32
    t1 = array "keep"
    t0 = t1
    t2 = attr d, 1 i32
    t3 = attr t2, 0 i32
    t4 = array "gate"
    t3 = t4
    t5 = attr d, 1 i32
    t6 = attr t5, 1 i32
    t6 = 1 i32
    t7 = array ""
    t8 = attr d, 0 i32
    t9 = load t8
    t10 = array " entry "
    t11 = attr d, 1 i32
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = array " floor "
    t15 = attr d, 1 i32
    t16 = attr t15, 1 i32
    t17 = load t16
    t18 = array "\n"
    t19 = format "%s%s%s%s%s%d%s", t7, t9, t10, t13, t14, t17, t18
    call io.out(t19)
    free t19
    return 0 i32
end
```

## 061 — struct: 'stack' and 'heap' are ordinary identifiers

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare stack i32
    stack = 5 i32
    declare heap i32
    heap = 7 i32
    t0 = array ""
    t1 = load stack
    t2 = array " "
    t3 = load heap
    t4 = array "\n"
    t5 = format "%s%d%s%d%s", t0, t1, t2, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 062 — struct: a 'ref?' field may refer to its own struct

```ucg
struct Node(value i32, next &Node)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a Node
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = array ""
    t2 = attr a, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t1, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 063 — struct: struct assignment copies by value

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a Room
    t0 = attr a, 0 i32
    t1 = array "hall"
    t0 = t1
    t2 = attr a, 1 i32
    t2 = 2 i32
    declare b Room
    t3 = load a
    b = t3
    t4 = attr b, 1 i32
    t4 = 9 i32
    t5 = array ""
    t6 = attr b, 0 i32
    t7 = load t6
    t8 = array " "
    t9 = attr b, 1 i32
    t10 = load t9
    t11 = array " / "
    t12 = attr a, 0 i32
    t13 = load t12
    t14 = array " "
    t15 = attr a, 1 i32
    t16 = load t15
    t17 = array "\n"
    t18 = format "%s%s%s%d%s%s%s%d%s", t5, t7, t8, t10, t11, t13, t14, t16, t17
    call io.out(t18)
    free t18
    return 0 i32
end
```

## 064 — struct: a struct as a by-value parameter

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn show(r Room) void:
    t0 = array "room "
    t1 = attr r, 0 i32
    t2 = load t1
    t3 = array "@"
    t4 = attr r, 1 i32
    t5 = load t4
    t6 = array "\n"
    t7 = format "%s%s%s%d%s", t0, t2, t3, t5, t6
    call io.out(t7)
    free t7
    return
end
fn main() i32:
    declare a Room
    t0 = attr a, 0 i32
    t1 = array "hall"
    t0 = t1
    t2 = attr a, 1 i32
    t2 = 2 i32
    t3 = load a
    call show(t3)
    return 0 i32
end
```

## 065 — struct: a 'ref' struct parameter mutates the caller's struct

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn bump(r &Room) void:
    t0 = load r
    t1 = attr t0, 1 i32
    t2 = load r
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = add t4, 1 i32
    t1 = t5
    return
end
fn main() i32:
    declare a Room
    t0 = attr a, 1 i32
    t0 = 2 i32
    t1 = ref a
    call bump(t1)
    t2 = array "after "
    t3 = attr a, 1 i32
    t4 = load t3
    t5 = array "\n"
    t6 = format "%s%d%s", t2, t4, t5
    call io.out(t6)
    free t6
    return 0 i32
end
```

## 066 — struct: returning a struct: the create() constructor convention

```ucg
struct Room(name i8[], floor i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn create(f i32) Room:
    declare r Room
    t0 = attr r, 0 i32
    t1 = array "made"
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load f
    t2 = t3
    t4 = load r
    return t4
end
fn describe(r Room) i8[]:
    t0 = attr r, 0 i32
    t1 = load t0
    return t1
end
fn main() i32:
    declare a Room
    t0 = call create(4 i32)
    a = t0
    t1 = array ""
    t2 = load a
    t3 = call describe(t2)
    t4 = array " "
    t5 = attr a, 1 i32
    t6 = load t5
    t7 = array "\n"
    t8 = format "%s%s%s%d%s", t1, t3, t4, t6, t7
    call io.out(t8)
    free t8
    return 0 i32
end
```

## 084 — name error: a struct declared twice

```ucg
```

## 085 — method: wrong argument count to a method

```ucg
```

## 086 — struct: a field declared twice

```ucg
```

## 087 — struct: a struct that contains itself by value

```ucg
```

## 088 — struct: two structs that contain each other by value

```ucg
```

## 089 — struct: reading a field the struct does not have

```ucg
```

## 090 — struct: reading a field from a scalar

```ucg
```

## 091 — struct: a struct declared twice in the same scope

```ucg
```

## 106 — structs: missing name

```ucg
```

## 107 — structs: expression inside a struct

```ucg
```

## 108 — structs: attribute without a type

```ucg
```

## 109 — structs: no attributes

```ucg
```

## 110 — structs: contains itself by value

```ucg
```

## 111 — structs: method with wrong arguments

```ucg
```

## 115 — structs: attribute declared twice

```ucg
```

## 117 — struct: struct redefinition

```ucg
```

## 128 — ref: &T where T[] goes, or T[] where &T goes, needs as

```ucg
```

## 129 — as: a struct can't be cast, operator = converts it

```ucg
```

## 130 — ref: a value function cannot return a reference

```ucg
```

## 131 — cast: a struct cannot be cast to or from a scalar

```ucg
```

## 132 — cast: casting a scalar to a struct

```ucg
```

## 133 — nullable: comparing a never-null value to null is rejected

```ucg
```

## 134 — nullable: a char[] (C string) can be null, an i32 can't

```ucg
```

## 135 — struct: a program struct can't reuse a core name

```ucg
```

## 136 — name: a spec can't reuse a core struct name

```ucg
```

## 137 — name: an enum can't reuse a core struct name

```ucg
```

