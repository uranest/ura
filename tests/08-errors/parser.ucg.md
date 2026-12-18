# parser ucg

## 021 — array: 1D i32 array: literal, index read, indexed write

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a i32[]
    t0 = array [10 i32, 20 i32, 30 i32]
    a = t0
    t1 = array "a[0]="
    t2 = load a
    t3 = access t2, 0 i32
    t4 = load t3
    t5 = array " a[1]="
    t6 = load a
    t7 = access t6, 1 i32
    t8 = load t7
    t9 = array " a[2]="
    t10 = load a
    t11 = access t10, 2 i32
    t12 = load t11
    t13 = array "\n"
    t14 = format "%s%d%s%d%s%d%s", t1, t4, t5, t8, t9, t12, t13
    call io.out(t14)
    free t14
    t15 = load a
    t16 = access t15, 1 i32
    t16 = 99 i32
    t17 = array "after a[1]=99: "
    t18 = load a
    t19 = access t18, 1 i32
    t20 = load t19
    t21 = array "\n"
    t22 = format "%s%d%s", t17, t20, t21
    call io.out(t22)
    free t22
    return 0 i32
end
```

## 022 — array: variable index and element arithmetic

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a i32[]
    t0 = array [5 i32, 10 i32, 15 i32, 20 i32]
    a = t0
    declare i i32
    i = 3 i32
    t1 = array "a[i]="
    t2 = load a
    t3 = load i
    t4 = access t2, t3
    t5 = load t4
    t6 = array " a[i-1]="
    t7 = load a
    t8 = load i
    t9 = sub t8, 1 i32
    t10 = access t7, t9
    t11 = load t10
    t12 = array "\n"
    t13 = format "%s%d%s%d%s", t1, t5, t6, t11, t12
    call io.out(t13)
    free t13
    t14 = array "a[0]+a[3]="
    t15 = load a
    t16 = access t15, 0 i32
    t17 = load t16
    t18 = load a
    t19 = access t18, 3 i32
    t20 = load t19
    t21 = add t17, t20
    t22 = array "\n"
    t23 = format "%s%d%s", t14, t21, t22
    call io.out(t23)
    free t23
    return 0 i32
end
```

## 023 — array: arrays of bool, char, f32

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare b u1[]
    t0 = array [1 u1, 0 u1, 1 u1]
    b = t0
    declare c i8[]
    t1 = array [97 i8, 98 i8, 99 i8]
    c = t1
    declare f f32[]
    t2 = array [1.5 f32, 2.5 f32, 3.0 f32]
    f = t2
    t3 = array "b[0]="
    t4 = load b
    t5 = access t4, 0 i32
    t6 = load t5
    t7 = array " c[1]="
    t8 = load c
    t9 = access t8, 1 i32
    t10 = load t9
    t11 = cast t10 to i32
    t12 = array " f[2]="
    t13 = load f
    t14 = access t13, 2 i32
    t15 = load t14
    t16 = cast t15 to f64
    t17 = array "\n"
    t18 = format "%s%s%s%c%s%f%s", t3, t6, t7, t11, t12, t16, t17
    call io.out(t18)
    free t18
    return 0 i32
end
```

## 024 — function: single ref param: buff hero hp

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn buff(hp &i32) void:
    t0 = load hp
    t1 = load hp
    t2 = load t1
    t3 = add t2, 20 i32
    t0 = t3
    return
end
fn main() i32:
    declare hero_hp i32
    hero_hp = 80 i32
    t0 = ref hero_hp
    call buff(t0)
    t1 = array "<"
    t2 = load hero_hp
    t3 = array ">\n"
    t4 = format "%s%d%s", t1, t2, t3
    call io.out(t4)
    free t4
    return 0 i32
end
```

## 025 — function: swap two weapon damage values via refs

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn swap_weapons(a &i32, b &i32) void:
    declare temp i32
    t0 = load a
    t1 = load t0
    temp = t1
    t2 = load a
    t3 = load b
    t4 = load t3
    t2 = t4
    t5 = load b
    t6 = load temp
    t5 = t6
    return
end
fn main() i32:
    declare sword i32
    sword = 30 i32
    declare dagger i32
    dagger = 15 i32
    t0 = ref sword
    t1 = ref dagger
    call swap_weapons(t0, t1)
    t2 = array "<"
    t3 = load sword
    t4 = array " "
    t5 = load dagger
    t6 = array ">\n"
    t7 = format "%s%d%s%d%s", t2, t3, t4, t5, t6
    call io.out(t7)
    free t7
    return 0 i32
