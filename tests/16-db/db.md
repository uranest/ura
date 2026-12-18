# 16-db

## index

- 001 — query: select sql shape
- 002 — query: insert update delete create sql
- 003 — query: empty cols becomes star
- 004 — query: unknown cmd yields empty sql
- 005 — execute: create insert select roundtrip
- 006 — execute: update then select
- 007 — execute: delete then select empty
- 008 — execute: many inserts order by
- 009 — execute: where filters rows
- 010 — execute: reopen and read again

---

## 001 — query: select sql shape

```ura
// stdout: select id, label from slots where taken = 0 order by id
// expect: 0
use "@/core"
use "@/db"

fn main() i32:
    q Query = {
        cmd: "select",
        table: "slots",
        cols: "id, label",
        where: "taken = 0",
        order: "id"
    }
    io::out($"{q.sql()}\n")
    return 0
```

---

## 002 — query: insert update delete create sql

```ura
// stdout: insert into t(a, b) values (1, 2)
// stdout: update t set b = 9 where a = 1
// stdout: delete from t where a = 1
// stdout: create table if not exists t(a integer, b integer)
// expect: 0
use "@/core"
use "@/db"

fn main() i32:
    a Query = {cmd: "insert", table: "t", cols: "a, b", values: "(1, 2)"}
    io::out($"{a.sql()}\n")
    b Query = {cmd: "update", table: "t", set: "b = 9", where: "a = 1"}
    io::out($"{b.sql()}\n")
    c Query = {cmd: "delete", table: "t", where: "a = 1"}
    io::out($"{c.sql()}\n")
    d Query = {cmd: "create", table: "t", body: "a integer, b integer"}
    io::out($"{d.sql()}\n")
    return 0
```

---

## 003 — query: empty cols becomes star

```ura
// stdout: select * from slots
// expect: 0
use "@/core"
use "@/db"

fn main() i32:
    q Query = {cmd: "select", table: "slots"}
    io::out($"{q.sql()}\n")
    return 0
```

---

## 004 — query: unknown cmd yields empty sql

```ura
// stdout: 0
// expect: 0
use "@/core"
use "@/db"

fn main() i32:
    q Query = {cmd: "upsert", table: "t"}
    io::out($"{q.sql().size}\n")
    return 0
```

---

## 005 — execute: create insert select roundtrip

```ura
// stdout: 2
// stdout: 10
// stdout: 20
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-005.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "t", body: "id integer primary key, n integer"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    match db.execute({cmd: "insert", table: "t", cols: "n", values: "(10), (20)"}):
        case fail(_):
            return 5
        case pending():
            return 6
        case ok(_):
    match db.execute({cmd: "select", table: "t", cols: "n", order: "n"}):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(rows):
            io::out($"{rows.size()}\n")
            io::out($"{rows[0][0]}\n")
            io::out($"{rows[1][0]}\n")
    db.shutdown()
    return 0
```

---

## 006 — execute: update then select

```ura
// stdout: 99
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-006.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "t", body: "id integer primary key, n integer"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    match db.execute({cmd: "insert", table: "t", cols: "id, n", values: "(1, 5)"}):
        case fail(_):
            return 5
        case pending():
            return 6
        case ok(_):
    match db.execute({cmd: "update", table: "t", set: "n = 99", where: "id = 1"}):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(_):
    match db.execute({cmd: "select", table: "t", cols: "n", where: "id = 1"}):
        case fail(_):
            return 9
        case pending():
            return 10
        case ok(rows):
            io::out($"{rows[0][0]}\n")
    db.shutdown()
    return 0
```

---

## 007 — execute: delete then select empty

```ura
// stdout: 0
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-007.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "t", body: "id integer primary key"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    match db.execute({cmd: "insert", table: "t", cols: "id", values: "(1), (2)"}):
        case fail(_):
            return 5
        case pending():
            return 6
        case ok(_):
    match db.execute({cmd: "delete", table: "t", where: "id > 0"}):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(_):
    match db.execute({cmd: "select", table: "t", cols: "id"}):
        case fail(_):
            return 9
        case pending():
            return 10
        case ok(rows):
            io::out($"{rows.size()}\n")
    db.shutdown()
    return 0
```

---

## 008 — execute: many inserts order by

```ura
// stdout: ok
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-008.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "t", body: "n integer"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    i i32 = 50
    while i > 0:
        q Query = {cmd: "insert", table: "t", cols: "n", values: $"({i})"}
        match db.execute(q):
            case fail(_):
                return 5
            case pending():
                return 6
            case ok(_):
        i -= 1
    match db.execute({cmd: "select", table: "t", cols: "n", order: "n"}):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(rows):
            if rows.size() != 50:
                return 9
            i = 0
            while i < 50:
                want String = $"{i + 1}"
                if rows[i][0] != want:
                    return 10
                i += 1
    db.shutdown()
    io::out("ok\n")
    return 0
```

---

## 009 — execute: where filters rows

```ura
// stdout: 2
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-009.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "slots", body: "id integer, taken integer"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    match db.execute({cmd: "insert", table: "slots", cols: "id, taken", values: "(1, 0), (2, 1), (3, 0), (4, 1)"}):
        case fail(_):
            return 5
        case pending():
            return 6
        case ok(_):
    match db.execute({cmd: "select", table: "slots", cols: "id", where: "taken = 0", order: "id"}):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(rows):
            io::out($"{rows.size()}\n")
            if rows.size() != 2:
                return 9
            if rows[0][0] != String::create("1"):
                return 10
            if rows[1][0] != String::create("3"):
                return 11
    db.shutdown()
    return 0
```

---

## 010 — execute: reopen and read again

```ura
// stdout: 42
// expect: 0
// leaks: ok
use "@/core"
use "@/db"

fn main() i32:
    db Db = Db::create(Driver::SQLITE)
    match db.connect("agg-010.db"):
        case fail(_):
            return 1
        case pending():
            return 2
        case ok(_):
    match db.execute({cmd: "create", table: "t", body: "n integer"}):
        case fail(_):
            return 3
        case pending():
            return 4
        case ok(_):
    match db.execute({cmd: "insert", table: "t", cols: "n", values: "(42)"}):
        case fail(_):
            return 5
        case pending():
            return 6
        case ok(_):
    db.shutdown()

    db2 Db = Db::create(Driver::SQLITE)
    match db2.connect("agg-010.db"):
        case fail(_):
            return 7
        case pending():
            return 8
        case ok(_):
    match db2.execute({cmd: "select", table: "t", cols: "n"}):
        case fail(_):
            return 9
        case pending():
            return 10
        case ok(rows):
            io::out($"{rows[0][0]}\n")
    db2.shutdown()
    return 0
```

