# Remaining

## Native libraries

A wrapper still depends on a shared C library that this machine may not have, at the path `has()` looks in.

```text
llvm        libLLVM-12.so     compiler itself needs LLVM 12; `set-llvm 12`
sqlite      libsqlite3
postgres    libpq
docker      Docker Engine     unix socket
ansible     ansible-playbook  PATH
graphics    SDL2 raylib GL
cuda        CUDA driver
opencl      OpenCL
vulkan      libvulkan
```

Each of those packages copies the same `native.sh`. `make` copies a found `.so` / `.dylib` / `.dll` into `./native`. If the library is missing, the wrapper prints `library not found` and the stub fails.

```ura
@if has("LLVM"):
    use "./bindings"
@else:
    io::err("llvm: library not found\n")
@end
```

A user-local LLVM 12 prefix is not `has("LLVM-12")` until `URA_LIBC` points at a folder that holds that name. Same hunt on every new PC.

## Platforms

Adapt each library so linux, macOS, and Windows compile the same app.

```text
cstd     unix/ and windows/ exist
core     File, sockets, process, pool already branch on os
http     Client::unix and conn/unix assume AF_UNIX
docker   Sock::find uses getuid and /var/run/docker.sock
ansible  ansible-playbook on PATH; unix temp dirs
llvm     has("LLVM") must see the library on that OS
native.sh searches Linux dirs first; macOS and Windows are unproven
```

```ura
// docker/engine/sock
uid i32 = cstd::getuid()
user String = $"/run/user/{uid}/docker.sock"
sock.path = "/var/run/docker.sock"
```

Windows Docker is a named pipe. `getuid` is unix-only.

## Tests

Run the compiler suite and the library samples on each OS. Record the failures. Fix the platform gap before saying the language runs there.

```text
linux     this machine     suite runs here
macOS     not tested
Windows   install.ps1 exists; suite not run
```

README still says `Linux, clang, LLVM 12.`

## After

Return to the rewrite in `src/ura`.
