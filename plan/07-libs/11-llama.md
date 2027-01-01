# Llama

Local `~/.ura/deps/llama@0.0.1` uses `Llama::open` and `ask`. The destructor shuts the model.

## Decision, 2026-12-28

`Llama::open` stays. It matches `File::open`: one call goes live. Conversation lives in `Ai`, not here.

```ura
use "@/core"
use "@/llama"

mind Llama = match Llama::open("model.gguf"):
             case fail(why): io::fatal(why)
             case ok(got): got

text String = match mind.ask("Say hello in one short sentence.", 32):
              case fail(why): io::fatal(why)
              case ok(got): got
io::out(text.chars())
```

```text
Llama::open(path)              go live
mind.ask(prompt, maxTokens)    one reply
```

The llama destructor runs when `mind` leaves the scope. See [15-clean.md](15-clean.md).

`32` is `maxTokens`, the most tokens the model may write. The library clamps that to 8 through 256.

The old plan note that `open` becomes `new` then `connect` is not needed here.
