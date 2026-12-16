# m03 llvm ir

## 034 — crazy: linked list: ref attributes, isNullable, rebinding a ref in a loop

```llvm
%Node = type { i32, %Node* }

define i32 @main() {
entry:
  %c = alloca %Node, align 8
  %b = alloca %Node, align 8
  %a = alloca %Node, align 8
  %sum = alloca i32, align 4
  %p = alloca %Node*, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %c.value = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  store i32 3, i32* %c.value, align 4
  store %Node zeroinitializer, %Node* %b, align 8
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  store i32 2, i32* %b.value, align 4
  %b.next = getelementptr inbounds %Node, %Node* %b, i32 0, i32 1
  store %Node* %c, %Node** %b.next, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  %a.value = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 1, i32* %a.value, align 4
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  store i32 0, i32* %sum, align 4
  store %Node* %a, %Node** %p, align 8
  br label %while0

while0:                                           ; preds = %while0.then, %entry
  %"*p" = load %Node*, %Node** %p, align 8
  %"$p" = load %Node*, %Node** %p, align 8
  %EQ = icmp eq %Node* %"$p", null
  %NOT = xor i1 %EQ, true
  br i1 %NOT, label %while0.then, label %endloop

while0.then:                                      ; preds = %while0
  %"*p1" = load %Node*, %Node** %p, align 8
  %"*p.value" = getelementptr inbounds %Node, %Node* %"*p1", i32 0, i32 0
  %"$*p.value" = load i32, i32* %"*p.value", align 4
  %"$sum" = load i32, i32* %sum, align 4
  %ADD = add i32 %"$sum", %"$*p.value"
  store i32 %ADD, i32* %sum, align 4
  %"*p2" = load %Node*, %Node** %p, align 8
  %"*p.next" = getelementptr inbounds %Node, %Node* %"*p2", i32 0, i32 1
  %"$*p.next" = load %Node*, %Node** %"*p.next", align 8
  store %Node* %"$*p.next", %Node** %p, align 8
  br label %while0

endloop:                                          ; preds = %while0
  %a.next3 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next" = load %Node*, %Node** %a.next3, align 8
  %"*a.next.next" = getelementptr inbounds %Node, %Node* %"*a.next", i32 0, i32 1
  %"**a.next.next" = load %Node*, %Node** %"*a.next.next", align 8
  %"**a.next.next.value" = getelementptr inbounds %Node, %Node* %"**a.next.next", i32 0, i32 0
  %"$**a.next.next.value" = load i32, i32* %"**a.next.next.value", align 4
  %MUL = mul i32 %"$**a.next.next.value", 10
  %"$sum4" = load i32, i32* %sum, align 4
  %ADD5 = add i32 %"$sum4", %MUL
  ret i32 %ADD5
}
```

## 039 — crazy: binary tree: recursion through ref attributes

```llvm
%Tree = type { i32, %Tree*, %Tree* }

define i32 @sum(%Tree* %0) {
entry:
  %t = alloca %Tree*, align 8
  store %Tree* %0, %Tree** %t, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*t" = load %Tree*, %Tree** %t, align 8
  %"$t" = load %Tree*, %Tree** %t, align 8
  %EQ = icmp eq %Tree* %"$t", null
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  ret i32 0

endif:                                            ; preds = %if0
  %"*t1" = load %Tree*, %Tree** %t, align 8
  %"*t.value" = getelementptr inbounds %Tree, %Tree* %"*t1", i32 0, i32 0
  %"*t2" = load %Tree*, %Tree** %t, align 8
  %"*t.left" = getelementptr inbounds %Tree, %Tree* %"*t2", i32 0, i32 1
  %"$*t.left" = load %Tree*, %Tree** %"*t.left", align 8
  %call.sum = call i32 @sum(%Tree* %"$*t.left")
  %"$*t.value" = load i32, i32* %"*t.value", align 4
  %ADD = add i32 %"$*t.value", %call.sum
  %"*t3" = load %Tree*, %Tree** %t, align 8
  %"*t.right" = getelementptr inbounds %Tree, %Tree* %"*t3", i32 0, i32 2
  %"$*t.right" = load %Tree*, %Tree** %"*t.right", align 8
  %call.sum4 = call i32 @sum(%Tree* %"$*t.right")
  %ADD5 = add i32 %ADD, %call.sum4
  ret i32 %ADD5
}

define i32 @depth(%Tree* %0) {
entry:
  %t = alloca %Tree*, align 8
  %l = alloca i32, align 4
  %r = alloca i32, align 4
  store %Tree* %0, %Tree** %t, align 8
  br label %if1

if1:                                              ; preds = %entry
  %"*t" = load %Tree*, %Tree** %t, align 8
  %"$t" = load %Tree*, %Tree** %t, align 8
  %EQ = icmp eq %Tree* %"$t", null
  br i1 %EQ, label %if1.then, label %endif

if1.then:                                         ; preds = %if1
  ret i32 0

endif:                                            ; preds = %if1
  %"*t2" = load %Tree*, %Tree** %t, align 8
  %"*t.left" = getelementptr inbounds %Tree, %Tree* %"*t2", i32 0, i32 1
  %"$*t.left" = load %Tree*, %Tree** %"*t.left", align 8
  %call.depth = call i32 @depth(%Tree* %"$*t.left")
  store i32 %call.depth, i32* %l, align 4
  %"*t3" = load %Tree*, %Tree** %t, align 8
  %"*t.right" = getelementptr inbounds %Tree, %Tree* %"*t3", i32 0, i32 2
  %"$*t.right" = load %Tree*, %Tree** %"*t.right", align 8
  %call.depth4 = call i32 @depth(%Tree* %"$*t.right")
  store i32 %call.depth4, i32* %r, align 4
  br label %if2

if2:                                              ; preds = %endif
  %"$l" = load i32, i32* %l, align 4
  %"$r" = load i32, i32* %r, align 4
  %GT = icmp sgt i32 %"$l", %"$r"
  br i1 %GT, label %if2.then, label %endif1

if2.then:                                         ; preds = %if2
  %"$l5" = load i32, i32* %l, align 4
  %ADD = add i32 %"$l5", 1
  ret i32 %ADD

endif1:                                           ; preds = %if2
  %"$r6" = load i32, i32* %r, align 4
  %ADD7 = add i32 %"$r6", 1
  ret i32 %ADD7
}

define i32 @main() {
entry:
  %a = alloca %Tree, align 8
  %b = alloca %Tree, align 8
  %c = alloca %Tree, align 8
  %d = alloca %Tree, align 8
  store %Tree zeroinitializer, %Tree* %a, align 8
  store %Tree zeroinitializer, %Tree* %b, align 8
  store %Tree zeroinitializer, %Tree* %c, align 8
  store %Tree zeroinitializer, %Tree* %d, align 8
  %a.value = getelementptr inbounds %Tree, %Tree* %a, i32 0, i32 0
  store i32 1, i32* %a.value, align 4
  %b.value = getelementptr inbounds %Tree, %Tree* %b, i32 0, i32 0
  store i32 2, i32* %b.value, align 4
  %c.value = getelementptr inbounds %Tree, %Tree* %c, i32 0, i32 0
  store i32 3, i32* %c.value, align 4
  %d.value = getelementptr inbounds %Tree, %Tree* %d, i32 0, i32 0
  store i32 4, i32* %d.value, align 4
  %a.left = getelementptr inbounds %Tree, %Tree* %a, i32 0, i32 1
  store %Tree* %b, %Tree** %a.left, align 8
  %a.right = getelementptr inbounds %Tree, %Tree* %a, i32 0, i32 2
  store %Tree* %c, %Tree** %a.right, align 8
  %b.left = getelementptr inbounds %Tree, %Tree* %b, i32 0, i32 1
  store %Tree* %d, %Tree** %b.left, align 8
  %call.sum = call i32 @sum(%Tree* %a)
  %MUL = mul i32 %call.sum, 10
  %call.depth = call i32 @depth(%Tree* %a)
  %ADD = add i32 %MUL, %call.depth
  ret i32 %ADD
}
```

