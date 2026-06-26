# Zappy AI

The AI client is written in **Python 3** and drives a Trantorian autonomously.

## Usage

```bash
./zappy_ai -p <port> -n <team> -h <machine> [--log]
```

- `-p port`: Server port
- `-n name`: Team name
- `-h machine`: Server host (default: `localhost`)
- `-l`: Enable send/receive logging

## How it works

Each game loop iteration the AI:

1. Checks its inventory
2. Looks around for resources
3. Moves toward food or needed stones
4. Attempts elevation if conditions are met

## Strategies

The AI randomly picks a personality at startup:

| Strategy | Food threshold | Explores | Coordinates |
| --- | --- | --- | --- |
| Collector | 10 | random | yes |
| Scout | 5 | forward | no |
| Survivor | 25 | spiral | no |

## Tests

```bash
make tests_ai
```
