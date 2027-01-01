# Rules

From the Dec 23 handoff, still in force.

| Rule | Do |
|---|---|
| Commits | Message is the change description. No co-author, no tool name, no Cursor email. |
| GitHub repos | Never delete a repo. List it; the user deletes. |
| `ura.lock` | Never edit hashes. If install rewrites a lock, `git checkout -- ura.lock`. The library release in [07-libs/20-release.md](07-libs/20-release.md) is the exception: `ura` writes the new pins there. |
| LLVM | Exact `.ucg.md` and `.llvm.md` recordings use `LLVM_VERSION=12` on linux x86_64. Other setups check output and status. |
| Old repos | Leave `mohammedhrima/Pacman`, `local-ai-chat`, and `raytracer-cpp` alone. |
| Installs | Ask before a download, `npm install`, or a push the plan does not already cover. |
| Long runs | Start them in the background and report progress. |
| Replies | Short, with tables. |
| READMEs | Visual projects get a screenshot or GIF. One review per README, every line checked. |
| Ura traps | `and` / `or` do not short-circuit. A global can override a local. |
| Compiler state | `ura` and `ucg` are the only compiler globals. New mutable state goes on those structs. Lookup tables stay tables. |
| Names | Do not hardcode library, type, function, or case names in the compiler. |
| Features | Do not invent a language feature unless asked. `never` was rejected. |
