# Branch

This checkout is `fallback-operator`.

```text
e136c799  Add the ? fallback operator for specs.
PR 27     merged 2026-12-25
```

`?` is already on `origin/dev`. Local `dev` is behind `origin/dev`. Local `main` is behind `origin/main`.

## Decision, 2026-12-28

Move to `dev` before compiler work. Update local `dev` from `origin/dev` first.

## Library repos

Decision, 2026-12-28. Start each library in `projects/libs` from its latest `main`. Make the changes on a new branch, then merge that branch into `main`.

```text
detached commit      core, cstd, db, http, json, llvm, postgres, sqlite
fallback-operator    orm, clickhouse
remote not fetched   cuda, gpu, opencl, vulkan
```
