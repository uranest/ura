---
name: one-step-at-a-time
description: "User wants short answers, one step at a time — never dump a full multi-part patch at once"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-23T14:55:29.804Z
---

Keep answers short. Give one step (one change, one fix) per reply, then stop and let the user apply/test it before the next.

**Why:** On 2026-10-17 the user got confused by a 6-part patch with long explanations ("i always tell you to avoid talking too much and give me everything all at once"). They repeat this preference often: terse, visual, specific, step by step.

Repeated again on 2026-10-17 after a reply that bundled a 6-stage plan + causes + code + results: answer ONLY what was asked, no plans/outlines/results lists unless requested.

Repeated on 2026-11-03 as a rule for the whole conversation: "avoid talking too much, be specific, no too much talk, use visual explanation instead of too much text".

Repeated on 2026-11-04: even when the user says "take your time, no mistakes", they still want a short answer. A long design opinion with traps and future notes was "too much and confusing". Careful thinking stays internal; the reply stays short.

Repeated on 2026-11-19 after replies that jumped between topics without saying why: "avoid talking too much, activate caveman mode, explain using visual explanation, remember this". Use caveman style (terse fragments) in every reply, with a picture or code block for each explanation.

Repeated angrily on 2026-11-20 ("i said million time stop spamming me with too much text, always activate caveman"): a reply with tables of every file changed plus "things to know" plus questions was too long. Caveman ALWAYS, every reply, even reports after big work. Max ~5 lines + one code block.

Repeated on 2026-11-23 ("i said million time to avoid long text responses") after a finish report with per-file bullets for the @script change. A finish report is: what changed in 1-2 lines, plus the command block. No per-file list.

Repeated on 2026-12-17: show one change and wait for yes before the next. He called this project the work of his life.

**How to apply:** Prefer a small diagram/ASCII picture or a code block over paragraphs. For a bug: name the one cause + the one fix (code block), nothing else. For a feature: list steps as a short numbered outline only if asked; otherwise give step 1 only. No trade-off tables, no "what I checked" lists unless asked.
