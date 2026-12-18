<p align="center">
  <img src="assets/logo.png" width="96" alt="ura raytracer">
</p>

<h1 align="center">ura raytracer</h1>

<p align="center">
  light through a dark room · samples gather · a night panel in SDL2
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ura-0.0.1-2F74E8" alt="ura 0.0.1">
  <img src="https://img.shields.io/badge/deps-core%20%7C%20math%20%7C%20posix%20%7C%20graphics-555" alt="deps">
  <img src="https://img.shields.io/badge/link-SDL2%20%2B%20libm-555" alt="link">
</p>

<p align="center">
  <img src="assets/demo.gif" width="480" alt="path-traced room converging over samples">
</p>

```
┌──────────────────────────────────────┐
│  each frame adds one more sample.    │
│  noise falls. the room wakes.        │
│  (slow on purpose — threads later)   │
└──────────────────────────────────────┘
```

## Run

```
ura install
ura src/main.ura
./main
```

Needs `libsdl2` on the machine (`apt install libsdl2-dev` / `brew install sdl2`).

## Keys

| key | action |
|---|---|
| arrows / page up·down | move the camera |
| `R` | reset samples |
| `Esc` | leave |

## What it shows

- `@/graphics` `Window` + `Promise` open
- `@heap` arena for pixel / accumulation buffers
- `Array.reserve` · `Range` · flat `Vec3` math
- progressive path tracing (one sample per frame)

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/render-dark.svg">
  <img src="assets/render-light.svg" alt="rays bounce through the cornell-style room into the pixel buffer">
</picture>

Demo clip is the shipped `assets/demo.gif` (and `assets/demo.mp4`) — same frames as before; no re-record until threads.
