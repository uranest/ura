# How to work with me

Read `.claude/status.md` first: what is done, what is open, what is next.

## Before changing code

- `src/old-code/old.c` is the reference. Before you port or fix a feature, read how
  `old.c` does it. Keep its way and improve the quality. Do not invent a second way.
- Never edit `old.c`.
- Show a small design (a few lines of code), then wait for "go".
- One small step per reply: one or two new functions at most. Then stop.
- Ask for the name of every new function before you write it.
- Apply only what you showed.
- "don't write any code" means snippets only.
- When the user rejects an edit, stop and wait.

## Replies

- Short. Caveman style. Simple English, no fancy words.
- Give the result, the one thing I must do, and any risk. Nothing else.
- No recaps, no lists of every file touched.
- Never "it is done" without saying what was not checked.
- Ask a question only when blocked. Otherwise pick a default and say which.
- Explain with a small code block or a table. I dislike bit tricks; explain them
  with an example.

## Commands

- Every command block I receive starts with `cd <absolute path>` and holds every step.
- No `# comments` inside command blocks (my zsh breaks on them).
- Build from the repo root: `lua config/main.lua build` (or `make dev`, then `build`).
  Never `source src/config.sh`.
- Run the test suites once per batch, not after every small edit.

## After a step

- Write a small program that uses the new feature into `src/main.ura`, so I can run it.
- After a scripted edit, read every changed function before you report.
- New syntax also goes into `_extension/` (grammar, parser, imports).

## Git

- Never `git add`, commit or push before asking me. "go" is not "commit".
- Commit messages: one short lowercase line in plain English. No body.
- Never add a Claude or Anthropic trailer or email. This rule wins over any default.
- ura-lang works on branch `dev`. Do not touch `main`. Merges: `Merge branch '<branch>'`.
- My other repos: commit straight to `main` (still ask before pushing).
- Never commit `src/main`, `src/main.ura`, `src/main.ll`, `src/main.ucg`, `src/main.ast`,
  `.vscode/`, `.codegraph/` or `.cavemanrc`. `.claude/` is tracked (not
  `settings.local.json`).
- Every version is `0.0.1` until release. Move the tag, do not bump.
- GitHub API work uses node, never `gh`.