## 040 — crazy: a linked list over array elements

```llvm
%Node = type { i32, %Node* }

define i32 @length(%Node* %0) {
entry:
  %n = alloca %Node*, align 8
  store %Node* %0, %Node** %n, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*n" = load %Node*, %Node** %n, align 8
  %"$n" = load %Node*, %Node** %n, align 8
  %EQ = icmp eq %Node* %"$n", null
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  ret i32 0

endif:                                            ; preds = %if0
  %"*n1" = load %Node*, %Node** %n, align 8
  %"*n.next" = getelementptr inbounds %Node, %Node* %"*n1", i32 0, i32 1
  %"$*n.next" = load %Node*, %Node** %"*n.next", align 8
  %call.length = call i32 @length(%Node* %"$*n.next")
  %ADD = add i32 1, %call.length
  ret i32 %ADD
}

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  %c = alloca %Node, align 8
  %nodes = alloca %Node*, align 8
  %arr = alloca [3 x %Node], align 8
  %i = alloca i32, align 4
  store %Node zeroinitializer, %Node* %a, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %"$a" = load %Node, %Node* %a, align 8
  %"$b" = load %Node, %Node* %b, align 8
  %"$c" = load %Node, %Node* %c, align 8
  %0 = insertvalue [3 x %Node] undef, %Node %"$a", 0
  %1 = insertvalue [3 x %Node] %0, %Node %"$b", 1
  %2 = insertvalue [3 x %Node] %1, %Node %"$c", 2
  store [3 x %Node] %2, [3 x %Node]* %arr, align 8
  %3 = getelementptr inbounds [3 x %Node], [3 x %Node]* %arr, i32 0, i32 0
  store %Node* %3, %Node** %nodes, align 8
  store i32 0, i32* %i, align 4
  br label %while1

while1:                                           ; preds = %endif, %entry
  %"$i" = load i32, i32* %i, align 4
  %LT = icmp slt i32 %"$i", 3
  br i1 %LT, label %while1.then, label %endloop

while1.then:                                      ; preds = %while1
  %"$nodes" = load %Node*, %Node** %nodes, align 8
  %"$i1" = load i32, i32* %i, align 4
  %"nodes[]" = getelementptr inbounds %Node, %Node* %"$nodes", i32 %"$i1"
  %"nodes[].value" = getelementptr inbounds %Node, %Node* %"nodes[]", i32 0, i32 0
  %"$i2" = load i32, i32* %i, align 4
  %ADD = add i32 %"$i2", 1
  %MUL = mul i32 %ADD, 10
  store i32 %MUL, i32* %"nodes[].value", align 4
  br label %if2

if2:                                              ; preds = %while1.then
  %"$i3" = load i32, i32* %i, align 4
  %LT4 = icmp slt i32 %"$i3", 2
  br i1 %LT4, label %if2.then, label %endif

if2.then:                                         ; preds = %if2
  %"$nodes5" = load %Node*, %Node** %nodes, align 8
  %"$i6" = load i32, i32* %i, align 4
  %"nodes[]7" = getelementptr inbounds %Node, %Node* %"$nodes5", i32 %"$i6"
  %"nodes[].next" = getelementptr inbounds %Node, %Node* %"nodes[]7", i32 0, i32 1
  %"$i8" = load i32, i32* %i, align 4
  %ADD9 = add i32 %"$i8", 1
  %"$nodes10" = load %Node*, %Node** %nodes, align 8
  %"nodes[]11" = getelementptr inbounds %Node, %Node* %"$nodes10", i32 %ADD9
  store %Node* %"nodes[]11", %Node** %"nodes[].next", align 8
  br label %endif

endif:                                            ; preds = %if2.then, %if2
  %"$i12" = load i32, i32* %i, align 4
  %ADD13 = add i32 %"$i12", 1
  store i32 %ADD13, i32* %i, align 4
  br label %while1

endloop:                                          ; preds = %while1
  %"$nodes14" = load %Node*, %Node** %nodes, align 8
  %"nodes[]15" = getelementptr inbounds %Node, %Node* %"$nodes14", i32 0
  %call.length = call i32 @length(%Node* %"nodes[]15")
  %"$nodes16" = load %Node*, %Node** %nodes, align 8
  %"nodes[]17" = getelementptr inbounds %Node, %Node* %"$nodes16", i32 0
  %"nodes[].next18" = getelementptr inbounds %Node, %Node* %"nodes[]17", i32 0, i32 1
  %"*nodes[].next" = load %Node*, %Node** %"nodes[].next18", align 8
  %"*nodes[].next.next" = getelementptr inbounds %Node, %Node* %"*nodes[].next", i32 0, i32 1
  %"**nodes[].next.next" = load %Node*, %Node** %"*nodes[].next.next", align 8
  %"**nodes[].next.next.value" = getelementptr inbounds %Node, %Node* %"**nodes[].next.next", i32 0, i32 0
  %"$**nodes[].next.next.value" = load i32, i32* %"**nodes[].next.next.value", align 4
  %ADD19 = add i32 %call.length, %"$**nodes[].next.next.value"
  ret i32 %ADD19
}
```

## 041 — crazy: search a linked list, -1 when missing

```llvm
%Node = type { i32, %Node* }

define i32 @find(%Node* %0, i32 %1) {
entry:
  %head = alloca %Node*, align 8
  %v = alloca i32, align 4
  %i = alloca i32, align 4
  %p = alloca %Node*, align 8
  store %Node* %0, %Node** %head, align 8
  store i32 %1, i32* %v, align 4
  store i32 0, i32* %i, align 4
  %"*head" = load %Node*, %Node** %head, align 8
  store %Node* %"*head", %Node** %p, align 8
  br label %while0

while0:                                           ; preds = %endif, %entry
  %"*p" = load %Node*, %Node** %p, align 8
  %"$p" = load %Node*, %Node** %p, align 8
  %EQ = icmp eq %Node* %"$p", null
  %NOT = xor i1 %EQ, true
  br i1 %NOT, label %while0.then, label %endloop

while0.then:                                      ; preds = %while0
  br label %if1

if1:                                              ; preds = %while0.then
  %"*p1" = load %Node*, %Node** %p, align 8
  %"*p.value" = getelementptr inbounds %Node, %Node* %"*p1", i32 0, i32 0
  %"$*p.value" = load i32, i32* %"*p.value", align 4
  %"$v" = load i32, i32* %v, align 4
  %EQ2 = icmp eq i32 %"$*p.value", %"$v"
  br i1 %EQ2, label %if1.then, label %endif

if1.then:                                         ; preds = %if1
  %"$i" = load i32, i32* %i, align 4
  ret i32 %"$i"

endif:                                            ; preds = %if1
  %"*p3" = load %Node*, %Node** %p, align 8
  %"*p.next" = getelementptr inbounds %Node, %Node* %"*p3", i32 0, i32 1
  %"$*p.next" = load %Node*, %Node** %"*p.next", align 8
  store %Node* %"$*p.next", %Node** %p, align 8
  %"$i4" = load i32, i32* %i, align 4
  %ADD = add i32 %"$i4", 1
  store i32 %ADD, i32* %i, align 4
  br label %while0

endloop:                                          ; preds = %while0
  ret i32 -1
}

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  %c = alloca %Node, align 8
  %r = alloca i32, align 4
  store %Node zeroinitializer, %Node* %a, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %a.value = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 5, i32* %a.value, align 4
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  store i32 8, i32* %b.value, align 4
  %c.value = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  store i32 13, i32* %c.value, align 4
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  %b.next = getelementptr inbounds %Node, %Node* %b, i32 0, i32 1
  store %Node* %c, %Node** %b.next, align 8
  %call.find = call i32 @find(%Node* %a, i32 13)
  %MUL = mul i32 %call.find, 10
  %call.find1 = call i32 @find(%Node* %a, i32 8)
  %ADD = add i32 %MUL, %call.find1
  store i32 %ADD, i32* %r, align 4
  br label %if2

if2:                                              ; preds = %entry
  %call.find2 = call i32 @find(%Node* %a, i32 99)
  %EQ = icmp eq i32 %call.find2, -1
  br i1 %EQ, label %if2.then, label %endif

if2.then:                                         ; preds = %if2
  %"$r" = load i32, i32* %r, align 4
  %ADD3 = add i32 %"$r", 100
  store i32 %ADD3, i32* %r, align 4
  br label %endif

endif:                                            ; preds = %if2.then, %if2
  %"$r4" = load i32, i32* %r, align 4
  ret i32 %"$r4"
}
```

