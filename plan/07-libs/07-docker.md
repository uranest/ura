# Docker

Local `docker@0.0.1` uses `Container::new(name, image, opts)` and `Image::new(name)`.

## Decision, 2026-12-28

Name and image stay normal params. Extras go in an unnamed struct. Ports use `host` / `guest`. Volumes use `name` / `path`. Env uses `key` / `value`.

```ura
use "@/core"
use "@/docker"

img Image = Image::new("postgres:16")
match img.pull():
    case fail(why): io::fatal(why)
    case ok():

box Container = Container::new("ura-pg", "postgres:16", {
    bind: "127.0.0.1",
    ports: [{host: 5432, guest: 5432}],
    volumes: [{name: "ura-pg", path: "/var/lib/postgresql/data"}],
    env: [{key: "POSTGRES_PASSWORD", value: "ura"}],
    cmd: "postgres -c log_statement=all"
})
match box.connect():
    case fail(why): io::fatal(why)
    case ok():
match box.ready():
    case fail(why): io::fatal(why)
    case ok():
```

```text
Image::new(name)                      make the image
img.pull()

Container::new(name, image)           make the container
Container::new(name, image, opts)     same, with extras
box.connect()                         start
box.ready()
```

The third param can be left off when there are no extras.

`cmd` is the command the container runs. `bind`, `port`, `volume`, `env`, and `cmd` methods go away. `start` becomes `connect`.

## Decision, 2026-12-28: cleanup

A container keeps running after the scope ends. Lantern starts Ollama inside `wakeMind()` and needs it afterward.

`temp: True` makes the destructor stop and remove the container. `box.stop()` stays for stopping a container by hand.

```ura
box Container = Container::new("test-pg", "postgres:16", {temp: True})
match box.connect():
    case fail(why): io::fatal(why)
    case ok():
// end of scope: stopped and removed
```

`Image` and `Container` come from the library. See [04-names.md](04-names.md).
