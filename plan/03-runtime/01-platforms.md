# Platforms

Adapt each library so linux, macOS, and Windows compile the same app, on every claimed architecture.

Ura must support every LLVM version on each of those systems. The user does not set `URA_LIBC`.

This machine is weak. Test linux here. Use a light container or VM for another OS only when needed.

```text
cstd     unix/ and windows/ exist
core     File, sockets, process, pool already branch on os
http     Client::unix and conn/unix assume AF_UNIX
docker   Sock::find uses getuid and /var/run/docker.sock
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

## Windows runtime still missing, 2026-12-31

The compiler platform work is on `dev`. The libraries that HTTP needs on Windows are not ready:

```text
core Thread     start fails: "thread: windows needs pthread"
core Mutex      Windows path is a no-op
core Cond       Windows path is a no-op
core Socket     uses fcntl and poll
cstd sockets    Winsock types differ from the POSIX names core calls
```

Plan that runtime here and in [07-libs/18-cstd.md](../07-libs/18-cstd.md). Do not patch `~/.ura/deps` for Windows threads or sockets until this note is the source of truth. Local library `@if` checks already use `os("windows")`. See [02-compiler/03-macros.md](../02-compiler/03-macros.md).

Drop `ansible` from this list. The package is gone.

README now says source builds use clang and LLVM 12 to 23. Recorded tests still need `set-llvm 12`.

## Decision, 2026-12-28

Adapt the compiler, the build, the installer, and the libraries to every LLVM version, OS, and architecture.

```text
LLVM     12 to 23, and each new release
OS       linux, macOS, Windows
arch     x86_64, arm64, riscv64, i686, arm, ppc64le, s390x
```

### LLVM versions

Keep one compatibility layer in `src/c/header.h` and in the `llvm` library. Each version difference lives there. Build `ura` against each LLVM version.

### OS

- Port the Unix-only compiler code to Windows: `llvm_link`, `ura_run_program`, `ura_live_watch`, `run_cmd`, `open_memstream`, `ura upgrade`, and the POSIX headers.
- Give `make` and `native.sh` a Windows path.
- Make the Lua build and test runner work on each OS.
- Turn on the macOS and Windows release builds.

### Architectures

- Size pointers, C structs, and calling conventions from the target.
- Handle 32-bit targets and big-endian `s390x`.
- Check `f80` and wide integers on each arch.
- Publish a release build for each arch the compiler claims.
