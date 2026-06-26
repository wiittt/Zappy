# Zappy

Zappy is a multiplayer network game. This repository contains the code for the server, the graphical client (GUI), and the artificial intelligence (AI).

## Server

The server is developed in **C++** and manages game state, client connections, and synchronization between all players.

### Prerequisites

You need a standard development environment for C++ projects:

```bash
sudo apt update && sudo apt install -y build-essential make
```

### Compilation

Compile the server from the root of the project with:

```bash
make zappy_server
```

*(Note: Use `make` to compile all project binaries: server, gui, ai).*

### Usage

To launch the server:

```bash
./zappy_server -p <port> -x <width> -y <height> -n <team> -c <clients> -f <frequency>
```

- `-p port`: Port on which the server will listen.
- `-x width`: Width of the game map.
- `-y height`: Height of the game map.
- `-n team`: Name of a team; repeat this option for each team.
- `-c clients`: Number of clients allowed per team.
- `-f frequency`: Game frequency.

## Graphical Client (GUI)

![alt](Documentation/GUI/key_art.png)

The graphical client is written in **C++20** and uses [Raylib](https://www.raylib.com/) for 3D rendering. It connects to the server as a passive observer, displaying the live game world and letting the user inspect players and tiles interactively.

### Architecture

The client follows a strict MVC separation behind interfaces:

- **`Core`** — main loop, owns `INetworkClient`, `IProtocolManager`, and `IRenderer`
- **`NetworkClient`** — TCP connection, non-blocking I/O, outgoing command queue
- **`ProtocolManager`** — parses every server message and updates `GameState`
- **`RaylibRenderer`** — 3D scene, HUD, menus, animation system

Full details are available in:
- [`Documentation/GUI/network_protocol.md`](Documentation/GUI/network_protocol.md)
- [`Documentation/GUI/graphics_engine.md`](Documentation/GUI/graphics_engine.md)

### Prerequisites: Raylib installation (Ubuntu / Linux)

```bash
sudo apt update && sudo apt install -y build-essential git cmake \
  libasound2-dev libx11-dev libxrandr-dev libxi-dev \
  libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev \
  libxinerama-dev libxkbcommon-dev

git clone https://github.com/raysan5/raylib.git && cd raylib
mkdir build && cd build
cmake .. -DBUILD_EXAMPLES=OFF
make && sudo make install
```

### Compilation

```bash
make zappy_gui
```

### Usage

```bash
./zappy_gui -p <port> [-h <machine>]
```

- `-p port`: Port the server is listening on.
- `-h machine`: Server hostname or IP. Defaults to `127.0.0.1`.

### Controls

| Input | Action |
|---|---|
| `ESC` | Return to main menu |
| Right click | Toggle free camera / cursor |
| Left click | Select a player or a tile |
| `↑` | Increase server time unit by 10 |
| `↓` | Decrease server time unit by 10 |



## Artificial Intelligence (AI)

The AI is coded in **Python** and has the task to handle the behavior of the client during the game.

### Prerequisites

Python 3 must be installed on your machine:

```bash
python3 --version  # should be 3.x
```

### Starting the AI

To start the AI, you will need to first launch the server. (see server part)
Once the server started, you will need to provide the required arguments defined below:

```bash
./zappy_ai -p port -n name -h machine
```

*(Note: Run `make zappy_ai` to generate the executable wrapper, or `make` for all binaries.)*

- `-p port`: Network port on which the server is listening.
- `-n name`: Name of the team to join.
- `-h machine`: (Optional) The server host. Default is `localhost`.

### Tests

We use `pytest` to test the AI functions.

To install pytest:

```bash
pip3 install pytest --break-system-packages
```

To run the tests:

```bash
make tests_ai
```

The test suite covers:

- Argument parsing (`test_parsing.py`)
- Server commands (`test_commands.py`)
- Message handling and broadcast (`test_message.py`)
- Elevation logic (`test_elevation.py`)


## Authors

- Gabriel Witkiewicz&emsp;&emsp;-&emsp;&emsp;gabriel.witkiewicz@epitech.eu
- Alaric Fiou &nbsp;&emsp;&emsp;&emsp;&emsp;&emsp;-&emsp;&emsp;alaric.fiou@epitech.eu
- Leandre Rocher&nbsp;&emsp;&emsp;&emsp;-&emsp;&emsp;leandre.rocher@epitech.eu
- Robin Wipff&emsp;&emsp;&emsp;&emsp;&emsp;-&emsp;&emsp;robin.wipff@epitech.eu


