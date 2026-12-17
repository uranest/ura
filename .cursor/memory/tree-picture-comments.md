---
name: tree-picture-comments
description: "user loves comments that draw the real ura line beside its tree (ASSIGN / DECLARE / ADD with value_type, declared arrows)"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-17T02:19:10.626Z
---

The user called this comment "veeery good one" (2026-12-17, src/main.c above ura_analyze):

    //     x i32 = 1 + y        ASSIGN       value_type i32
    //                          /    \
    //                    DECLARE x   ADD    value_type i32
    //                               /   \
    //                          INT 1     ID y   declared -> the DECLARE of y

**Why:** real code on the left, the tree on the right, the fields that matter written on the nodes: shows the idea at a glance without prose.

**How to apply:** for hard compiler functions, draw this kind of picture (real ura line + tree + key fields) instead of explaining in sentences. See [[short-names-few-comments]], [[visual-short-docs]].
