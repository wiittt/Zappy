# GUI Network Protocol

This document describes how the graphical client communicates with the Zappy server.

## Connection handshake

Once the TCP connection is established, the server sends `WELCOME\n`. The client responds with `GRAPHIC\n` to identify itself as a GUI. On the next frame, the client sends the four initialization commands below.

## Initialization sequence

After authentication, the client requests the full world state:

| Command | Server response | Purpose |
|---|---|---|
| `msz` | `msz X Y` | Map dimensions |
| `mct` | `bct X Y q0..q6` × N | Full tile resource dump |
| `tna` | `tna N` × teams | Team names |
| `sgt` | `sgt T` | Current time unit |

Each command is sent in its own TCP segment (one `send()` per command, `TCP_NODELAY` enabled). This is required because the server reads and dispatches one command per `read()` call.

## Outgoing commands

| Command | Trigger | Description |
|---|---|---|
| `GRAPHIC\n` | WELCOME received | Client authentication |
| `msz\n` | Init | Request map size |
| `mct\n` | Init | Request all tile contents |
| `tna\n` | Init | Request team names |
| `sgt\n` | Init | Request time unit |
| `sst T\n` | KEY_UP / KEY_DOWN | Change server time unit |
| `pin #n\n` | Player clicked in 3D view | Request player inventory |
| `plv #n\n` | Post-Incantation (`pie`) | Automatically request new level for players who just finished incanting |

## Incoming commands handled

| Command | Handler | Action |
|---|---|---|
| `msz X Y` | `handleMsz` | Allocates `gameState.map` |
| `bct X Y q0..q6` | `handleBct` | Updates tile resources |
| `tna N` | `handleTna` | Appends team name |
| `sgt T` | `handleSgt` | Sets `gameState.timeUnit` |
| `sst T` | `handleSst` | Updates `gameState.timeUnit` |
| `pnw #n X Y O L N` | `handlePnw` | Adds player to `gameState.players` |
| `ppo #n X Y O` | `handlePpo` | Updates player position and orientation |
| `plv #n L` | `handlePlv` | Updates player level |
| `pin #n X Y q0..q6` | `handlePin` | Overwrites player inventory |
| `pdi #n` | `handlePdi` | Removes player from map, closes their HUD, and logs death |
| `pex #n` | `handlePex` | Logs expulsion event |
| `pbc #n M` | `handlePbc` | Logs broadcast message |
| `pdr #n i` | `handlePdr` | Decrements tile resource, increments player inventory |
| `pgt #n i` | `handlePgt` | Decrements tile resource, increments player inventory |
| `pfk #n` | `handlePfk` | Logs egg-laying event |
| `pic X Y L #n...` | `handlePic` | Marks player as incanting |
| `pie X Y R` | `handlePie` | Clears incanting flag for players at (X, Y) |
| `enw #e #n X Y` | `handleEnw` | Adds egg to `gameState.eggs` |
| `ebo #e` | `handleEbo` | Removes egg (hatched) |
| `eht #e` | `handleEht` | Logs egg hatched event |
| `edi #e` | `handleEdi` | Removes egg (died) |
| `seg N` | `handleSeg` | Sets `gameState.winningTeam` |
| `smg M` | `handleSmg` | Appends server message to event log |
| `suc` | `handleSuc` | Logs unknown command |
| `sbp` | `handleSbp` | Logs bad parameter error |

## Outgoing command queue

The `NetworkClient` holds an internal `outQueue_` (a `std::queue<std::string>`). Commands like `requestInitialData()` push entries into this queue rather than sending them immediately. One command is dequeued and sent per call to `update()`, which runs once per frame. This guarantees one frame of separation between each send, preventing TCP coalescing on loopback.

## Asynchronous Requests (Post-Incantation)
When the server broadcasts the end of an incantation (`pie`), the GUI automatically queues a `plv` request for every player present on that tile via `gameState.pendingPlvRequests`. These requests are dispatched by the `Core` on the very next frame, ensuring the 3D floating level tags are instantly synchronized without manual user input.

## Error resilience

All numeric IDs received from the server pass through `extractId()`, which wraps `std::stoi` in a `try/catch(...)`. Any malformed or non-numeric token returns `-1`, and the corresponding handler silently discards the message.
