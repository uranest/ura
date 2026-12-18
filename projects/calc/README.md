<h1 align="center">ura calc</h1>

<p align="center">
  expressions in the dark · empty line closes the page
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ura-0.0.1-2F74E8" alt="ura 0.0.1">
  <img src="https://img.shields.io/badge/deps-core-555" alt="deps">
  <img src="https://img.shields.io/badge/specs-Promise-2F74E8" alt="Promise">
</p>

```
┌─────────────────────────────┐
│  ura calc                   │
│  type an expression.        │
│  empty line closes the page │
└─────────────────────────────┘
> 1+2*3
┌ calculate  1+2*3
│ ast
│ op: +
│ ├─ 1
│ └─ op: *
│    ├─ 2
│    └─ 3
└ result: 7
```

## Run

```
ura install
ura main.ura
./main
```

## Inside

| piece | what |
|---|---|
| `@heap` | arena for parser nodes |
| `Array.reserve` | room for the AST |
| `Promise` | eval ok / fail |
| comic panel | night-page I/O |
