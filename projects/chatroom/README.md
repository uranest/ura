<h1 align="center">ura chatroom</h1>

<p align="center">
  voices in the dark · a room waits open
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ura-0.0.1-2F74E8" alt="ura 0.0.1">
  <img src="https://img.shields.io/badge/deps-core%20%7C%20posix-555" alt="deps">
  <img src="https://img.shields.io/badge/specs-Promise%20%7C%20Maybe-2F74E8" alt="specs">
</p>

<p align="center">
  <img src="assets/demo.gif" width="640" alt="server and client night-panel session">
</p>

```
┌──────────────────────────────────────┐
│  Hub · Socket.poll · @heap arena     │
│  /nick /join /dice /quit             │
└──────────────────────────────────────┘
```

## Run

```
ura install
ura src/server.ura
./server &
ura src/client.ura
./client
```

Default port `6667`. Pass another as `./server 7000`.

## Commands

| cmd | effect |
|---|---|
| `/nick name` | rename |
| `/join room` | change room |
| `/dice` | roll |
| `/quit` | leave |
