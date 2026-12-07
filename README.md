# Chess

A chess application with a **Python/Pygame interface** and a separate **C++ chess engine**. The GUI communicates with the engine through a small standard-input/standard-output command interface.

## Features

- Local two-player chess.
- Play against the C++ engine.
- Choose whether to play as White or Black.
- Adjust the engine search depth from the settings screen.
- Highlight legal destinations when selecting a piece.
- Pawn promotion choice (queen, rook, bishop or knight).
- Checkmate and stalemate detection.
- C++ move generation using a 0x88 board representation.
- Negamax search with alpha-beta pruning.
- Material evaluation and piece-square tables.
- Engine search runs on a background thread so the Pygame window can continue processing events while the engine thinks.

## Requirements

- Python 3.10 or newer.
- A C++20 compiler. The build instructions below use `g++` (for example, MinGW-w64/MSYS2 on Windows).
- Pygame, installed through `requirements.txt`.

## Setup (Windows)

Clone or download the repository, then open a terminal in the repository's root directory (the directory containing `main.py` and `main.cpp`).

### 1. Create a Python environment and install Pygame

```powershell
py -m venv .venv
.venv\Scripts\Activate.ps1
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

If PowerShell blocks activation, either allow script activation for your user or run the commands from a terminal where the virtual environment can be activated. You can also install the dependency with `py -m pip install pygame`.

### 2. Build the C++ engine

Make sure `g++` is available in your terminal, then run:

```powershell
g++ -std=c++20 -O3 -DNDEBUG main.cpp Board.cpp MoveGenerator.cpp Search.cpp -o chess_engine.exe
```

The executable must be named **`chess_engine.exe`** and placed in the repository root, alongside `engine_connection.py`. `engine_connection.py` looks for the executable in that location.

Alternatively, run `build_engine.bat` from the repository root.

### 3. Launch the game

Run the application from the repository root so the relative paths to the image assets resolve correctly:

```powershell
py main.py
```

## Project structure

```text
Chess/
├── assets/                 # Chess-piece images and other bundled assets
├── Board.cpp / Board.hpp  # Board state, FEN setup and move application
├── Move.hpp                # Move representation
├── MoveGenerator.cpp       # Pseudo-legal/legal move generation and perft
├── MoveGenerator.hpp
├── MoveHistory.hpp         # State required to undo simulated moves
├── Search.cpp              # Position evaluation and negamax search
├── Search.hpp
├── main.cpp                # C++ engine command loop
├── engine_connection.py    # Python-to-C++ subprocess communication
├── game.py                 # Game rules and GUI state
├── renderer.py             # Pygame board and piece rendering
├── main.py                 # Application entry point
├── requirements.txt
└── build_engine.bat
```

## Engine implementation

The C++ engine stores the board in a 128-entry array using the 0x88 representation. Move generation covers ordinary piece movement and special moves such as castling, en passant and promotion. Search uses negamax with alpha-beta pruning. The current evaluation combines material values with piece-square tables, including separate king tables for the opening/middlegame and endgame.

The Python application starts the C++ engine as a persistent subprocess. Commands and responses are exchanged through standard input and output. The interface is a project-specific protocol; it is **not UCI**.

## Testing the move generator

The engine accepts a `PERFT <depth>` command when run directly. Starting-position perft results should be:

| Depth | Expected nodes |
|---:|---:|
| 1 | 20 |
| 2 | 400 |
| 3 | 8,902 |
| 4 | 197,281 |
| 5 | 4,865,609 |

For a quick manual check, build the executable, open a terminal in the repository root, run `chess_engine.exe`, enter `PERFT 5`, and then enter `QUIT` to exit. These starting-position counts were checked against the included engine source during preparation of this README; they are not a substitute for testing additional special-move positions.

## Current limitations

- The engine is a learning project and is not intended to compete with established chess engines.
- The engine interface is custom rather than UCI-compatible.
- The current search/evaluation is relatively basic; it does not include an opening book or endgame tablebases.
- Draw handling is incomplete. Do not assume that all repetition, 50-move/75-move and insufficient-material draw rules are implemented.
- `ChessEval.pth`, if retained in the repository, is not loaded by this application. The active C++ evaluator is implemented in `Search.cpp` using material values and piece-square tables.

## License

Add the license you intend to distribute this project under. If you choose MIT, include the standard MIT `LICENSE` file and your copyright notice.