## 044 — crazy: compound assignment through a ref attribute

```llvm
%Node = type { i32, %Node* }

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  %a.next1 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next" = load %Node*, %Node** %a.next1, align 8
  %"*a.next.value" = getelementptr inbounds %Node, %Node* %"*a.next", i32 0, i32 0
  %"$*a.next.value" = load i32, i32* %"*a.next.value", align 4
  %ADD = add i32 %"$*a.next.value", 5
  store i32 %ADD, i32* %"*a.next.value", align 4
  %a.next2 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next3" = load %Node*, %Node** %a.next2, align 8
  %"*a.next.value4" = getelementptr inbounds %Node, %Node* %"*a.next3", i32 0, i32 0
  %"$*a.next.value5" = load i32, i32* %"*a.next.value4", align 4
  %MUL = mul i32 %"$*a.next.value5", 3
  store i32 %MUL, i32* %"*a.next.value4", align 4
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  %"$b.value" = load i32, i32* %b.value, align 4
  %SUB = sub i32 %"$b.value", 1
  store i32 %SUB, i32* %b.value, align 4
  %b.value6 = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  %"$b.value7" = load i32, i32* %b.value6, align 4
  ret i32 %"$b.value7"
}
```

## 046 — crazy: builder: a method returns a ref to self, chained

```llvm
%Builder = type { i32 }

define %Builder* @Builder.add(%Builder* %0, i32 %1) {
entry:
  %self = alloca %Builder*, align 8
  %v = alloca i32, align 4
  store %Builder* %0, %Builder** %self, align 8
  store i32 %1, i32* %v, align 4
  %"*self" = load %Builder*, %Builder** %self, align 8
  %"*self.total" = getelementptr inbounds %Builder, %Builder* %"*self", i32 0, i32 0
  %"$v" = load i32, i32* %v, align 4
  %"$*self.total" = load i32, i32* %"*self.total", align 4
  %ADD = add i32 %"$*self.total", %"$v"
  store i32 %ADD, i32* %"*self.total", align 4
  %"*self1" = load %Builder*, %Builder** %self, align 8
  ret %Builder* %"*self1"
}

define i32 @main() {
entry:
  %b = alloca %Builder, align 8
  %ref = alloca %Builder*, align 8
  %ref2 = alloca %Builder*, align 8
  %ref5 = alloca %Builder*, align 8
  store %Builder zeroinitializer, %Builder* %b, align 4
  %call.Builder.add = call %Builder* @Builder.add(%Builder* %b, i32 1)
  store %Builder* %call.Builder.add, %Builder** %ref, align 8
  %"*ref" = load %Builder*, %Builder** %ref, align 8
  %call.Builder.add1 = call %Builder* @Builder.add(%Builder* %"*ref", i32 2)
  store %Builder* %call.Builder.add1, %Builder** %ref2, align 8
  %"*ref3" = load %Builder*, %Builder** %ref2, align 8
  %call.Builder.add4 = call %Builder* @Builder.add(%Builder* %"*ref3", i32 3)
  store %Builder* %call.Builder.add4, %Builder** %ref5, align 8
  %"*ref6" = load %Builder*, %Builder** %ref5, align 8
  %b.total = getelementptr inbounds %Builder, %Builder* %b, i32 0, i32 0
  %"$b.total" = load i32, i32* %b.total, align 4
  ret i32 %"$b.total"
}
```

## 048 — crazy: tree walk with a ref out-parameter

```llvm
%Tree = type { i32, %Tree*, %Tree* }

define i32 @walk(%Tree* %0, i32* %1) {
entry:
  %t = alloca %Tree*, align 8
  %count = alloca i32*, align 8
  store %Tree* %0, %Tree** %t, align 8
  store i32* %1, i32** %count, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*t" = load %Tree*, %Tree** %t, align 8
  %"$t" = load %Tree*, %Tree** %t, align 8
  %EQ = icmp eq %Tree* %"$t", null
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  ret i32 0

endif:                                            ; preds = %if0
  %"*count" = load i32*, i32** %count, align 8
  %"$*count" = load i32, i32* %"*count", align 4
  %ADD = add i32 %"$*count", 1
  store i32 %ADD, i32* %"*count", align 4
  %"*t1" = load %Tree*, %Tree** %t, align 8
  %"*t.value" = getelementptr inbounds %Tree, %Tree* %"*t1", i32 0, i32 0
  %"*t2" = load %Tree*, %Tree** %t, align 8
  %"*t.left" = getelementptr inbounds %Tree, %Tree* %"*t2", i32 0, i32 1
  %"*count3" = load i32*, i32** %count, align 8
  %"$*t.left" = load %Tree*, %Tree** %"*t.left", align 8
  %call.walk = call i32 @walk(%Tree* %"$*t.left", i32* %"*count3")
  %"$*t.value" = load i32, i32* %"*t.value", align 4
  %ADD4 = add i32 %"$*t.value", %call.walk
  %"*t5" = load %Tree*, %Tree** %t, align 8
  %"*t.right" = getelementptr inbounds %Tree, %Tree* %"*t5", i32 0, i32 2
  %"*count6" = load i32*, i32** %count, align 8
  %"$*t.right" = load %Tree*, %Tree** %"*t.right", align 8
  %call.walk7 = call i32 @walk(%Tree* %"$*t.right", i32* %"*count6")
  %ADD8 = add i32 %ADD4, %call.walk7
  ret i32 %ADD8
}

define i32 @main() {
entry:
  %a = alloca %Tree, align 8
  %b = alloca %Tree, align 8
  %c = alloca %Tree, align 8
  %n = alloca i32, align 4
  %s = alloca i32, align 4
  store %Tree zeroinitializer, %Tree* %a, align 8
  store %Tree zeroinitializer, %Tree* %b, align 8
  store %Tree zeroinitializer, %Tree* %c, align 8
  %a.value = getelementptr inbounds %Tree, %Tree* %a, i32 0, i32 0
  store i32 5, i32* %a.value, align 4
  %b.value = getelementptr inbounds %Tree, %Tree* %b, i32 0, i32 0
  store i32 6, i32* %b.value, align 4
  %c.value = getelementptr inbounds %Tree, %Tree* %c, i32 0, i32 0
  store i32 7, i32* %c.value, align 4
  %a.left = getelementptr inbounds %Tree, %Tree* %a, i32 0, i32 1
  store %Tree* %b, %Tree** %a.left, align 8
  %b.right = getelementptr inbounds %Tree, %Tree* %b, i32 0, i32 2
  store %Tree* %c, %Tree** %b.right, align 8
  store i32 0, i32* %n, align 4
  %call.walk = call i32 @walk(%Tree* %a, i32* %n)
  store i32 %call.walk, i32* %s, align 4
  %"$s" = load i32, i32* %s, align 4
  %MUL = mul i32 %"$s", 10
  %"$n" = load i32, i32* %n, align 4
  %ADD = add i32 %MUL, %"$n"
  ret i32 %ADD
}
```

