# GUI Graphics Engine

This document covers the rendering architecture of the Zappy graphical client.

## Technology

The renderer uses [Raylib](https://www.raylib.com/) with a 3D perspective camera (`Camera3D`, `CAMERA_FREE` mode). Everything is drawn with Raylib primitives — no external model files are required.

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
| `SETTINGS` | Resolution, fullscreen toggle, FPS selector |
| `GAME` | Full 3D world view with HUD |
| `WIN_SCREEN` | Displays the winning team name |

Screen transitions are stored in `gameState.currentScreen` and handled inside the renderer. Window and FPS changes from the settings screen are deferred via `pendingResolutionChange` and applied before `BeginDrawing()` on the next frame, preventing OpenGL state corruption.

## 3D Scene

### Map

The map is a flat grid of cubes. Tile colors alternate in a checkerboard pattern. Resource spheres are drawn on top of tiles at fixed offsets per resource type:

| Resource | Color |
|---|---|
| Food | Red |
| Linemate | Blue |
| Sibur | Green |

### Players

Each player is rendered as a purple cylinder with a yellow vision cone pointing in their orientation direction.

#### Animation system

`VisualPlayer` is the renderer-side representation of a player, decoupled from the `Player` struct in `GameState`. It holds interpolated position, direction, and a scale factor used for spawn/death animations.

Each frame, `updatePlayerAnimations` runs three passes:

1. **`syncVisualPlayers`** — creates new `VisualPlayer` entries for newly connected players and updates target position/direction for existing ones.
2. **`markDyingPlayers`** — sets `isDying = true` for players that no longer exist in `gameState.players`.
3. **`animateVisualPlayers(dt)`** — applies lerp-based movement and rotation, scales up on spawn, scales down on death, and removes fully-dead entries.

### Eggs

Eggs are rendered as small white spheres with wireframe outlines, offset from the tile center.

### Incantations

A translucent blue cylinder is drawn above any player whose `isIncanting` flag is set.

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

The camera uses Raylib's built-in `CAMERA_FREE` mode when the cursor is hidden (right-click to toggle). When the cursor is visible, camera movement is disabled so the player can interact with the HUD and select entities.

## Raycasting

Left-click fires a ray from the camera through the clicked screen pixel. Collision is checked first against player bounding boxes, then against tile bounding boxes. The closest hit wins. When a player is newly selected, `pendingPinRequest` is raised so `Core` sends a `pin` command on the next frame.

## Input bindings

| Key / Button | Action |
|---|---|
| `ESC` | Return to main menu |
| `Right click` | Toggle cursor / free camera |
| `Left click` | Select player or tile |
| `↑` | Increase server time unit by 10 (max 1000) |
| `↓` | Decrease server time unit by 10 (min 1) |
