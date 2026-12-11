# Sudoku Game

A Sudoku game built with **C** and **Raylib**, featuring an interactive graphical interface, keyboard controls, and visual highlighting to make solving puzzles more intuitive.

## Overview

This project is a simple desktop Sudoku game developed in C using the Raylib graphics library.

The game features a 9×9 Sudoku board where players can select empty cells, enter numbers, and solve the puzzle while keeping track of their remaining attempts.

## Features

- **Interactive 9×9 Sudoku board**
- **Mouse-based cell selection**
- **Keyboard number input** (1–9 and numeric keypad)
- **Cell highlighting** for the selected row, column, and 3×3 region
- **Answer validation** with automatic checking
- **Score system** with 5 initial attempts
- **Number deletion** using Backspace or Delete
- **Resizable game window**
- **Custom graphical assets and typography**

## Technologies

| Technology | Purpose |
|---|---|
| C | Core game logic |
| Raylib | Graphics, rendering, and input handling |
| CMake | Build configuration |
| GCC | C compiler |
| Git | Version control |

## Project Structure

```text
sudoku/
├── dev_data/           # Game assets (images and fonts)
├── external/
│   └── raylib/         # Raylib library
├── include/
│   ├── game.h          # Game structures and declarations
│   └── render.h        # Rendering structures and declarations
├── src/
│   ├── main.c          # Application entry point
│   ├── game.c          # Game logic and input handling
│   └── render.c        # Rendering and visual elements
├── test/               # Testing files
├── CMakeLists.txt      # CMake configuration
├── run.sh              # Build and launch script
└── run_t.sh            # Test execution script
```

## Getting Started

### Prerequisites

Make sure you have the following installed:

- GCC
- CMake (3.16 or newer)
- Make
- Git
- Raylib and its required system dependencies

### Clone the repository

```bash
git clone https://github.com/Ahmedxs1/sudoku.git
cd sudoku
```

### Build and run

Create a build directory and compile the project:

```bash
mkdir -p build
cd build
cmake ..
make
```

Run the game:

```bash
./game
```

Alternatively, from the project root, use the provided script:

```bash
bash run.sh
```

## How to Play

1. Launch the game.
2. Click on an empty cell to select it.
3. Enter a number between **1 and 9** using your keyboard or numeric keypad.
4. The selected cell's row, column, and 3×3 region are highlighted.
5. Enter the correct number to fill the cell.
6. Incorrect answers decrease your remaining score.
7. Use **Backspace** or **Delete** to erase a number from a cell.
8. Complete the board to win!

**Important:** You start with 5 attempts. Incorrect answers consume one attempt.

## Controls

| Input | Action |
|---|---|
| Left Mouse Button | Select a cell |
| `1` – `9` | Enter a number |
| Numpad `1` – `9` | Enter a number |
| `Backspace` | Erase a number |
| `Delete` | Erase a number |
| Window Close | Exit the game |

## Architecture

The project separates game logic from rendering to keep the code organized and maintainable.

- **Game (`game.c` / `game.h`)**: Manages the Sudoku board, player input, answer validation, score, and game state.
- **Renderer (`render.c` / `render.h`)**: Handles drawing the board, numbers, background, selected cells, and visual highlights.
- **Main (`main.c`)**: Initializes Raylib, creates the game and renderer instances, and runs the main game loop.

## Current Limitations

- The game currently uses a predefined Sudoku puzzle.
- The solution is predefined rather than generated dynamically.
- Difficulty selection and multiple puzzles are not yet implemented.

## Future Improvements

- [ ] Sudoku puzzle generation
- [ ] Multiple difficulty levels
- [ ] Random puzzle selection
- [ ] Victory and game-over screens
- [ ] Pause and restart functionality
- [ ] In-game hints
- [ ] Improved UI and animations
- [ ] Persistent high scores

## License

This project is open-source. A license has not yet been specified.

---

**Developed by [Ahmedxs1](https://github.com/Ahmedxs1)**

[View the source code on GitHub](https://github.com/Ahmedxs1/sudoku)
