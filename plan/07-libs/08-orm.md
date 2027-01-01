# ORM

Local `~/.ura/deps/orm@0.0.1` uses `new` then `connect`, and `db.table(name, cols)`.

## Decision, 2026-12-28

`Orm` follows `Db`: `new`, then `connect`. The destructor ends it. Tables use unnamed structs. `db.table` both creates and looks up.

```ura
use "@/core"
use "@/orm"

db Orm = Orm::new(Db::Driver::SQLITE, "app.db")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

slot Table = match db.table("slots", [
    {name: "id", kind: "serial", primary: True},
    {name: "label", kind: "text", need: True},
    {name: "taken", kind: "flag", fallback: "0"}
]):
    case fail(why): io::fatal(why)
    case ok(got): got

match db.migrate():
    case fail(why): io::fatal(why)
    case ok():

same Table = db.table("slots")
```

```text
Orm::new(driver, path)        sqlite
Orm::new(driver, name, host, port)   postgres
db.user(name, password)       postgres account
db.connect()                  go live, same as Db
db.table(name, cols)          create and register
db.table(name)                read a table already there
db.migrate()
```

The orm destructor runs when `db` leaves the scope. See [15-clean.md](15-clean.md).

A foreign key sits on the same column struct:

```ura
{name: "user_id", kind: "int", need: True, table: "users", key: "id"}
```

`open` becomes `connect`. `Table::named`, `.col()`, and `db.add` go away. `Table` comes from the library. If csv is also used, the app writes `type Table = Orm::Table`. See [04-names.md](04-names.md).