## 052 — crazy: print a linked list backwards with recursion

```llvm
%Node = type { i32, %Node* }

@str = private unnamed_addr constant [3 x i8] c"%d\00", align 1
@str.1 = private unnamed_addr constant [2 x i8] c"\0A\00", align 1

declare i32 @printf(i8*, ...)

define void @print_rev(%Node* %0) {
entry:
  %n = alloca %Node*, align 8
  store %Node* %0, %Node** %n, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*n" = load %Node*, %Node** %n, align 8
  %"$n" = load %Node*, %Node** %n, align 8
  %EQ = icmp eq %Node* %"$n", null
  br i1 %EQ, label %if0.then, label %endif

if0.then:                                         ; preds = %if0
  ret void

endif:                                            ; preds = %if0
  %"*n1" = load %Node*, %Node** %n, align 8
  %"*n.next" = getelementptr inbounds %Node, %Node* %"*n1", i32 0, i32 1
  %"$*n.next" = load %Node*, %Node** %"*n.next", align 8
  call void @print_rev(%Node* %"$*n.next")
  %"*n2" = load %Node*, %Node** %n, align 8
  %"*n.value" = getelementptr inbounds %Node, %Node* %"*n2", i32 0, i32 0
  %"$*n.value" = load i32, i32* %"*n.value", align 4
  %call.printf = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @str, i32 0, i32 0), i32 %"$*n.value")
  ret void
}

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  %c = alloca %Node, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %a.value = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 1, i32* %a.value, align 4
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  store i32 2, i32* %b.value, align 4
  %c.value = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  store i32 3, i32* %c.value, align 4
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  %b.next = getelementptr inbounds %Node, %Node* %b, i32 0, i32 1
  store %Node* %c, %Node** %b.next, align 8
  call void @print_rev(%Node* %a)
  %call.printf = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([2 x i8], [2 x i8]* @str.1, i32 0, i32 0))
  %a.value1 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  %b.value2 = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  %"$a.value" = load i32, i32* %a.value1, align 4
  %"$b.value" = load i32, i32* %b.value2, align 4
  %ADD = add i32 %"$a.value", %"$b.value"
  %c.value3 = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  %"$c.value" = load i32, i32* %c.value3, align 4
  %ADD4 = add i32 %ADD, %"$c.value"
  ret i32 %ADD4
}
```

## 059 — crazy: binary search tree: recursive methods through ref attributes

