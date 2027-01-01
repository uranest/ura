# JSON

Keep the library as it is today.

```ura
use "@/core"
use "@/json"

body Json = Json::object()
body.put("Image", Json::text("postgres:16"))
body.put("AttachStdout", Json::flag(True))
io::out($"{body.encode()}\n")

doc Json = match Json::parse(body.encode()):
           case fail(why): io::fatal(why)
           case ok(got): got
io::out(doc.field("Image").asText().chars())
```

```text
Json::object()        empty object
Json::array()         empty array
Json::text(value)     text node
Json::flag(value)     bool node
Json::num(value)      number node
body.put(key, node)   store a Json node
Json::parse(raw)      Promise<Json>
body.encode()         JSON text
```

`put` takes a `Json` node. App code builds nodes with `Json::text`, `Json::flag`, and `Json::num`.
