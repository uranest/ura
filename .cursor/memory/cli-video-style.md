---
name: cli-video-style
description: "Terminal GIFs/videos for READMEs use DejaVu Sans Mono 16px with 22px lines, shown near native width; recorded via tmux capture-pane + Pillow"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T03:03:59.390Z
---

Every CLI recording (README GIFs, videos) uses the ura-donut GIF's look: DejaVu Sans Mono (`/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf`, bold variant for bold) at 16 px, 22 px line height, cell width = the font's advance for "M" (~9.6 px). Keep the image narrow enough (about 120 columns, ~1150 px) that the README shows it close to full size. Emojis come from `/usr/share/fonts/truetype/noto/NotoColorEmoji.ttf`. The user liked the GitHub-dark palette (bg 13,17,23) used for the ura-chatroom GIF.

The user said on 2026-11-21: "always use these fonts for future cli videos", after rejecting a 15 px render shrunk from 1374 px to 900 ("the font family and size are ugly, use the same ones as ura-donut").

How it is made on this machine (no vhs/asciinema/agg/ffmpeg; downloading tools gets blocked): drive the demo in a detached tmux session with `send-keys`, capture each pane with `tmux capture-pane -e -p` ~10 times a second, parse the SGR colors and draw the cells with Pillow, save with `save_all` (dedupe identical frames into longer durations).

**Why:** small or downscaled text looks bad on GitHub; one consistent look across the ura repos.
**How to apply:** any README demo for ura-lang or the ura-computing repos. Related: [[no-emojis-readme]].
