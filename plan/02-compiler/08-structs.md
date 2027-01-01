# Unnamed struct params

The C compiler picks the overload whose fields match the call.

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

## Implemented, 2026-12-31

A call like `date({year: 26, month: 1, day: 23})` picks `date({year, month, day})`. The same pick works for methods, for `date(text)` next to `date({y, m, d})`, and when field types differ. A call that fits two unnamed overloads reports `'date' is ambiguous`. Named struct overloads still take the first fit.