```llvm
%Tree = type { i32, %Tree*, %Tree* }

@a = global %Tree zeroinitializer
@b = global %Tree zeroinitializer
@c = global %Tree zeroinitializer
@d = global %Tree zeroinitializer
@e = global %Tree zeroinitializer

define void @Tree.insert(%Tree* %0, %Tree* %1) {
entry:
  %self = alloca %Tree*, align 8
  %t = alloca %Tree*, align 8
  store %Tree* %0, %Tree** %self, align 8
  store %Tree* %1, %Tree** %t, align 8
  br label %if0

if0:                                              ; preds = %entry
  %"*t" = load %Tree*, %Tree** %t, align 8
  %"*t.value" = getelementptr inbounds %Tree, %Tree* %"*t", i32 0, i32 0
  %"*self" = load %Tree*, %Tree** %self, align 8
  %"*self.value" = getelementptr inbounds %Tree, %Tree* %"*self", i32 0, i32 0
  %"$*t.value" = load i32, i32* %"*t.value", align 4
  %"$*self.value" = load i32, i32* %"*self.value", align 4
  %LT = icmp slt i32 %"$*t.value", %"$*self.value"
  br i1 %LT, label %if0.then, label %else3

if0.then:                                         ; preds = %if0
  br label %if1

if1:                                              ; preds = %if0.then
  %"*self3" = load %Tree*, %Tree** %self, align 8
  %"*self.left" = getelementptr inbounds %Tree, %Tree* %"*self3", i32 0, i32 1
  %"$*self.left" = load %Tree*, %Tree** %"*self.left", align 8
  %EQ = icmp eq %Tree* %"$*self.left", null
  br i1 %EQ, label %if1.then, label %else2

if1.then:                                         ; preds = %if1
  %"*self4" = load %Tree*, %Tree** %self, align 8
  %"*self.left5" = getelementptr inbounds %Tree, %Tree* %"*self4", i32 0, i32 1
  %"*t6" = load %Tree*, %Tree** %t, align 8
  store %Tree* %"*t6", %Tree** %"*self.left5", align 8
  br label %endif

else2:                                            ; preds = %if1
  %"*self7" = load %Tree*, %Tree** %self, align 8
  %"*self.left8" = getelementptr inbounds %Tree, %Tree* %"*self7", i32 0, i32 1
  %"**self.left" = load %Tree*, %Tree** %"*self.left8", align 8
  %"*t9" = load %Tree*, %Tree** %t, align 8
  call void @Tree.insert(%Tree* %"**self.left", %Tree* %"*t9")
  br label %endif

endif:                                            ; preds = %else2, %if1.then
  br label %endif2

else3:                                            ; preds = %if0
  br label %if4

if4:                                              ; preds = %else3
  %"*self10" = load %Tree*, %Tree** %self, align 8
  %"*self.right" = getelementptr inbounds %Tree, %Tree* %"*self10", i32 0, i32 2
  %"$*self.right" = load %Tree*, %Tree** %"*self.right", align 8
  %EQ11 = icmp eq %Tree* %"$*self.right", null
  br i1 %EQ11, label %if4.then, label %else5

if4.then:                                         ; preds = %if4
  %"*self12" = load %Tree*, %Tree** %self, align 8
  %"*self.right13" = getelementptr inbounds %Tree, %Tree* %"*self12", i32 0, i32 2
  %"*t14" = load %Tree*, %Tree** %t, align 8
  store %Tree* %"*t14", %Tree** %"*self.right13", align 8
  br label %endif1

else5:                                            ; preds = %if4
  %"*self15" = load %Tree*, %Tree** %self, align 8
  %"*self.right16" = getelementptr inbounds %Tree, %Tree* %"*self15", i32 0, i32 2
  %"**self.right" = load %Tree*, %Tree** %"*self.right16", align 8
  %"*t17" = load %Tree*, %Tree** %t, align 8
  call void @Tree.insert(%Tree* %"**self.right", %Tree* %"*t17")
  br label %endif1

endif1:                                           ; preds = %else5, %if4.then
  br label %endif2

endif2:                                           ; preds = %endif1, %endif
  ret void
}

define i32 @Tree.sum(%Tree* %0) {
entry:
  %self = alloca %Tree*, align 8
  %s = alloca i32, align 4
  store %Tree* %0, %Tree** %self, align 8
  %"*self" = load %Tree*, %Tree** %self, align 8
  %"*self.value" = getelementptr inbounds %Tree, %Tree* %"*self", i32 0, i32 0
  %"$*self.value" = load i32, i32* %"*self.value", align 4
  store i32 %"$*self.value", i32* %s, align 4
  br label %if6

if6:                                              ; preds = %entry
  %"*self2" = load %Tree*, %Tree** %self, align 8
  %"*self.left" = getelementptr inbounds %Tree, %Tree* %"*self2", i32 0, i32 1
  %"$*self.left" = load %Tree*, %Tree** %"*self.left", align 8
  %EQ = icmp eq %Tree* %"$*self.left", null
  %NOT = xor i1 %EQ, true
  br i1 %NOT, label %if6.then, label %endif

if6.then:                                         ; preds = %if6
  %"*self3" = load %Tree*, %Tree** %self, align 8
  %"*self.left4" = getelementptr inbounds %Tree, %Tree* %"*self3", i32 0, i32 1
  %"**self.left" = load %Tree*, %Tree** %"*self.left4", align 8
  %call.Tree.sum = call i32 @Tree.sum(%Tree* %"**self.left")
  %"$s" = load i32, i32* %s, align 4
  %ADD = add i32 %"$s", %call.Tree.sum
  store i32 %ADD, i32* %s, align 4
  br label %endif

endif:                                            ; preds = %if6.then, %if6
  br label %if7

if7:                                              ; preds = %endif
  %"*self5" = load %Tree*, %Tree** %self, align 8
  %"*self.right" = getelementptr inbounds %Tree, %Tree* %"*self5", i32 0, i32 2
  %"$*self.right" = load %Tree*, %Tree** %"*self.right", align 8
  %EQ6 = icmp eq %Tree* %"$*self.right", null
  %NOT7 = xor i1 %EQ6, true
  br i1 %NOT7, label %if7.then, label %endif1

if7.then:                                         ; preds = %if7
  %"*self8" = load %Tree*, %Tree** %self, align 8
  %"*self.right9" = getelementptr inbounds %Tree, %Tree* %"*self8", i32 0, i32 2
  %"**self.right" = load %Tree*, %Tree** %"*self.right9", align 8
  %call.Tree.sum10 = call i32 @Tree.sum(%Tree* %"**self.right")
  %"$s11" = load i32, i32* %s, align 4
  %ADD12 = add i32 %"$s11", %call.Tree.sum10
  store i32 %ADD12, i32* %s, align 4
  br label %endif1

endif1:                                           ; preds = %if7.then, %if7
  %"$s13" = load i32, i32* %s, align 4
  ret i32 %"$s13"
}

define i32 @Tree.depth(%Tree* %0) {
entry:
  %self = alloca %Tree*, align 8
  %l = alloca i32, align 4
  %r = alloca i32, align 4
  store %Tree* %0, %Tree** %self, align 8
  store i32 0, i32* %l, align 4
  store i32 0, i32* %r, align 4
  br label %if8

if8:                                              ; preds = %entry
  %"*self" = load %Tree*, %Tree** %self, align 8
  %"*self.left" = getelementptr inbounds %Tree, %Tree* %"*self", i32 0, i32 1
  %"$*self.left" = load %Tree*, %Tree** %"*self.left", align 8
  %EQ = icmp eq %Tree* %"$*self.left", null
  %NOT = xor i1 %EQ, true
  br i1 %NOT, label %if8.then, label %endif

if8.then:                                         ; preds = %if8
  %"*self3" = load %Tree*, %Tree** %self, align 8
  %"*self.left4" = getelementptr inbounds %Tree, %Tree* %"*self3", i32 0, i32 1
  %"**self.left" = load %Tree*, %Tree** %"*self.left4", align 8
  %call.Tree.depth = call i32 @Tree.depth(%Tree* %"**self.left")
  store i32 %call.Tree.depth, i32* %l, align 4
  br label %endif

endif:                                            ; preds = %if8.then, %if8
  br label %if9

if9:                                              ; preds = %endif
  %"*self5" = load %Tree*, %Tree** %self, align 8
  %"*self.right" = getelementptr inbounds %Tree, %Tree* %"*self5", i32 0, i32 2
  %"$*self.right" = load %Tree*, %Tree** %"*self.right", align 8
  %EQ6 = icmp eq %Tree* %"$*self.right", null
  %NOT7 = xor i1 %EQ6, true
  br i1 %NOT7, label %if9.then, label %endif1

if9.then:                                         ; preds = %if9
  %"*self8" = load %Tree*, %Tree** %self, align 8
  %"*self.right9" = getelementptr inbounds %Tree, %Tree* %"*self8", i32 0, i32 2
  %"**self.right" = load %Tree*, %Tree** %"*self.right9", align 8
  %call.Tree.depth10 = call i32 @Tree.depth(%Tree* %"**self.right")
  store i32 %call.Tree.depth10, i32* %r, align 4
  br label %endif1

endif1:                                           ; preds = %if9.then, %if9
  br label %if10

if10:                                             ; preds = %endif1
  %"$l" = load i32, i32* %l, align 4
  %"$r" = load i32, i32* %r, align 4
  %GT = icmp sgt i32 %"$l", %"$r"
  br i1 %GT, label %if10.then, label %endif2

if10.then:                                        ; preds = %if10
  %"$l11" = load i32, i32* %l, align 4
  %ADD = add i32 %"$l11", 1
  ret i32 %ADD

endif2:                                           ; preds = %if10
  %"$r12" = load i32, i32* %r, align 4
  %ADD13 = add i32 %"$r12", 1
  ret i32 %ADD13
}

define i32 @main() {
entry:
  store i32 50, i32* getelementptr inbounds (%Tree, %Tree* @a, i32 0, i32 0), align 4
  store i32 30, i32* getelementptr inbounds (%Tree, %Tree* @b, i32 0, i32 0), align 4
  store i32 70, i32* getelementptr inbounds (%Tree, %Tree* @c, i32 0, i32 0), align 4
  store i32 20, i32* getelementptr inbounds (%Tree, %Tree* @d, i32 0, i32 0), align 4
  store i32 40, i32* getelementptr inbounds (%Tree, %Tree* @e, i32 0, i32 0), align 4
  call void @Tree.insert(%Tree* @a, %Tree* @b)
  call void @Tree.insert(%Tree* @a, %Tree* @c)
  call void @Tree.insert(%Tree* @a, %Tree* @d)
  call void @Tree.insert(%Tree* @a, %Tree* @e)
  %call.Tree.sum = call i32 @Tree.sum(%Tree* @a)
  %call.Tree.depth = call i32 @Tree.depth(%Tree* @a)
  %ADD = add i32 %call.Tree.sum, %call.Tree.depth
  ret i32 %ADD
}
```

## 061 — name error: a struct declared twice

```stderr
error: struct 'User' is already declared, on line 3
at test.ura:6:8
  |
6 | struct User:
  |        ^^^^
error: aborting due to 1 error
1
```

## 065 — structs: missing name

```stderr
error: expected a struct name after 'struct'
at test.ura:2:8
  |
2 | struct :
  |        ^
help: use struct Name :
error: aborting due to 1 error
1
```

## 067 — structs: expression inside a struct

```stderr
error: a struct holds only attributes and methods
at test.ura:4:7
  |
4 |     1 + 2
  |       ^
error: aborting due to 1 error
1
```

## 068 — structs: attribute without a type

```stderr
error: attribute 'a' needs a type
at test.ura:3:5
  |
3 |     a
  |     ^
help: like: a i32
error: aborting due to 1 error
1
```

## 069 — structs: attribute declared twice

```stderr
error: 'a' is already declared, on line 3
at test.ura:4:5
  |
4 |     a i32
  |     ^
error: aborting due to 1 error
1
```

## 070 — structs: no attributes

```stderr
error: struct 'E' has no attributes
at test.ura:2:8
  |
2 | struct E:
  |        ^
error: aborting due to 1 error
1
```

## 071 — structs: contains itself by value

```stderr
error: struct 'N' can't contain itself
at test.ura:3:10
  |
3 |     next N
  |          ^
help: use a ref: '&N'
error: aborting due to 1 error
1
```

## 074 — structs: method with wrong arguments

```stderr
error: 'User' has no method 'add' that takes (i32, i32)
at test.ura:10:14
   |
10 |     return u.add(1, 2)
   |              ^^^
help: 'add' takes (i32)
error: aborting due to 1 error
1
```

## 077 — structs: method called on the type

```stderr
error: 'User' is a type, not a value
at test.ura:9:12
  |
9 |     return User.get()
  |            ^^^^
error: aborting due to 1 error
1
```

## 086 — struct: linked list

