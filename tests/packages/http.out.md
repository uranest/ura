# http out

## 001 — response: status text html json mime

```stdout
200 text/plain; charset=utf-8 hi
201 text/html; charset=utf-8 <p>x</p>
200 application/json; charset=utf-8 {}
```
```stderr
```
```status
0
```

## 002 — response: wire bytes shape 200/404/302

```stdout
ok
```
```stderr
```
```status
0
```

## 003 — request: parse GET with query and body

```stdout
GET /hi?x=1 HTTP/1.1 body
```
```stderr
```
```status
0
```

## 004 — request: parse POST body after headers

```stdout
POST /book name=ada
```
```stderr
```
```status
0
```

## 005 — request: reject bad request line

```stdout
fail
```
```stderr
```
```status
0
```

## 006 — router: find exact and strip query

```stdout
0 1 -1
```
```stderr
```
```status
0
```

## 007 — router: method mismatch is miss

```stdout
0 -1 1
```
```stderr
```
```status
0
```

## 008 — router: mount merges one or more routers

```stdout
0 1 2 3
```
```stderr
```
```status
0
```

## 009 — router: many routes last wins index

```stdout
ok
```
```stderr
```
```status
0
```

## 010 — response: large body content-length

```stdout
ok
```
```stderr
```
```status
0
```

## 011 — request: parse versions and paths stress

```stdout
ok
```
```stderr
```
```status
0
```

## 012 — router: adversarial path catalog

```stdout
ok
```
```stderr
```
```status
0
```

