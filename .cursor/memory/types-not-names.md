---
name: types-not-names
description: "In the ura compiler, identify operators/keywords by token type (args->symbol->token->type == AS), never by comparing names"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T04:59:41.176Z
---

To recognize an operator method, check its symbol token's type (`child->args->symbol->token->type == AS`, `ASSIGN`, ...), not `strcmp2(child->token->name, "as")`. Same for keywords: a Type enum value, never a string compare. The user said on 2026-11-21 "this is the 5th time you make the same mistake, why check the name, it is an operator and type == AS".

**Why:** names are text and can collide; the token type is what the parser already decided.
**How to apply:** every C change that looks for an operator, keyword or builtin. Related: CLAUDE.md "A keyword is a Type enum value ... Never strcmp2(token->name, ...)".