```llvm
%Node = type { i32, %Node* }

define %Node @create(i32 %0) {
entry:
  %value = alloca i32, align 4
  %res = alloca %Node, align 8
  store i32 %0, i32* %value, align 4
  store %Node zeroinitializer, %Node* %res, align 8
  %res.value = getelementptr inbounds %Node, %Node* %res, i32 0, i32 0
  %"$value" = load i32, i32* %value, align 4
  store i32 %"$value", i32* %res.value, align 4
  %res.next = getelementptr inbounds %Node, %Node* %res, i32 0, i32 1
  store %Node* null, %Node** %res.next, align 8
  %"$res" = load %Node, %Node* %res, align 8
  ret %Node %"$res"
}

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  %p = alloca %Node*, align 8
  %sum = alloca i32, align 4
  %call.create = call %Node @create(i32 1)
  store %Node %call.create, %Node* %a, align 8
  %call.create1 = call %Node @create(i32 2)
  store %Node %call.create1, %Node* %b, align 8
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  store %Node* %a, %Node** %p, align 8
  store i32 0, i32* %sum, align 4
  br label %while0

while0:                                           ; preds = %while0.then, %entry
  %"*p" = load %Node*, %Node** %p, align 8
  %NQ = icmp ne %Node* %"*p", null
  br i1 %NQ, label %while0.then, label %endloop

while0.then:                                      ; preds = %while0
  %"*p2" = load %Node*, %Node** %p, align 8
  %"*p.value" = getelementptr inbounds %Node, %Node* %"*p2", i32 0, i32 0
  %"$*p.value" = load i32, i32* %"*p.value", align 4
  %"$sum" = load i32, i32* %sum, align 4
  %ADD = add i32 %"$sum", %"$*p.value"
  store i32 %ADD, i32* %sum, align 4
  %"*p3" = load %Node*, %Node** %p, align 8
  %"*p.next" = getelementptr inbounds %Node, %Node* %"*p3", i32 0, i32 1
  %"$*p.next" = load %Node*, %Node** %"*p.next", align 8
  store %Node* %"$*p.next", %Node** %p, align 8
  br label %while0

endloop:                                          ; preds = %while0
  ret i32 0
}
```

## 087 — program: linked list walked through ref attributes

```llvm
%Node = type { i32, %Node* }

define i32 @main() {
entry:
  %c = alloca %Node, align 8
  %b = alloca %Node, align 8
  %a = alloca %Node, align 8
  %sum = alloca i32, align 4
  %p = alloca %Node*, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %c.value = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  store i32 3, i32* %c.value, align 4
  %c.next = getelementptr inbounds %Node, %Node* %c, i32 0, i32 1
  store %Node* null, %Node** %c.next, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  store i32 2, i32* %b.value, align 4
  %b.next = getelementptr inbounds %Node, %Node* %b, i32 0, i32 1
  store %Node* %c, %Node** %b.next, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  %a.value = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 1, i32* %a.value, align 4
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  store i32 0, i32* %sum, align 4
  store %Node* %a, %Node** %p, align 8
  br label %while0

while0:                                           ; preds = %while0.then, %entry
  %"*p" = load %Node*, %Node** %p, align 8
  %NQ = icmp ne %Node* %"*p", null
  br i1 %NQ, label %while0.then, label %endloop

while0.then:                                      ; preds = %while0
  %"*p1" = load %Node*, %Node** %p, align 8
  %"*p.value" = getelementptr inbounds %Node, %Node* %"*p1", i32 0, i32 0
  %"$*p.value" = load i32, i32* %"*p.value", align 4
  %"$sum" = load i32, i32* %sum, align 4
  %ADD = add i32 %"$sum", %"$*p.value"
  store i32 %ADD, i32* %sum, align 4
  %"*p2" = load %Node*, %Node** %p, align 8
  %"*p.next" = getelementptr inbounds %Node, %Node* %"*p2", i32 0, i32 1
  %"$*p.next" = load %Node*, %Node** %"*p.next", align 8
  store %Node* %"$*p.next", %Node** %p, align 8
  br label %while0

endloop:                                          ; preds = %while0
  %a.next3 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next" = load %Node*, %Node** %a.next3, align 8
  %"*a.next.next" = getelementptr inbounds %Node, %Node* %"*a.next", i32 0, i32 1
  %"**a.next.next" = load %Node*, %Node** %"*a.next.next", align 8
  %"**a.next.next.value" = getelementptr inbounds %Node, %Node* %"**a.next.next", i32 0, i32 0
  %"$**a.next.next.value" = load i32, i32* %"**a.next.next.value", align 4
  %MUL = mul i32 %"$**a.next.next.value", 10
  %"$sum4" = load i32, i32* %sum, align 4
  %ADD5 = add i32 %"$sum4", %MUL
  ret i32 %ADD5
}
```

## 097 — method: wrong argument count to a method

```stderr
error: 'Room' has no method 'climb' that takes ()
at test.ura:12:7
   |
12 |     r.climb()
   |       ^^^^^
help: 'climb' takes (i32)
error: aborting due to 1 error
1
```

## 104 — struct: a struct declared inside a loop body

