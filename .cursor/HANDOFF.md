# Ura project handoff

Read this first on a new machine or a new Cursor session. It is the saved state of the compiler, libraries, apps, benches, and unfinished work as of 21 December 2026.

The owner is Mohammed Hrima (`mohammedhrima`, `mohammedxhrima@gmail.com`). Commit with that identity. Never use a Cursor, agent, bot, or `noreply` email.

## What this repo is

`ura-lang` is the Ura compiler. Ura is a compiled, statically typed language. Indentation instead of braces. Native code through LLVM 12.

- Compiler sources: `src/c/` (`main.c`, `header.h`, `assert.c`)
- Rewrite in progress: `src/ura/`
- Tests: `tests/`
- Build: `lua config/main.lua build` or `make`
- Binary after build: `bin/ura`
- Default compile of apps for benches used `--O2`
- AddressSanitizer in `config/tools/build.lua` is currently **off**. Turn `ENABLE_SANITIZER` back on to hunt compiler bugs. When sanitizer is off, the compiler build uses `-O2`.

Libraries do **not** live in this repo. They live in `~/.ura/deps/<name>@0.0.1` and are cloned from `https://github.com/uranest/<name>`. Apps live in `projects/apps/`, which is gitignored here because each app has its own GitHub repo.

There is no `math` package. `libm` lives in cstd (`cstd::sin`, `cstd::sqrt`, `cstd::PI`). GitHub `uranest/math` does not exist.

`ura install` links `@/` inside a project to those deps.

## Setup on another PC

1. Clone `git@github.com:mohammedhrima/ura-lang.git` and check out `dev`.
2. `origin` is `mohammedhrima/ura-lang`. `uranest` is `uranest/ura`. Both `dev` tips should match after this handoff.
3. Install LLVM 12, clang, lua, make.
4. Build the compiler: `lua config/main.lua build`.
5. Put `bin/` on `PATH`, or `source config/config.sh`.
6. Install libraries with `ura install` inside each app, or clone `uranest` packages into `~/.ura/deps`.
7. Clone apps into `projects/apps/` (see repo list below).
8. Read `.cursor/rules/camelcase.mdc`, `.cursor/rules/match.mdc`, and `.cursor/rules/git-author.mdc`. They always apply.

This old machine used `/goinfre/mhrima/workspace/ura-lang`. Do not assume that path exists on the new PC.

## Naming and match rules

- Ura names are camelCase. Types are PascalCase.
- snake_case only for C/OS names that already exist (`cstd::pthread_mutex_lock`, `cstd::O_RDONLY`).
- Do not nest a `match` inside a `case` of another `match`. Bind the value, then match the next call.
- Reusable code belongs in HTTP, database, JSON, ORM, or core. Do not hide library work inside one app.

## Repos to clone

### Compiler

| Repo | Branch | Role |
|---|---|---|
| https://github.com/mohammedhrima/ura-lang | `dev` | compiler, tests, this handoff |
| https://github.com/uranest/ura | `dev` | same compiler, uranest mirror |

### Libraries (`~/.ura/deps`)

| Package | Repo |
|---|---|
| core | https://github.com/uranest/core |
| cstd | https://github.com/uranest/cstd |
| http | https://github.com/uranest/http |
| json | https://github.com/uranest/json |
| db | https://github.com/uranest/db |
| sqlite | https://github.com/uranest/sqlite |
| postgres | https://github.com/uranest/postgres |
| orm | https://github.com/uranest/orm |
| mongo | https://github.com/uranest/mongo |
| ai | https://github.com/uranest/ai |
| llama | https://github.com/uranest/llama |
| agent | https://github.com/uranest/agent |
| test | https://github.com/uranest/test |
| docker | https://github.com/uranest/docker |
| ansible | https://github.com/uranest/ansible |
| llvm | https://github.com/uranest/llvm |
| graphics | https://github.com/uranest/graphics |
| cuda / opencl / vulkan / gpu | https://github.com/uranest/\<name\> |

