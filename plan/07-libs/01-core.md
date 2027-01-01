# Core: File, Socket, Server, Process, Thread, Array, Address, Mutex, Cond, and destructor

Implementation started 2026-12-31. Local `core` already has some of these edits.

`File::create` and `File::append` are gone from local `core`. Write with `File::open(path, "w")`. Append with `File::open(path, "a")`.

## File

Decision, 2026-12-28. Prefer one `open` with a mode. Not `File::new` plus `file.read()`.

Now:

```ura
File::open(path)      // read
File::create(path)    // write, replace
File::append(path)    // append
```

Want:

```ura
file File = match File::open("notes.txt", "rw"):
            case fail(why):
                io::fatal(why)
                return 1
            case ok(got): got

text String = match file.readfull():
              case fail(why):
                  io::fatal(why)
                  return 1
              case ok(got): got
```

The file destructor runs when `file` leaves the scope. See [15-clean.md](15-clean.md).

The user wrote the mode as `"rwx"`. Open modes are usually:

```text
"r"     read; fails if missing
"w"     write, replace; creates if missing
"a"     append; creates if missing
"rw"    read and write; creates if missing, keeps existing content
```

Any other mode fails with `unknown file mode`.

`x` is a permission bit, not an open mode. Keep `"rw"` unless execute is really needed.

`File::create` and `File::append` go away. The mode on `open` picks the kind.

## Socket

Now the app builds an address, then dials it:

```ura
sock Socket = match Socket::new():
              case fail(why): ...
              case ok(got): got
addr Address = match Address::new("127.0.0.1", 6667):
               case fail(why): ...
               case ok(got): got
match sock.connect(&addr):
    case fail(why): ...
    case ok():
```

Want: host and port on `new` when they are known. `connect` uses that address. Ura already allows the same name with different params.

```ura
// no address yet
sock Socket = match Socket::new():
              case fail(why): ...
              case ok(got): got

// address set on new
sock Socket = match Socket::new("127.0.0.1", 6667):
              case fail(why): ...
              case ok(got): got

match sock.connect():
    case fail(why):
        io::fatal(why)
        return 1
    case ok():
```

```text
Socket::new()                 make the socket
Socket::new(host, port)       make the socket and keep that address
sock.connect()                dial the kept address
```

If `connect()` runs with no address, it fails with a clear reason.

`Address` can stay for `bind`, `peer`, and a later `sock.address(host, port)`.

Chatroom client today does the three-step form. After this change it becomes `Socket::new(HOST, port)` then `connect()`.

## Server

Decision, 2026-12-28. Keep both forms.

`open` goes live in one call, like File. `new` then `listen` is the stepwise form, like Socket.

Now `Server::new(port, backlog)` already binds and listens. Chatroom must pass a backlog. HTTP hides that as `Server::new(port, 128)`, then the app calls `app.listen(8080)`.

Want:

```ura
// one call
server Server = match Server::open(6667):
                case fail(why):
                    io::fatal(why)
                    return 1
                case ok(got): got
```

```ura
// two steps
server Server = match Server::new(6667):
                case fail(why):
                    io::fatal(why)
                    return 1
                case ok(got): got

match server.listen():
    case fail(why):
        io::fatal(why)
        return 1
    case ok():
```

```text
Server::open(port)     make the server and start listening
Server::new(port)      make the server, keep the port
server.listen()        bind and listen on that port
```

If `listen()` runs with no port, it fails with a clear reason.

Backlog stays optional. `Server::open(port)` and `server.listen()` can use a default. A later call can still set it.

Chatroom server today is `Server::new(port, BACKLOG)`. After this change it can be `Server::open(port)`, or `Server::new(port)` then `listen()`.

## Process

Decision, 2026-12-28. App code uses `@run`. The fork plus `isChild()` form stays out of app and test code.

`@run` already exists. `Pool::process` forks a child for the block. `wait()` joins when the block ends.

Now HTTP tests and `test::run` fork by hand:

```ura
proc Process = match Process::new():
               case fail(why): ...
               case ok(got): got
if proc.isChild():
    runServer()
    exit(1)
```

Want:

```ura
kids Pool = match Pool::process(1):
            case fail(why): io::fatal(why)
            case ok(got): got
@run kids:
    runServer()
@end
kids.wait()
```

