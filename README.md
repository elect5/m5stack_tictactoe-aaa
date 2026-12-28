# Four games for the M5Stack Core2

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Tic-Tac-Toe, Tetris, Snake and Tilt-Maze in one firmware, with a touch menu, vibration and light effects.

## Install

You need an M5Stack Core2, a USB-C cable that carries data, and [PlatformIO](https://platformio.org/install).

```bash
git clone https://github.com/elect5/m5stack_tictactoe-aaa.git
cd m5stack_tictactoe-aaa
pio run --target upload
```

The first build downloads the ESP32 tools and takes a few minutes. After the upload the device starts with the game menu.

## Controls

The three round touch buttons below the screen are A (left), B (middle) and C (right).

| Screen | A | B | C | Touch or tilt |
|---|---|---|---|---|
| Menu | Next game | Previous game | Open the game | Tap a game to select it |
| Tic-Tac-Toe | | | Back to the menu | Tap a square. You play X, the device plays O |
| Tetris | Start, then move right | Move left | Back to the menu | |
| Snake | Start | Turn right | Back to the menu | |
| Tilt-Maze | Start, next level | Calibrate (before the start) | Back to the menu | Tilt the device to roll the ball |

**Known limit:** pieces in Tetris cannot be turned yet. No button is assigned to it.

## If something does not work

- **The computer does not see the device:** try another cable. On Windows, install the CP210x or CH9102 driver from the [M5Stack download page](https://docs.m5stack.com/en/download).
- **The build fails in `M5Core2`:** keep the `platform` version that `platformio.ini` names. The library does not build with the newest ESP32 tools.
- **The ball rolls by itself:** put the device on a flat table and press B before the start.

## What is where

| Path | Content |
|---|---|
| `src/main.ino` | The whole firmware |
| `platformio.ini` | Build settings |
| `docs/` | How the graphics, the vibration and lights, and Tilt-Maze work, and the notes for release 1.0.0 |
| `archive/` | An older version split into an engine and separate games, with its tests and guides. It is not part of the build |

## License

[MIT](LICENSE)
