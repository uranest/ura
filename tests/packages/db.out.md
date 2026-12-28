# db out

## 001 — query: select sql shape

```stdout
select id, label from slots where taken = 0 order by id
```
```stderr
```
```status
0
```

## 002 — query: insert update delete create sql

```stdout
insert into t(a, b) values (1, 2)
update t set b = 9 where a = 1
delete from t where a = 1
create table if not exists t(a integer, b integer)
```
```stderr
```
```status
0
```

## 003 — query: empty cols becomes star

```stdout
select * from slots
```
```stderr
```
```status
0
```

## 004 — query: unknown cmd yields empty sql

```stdout
0
```
```stderr
```
```status
0
```

## 005 — execute: create insert select roundtrip

```stdout
2
10
20
```
```stderr
```
```status
0
```

## 006 — execute: update then select

```stdout
99
```
```stderr
```
```status
0
```

## 007 — execute: delete then select empty

```stdout
0
```
```stderr
```
```status
0
```

## 008 — execute: many inserts order by

```stdout
ok
```
```stderr
```
```status
0
```

## 009 — execute: where filters rows

```stdout
2
```
```stderr
```
```status
0
```

## 010 — execute: reopen and read again

```stdout
42
```
```stderr
```
```status
0
```

