# programs out

## 001 — packages: core, json and http serve a booking request

```stdout
201 {"name":"ada","seats":2}
400 {"error":"need name and seats"}
200 {"id":"7","view":"full"}
404 {"error":"no route"}
```
```stderr
```
```status
0
```

## 002 — macros: os, arch, lib and bin checks

```stdout
known os
known arch
pointer width matches
lib and bin found
missing lib and bin skipped
3
```
```stderr
```
```status
0
```

## 003 — specs: a stack machine with match and ?

```stdout
push 5
push 7
add
12
0
fail: stack is empty
```
```stderr
```
```status
0
```

## 004 — apps: a book shop through db and json

```stdout
3 books
dune 12
emma 8
{"left":2,"total":20}
```
```stderr
```
```status
0
```