```llvm
%"Array<i8>" = type { i8*, i32, i32 }
%String = type { i8*, i32, i32 }
%Range = type { i32, i32, i32 }
%Tick = type { i32 }

@str = private unnamed_addr constant [4 x i8] c"ok\0A\00", align 1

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

define %Range @Range.create(i32 %0, i32 %1) {
entry:
  %start = alloca i32, align 4
  %stop = alloca i32, align 4
  %r = alloca %Range, align 8
  store i32 %0, i32* %start, align 4
  store i32 %1, i32* %stop, align 4
  %"$start" = load i32, i32* %start, align 4
  %"$stop" = load i32, i32* %stop, align 4
  %2 = insertvalue %Range zeroinitializer, i32 %"$start", 0
  %3 = insertvalue %Range %2, i32 %"$stop", 1
  %4 = insertvalue %Range %3, i32 1, 2
  store %Range %4, %Range* %r, align 4
  br label %if6

if6:                                              ; preds = %entry
  %"$stop1" = load i32, i32* %stop, align 4
  %"$start2" = load i32, i32* %start, align 4
  %LT = icmp slt i32 %"$stop1", %"$start2"
  br i1 %LT, label %if6.then, label %endif

if6.then:                                         ; preds = %if6
  %r.step = getelementptr inbounds %Range, %Range* %r, i32 0, i32 2
  store i32 -1, i32* %r.step, align 4
  br label %endif

endif:                                            ; preds = %if6.then, %if6
  %"$r" = load %Range, %Range* %r, align 4
  ret %Range %"$r"
}

define i1 @Range.in(%Range* %0, i32* %1, i32* %2) {
entry:
  %range = alloca %Range*, align 8
  %i = alloca i32*, align 8
  %x = alloca i32*, align 8
  %done = alloca i1, align 1
  store %Range* %0, %Range** %range, align 8
  store i32* %1, i32** %i, align 8
  store i32* %2, i32** %x, align 8
  %"*x" = load i32*, i32** %x, align 8
  %"*range" = load %Range*, %Range** %range, align 8
  %"*range.start" = getelementptr inbounds %Range, %Range* %"*range", i32 0, i32 0
  %"*i" = load i32*, i32** %i, align 8
  %"*range1" = load %Range*, %Range** %range, align 8
  %"*range.step" = getelementptr inbounds %Range, %Range* %"*range1", i32 0, i32 2
  %"$*i" = load i32, i32* %"*i", align 4
  %"$*range.step" = load i32, i32* %"*range.step", align 4
  %MUL = mul i32 %"$*i", %"$*range.step"
  %"$*range.start" = load i32, i32* %"*range.start", align 4
  %ADD = add i32 %"$*range.start", %MUL
  store i32 %ADD, i32* %"*x", align 4
  %"*range2" = load %Range*, %Range** %range, align 8
  %"*range.step3" = getelementptr inbounds %Range, %Range* %"*range2", i32 0, i32 2
  %"$*range.step4" = load i32, i32* %"*range.step3", align 4
  %GT = icmp sgt i32 %"$*range.step4", 0
  %"*x5" = load i32*, i32** %x, align 8
  %"*range6" = load %Range*, %Range** %range, align 8
  %"*range.stop" = getelementptr inbounds %Range, %Range* %"*range6", i32 0, i32 1
  %"$*x" = load i32, i32* %"*x5", align 4
  %"$*range.stop" = load i32, i32* %"*range.stop", align 4
  %GE = icmp sge i32 %"$*x", %"$*range.stop"
  %AND = and i1 %GT, %GE
  %"*range7" = load %Range*, %Range** %range, align 8
  %"*range.step8" = getelementptr inbounds %Range, %Range* %"*range7", i32 0, i32 2
  %"$*range.step9" = load i32, i32* %"*range.step8", align 4
  %LT = icmp slt i32 %"$*range.step9", 0
  %"*x10" = load i32*, i32** %x, align 8
  %"*range11" = load %Range*, %Range** %range, align 8
  %"*range.stop12" = getelementptr inbounds %Range, %Range* %"*range11", i32 0, i32 1
  %"$*x13" = load i32, i32* %"*x10", align 4
  %"$*range.stop14" = load i32, i32* %"*range.stop12", align 4
  %LE = icmp sle i32 %"$*x13", %"$*range.stop14"
  %AND15 = and i1 %LT, %LE
  %OR = or i1 %AND, %AND15
  store i1 %OR, i1* %done, align 1
  br label %if7

if7:                                              ; preds = %entry
  %"$done" = load i1, i1* %done, align 1
  br i1 %"$done", label %if7.then, label %endif

if7.then:                                         ; preds = %if7
  ret i1 false

endif:                                            ; preds = %if7
  %"*i16" = load i32*, i32** %i, align 8
  %"$*i17" = load i32, i32* %"*i16", align 4
  %ADD18 = add i32 %"$*i17", 1
  store i32 %ADD18, i32* %"*i16", align 4
  ret i1 true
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

define i32 @main() {
entry:
  %tmp = alloca %Range, align 8
  %i = alloca i32, align 4
  %i1 = alloca i32, align 4
  %t = alloca %Tick, align 8
  %call.Range.create = call %Range @Range.create(i32 0, i32 2)
  store %Range %call.Range.create, %Range* %tmp, align 4
  store i32 0, i32* %i, align 4
  store i32 0, i32* %i1, align 4
  br label %while8

while8:                                           ; preds = %while8.then, %entry
  %call.Range.in = call i1 @Range.in(%Range* %tmp, i32* %i, i32* %i1)
  br i1 %call.Range.in, label %while8.then, label %endloop

while8.then:                                      ; preds = %while8
  store %Tick zeroinitializer, %Tick* %t, align 4
  br label %while8

endloop:                                          ; preds = %while8
  call void @"io::out"(%String { i8* getelementptr inbounds ([4 x i8], [4 x i8]* @str, i32 0, i32 0), i32 3, i32 0 })
  ret i32 0
}

declare i8* @calloc(i64, i64)

declare i8* @memcpy(i8*, i8*, i64)

declare void @free(i8*)
```

## 117 — struct: bind, read and write through a 'ref?' field

```llvm
%"Array<i8>" = type { i8*, i32, i32 }
%String = type { i8*, i32, i32 }
%Node = type { i32, %Node* }

@str = private unnamed_addr constant [10 x i8] c"%d %d %d\0A\00", align 1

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

define i32 @main() {
entry:
  %a = alloca %Node, align 8
  %b = alloca %Node, align 8
  %c = alloca %Node, align 8
  %format.size = alloca i32, align 4
  %format.text = alloca i8*, align 8
  store %Node zeroinitializer, %Node* %a, align 8
  store %Node zeroinitializer, %Node* %b, align 8
  store %Node zeroinitializer, %Node* %c, align 8
  %a.value = getelementptr inbounds %Node, %Node* %a, i32 0, i32 0
  store i32 1, i32* %a.value, align 4
  %b.value = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  store i32 2, i32* %b.value, align 4
  %c.value = getelementptr inbounds %Node, %Node* %c, i32 0, i32 0
  store i32 3, i32* %c.value, align 4
  %a.next = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  store %Node* %b, %Node** %a.next, align 8
  %b.next = getelementptr inbounds %Node, %Node* %b, i32 0, i32 1
  store %Node* %c, %Node** %b.next, align 8
  %a.next1 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next" = load %Node*, %Node** %a.next1, align 8
  %"*a.next.value" = getelementptr inbounds %Node, %Node* %"*a.next", i32 0, i32 0
  store i32 20, i32* %"*a.next.value", align 4
  %a.next2 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next3" = load %Node*, %Node** %a.next2, align 8
  %"*a.next.value4" = getelementptr inbounds %Node, %Node* %"*a.next3", i32 0, i32 0
  %a.next5 = getelementptr inbounds %Node, %Node* %a, i32 0, i32 1
  %"*a.next6" = load %Node*, %Node** %a.next5, align 8
  %"*a.next.next" = getelementptr inbounds %Node, %Node* %"*a.next6", i32 0, i32 1
  %"**a.next.next" = load %Node*, %Node** %"*a.next.next", align 8
  %"**a.next.next.value" = getelementptr inbounds %Node, %Node* %"**a.next.next", i32 0, i32 0
  %b.value7 = getelementptr inbounds %Node, %Node* %b, i32 0, i32 0
  %"$*a.next.value" = load i32, i32* %"*a.next.value4", align 4
  %"$**a.next.next.value" = load i32, i32* %"**a.next.next.value", align 4
  %"$b.value" = load i32, i32* %b.value7, align 4
  %call.snprintf = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$*a.next.value", i32 %"$**a.next.next.value", i32 %"$b.value")
  store i32 %call.snprintf, i32* %format.size, align 4
  %"$format.size" = load i32, i32* %format.size, align 4
  %ADD = add i32 %"$format.size", 1
  %AS = sext i32 %ADD to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc, i8** %format.text, align 8
  %"$format.text" = load i8*, i8** %format.text, align 8
  %call.snprintf8 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text", i64 %AS, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$*a.next.value", i32 %"$**a.next.next.value", i32 %"$b.value")
  %"$format.size9" = load i32, i32* %format.size, align 4
  %ADD10 = add i32 %"$format.size9", 1
  %"$format.text11" = load i8*, i8** %format.text, align 8
  %"$format.size12" = load i32, i32* %format.size, align 4
  %0 = insertvalue %String zeroinitializer, i8* %"$format.text11", 0
  %1 = insertvalue %String %0, i32 %"$format.size12", 1
  %2 = insertvalue %String %1, i32 %ADD10, 2
  call void @"io::out"(%String %2)
  ret i32 0
}

declare i8* @calloc(i64, i64)

declare i8* @memcpy(i8*, i8*, i64)

declare void @free(i8*)

declare i32 @snprintf(i8*, i64, i8*, ...)
```

## 122 — struct: a field declared twice

```stderr
error: 'hp' is already declared, on line 6
at test.ura:7:5
  |
7 |     hp   i32
  |     ^^
error: aborting due to 1 error
1
```

## 123 — struct: a field whose type does not exist

```stderr
error: unknown symbol 'Room'
at test.ura:5:11
  |
5 |     entry Room
  |           ^^^^
error: aborting due to 1 error
1
```

## 124 — struct: a struct that contains itself by value

```stderr
error: struct 'Node' can't contain itself
at test.ura:6:11
  |
6 |     next  Node
  |           ^^^^
help: use a ref: '&Node'
error: aborting due to 1 error
1
```

## 125 — struct: two structs that contain each other by value

