# Short type names

The C compiler reports a short-name clash. Library short names still wait on the library pass.

`Http::Client` and `Docker::Container` are the real types. The module path makes app code look long.

`DockerContainer` is not a Ura name. Nested types use `::`.

HTTP today asks the app to shorten names by hand:

```ura
type Req = Http::Request
type Res = Http::Response
```

## Decision, 2026-12-28: short names

Keep the full names inside the library. The library ships short names for app code.

```ura
// http/_.ura
type Client = Http::Client
type Req = Http::Request
type Res = Http::Response

// docker/_.ura
type Container = Docker::Container
type Image = Docker::Image

// postgres/_.ura
type User = Postgres::User
```

App code:

```ura
use "@/http"
use "@/docker"

client Client = Client::new("127.0.0.1", 8080)
box Container = Container::new("ura-pg", "postgres:16")
img Image = Image::new("postgres:16")

app.get("/", req &Req) Res:
    return Res::ok().text("hi")
```

`use "@/http"` pastes those aliases into the app.

## Decision, 2026-12-28: clash

Each library keeps its own type names. The short name is the default when the app uses one package.

If two packages export the same short name, the app writes a longer alias once:

```ura
use "@/orm"
use "@/csv"

type Table = Orm::Table
```

```ura
use "@/core"
use "@/orm"

db Orm = Orm::new(Db::Driver::SQLITE, "app.db")
match db.connect():
    case fail(why): io::fatal(why)
    case ok():

slot Table = match db.table("slots", [
    {name: "id", kind: "serial", primary: True},
    {name: "label", kind: "text", need: True}
]):
    case fail(why): io::fatal(why)
    case ok(got): got

sheet csv::Table = match csv::parse("Name;Price\nNotebook;12,50\n"):
                   case fail(why): io::fatal(why)
                   case ok(got): got
```

The other package stays on the module path: `csv::Table`, `Postgres::User`, `Sqlite::User`, `Http::Status`.

There is no `SQL` library in this tree. The ORM type is `Orm::Table`.

`Table` moves into `mod csv`, so `csv::Table` exists.

## Decision, 2026-12-28: clash error

Two libraries with the same short name used to pick one. The compiler reports the clash when the app uses that name without choosing:

```text
error: 'Table' comes from both orm and csv
help: pick one, like: type Table = Orm::Table
```

A short name only reaches a file that writes `use "@/name"` itself. Library code uses the full module path, so `db` can load both `sqlite` and `postgres` without a clash.

## Implemented, 2026-12-31

Using `Table` after `use "@/orm"` and `use "@/csv"` reports `'Table' comes from both orm and csv`. `type Table = Orm::Table` picks one. A file that only uses `db` does not see those short names.

## Clash today

| Name | Where | App on a clash |
|---|---|---|
| `Table` | csv, orm | `type Table = Orm::Table` or `type Table = csv::Table` |
| `User` | sqlite, postgres, clickhouse, mongo, db | `type User = Postgres::User` |
| `Status` | core, http | core keeps `Status`; http stays `Http::Status` |

The default is still the short name. The long alias is only for a clash.

`DockCon` is too short. Prefer `Container`.

## Same rule

| Library | Full name | App name |
|---|---|---|
| http | `Http::Client` | `Client` |
| http | `Http::Request` | `Req` |
| http | `Http::Response` | `Res` |
| docker | `Docker::Container` | `Container` |
| docker | `Docker::Image` | `Image` |
| postgres | `Postgres::User` | `User` |
| clickhouse | `Clickhouse::User` | `User` |
| orm | `Orm::Table` | `Table` |
| db | `Db::Query` | `Query` |
| http | `Http::Reply` | `Reply` |
| csv | `csv::Table` | `Table` |
| test | `test::Kid` | `Kid` |
| llvm | `LLVM::Value` | `Value` |

`Login` stays inside the database libraries. App code does not need that type after the `new` / `user` / `connect` split. `Turn` stays inside `Ai`. See [12-ai.md](12-ai.md).