### Apps

| App | Repo | Port / notes |
|---|---|---|
| booking | https://github.com/mohammedhrima/booking and https://github.com/uranest/booking | keep off 8080 unless asked |
| lantern | https://github.com/mohammedhrima/lantern | `8092`, Mongo `27017`, Ollama `11434` |
| study | https://github.com/mohammedhrima/study | `8090`, Mongo, llama.cpp model |
| speed | https://github.com/mohammedhrima/ura-speed | notes API bench vs other stacks |
| calc, chatroom, donut, snake, tetris, pacman | mohammedhrima and/or uranest | demos |
| Ura Raytracer | https://github.com/uranest/Raytracer `main`, and https://github.com/mohammedhrima/Raytracer branch `ura` | `mohammedhrima/Raytracer` `main` is the older C++ path tracer; do not overwrite it |
| ura-extension | https://github.com/uranest/vscode | editor extension; folder is `projects/apps/ura-extension` |
| website | https://github.com/uranest/website | docs site |
| agent app | https://github.com/uranest/agent | also the guides package |

## Current apps

### Booking

Book-selling HTTP app. Backend layout from `ura init --backend`: `backend/app.ura`, modules, shared. Frontend is UraJS. Do **not** start booking on 8080 unless the user asks.

### Lantern

Private local chat. Guest mode and saved history. UraJS + Ura + `@/ai`. `make run` serves `http://127.0.0.1:8092`. Needs MongoDB on `27017` and Ollama on `11434`.

On the old machine it was left running. On a new PC, start it only if asked.

Auth cookie: `lanternToken`. Token JSON field: `access_token`. Test password used in suites: `password1`.

### Study

Local ChatGPT-style assistant. UraJS + Ura + `@/ai` over llama.cpp and Ollama. MongoDB. `make run` serves `http://127.0.0.1:8090`. Model path: `models/model.gguf`, downloaded to `/tmp/ura-models/model.gguf` if missing. The GGUF is **not** in git.

Auth cookie: `studyToken`.

### Speed

Same notes API in several stacks:

```
GET  /api/health
GET  /api/notes
GET  /api/notes/:id
POST /api/notes
```

Ura app: `projects/apps/speed/ura/`, listens on **8080 inside Docker**. Host bench port is **18090**. SQLite file `database/notes.db`. Seeds 50 notes.

Competitors: FastAPI+SQLAlchemy, Express+better-sqlite3, NestJS+TypeORM, Spring Boot+JPA, Go `net/http`+mattn/go-sqlite3, Rust Axum+rusqlite.

Fair Docker bench: `python3 projects/apps/speed/bench-docker.py`

Host cold start + RSS: `python3 projects/apps/speed/bench-extras.py` (one process at a time on host `8080`).

Rules of that bench:

- Every stack, including Ura, runs in its own container
- One container at a time
- `--memory 2g`
- Host `18090` maps to container `8080`
- SQLite WAL, `synchronous=NORMAL`, `busy_timeout=5000` on every stack
- 50 seed notes; the waiter starts measuring only when `/api/health` reports `notes == 50`
- 3 seconds of keep-alive traffic
- Clients: 1 and 16
- Results: `results.md` and `results.json` (includes `startup_ms` and `memory_mb` from extras)

This host has no Docker CPU CFS quota. Fairness was same memory, one container at a time, same routes, host client.

Website home `#speed` shows all six charts (four Docker req/s panels plus cold start and memory) from `projects/apps/website/src/services/bench.ts`. Keep that file aligned with `results.json` / README after a new run. Dev site: `http://127.0.0.1:4321/home`.

## Docker bench results (21 Dec 2026)

Successful requests per second. 0 failed requests on every stack.

### 1 client

