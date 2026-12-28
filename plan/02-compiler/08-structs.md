# Unnamed struct params

Still planning. No compiler code changes until this is implemented.

## Decision, 2026-12-28: overloads

Two functions with the same name can take different unnamed structs. The compiler picks the one whose fields match the call.

```ura
fn date(d {y i32, m i32, d i32}) String:
    ...

fn date(d {year i32, month i32, day i32}) String:
    ...

date({y: 26, m: 1, d: 23})
date({year: 26, month: 1, day: 23})
```

Today the second call fails with `'{y i32, m i32, d i32}' has no attribute 'year'`.

If more than one function matches, the compiler reports the call as ambiguous.

Used by `csv::date` and `mind.open`.