end
```

## 026 — function: refs used in expression, return result

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn add_xp(a &i32, b &i32) i32:
    declare result i32
    t0 = load a
    t1 = load t0
    t2 = load b
    t3 = load t2
    t4 = add t1, t3
    result = t4
    t5 = load result
    return t5
end
fn main() i32:
    declare kill_xp i32
    kill_xp = 30 i32
    declare bonus_xp i32
    bonus_xp = 20 i32
    declare z i32
    t0 = ref kill_xp
    t1 = ref bonus_xp
    t2 = call add_xp(t0, t1)
    z = t2
    t3 = array "<"
    t4 = load z
    t5 = array ">\n"
    t6 = format "%s%d%s", t3, t4, t5
    call io.out(t6)
    free t6
    return 0 i32
end
```

## 027 — function: compound ref assign through in a loop

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn tick(kills &i32) void:
    t0 = load kills
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    return
end
fn main() i32:
    declare kills i32
    kills = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 5 i32
    then t1:
        t2 = ref kills
        call tick(t2)
        t3 = load i
        t4 = add t3, 1 i32
        i = t4
    end
    t5 = array "<"
    t6 = load kills
    t7 = array ">\n"
    t8 = format "%s%d%s", t5, t6, t7
    call io.out(t8)
    free t8
    return 0 i32
end
```

## 028 — function: ref-to-value: ref passing a where value is expected

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn show_hp(hp i32) void:
    t0 = array "HP: "
    t1 = load hp
    t2 = array "\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    return
end
fn main() i32:
    declare hero_hp i32
    hero_hp = 75 i32
    declare r &i32
    t0 = ref hero_hp
    r = t0
    t1 = load r
    t2 = load t1
    call show_hp(t2)
    return 0 i32
end
```

## 029 — ref: basic ref: bind to hp, ref write through

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare hp i32
    hp = 100 i32
    declare r &i32
    t0 = ref hp
    r = t0
    t1 = load r
    t1 = 0 i32
    t2 = array "<"
    t3 = load hp
    t4 = array ">\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 030 — ref: aliasing: two refs to same hp, both see mutations

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare hp i32
    hp = 100 i32
    declare a &i32
    t0 = ref hp
    a = t0
    declare b &i32
    t1 = ref hp
    b = t1
    t2 = load a
    t2 = 80 i32
    t3 = load b
    t4 = load b
    t5 = load t4
    t6 = sub t5, 10 i32
    t3 = t6
    t7 = array "<"
    t8 = load hp
    t9 = array ">\n"
    t10 = format "%s%d%s", t7, t8, t9
    call io.out(t10)
    free t10
    return 0 i32
end
```

## 031 — ref: compound ref assignment through in a loop

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare xp i32
    xp = 0 i32
    declare xp_gain i32
    xp_gain = 50 i32
    declare r &i32
    t0 = ref xp
    r = t0
    declare i i32
    i = 0 i32
    while:
        t1 = load i
        t2 = lt t1, 4 i32
    then t2:
        t3 = load r
        t4 = load xp_gain
        t5 = load t3
        t6 = add t5, t4
        t3 = t6
        t7 = load i
        t8 = add t7, 1 i32
        i = t8
    end
    t9 = array "<"
    t10 = load xp
    t11 = array ">\n"
    t12 = format "%s%d%s", t9, t10, t11
    call io.out(t12)
    free t12
    return 0 i32
end
```

## 032 — ref: separate refs to different vars: hp ref ref and mp

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare hp i32
    hp = 100 i32
    declare mp i32
    mp = 50 i32
    declare shield &i32
    t0 = ref hp
    shield = t0
    t1 = load shield
    t2 = load shield
    t3 = load t2
    t4 = sub t3, 30 i32
    t1 = t4
    t5 = array "HP after hit:   "
    t6 = load hp
    t7 = array "\n"
    t8 = format "%s%d%s", t5, t6, t7
    call io.out(t8)
    free t8
    declare mana &i32
    t9 = ref mp
    mana = t9
    t10 = load mana
    t11 = load mana
    t12 = load t11
    t13 = sub t12, 20 i32
    t10 = t13
    t14 = array "MP after spell: "
    t15 = load mp
    t16 = array "\n"
    t17 = format "%s%d%s", t14, t15, t16
    call io.out(t17)
    free t17
    return 0 i32
end
```

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare shield i32
    shield = 10 i32
    declare mp i32
    mp = 80 i32
    declare s &i32
    t0 = ref shield
    s = t0
    declare m &i32
    t1 = ref mp
    m = t1
    t2 = load s
    t3 = load t2
    t4 = mul t3, 2 i32
    t2 = t4
    t5 = load m
    t6 = load t5
    t7 = sub t6, 25 i32
    t5 = t7
    t8 = array "<"
    t9 = load shield
    t10 = array " "
    t11 = load mp
    t12 = array ">\n"
    t13 = format "%s%d%s%d%s", t8, t9, t10, t11, t12
    call io.out(t13)
    free t13
    return 0 i32
end
```

