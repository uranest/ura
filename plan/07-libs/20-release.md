# Release the new library APIs

Still planning.

## Decision, 2026-12-28

Each changed library gets a new version. Apps, tests, and docs move to that version in the same pass.

```text
1  release libraries in dependency order: cstd, core, then the rest
2  update each library's own ura.lock before releasing it
3  update the apps and the compiler tests to the new APIs
4  refresh each ura.lock with ura
5  update the READMEs, the agent docs, and the website
6  re-record the compiler tests
```

`ura update` only takes a newer patch on `0.0.x`. A jump to `0.1.0` uses `ura install core <url> 0.1.0`. `ura` writes the lock either way.

CI installs the newest tag of each library, so the compiler tests must match the new release when it is tagged.
