# Zappy

Zappy is a multiplayer network game. This repository contains the code for the server, the graphical client (GUI), and the artificial intelligence (AI).

<img width="728" height="406" alt="KeyNote Zappy" src="https://github.com/user-attachments/assets/f9832de4-854e-439f-b3b7-e46de7303427" />


## Server

The server is developed in **C++** and manages game state, client connections, and synchronization between all players.

### Prerequisites

You need a standard development environment for C projects:

```bash
sudo apt update && sudo apt install -y build-essential git cmake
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

The graphical client is developed in **C++20** and uses the **Raylib** library for rendering (currently 2D isometric, planned to evolve to 3D). It is based on a highly decoupled MVC architecture.

### Prerequisites: Raylib Installation (Ubuntu / Linux)

To compile and run the graphical client, you first need to install Raylib and its dependencies on your machine:

```bash
# 1. Update packages and install required dependencies
sudo apt update && sudo apt install -y build-essential git cmake libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libxkbcommon-dev

# 2. Clone the official raylib repository
git clone https://github.com/raysan5/raylib.git && cd raylib

# 3. Create the build folder and compile
mkdir build && cd build
cmake .. -DBUILD_EXAMPLES=OFF  # Optional: change OFF to ON if you want the examples
make

# 4. Install the library on the system
sudo make install
```

### Compilation

Once Raylib is installed, you can compile the graphical client with the following command at the root of the project:

```bash
make zappy_gui
```

*(Note: Use `make` to compile all project binaries: server, gui, ai).*

### Usage

To launch the graphical client and connect to the server:

```bash
./zappy_gui -p <port> [-h <machine>]
```

- `-p port`: Network port on which the server is listening.
- `-h machine`: (Optional) The server host. Default is `127.0.0.1`.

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