## 034 — ref: chain of compound mutations ref through a

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare score i32
    score = 0 i32
    declare r &i32
    t0 = ref score
    r = t0
    t1 = load r
    t2 = load t1
    t3 = add t2, 100 i32
    t1 = t3
    t4 = load r
    t5 = load t4
    t6 = add t5, 50 i32
    t4 = t6
    t7 = load r
    t8 = load t7
    t9 = mul t8, 2 i32
    t7 = t9
    t10 = load r
    t11 = load t10
    t12 = sub t11, 30 i32
    t10 = t12
    t13 = array "<"
    t14 = load score
    t15 = array ">\n"
    t16 = format "%s%d%s", t13, t14, t15
    call io.out(t16)
    free t16
    return 0 i32
end
```

## 035 — ref: reference in conditional

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare hp i32
    hp = 75 i32
    declare r &i32
    t0 = ref hp
    r = t0
    if:
        t1 = load r
        t2 = load t1
        t3 = gt t2, 50 i32
    then t3:
        t4 = array "healthy\n"
        call io.out(t4)
    else:
        t5 = array "critical\n"
        call io.out(t5)
    end
    return 0 i32
end
```

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    declare x i32
    x = 12 i32
    declare r &i32
    t0 = ref x
    r = t0
    t1 = array ""
    t2 = load r
    t3 = load t2
    t4 = add t3, 3 i32
    t5 = array "\n"
    t6 = format "%s%d%s", t1, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = load r
    t9 = load t8
    t10 = sub t9, 5 i32
    t11 = array "\n"
    t12 = format "%s%d%s", t7, t10, t11
    call io.out(t12)
    free t12
    t13 = array ""
    t14 = load r
    t15 = load t14
    t16 = mul t15, 2 i32
    t17 = array "\n"
    t18 = format "%s%d%s", t13, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = load r
    t21 = load t20
    t22 = gt t21, 10 i32
    t23 = array "\n"
    t24 = format "%s%s%s", t19, t22, t23
    call io.out(t24)
    free t24
    t25 = array ""
    t26 = load r
    t27 = load t26
    t28 = eq t27, 12 i32
    t29 = array "\n"
    t30 = format "%s%s%s", t25, t28, t29
    call io.out(t30)
    free t30
    t31 = array ""
    t32 = load r
    t33 = load t32
    t34 = and t33, 10 i32
    t35 = array "\n"
    t36 = format "%s%d%s", t31, t34, t35
    call io.out(t36)
    free t36
    t37 = array ""
    t38 = load r
    t39 = load t38
    t40 = shl t39, 1 i32
    t41 = array "\n"
    t42 = format "%s%d%s", t37, t40, t41
    call io.out(t42)
    free t42
    t43 = array ""
    t44 = load r
    t45 = load t44
    t46 = neg t45
    t47 = array "\n"
    t48 = format "%s%d%s", t43, t46, t47
    call io.out(t48)
    free t48
    t49 = array ""
    t50 = load r
    t51 = load t50
    t52 = not t51
    t53 = array "\n"
    t54 = format "%s%d%s", t49, t52, t53
    call io.out(t54)
    free t54
    t55 = array ""
    t56 = load r
    t57 = load t56
    t58 = call twice(t57)
    t59 = array "\n"
    t60 = format "%s%d%s", t55, t58, t59
    call io.out(t60)
    free t60
    return 0 i32
end
```

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare x i32
    x = 42 i32
    declare m &i32
    t0 = ref x
    m = t0
    t1 = array ""
    t2 = load m
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t1, t3, t4
    call io.out(t5)
    free t5
    t6 = load m
    t6 = 7 i32
    t7 = array ""
    t8 = load x
    t9 = array "\n"
    t10 = format "%s%d%s", t7, t8, t9
    call io.out(t10)
    free t10
    return 0 i32
end
```

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare x i32
    x = 5 i32
    t0 = ref x
    call main.bump(t0)
    t1 = array ""
    t2 = load x
    t3 = array "\n"
    t4 = format "%s%d%s", t1, t2, t3
    call io.out(t4)
    free t4
    return 0 i32
end
fn main.bump(n &i32) void:
    t0 = load n
    t1 = load n
    t2 = load t1
    t3 = add t2, 1 i32
    t0 = t3
    return
