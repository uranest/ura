# Now

Stopped on 2027-01-01. This note is the current tree, not a new design.

## In the C compiler

| Piece | State |
|---|---|
| Packs | `...args T` becomes `args T[]`. Untyped `...args` becomes `Any[]`. The callee gets a hidden length. `for x in args` walks the pack. `args.size` is that length. A pack fills a list param of the same item type. `Array.push(...args T)` and `String.push(...args char)`. |
| Spec operators | Specs look up ordinary operators the same way structs do: `+`, `==`, `$`, `[]`, `+=`, `[]=`, `in`. |
| `operator ?` | Still rejected. Unwrap is not an operator. |
| `operator clean` | One `&Struct`, returns nothing or `Status`. |
| Match | Integers, enums, specs, and structs with `operator ==`. |
| Infix `?` | Spec fallback. First case is the miss. |
| Postfix `?` | Not implemented. See [10-question.md](10-question.md). |

Language tests `197`–`206` cover spec operators.

```ura
spec Pair:
    both(x i32, y i32)

operator + (left &Pair, right &Pair) Pair:
    match left:
        case both(x, y):
            match right:
                case both(a, b):
                    return Pair::both(x + a, y + b)
    return Pair::both(0, 0)
```

## Still open

Value match cannot use `io::fatal` yet:

```ura
n i32 = match Promise<i32>::ok(3):
        case fail(why): io::fatal(why)
        case pending(): io::fatal("pending")
        case ok(got):   got
```

`io::fatal` ends in proto `cstd::exit`. `leaves()` only walks Ura functions. Proto `exit` is `void`. Hardcoding `exit`/`abort` was rejected. `never` was rejected and removed.

## Design, not implemented

Keep `spec`. `match` works for every spec. Ordinary spec operators are in. Postfix `?` stays planning: one keep case on the spec, other cases return, no hardcoded `fail`. Core still returns `Promise` / `Status` with `pending`. Result migration was not started.
