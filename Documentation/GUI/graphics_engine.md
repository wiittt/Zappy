# GUI Graphics Engine

This document covers the rendering architecture of the Zappy graphical client.

## Technology

The renderer uses [Raylib](https://www.raylib.com/) with a custom-managed 3D perspective camera (`UpdateCameraPro`). Unlike earlier iterations, the engine now fully supports external 3D models (GLTF/OBJ) and 2D textures (PNG) loaded efficiently via an internal `AssetManager` using the RAII pattern.

## Architecture

The graphics layer sits behind the `IRenderer` interface, which `Core` holds via a `unique_ptr`. The concrete implementation is `RaylibRenderer`.

```
Core
 └── IRenderer
      └── RaylibRenderer
           ├── drawMenu
           ├── drawSettings
           ├── drawGame
           │    ├── handleGameInput
           │    ├── handleRaycast
           │    ├── draw3DScene
           │    │    ├── drawMap
           │    │    ├── drawEggs
           │    │    ├── drawPlayers  ← updatePlayerAnimations
           │    │    └── drawIncantations
           │    ├── drawFloatingLevels
           │    ├── drawHUD
           │    └── drawEventLog
           └── drawWinScreen
```

## Screens

| Screen | Description |
|---|---|
| `MENU` | Main menu with Play, Settings, Quit buttons |
| `SETTINGS` | Resolution, fullscreen toggle, FPS selector, Camera Sensitivity (+, -, Reset) |
| `GAME` | Full 3D world view with HUD |
| `WIN_SCREEN` | Displays the winning team name |

Screen transitions are stored in `gameState.currentScreen` and handled inside the renderer. Window and FPS changes from the settings screen are deferred via `pendingResolutionChange` and applied before `BeginDrawing()` on the next frame, preventing OpenGL state corruption.

## Configuration Serialization (Save/Load)

To ensure user preferences persist between application launches, the client implements a native, dependency-free configuration serializer reading and writing to a local `config.cfg` file.

- **Loading (`loadConfig`)**: Executed at the very beginning of `Core::run()`. It parses `key=value` strings (e.g., `windowWidth=1920`, `cameraSensitivity=0.10`). Corrupted values or manual edits that cause parsing errors are safely ignored via `try-catch(...)` blocks, falling back to default values. It then triggers `pendingResolutionChange` to apply the loaded settings on the first frame.
- **Saving (`saveConfig`)**: Executed safely at the end of the `Core::run()` lifecycle, writing the current `GameState::Settings` structure back to the disk.

## Audio Engine

The client features a lightweight, event-driven audio system powered by Raylib's native audio device. It is specifically designed to be non-intrusive, focusing only on major game events to prevent sound overlapping (cacophony) when the server runs at high speeds (`sgt`).

### Architecture
- **Asset Management**: Handled by the `AssetManager`. Background music (`Music`) is streamed directly from the disk to minimize RAM usage, while Sound Effects (`Sound`) are fully loaded into memory for zero-latency playback.
- **Event-Driven Queue**: The pure-logic `ProtocolManager` never plays sounds directly. Instead, when a specific network event occurs, it pushes a `SoundType` enum into the `gameState.pendingSounds` vector.
- **Playback & Cleanup**: At the start of every render frame, `RaylibRenderer::playPendingSounds()` updates the music stream, processes all requested SFX in the queue, and immediately clears it. Raylib's `PlaySound` function automatically restarts a sound if it is already playing, which naturally prevents deafening audio stacking if 10 players die on the exact same frame.

### Audio Triggers
| Event | Network Command | Sound Type |
|-------|-----------------|------------|
| **BGM** | *None (Init)* | Continuous ambient background music (low volume). |
| **Broadcast** | `pbc` | Sonar or ping effect. |
| **Incantation** | `pic` | Mystical chime (queued uniquely per tile to avoid spam). |
| **Death** | `pdi` | Deactivation or "poof" sound. |
| **Win Screen** | `seg` | Short triumphant fanfare. |

## 3D Scene

### Map

The map is constructed using 3D models (e.g., grass blocks). To avoid Z-fighting and provide a clean tactical look, a unified mathematical grid is drawn over the entire map using single-pixel-thick lines (`DrawLine3D`). 

Resources are rendered using a **Billboarding** technique (2D textures always facing the camera). They feature an organic, time-based sinusoidal levitation animation (`GetTime()`), offset per resource type to avoid overlapping.

### Resources Mapping

Les ressources sont affichées en mode Billboard en utilisant les textures suivantes :

| Icon | Resource Name | Description |
|:---:|---|---|
| <img src="../../assets/textures/food.png" width="32"> | **Food** | Food (To keep player alive) |
| <img src="../../assets/textures/linemate.png" width="32"> | **Linemate** | Gems for level 1+ |
| <img src="../../assets/textures/deraumere.png" width="32"> | **Deraumere** | Gems for level 2+ |
| <img src="../../assets/textures/sibur.png" width="32"> | **Sibur** | Gems for level 3+ |
| <img src="../../assets/textures/mendiane.png" width="32"> | **Mendiane** | Gems for level 4+ |
| <img src="../../assets/textures/phiras.png" width="32"> | **Phiras** | Gems for level 5+ |
| <img src="../../assets/textures/thystame.png" width="32"> | **Thystame** | Gems for level 6+ |

### Players

Players are represented by 3D models dynamically scaled during their spawn and death. 
A Field of View (FOV) cone can be toggled via the UI, which calculates and highlights the exact tiles the player can see based on their level and orientation directly on the ground mesh.

#### Animation system

`VisualPlayer` is the renderer-side representation of a player, decoupled from the `Player` struct in `GameState`. It holds interpolated position, direction, and a scale factor used for spawn/death animations.

Each frame, `updatePlayerAnimations` runs three passes:

1. **`syncVisualPlayers`** — creates new `VisualPlayer` entries for newly connected players and updates target position/direction for existing ones.
2. **`markDyingPlayers`** — sets `isDying = true` for players that no longer exist in `gameState.players`.
3. **`animateVisualPlayers(dt)`** — applies lerp-based movement and rotation, scales up on spawn, scales down on death, and removes fully-dead entries.

### Eggs

Eggs are rendered as small white egg sprite, offset from the tile center.

### Incantations

A translucent blue cylinder is drawn above any player whose `isIncanting` flag is set.

### VFX & Broadcasts

When a player broadcasts a message (`pbc`), a visual shockwave is rendered at their position. It uses an additive blending mode (`BLEND_ADDITIVE`) to create a glowing cylinder that expands and fades out over 1.5 seconds, accompanied by floating text in 3D space.

## HUD

### Tile HUD

When a tile is selected by left-click, a panel in the top-left corner shows all seven resource counts for that tile.

### Player HUD

When a player is selected by left-click, a panel in the top-right corner shows the player's level and full inventory. Selecting a new player triggers a `pin` request to the server, which responds with the authoritative inventory.

### Floating labels

For each player visible in the scene, a label showing `Lvl X | TeamName` is projected from world space to screen space and drawn above their head.

### Event log

The last five server events (broadcasts, resource picks/drops, expulsions, egg events) are shown in the bottom-left corner.

## Camera

The camera uses a custom implementation based on `UpdateCameraPro` to bypass OS trackpad limitations and support simultaneous keyboard and mouse inputs.
- It natively supports both **AZERTY (ZQSD)** and **QWERTY (WASD)** layouts simultaneously.
- When the cursor is hidden (right-click), the user controls the camera freely.
- When the cursor is visible, the camera freezes to allow UI interaction and raycasting selection.
- Five predefined camera presets are available, automatically centering on the map's mathematical midpoint.

## Raycasting

Left-click fires a ray from the camera through the clicked screen pixel. Collision is checked first against player bounding boxes, then against tile bounding boxes. The closest hit wins. When a player is newly selected, `pendingPinRequest` is raised so `Core` sends a `pin` command on the next frame.

## Input bindings

| Key / Button | Action |
|---|---|
| `ESC` | Return to main menu |
| `Right click` | Toggle cursor / free camera |
| `Left click` | Select player or tile |
| `W/A/S/D` or `Z/Q/S/D` | Move camera on X and Z axes |
| `Space` / `Left Shift` | Elevate / Lower camera on Y axis |
| `1` to `5` | Trigger Camera Presets (Top, Iso, Front, Side, Global) |
| `U` | Toggle Field of View (FOV) visualization |
| `↑` | Increase server time unit by 10 (max 1000) |
| `↓` | Decrease server time unit by 10 (min 1) |
