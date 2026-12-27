# Chess Engine (C++ Backend)

## Overview

A two-player chess engine implemented in C++ using object-oriented design principles. The backend handles full board state management, move validation, check, self-check prevention, and checkmate detection. It communicates with a C# graphical frontend (`chessGraphics.exe`) over Windows Named Pipes using a lightweight text-based application protocol.

![Chess Engine GUI and Named Pipe IPC Console](docs/screenshot.png)

## Technical Architecture

The project separates game logic (C++ backend) from rendering and user input (C# frontend) through an IPC layer (`Pipe.h`).

### Class Hierarchy

```mermaid
classDiagram
    class Board {
        -Piece* _board[8][8]
        -Piece* _lastCaptured
        -int _currentTurn
        +SetBoard(board)
        +getBoard() char*
        +handleMove(place) int
        +MovePiece(place)
        +undoMove(place, captured)
        +isCheck(kingColor) bool
        +isCheckMate(color) bool
        +checkMoveInput(place) int
    }

    class Piece {
        <<abstract>>
        -string _place
        -int _color
        -char _type
        +move(place, b)* int
    }

    class Pipe {
        +connect() bool
        +sendMessageToGraphics(msg) bool
        +getMessageFromGraphics() string
        +close()
    }

    Board *-- Piece : owns 8x8 grid
    Piece <|-- King
    Piece <|-- Queen
    Piece <|-- Rook
    Piece <|-- Bishop
    Piece <|-- Knight
    Piece <|-- Pawn
```

The editable Draw.io source diagram is available in `chessPJ_design.drawio`.

### Move Execution Flow

```mermaid
sequenceDiagram
    participant GUI as Frontend GUI (chessGraphics.exe)
    participant Pipe as Named Pipe (Pipe.h)
    participant Board as C++ Engine (Board)
    participant Piece as Derived Piece

    Board->>Pipe: Initial 66-char board string
    Pipe->>GUI: Render starting board

    loop Until "quit"
        GUI->>Pipe: Move string (e.g. "e2e4")
        Pipe->>Board: handleMove("e2e4")
        Board->>Board: checkMoveInput() [codes 2, 3, 5, 7]
        Board->>Piece: piece->move("e2e4", this) [code 6]
        Piece->>Board: MovePiece() (saves _lastCaptured)
        Board->>Board: isCheck(currentTurn)?
        alt Self-check detected
            Board->>Board: undoMove() + restore _lastCaptured
            Board-->>Pipe: Status code 4
        else Legal move
            Board->>Board: delete capturedPiece
            Board->>Board: isCheck(opponent) & isCheckMate(opponent)
            Board-->>Pipe: Status code 0 / 1 / 8
        end
        Pipe->>GUI: Update board or display error
    end
```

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

## License

This project is licensed under the [MIT License](LICENSE).