```text
Pool::process(n)     Promise<Pool>, a process pool
@run pool:           run the block in a child
@end
pool.wait()          join the children
```

`Process::new()` and `isChild()` can stay inside core, for `@run` and for `test::run` if that helper still needs `exec`. App code and library tests write the `@run` block.

`wait()` is for jobs that finish on their own. A server child never finishes, so the app skips `wait()` and the `Pool` destructor stops any children still running.

On Windows, `Pool::process` runs the job in the same process today. It will start a real child. Windows has no `fork`, so the child relaunches the program and runs only that `@run` block.

A failed `fork` also runs the job in the parent today. That failure is reported by `wait()`, which returns `Status`.

## Thread

Decision, 2026-12-28. Hide `Thread` the same way as `Process`. App code keeps `Pool::thread`.

`Thread::start` is used in two places today: core `Pool` internals, and HTTP workers.

```ura
// core Pool
match Thread::start(poolWorker, handle):

// http
startedOne Promise<Thread> = Thread::start(httpWorker, handle)
```

No app and no language test calls `Thread::start`. Pool already owns the threads.

Want:

```ura
workers Pool = match Pool::thread(2):
               case fail(why): io::fatal(why)
               case ok(got): got
@run workers:
    io::out("job\n")
@end
workers.wait()
```

```text
Pool::thread()       Promise<Pool>, one worker thread
Pool::thread(n)      Promise<Pool>, n worker threads
@run pool:           run the block on that pool
@end
pool.wait()          join the jobs
```

The pool destructor stops the workers when `workers` leaves the scope. See [15-clean.md](15-clean.md).

`Thread` can stay inside core, because `Pool::thread` still needs it. `Thread::start` leaves the public core API.

HTTP starts workers with `Pool::thread` as well, instead of its own `Array<Thread>`.

`Pool::new(n)` is the same as `Pool::thread(n)`. The public start names stay `Pool::thread` and `Pool::process`.

## Array

Decision, 2026-12-28. One length name: `size()`. Drop `len()`.

`Array` today has three names for the same number:

```ura
names.size      // field
names.size()    // method
names.len()     // method
```

`String` inherits that from `Array<char>`. `Map` and `Set` already have only `size()`. `Stat.size()` is the file byte count.

Apps and docs mostly write `size()` or the field. Graphics and some core internals write `len()`.

Want:

```ura
io::out($"{names.size()}\n")
io::out($"{line.size()}\n")
io::out($"{ages.size()}\n")
io::out($"{seen.size()}\n")
```

```text
array.size      field, same number
array.size()    public length
map.size()
set.size()
string.size()
```

`len()` goes away. Call sites that write `pixels.len()` become `pixels.size()`.

## Address, Mutex, and Cond

Decision, 2026-12-28. These follow the C-error rule in [02-errors.md](02-errors.md).

```ura
addr Address = match Address::new(6667):
               case fail(why): io::fatal(why)
               case ok(got): got

gate Mutex = match Mutex::new():
             case fail(why): io::fatal(why)
             case ok(got): got
wake Cond = match Cond::new():
            case fail(why): io::fatal(why)
            case ok(got): got

match gate.lock():
    case fail(why): io::fatal(why)
    case ok():
match wake.wait(&gate):
    case fail(why): io::fatal(why)
    case ok():
match gate.unlock():
    case fail(why): io::fatal(why)
    case ok():
```

```text
Address::new(port)          Promise<Address>, fails outside 0..65535
Address::new(ip, port)      Promise<Address>, same port check
addr.ip()                   Promise<String>
Mutex::new()                Promise<Mutex>
gate.lock(), unlock()       Status
gate.tryLock()              Promise<bool>, False when busy
Cond::new()                 Promise<Cond>
wait, signal, broadcast     Status
```

On Windows, `Mutex` and `Cond` do nothing today. They get real locks and waits there. The storage size also follows each OS instead of the fixed 40 and 48 bytes.

## destructor

Decision, 2026-12-28, later the same day. App code does not call `close()`. `operator clean` shuts the resource when the value leaves the scope. Details in [15-clean.md](15-clean.md).

The older note that every `close()` returns `Status` and the app matches it is replaced by the destructor.

The wider C rule is in [02-errors.md](02-errors.md): a C number or pointer becomes `Status` or `Promise`. A close inside the destructor may still return `Status`. The compiler drops that result.
