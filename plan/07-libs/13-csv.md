# CSV

Local `~/.ura/deps/csv@0.0.1` uses `csv::parse(file)` and `csv::date({y, m, d})`.

## Decision, 2026-12-28: parse a File

`csv::parse` already takes text. It also takes a `File`.

```ura
use "@/core"
use "@/csv"

file File = match File::open("prices.csv", "r"):
            case fail(why): io::fatal(why)
            case ok(got): got

table Table = match csv::parse(file):
              case fail(why): io::fatal(why)
              case ok(got): got
```

The file destructor runs when `file` leaves the scope. See [15-clean.md](15-clean.md).

```text
csv::parse(text)         Promise<Table>
csv::parse(text, sep)    Promise<Table>
csv::parse(file)         read the file, then parse
csv::parse(file, sep)    same, with `;` or `,`
```

`parse(file)` calls `readfull`, then decodes like `csv::read`, then parses. A CSV file can be Latin-1.

`Table` moves into `mod csv`. If orm is also used, the app writes `type Table = Orm::Table`. See [04-names.md](04-names.md).

## Decision, 2026-12-28: rest of csv

Keep the current shape. `parse` stays the main call. `read` stays for raw bytes. `number` and `datetime` stay.

`csv::date` takes text from a cell, or an unnamed struct with short or long names.

```ura
use "@/core"
use "@/csv"

text String = "Name;Price;When\nNotebook;12,50;23/1/26\n"
table Table = match csv::parse(text):
              case fail(why): io::fatal(why)
              case ok(got): got

io::out(table.cell(0, "Name").chars())
io::out(csv::number(table.cell(0, "Price")).chars())
io::out(csv::date(table.cell(0, "When")).chars())
io::out(csv::date({y: 26, m: 1, d: 23}).chars())
io::out(csv::date({year: 26, month: 1, day: 23}).chars())
```

```text
csv::parse(text)         delimiter from the header
csv::parse(text, sep)
csv::read(bytes)         UTF-8 or Latin-1, then parse
table.cell(row, name)
csv::number(text)
csv::date(text)
csv::date({y, m, d})
csv::date({year, month, day})
csv::datetime(text)
```

All three `date` forms write `2026-01-23`. A two-digit year becomes `2000 + year`, same as today.
