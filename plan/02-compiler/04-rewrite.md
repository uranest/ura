# Rewrite

The rewrite in `src/ura` must follow the C compiler. Use Ura features. Do not invent a new parse, analyze, normalize, or codegen.

Split the rewrite by the same steps `src/c/main.c` runs.

## C steps

```text
paste       ura_paste          tokens, use, @if
parse       ura_parse
            drop_overridden
            add_self
            add_receiver
analyze     ura_analyze
assert      ura_assert
normalize   ura_normalize
codegen     ura_codegen
            ucg_optimize
llvm        llvm_start
            llvm_compile
            llvm_optimize
            llvm_verify
            llvm_link
```

Print flags stay the same: `-tokens` `-ast` `-ucg` `-ll`.

## Split

```text
src/ura/main.ura
src/ura/lex/          tokenize, paste, @if
src/ura/parse/        ura_parse, drop_overridden, add_self, add_receiver
src/ura/analyze/      ura_analyze
src/ura/assert/       ura_assert
src/ura/normalize/    ura_normalize
src/ura/codegen/      ura_codegen, ucg_optimize
src/ura/llvm/         llvm_start, llvm_compile, llvm_optimize, llvm_verify, llvm_link
src/ura/report/       errors, -ast -ucg -ll dumps
```

Each folder is one C step. Same structs and functions as C, written in Ura.

Work one step at a time. After each step, stop. The user reviews that code before the next step starts.

```text
1  lex
2  parse
3  analyze
4  assert
5  normalize
6  codegen
7  llvm
8  report
```

## Not this

```text
src/ura/compiler/     current rewrite, different logic
src/ura/c/            C-shaped draft, still in the tree
```

## Rule

```text
same structs     Token Node Ucg GlobalUra GlobalUcg
same functions   ura_parse ura_analyze ura_normalize ura_codegen
same order       paste parse analyze assert normalize codegen llvm
Ura tools        struct Array String enum match @heap
null T[]         x == []
no new pipeline
```
