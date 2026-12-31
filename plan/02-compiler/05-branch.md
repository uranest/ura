# Branch

`fallback-operator` added `?` and this plan folder. Both PRs are merged.

```text
e136c799  Add the ? fallback operator for specs.
PR 27     merged 2026-12-25
PR 29     merged 2026-12-28
tip       34558540  Add the C-shaped rewrite draft in src/ura/c.
```

The tip is an ancestor of `origin/dev`. Later `dev` commits already did native libraries, platforms, tests, config, and `lld`.

## Decision, 2026-12-28

Move to `dev` before compiler work. Update local `dev` from `origin/dev` first.

## Now, 2026-12-31

The checkout is `dev`. `uranest/ura` no longer has `fallback-operator`.

Library repos: start each library in `projects/libs` from its latest `main`. Make the changes on a new branch, then merge that branch into `main`.

These library remotes still have a merged `fallback-operator` branch: `core`, `http`, `orm`.
