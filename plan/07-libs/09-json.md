# JSON

Still planning. No library code changes until this is implemented.

## Decision, 2026-12-28

`Json::new` takes an unnamed struct. App code writes the values directly. `Json::text` and `Json::flag` stay inside the library.

```ura
use "@/core"
use "@/json"

body Json = Json::new({
    Image: "postgres:16",
    AttachStdout: True
})
io::out($"{body.encode()}\n")

doc Json = match Json::parse(body.encode()):
           case fail(why): io::fatal(why)
           case ok(got): got
io::out(doc.field("Image").asText().chars())
```

```text
Json::new()           empty object
Json::new({...})      object from an unnamed struct
Json::array()         empty array
Json::parse(raw)      Promise<Json>
```

Nested objects use the same `{}` form.

`Json::object()` goes away. `Json::array()` stays, because an array is a different kind.

## Decision, 2026-12-28: `put`

`put` stays for keys known only at runtime and for keys that are not valid Ura names. It takes plain values.

```ura
body Json = Json::new()
for name in users:
    body.put(name, True)
body.put("Content-Type", "text/plain")
```