| Route | Ura | FastAPI | Express | NestJS | Spring | Go | Rust |
|---|---:|---:|---:|---:|---:|---:|---:|
| GET /api/health | 9,000 | 1,477 | 7,998 | 5,601 | 1,997 | 12,124 | 13,445 |
| GET /api/notes | 2,902 | 1,042 | 6,395 | 3,567 | 1,390 | 8,353 | 11,419 |
| GET /api/notes/1 | 8,378 | 1,277 | 7,677 | 5,265 | 2,146 | 12,518 | 14,330 |
| POST /api/notes | 6,750 | 932 | 5,308 | 2,756 | 2,122 | 9,105 | 9,935 |

### 16 clients

| Route | Ura | FastAPI | Express | NestJS | Spring | Go | Rust |
|---|---:|---:|---:|---:|---:|---:|---:|
| GET /api/health | 13,487 | 1,496 | 11,944 | 9,936 | 4,926 | 13,575 | 16,328 |
| GET /api/notes | 11,766 | 628 | 10,143 | 5,167 | 3,673 | 12,731 | 15,572 |
| GET /api/notes/1 | 13,776 | 1,303 | 11,999 | 8,850 | 5,310 | 14,474 | 16,327 |
| POST /api/notes | 10,224 | 874 | 8,400 | 4,367 | 4,098 | 8,796 | 9,851 |

Ura beat FastAPI, Express, NestJS, and Spring on the 16-client routes. Go and Rust were still ahead on most GET routes. With 16 clients Ura POST was 10,224 vs Go 8,796 and Rust 9,851.

### Cold start + memory (host, 21 Dec 2026)

| Metric | Ura | FastAPI | Express | NestJS | Spring | Go | Rust |
|---|---:|---:|---:|---:|---:|---:|---:|
| Cold start (ms) | 52 | 412 | 106 | 307 | 4,014 | 52 | 52 |
| Memory (MB) | 8.4 | 68.1 | 76.9 | 129.4 | 317.7 | 12.1 | 4.4 |

An earlier Docker run compared POST unfairly: Ura already used WAL + `synchronous=NORMAL`, the other stacks used SQLite defaults. Those old POST numbers (Ura ~6k vs others ~300) are **not** the fair result. Use the tables above.

## Where Ura is still slow

These points come from the fair bench and from reading the current code. They are **not** a profiler breakdown. The old machine had no `perf`.

The weak route is **`GET /api/notes` with 1 client**: Ura 2,902 vs Express 6,395, Go 8,353, Rust 11,419. On the same Ura process, health was 9,000 and the 50-note list fell to 2,902. Rust health 13,445 vs list 11,419. So Ura pays a large extra cost to return 50 notes. List body was 2,224 bytes; health was 26 bytes.

List path today:

1. `store.table("notes")` copies the table (`copyTable`), including the column map.
2. SQLite `SELECT`.
3. Every column, including integer `id`, is read with `sqlite3_column_text` into a `String`. There is no `sqlite3_column_int` in the SQLite bindings.
4. `Note::fromRow` parses `id` back with `row[0].to<i32>()` and copies `title` and `body`.
5. `listText` writes JSON from the 50 notes. That part is already the fast path.
6. `Response.bytes()` builds a new HTTP message and appends the JSON body again.

Other measured gaps vs Go/Rust exist even on small routes, so HTTP parse/reply still costs something. Health, get-one, and POST still build a `Json` object and `encode()`. Get-by-id matches `/api/notes/:id` by splitting the path, rebuilds `WHERE id = ?` SQL each call, and binds id as text (`sqlite3_bind_text`).

Do **not** redo work that is already in the libraries:

- HTTP multiplex: poller + worker pool, per-worker arena, fixed `Raw<Peer>` table
- Worker arena `bare = True`
- String copies use memcpy (`putBytes` / `appendBytes` / `appendAt`)
- `sendAll` sends from existing bytes
- SQLite prepared-statement cache, WAL, busy timeout, read-only connections
- ORM cached `listSql` / `countText`
- DTO `writeJson` / `writeInt` / `writeText`
- Request parse skips the query map when there is no `?`

## Next speed work (not done yet)

Try in this order, then re-run `bench-docker.py`. Do not claim a win without a new bench.

