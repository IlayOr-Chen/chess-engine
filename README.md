# Chess Engine (C++ Backend)

## Overview

A two-player chess engine implemented in C++ using object-oriented design principles. The backend handles full board state management, move validation, check, self-check prevention, and checkmate detection. It communicates with a C# graphical frontend (`chessGraphics.exe`) over Windows Named Pipes using a lightweight text-based application protocol.

## Technical Architecture

The project separates game logic (C++ backend) from rendering and user input (C# frontend) through an IPC layer (`Pipe.h`).

### Class Hierarchy
- **`Board`**: Owns the `8x8` grid of `Piece*`, tracks the active player turn, validates move coordinates and ownership, executes and reverts moves (`MovePiece` / `undoMove`), and evaluates check and checkmate states.
- **`Piece` (Abstract Base Class)**: Stores common piece state (`_place`, `_color`, `_type`) and defines the pure virtual interface `virtual int move(const std::string place, Board* b) = 0`.
- **Derived Piece Classes**: `King`, `Queen`, `Rook`, `Bishop`, `Knight`, and `Pawn` each implement piece-specific movement rules and path-obstruction checks.

The class design diagram is available in `chessPJ_design.drawio`.

### Frontend-Backend Protocol
1. **Initialization**: On startup, the backend sends a 66-character null-terminated string representing the 64 board squares (top-left to bottom-right, uppercase for white, lowercase for black, `#` for empty) followed by the starting player (`0` for white, `1` for black).
2. **Move Loop**: The frontend sends 4-character move strings (e.g., `e2e4`), and the backend responds with a single-digit status code (`0`-`8`) until `"quit"` is received:
   - `0`: Valid move
   - `1`: Valid move (opponent in check)
   - `2`: Invalid move (empty source square or opponent's piece)
   - `3`: Invalid move (destination occupied by current player's piece)
   - `4`: Invalid move (move leaves current player in check)
   - `5`: Invalid move (out-of-bounds square indexes)
   - `6`: Invalid move (illegal movement pattern or blocked path)
   - `7`: Invalid move (source and destination squares are identical)
   - `8`: Valid move (checkmate)

## Key Features / Challenges Solved

- **Polymorphic Move Validation**: Uniformly dispatches move validation across all six piece types through the abstract `Piece` interface while resolving circular dependencies between `Board` and `Piece` via forward declarations.
- **Zero-Allocation Move Simulation and Rollback**: `MovePiece` temporarily holds captured pieces instead of deleting them immediately, allowing `handleMove`, `isCheck`, and `isCheckMate` to simulate moves and revert them safely via `undoMove` without heap allocations or memory leaks.
- **Check and Checkmate Detection**: Evaluates self-check priority before opponent check and scans all legal escape moves for the threatened player to detect checkmate (`code 8`).
- **Manual Memory Management**: Proper polymorphic destruction via virtual destructors and clean allocation/deallocation matching across the board and IPC buffers.

## Tech Stack

- **Language**: C++ (MSVC)
- **IDE / Build System**: Visual Studio (`ChessProjectVS.sln` / MSBuild)
- **IPC**: Windows API Named Pipes (`Pipe.h`)
- **Frontend**: Prebuilt C# GUI (`chessGraphics.exe`)
- **Design**: Draw.io (`chessPJ_design.drawio`)

## How to Run

### Prerequisites
- Windows OS
- Visual Studio with the Desktop development with C++ workload (or MSBuild)

### Build and Launch
1. Open `ChessProjectVS/ChessProjectVS.sln` in Visual Studio and build the solution (e.g., `Debug | x64`), or build via MSBuild:
   ```powershell
   msbuild ChessProjectVS\ChessProjectVS.sln /p:Configuration=Debug /p:Platform=x64
   ```
2. Start the graphical frontend by running `chessGraphics.exe` from the repository root.
3. Run the compiled backend executable (`ChessProjectVS\x64\Debug\ChessProjectVS.exe` or directly from Visual Studio).
4. Once connected via the Named Pipe, the board initializes in the GUI and turns alternate between White and Black.