```stderr
error: struct 'A' can't contain itself
at test.ura:5:7
  |
5 |     b B
  |       ^
help: use a ref: '&B'
error: aborting due to 1 error
1
```

## 126 — struct: a variable of a type that was never declared

```stderr
error: unknown symbol 'Player'
at test.ura:5:7
  |
5 |     p Player
  |       ^^^^^^
error: aborting due to 1 error
1
```

## 127 — struct: reading a field the struct does not have

```stderr
error: 'Player' has no attribute 'nope'
at test.ura:10:18
   |
10 |     io::out($"{p.nope}")
   |                  ^^^^
help: Player has: name, hp
error: aborting due to 1 error
1
```

## 128 — struct: reading a field from a scalar

```stderr
error: 'x' is 'i32', not a struct
at test.ura:6:16
  |
6 |     io::out($"{x.foo}")
  |                ^
error: aborting due to 1 error
1
```

## 131 — struct: a struct declared twice in the same scope

```stderr
error: struct 'Player' is already declared, on line 4
at test.ura:7:8
  |
7 | struct Player:
  |        ^^^^^^
error: aborting due to 1 error
1
```

## 132 — struct: a method and a field chain called on a ref? field

```llvm
%"Array<i8>" = type { i8*, i32, i32 }
%String = type { i8*, i32, i32 }
%Item = type { i32, %Item* }

@str = private unnamed_addr constant [10 x i8] c"worth %d\0A\00", align 1
@str.1 = private unnamed_addr constant [18 x i8] c"chained field %d\0A\00", align 1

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

define %Item @Item.create(i32 %0) {
entry:
  %w = alloca i32, align 4
  %it = alloca %Item, align 8
  store i32 %0, i32* %w, align 4
  store %Item zeroinitializer, %Item* %it, align 8
  %it.worth = getelementptr inbounds %Item, %Item* %it, i32 0, i32 0
  %"$w" = load i32, i32* %w, align 4
  store i32 %"$w", i32* %it.worth, align 4
  %"$it" = load %Item, %Item* %it, align 8
  ret %Item %"$it"
}

define void @Item.show(%Item* %0) {
entry:
  %self = alloca %Item*, align 8
  %format.size = alloca i32, align 4
  %format.text = alloca i8*, align 8
  store %Item* %0, %Item** %self, align 8
  %"*self" = load %Item*, %Item** %self, align 8
  %"*self.worth" = getelementptr inbounds %Item, %Item* %"*self", i32 0, i32 0
  %"$*self.worth" = load i32, i32* %"*self.worth", align 4
  %call.snprintf = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$*self.worth")
  store i32 %call.snprintf, i32* %format.size, align 4
  %"$format.size" = load i32, i32* %format.size, align 4
  %ADD = add i32 %"$format.size", 1
  %AS = sext i32 %ADD to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc, i8** %format.text, align 8
  %"$format.text" = load i8*, i8** %format.text, align 8
  %call.snprintf1 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text", i64 %AS, i8* getelementptr inbounds ([10 x i8], [10 x i8]* @str, i32 0, i32 0), i32 %"$*self.worth")
  %"$format.size2" = load i32, i32* %format.size, align 4
  %ADD3 = add i32 %"$format.size2", 1
  %"$format.text4" = load i8*, i8** %format.text, align 8
  %"$format.size5" = load i32, i32* %format.size, align 4
  %1 = insertvalue %String zeroinitializer, i8* %"$format.text4", 0
  %2 = insertvalue %String %1, i32 %"$format.size5", 1
  %3 = insertvalue %String %2, i32 %ADD3, 2
  call void @"io::out"(%String %3)
  ret void
}

define i32 @main() {
entry:
  %head = alloca %Item, align 8
  %mid = alloca %Item, align 8
  %tail = alloca %Item, align 8
  %format.size = alloca i32, align 4
  %format.text = alloca i8*, align 8
  %call.Item.create = call %Item @Item.create(i32 5)
  store %Item %call.Item.create, %Item* %head, align 8
  %call.Item.create1 = call %Item @Item.create(i32 7)
  store %Item %call.Item.create1, %Item* %mid, align 8
  %call.Item.create2 = call %Item @Item.create(i32 9)
  store %Item %call.Item.create2, %Item* %tail, align 8
  %head.next = getelementptr inbounds %Item, %Item* %head, i32 0, i32 1
  store %Item* %mid, %Item** %head.next, align 8
  %mid.next = getelementptr inbounds %Item, %Item* %mid, i32 0, i32 1
  store %Item* %tail, %Item** %mid.next, align 8
  call void @Item.show(%Item* %head)
  %head.next3 = getelementptr inbounds %Item, %Item* %head, i32 0, i32 1
  %"*head.next" = load %Item*, %Item** %head.next3, align 8
  call void @Item.show(%Item* %"*head.next")
  %head.next4 = getelementptr inbounds %Item, %Item* %head, i32 0, i32 1
  %"*head.next5" = load %Item*, %Item** %head.next4, align 8
  %"*head.next.next" = getelementptr inbounds %Item, %Item* %"*head.next5", i32 0, i32 1
  %"**head.next.next" = load %Item*, %Item** %"*head.next.next", align 8
  call void @Item.show(%Item* %"**head.next.next")
  %head.next6 = getelementptr inbounds %Item, %Item* %head, i32 0, i32 1
  %"*head.next7" = load %Item*, %Item** %head.next6, align 8
  %"*head.next.next8" = getelementptr inbounds %Item, %Item* %"*head.next7", i32 0, i32 1
  %"**head.next.next9" = load %Item*, %Item** %"*head.next.next8", align 8
  %"**head.next.next.worth" = getelementptr inbounds %Item, %Item* %"**head.next.next9", i32 0, i32 0
  %"$**head.next.next.worth" = load i32, i32* %"**head.next.next.worth", align 4
  %call.snprintf = call i32 (i8*, i64, i8*, ...) @snprintf(i8* null, i64 0, i8* getelementptr inbounds ([18 x i8], [18 x i8]* @str.1, i32 0, i32 0), i32 %"$**head.next.next.worth")
  store i32 %call.snprintf, i32* %format.size, align 4
  %"$format.size" = load i32, i32* %format.size, align 4
  %ADD = add i32 %"$format.size", 1
  %AS = sext i32 %ADD to i64
  %call.calloc = call i8* @calloc(i64 %AS, i64 sext (i32 ptrtoint (i8* getelementptr (i8, i8* null, i32 1) to i32) to i64))
  store i8* %call.calloc, i8** %format.text, align 8
  %"$format.text" = load i8*, i8** %format.text, align 8
  %call.snprintf10 = call i32 (i8*, i64, i8*, ...) @snprintf(i8* %"$format.text", i64 %AS, i8* getelementptr inbounds ([18 x i8], [18 x i8]* @str.1, i32 0, i32 0), i32 %"$**head.next.next.worth")
  %"$format.size11" = load i32, i32* %format.size, align 4
  %ADD12 = add i32 %"$format.size11", 1
  %"$format.text13" = load i8*, i8** %format.text, align 8
  %"$format.size14" = load i32, i32* %format.size, align 4
  %0 = insertvalue %String zeroinitializer, i8* %"$format.text13", 0
  %1 = insertvalue %String %0, i32 %"$format.size14", 1
  %2 = insertvalue %String %1, i32 %ADD12, 2
  call void @"io::out"(%String %2)
  ret i32 0
}

declare i8* @calloc(i64, i64)

declare i8* @memcpy(i8*, i8*, i64)

declare void @free(i8*)

declare i32 @snprintf(i8*, i64, i8*, ...)
```

## 133 — struct: struct redefinition

```stderr
error: struct 'Point' is already declared, on line 5
at test.ura:9:8
  |
9 | struct Point:
  |        ^^^^^
error: aborting due to 1 error
1
```