1. List path: read `id` as integer, write list JSON from SQLite rows, skip `Rows` → `Array<Note>` copies.
2. Typed SQLite reads and binds (`sqlite3_column_int`, `sqlite3_bind_int`).
3. Cache find-by-id SQL; bind id as integer; return `row.writeJson`.
4. Health and POST: write JSON directly instead of `Json::object()` + `encode()`.
5. HTTP reply: send headers and body without copying the body into one `wire` string.
6. `store.table()` copies the table on every request. A borrowed handle would remove that copy.

## Library state that the next agent must know

Installed copies are `~/.ura/deps/<name>@0.0.1`. After this handoff those trees should match `uranest` `main`.

Important local work that belongs in those packages:

- **core**: memcpy string edits, heap `bare` arena flag, sockets, `Watch`, mutex/cond (`sys/sync`), `Thread` (`sys/thread`), pool workers
- **http**: keep-alive multiplex server, peer table, worker pool, cookies, sessions, OpenAPI docs page, JSON replies, CORS, path params
- **json**: `writeInt`, `writeText`, bulk string parse copies, `textAt` / `numAt`
- **sqlite**: statement cache, WAL, read connections
- **orm**: DTO `writeJson`, cached list/count SQL, `insertId`
- **db**: driver run helpers, `migrate/`
- **mongo**: JSON `find` / `insert` / `drop` / `count` / `index` / `put`
- **cstd**: unix fs io helpers
- **ai**: Makefile / README for native libs

HTTP worker count defaults to `os::cpuCount()`, override with `HTTPWORKERS`.

Remaining native-library and platform work is in `PLAN.md`.

## Compiler notes

Recent compiler work already on `dev` before this handoff:

- Folder entries compile
- `ura tests` scaffolds/runs folder tests
- `match` as a value
- `ura init --backend`
- packed flag bits instead of many bools
- sanitizer file/line/assert support

Uncommitted compiler work saved in this handoff includes README/config Quill rename, sanitizer off + `-O2` compiler build, flag macros, template name tables, and regenerated `tests/05-modules` and `tests/15-http` dumps.

`.cache/` in the compiler tree is scratch. Do not commit it.

## Ports and process rules

| Service | Port |
|---|---|
| booking | leave off 8080 unless asked |
| speed Ura host (old `bench.py`) | 18082 historically; Docker Ura is 8080 inside, 18090 on host |
| FastAPI old host bench | 18081 |
| Study | 8090 |
| Lantern | 8092 |
| MongoDB | 27017 |
| Ollama | 11434 |
| Docker bench | 18090 |

Do not start extra 8080 servers. Do not kill Study/Lantern unless asked.

## Disk

On the old 42 machine, `/goinfre` filled up during Docker image builds. Keep Docker images to the seven `notes-*` runtime images while benching. Do not leave dangling images or the Rust compiler image around if disk is tight. `/goinfre` is shared with other students.

## Pending reminder

When the website refactoring is finished, remind the owner to update the agent repo on uranest: https://github.com/uranest/agent. Do not update that repo before the website work is done.

## What the next agent should do first

1. Read this file and the three always-on rules.
2. Confirm compiler `dev`, library `main`, and app repos cloned.
3. Rebuild `bin/ura`.
4. If continuing speed work, start at the list path above, then re-run the Docker bench with Ura inside Docker under the same conditions.
5. Keep camelCase, flat `match`, and library-owned reusable code.

## Bench commands

```
# host Ura vs FastAPI (old)
python3 projects/apps/speed/bench.py

# fair Docker bench, all seven stacks
python3 projects/apps/speed/bench-docker.py

# host cold start (ms) + RSS (MB)
python3 projects/apps/speed/bench-extras.py
```

Rebuild one notes image:

```
docker build -t notes-ura projects/apps/speed/ura
```

Ura image copies a prebuilt `app` and `native/`. Compile with `ura backend/app.ura --O2 -o app` from `projects/apps/speed/ura` before `docker build`.