end
```

## 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a i32
    a = 20 i32
    declare r &i32
    t0 = ref a
    r = t0
    t1 = array ""
    t2 = load r
    t3 = load t2
    t4 = div t3, 6 i32
    t5 = array "\n"
    t6 = format "%s%d%s", t1, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = load r
    t9 = load t8
    t10 = mod t9, 6 i32
    t11 = array "\n"
    t12 = format "%s%d%s", t7, t10, t11
    call io.out(t12)
    free t12
    t13 = array ""
    t14 = load r
    t15 = load t14
    t16 = nq t15, 20 i32
    t17 = array "\n"
    t18 = format "%s%s%s", t13, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = load r
    t21 = load t20
    t22 = lt t21, 25 i32
    t23 = array "\n"
    t24 = format "%s%s%s", t19, t22, t23
    call io.out(t24)
    free t24
    t25 = array ""
    t26 = load r
    t27 = load t26
    t28 = le t27, 20 i32
    t29 = array "\n"
    t30 = format "%s%s%s", t25, t28, t29
    call io.out(t30)
    free t30
    t31 = array ""
    t32 = load r
    t33 = load t32
    t34 = ge t33, 21 i32
    t35 = array "\n"
    t36 = format "%s%s%s", t31, t34, t35
    call io.out(t36)
    free t36
    t37 = array ""
    t38 = load r
    t39 = load t38
    t40 = or t39, 3 i32
    t41 = array "\n"
    t42 = format "%s%d%s", t37, t40, t41
    call io.out(t42)
    free t42
    t43 = array ""
    t44 = load r
    t45 = load t44
    t46 = xor t45, 4 i32
    t47 = array "\n"
    t48 = format "%s%d%s", t43, t46, t47
    call io.out(t48)
    free t48
    t49 = array ""
    t50 = load r
    t51 = load t50
    t52 = shr t51, 2 i32
    t53 = array "\n"
    t54 = format "%s%d%s", t49, t52, t53
    call io.out(t54)
    free t54
    t55 = array ""
    t56 = load r
    t57 = load t56
    t58 = cast t57 to i64
    t59 = array "\n"
    t60 = format "%s%lld%s", t55, t58, t59
    call io.out(t60)
    free t60
    declare flag u1
    flag = 1 u1
    declare b &u1
    t61 = ref flag
    b = t61
    t62 = array ""
    t63 = load b
    t64 = load t63
    t65 = and t64, 0 u1
    t66 = array "\n"
    t67 = format "%s%s%s", t62, t65, t66
    call io.out(t67)
    free t67
    t68 = array ""
    t69 = load b
    t70 = load t69
    t71 = or t70, 0 u1
    t72 = array "\n"
    t73 = format "%s%s%s", t68, t71, t72
    call io.out(t73)
    free t73
    t74 = array ""
    t75 = load b
    t76 = load t75
    t77 = not t76
    t78 = array "\n"
    t79 = format "%s%s%s", t74, t77, t78
    call io.out(t79)
    free t79
    return 0 i32
end
```

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare x i32
    x = 10 i32
    declare y i32
    y = 20 i32
    declare cur &i32
    t0 = ref x
    cur = t0
    t1 = load cur
    t1 = 99 i32
    t2 = array ""
    t3 = load x
    t4 = array " "
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = ref y
    cur = t6
    t7 = load cur
    t7 = 88 i32
    t8 = array ""
    t9 = load x
    t10 = array " "
    t11 = load y
    t12 = array "\n"
    t13 = format "%s%d%s%d%s", t8, t9, t10, t11, t12
    call io.out(t13)
    free t13
    return 0 i32
end
```

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

```ucg
struct N(v i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a N
    declare b N
    t0 = array ""
    t1 = ref a
    t2 = ref a
    t3 = eq t1, t2
    t4 = array " "
    t5 = ref a
    t6 = ref b
    t7 = eq t5, t6
    t8 = array "\n"
    t9 = format "%s%s%s%s%s", t0, t3, t4, t7, t8
    call io.out(t9)
    free t9
    return 0 i32
end
```

## 067 — logic: a lone && shows '&&' in the error

```ucg
```

## 068 — logic: a lone and shows 'and' in the error

```ucg
```

## 081 — array: indexing a non-array

```ucg
```

## 082 — array: non-integer index

```ucg
```

## 083 — array: unknown member

```ucg
```

## 104 — expressions: compound assign on chars

```ucg
```

## 105 — expressions: negate a string

```ucg
```

## 106 — refs: ref to a ref

```ucg
```

## 107 — refs: missing type after &

```ucg
```

## 108 — refs: initialized with a value

```ucg
```

## 109 — refs: address of an address

```ucg
```

## 110 — null: assigned to a value

```ucg
```

## 111 — null: compared with a value

```ucg
```

## 112 — null: address of null

```ucg
```

## 113 — arrays: missing comma between elements

```ucg
```

## 114 — ref: a ref declaration cannot be bound to a plain value

```ucg
```

## 115 — ref: a non-nullable value cannot be compared to null

```ucg
```

