# Review status

Still planning. The library review is done.

## Libraries

HTTP is decided in [06-http.md](06-http.md), including `client.send({...})`. Docker is decided in [07-docker.md](07-docker.md). ORM is decided in [08-orm.md](08-orm.md). JSON is decided in [09-json.md](09-json.md). Graphics is decided in [10-graphics.md](10-graphics.md). Llama is decided in [11-llama.md](11-llama.md). AI is decided in [12-ai.md](12-ai.md). CSV is decided in [13-csv.md](13-csv.md). GPU is decided in [14-gpu.md](14-gpu.md). Destructor is decided in [15-clean.md](15-clean.md). Test is decided in [16-test.md](16-test.md). Term is decided in [17-term.md](17-term.md). cstd is decided in [18-cstd.md](18-cstd.md). llvm is decided in [19-llvm.md](19-llvm.md); the rest of its API is covered during the llvm refactor.

Address, Mutex, and Cond are decided in [01-core.md](01-core.md).

## Docs

`URA_LIBC` leaves the READMEs and `native.sh`. The compiler finds each package's `native/` folder. Details in [02-native.md](../02-compiler/02-native.md).

## Outside this folder

The compiler list in [plan/00-index.md](../00-index.md) still waits on rewrite, leftover test folders, project bugs, and the library API pass. Local libraries already write `@if os("windows")`. `operator clean` may return `Status`. Unnamed struct overloads work. Short-name clashes are reported. Native libs, config, `lld`, and `urac2` are done.

## End

After the library APIs land, run the compiler suite and every library test on each OS and each architecture.