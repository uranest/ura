# Graphics

Local `~/.ura/deps/graphics@0.0.1` uses one `Window` struct. SDL2, OpenGL, and raylib fill the native helpers.

## Decision, 2026-12-28

`Window::open` stays. It matches `File::open`: one call goes live. Event and pixels live on `Window`. The app gives `x` and `y`. `frames` stays in the app.

```ura
use "@/core"
use "@/graphics/sdl2"

W i32 = 320
H i32 = 200

fn plasma(win &Window) i32:
    frames i32 = 0

    while win.isOpen() and frames < 180:
        while win.event():
            if win.event.kind == EventKind::KEY_DOWN and win.event.key == Key::ESCAPE:
                return 0
        for y in Range::new(0, H):
            for x in Range::new(0, W):
                win.pixel({x: x, y: y}, Color::new(
                    ((x + frames) % 256) as u8,
                    ((y + frames / 2) % 256) as u8,
                    ((x + y + frames) % 256) as u8,
                    255
                ))
        match win.draw():
            case fail(why):
                io::fatal(why)
                return 1
            case ok():
        win.present()
        frames += 1
    return 0

fn main() i32:
    win Window = match Window::open("ura", W, H):
                 case fail(why):
                     io::fatal(why)
                     return 1
                 case ok(got): got
    return plasma(&win)
```

The window destructor runs when `win` leaves `main`. See [15-clean.md](15-clean.md).

```text
Window::open(title, w, h)          go live, fill pixels
win.isOpen()
win.event()                       poll into win.event
win.pixel({x, y})                 read
win.pixel({x, y}, color)          write
win.draw()
win.present()
win.setTitle(title)
```

`is_open` becomes `isOpen`. `set_title` becomes `setTitle`. `poll(&event)` becomes `win.event()`. `draw(&pixels)` becomes `win.draw()`. The `y * W + x` index stays inside `pixel`.

SDL2, raylib, and OpenGL keep the same `Window` calls.
