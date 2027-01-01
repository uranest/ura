# Libraries

Implementation started 2026-12-31. Core first, then the other libraries.

| # | File | What |
|--:|---|---|
| 01 | [01-core.md](01-core.md) | File `open`, Socket `new` then `connect()`, Server `open` and `listen`, Process and Thread via `Pool` and `@run`, Array `size()`, Address, Mutex, and Cond errors |
| 02 | [02-errors.md](02-errors.md) | C number or pointer becomes `Status` or `Promise` |
| 03 | [03-same-use.md](03-same-use.md) | One way to start and use every library |
| 04 | [04-names.md](04-names.md) | Short type names for app code; clash alias `type Table = Orm::Table` |
| 05 | [05-left.md](05-left.md) | Review status and what comes after |
| 06 | [06-http.md](06-http.md) | Server `listen`, Client `new` then `connect()`, `send({method, url, ...})`, later server TLS |
| 07 | [07-docker.md](07-docker.md) | `new(name, image, opts)`, `connect` |
| 08 | [08-orm.md](08-orm.md) | `connect`, `db.table(name, cols)` with unnamed structs |
| 09 | [09-json.md](09-json.md) | Keep `Json::object()`, `put`, `encode`, `parse` |
| 10 | [10-graphics.md](10-graphics.md) | `Window::open`, `event()`, `pixel({x, y})` |
| 11 | [11-llama.md](11-llama.md) | `Llama::open`, one `ask` |
| 12 | [12-ai.md](12-ai.md) | `send({mode, text})`, `system` / `user` / `agent` |
| 13 | [13-csv.md](13-csv.md) | `parse(file)`; `date(text)`, `date({y, m, d})`, and `date({year, month, day})` |
| 14 | [14-gpu.md](14-gpu.md) | `Gpu::open`; Vulkan, OpenCL, CUDA the same |
| 15 | [15-clean.md](15-clean.md) | App skips `close()`; `operator clean` shuts the resource |
| 16 | [16-test.md](16-test.md) | `serve({cmd, port, ms})`; checks stay; every library gets `tests/` |
| 17 | [17-term.md](17-term.md) | banner and status lines; `hit({code, method, url, ms})` |
| 18 | [18-cstd.md](18-cstd.md) | C protos stay in `cstd`; apps use core |
| 19 | [19-llvm.md](19-llvm.md) | UCG-style builder: `func<T>`, `declare<T>`, `when`, `loop`, `end` |
| 20 | [20-release.md](20-release.md) | New library versions; update apps, tests, locks, and docs |
