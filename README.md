# Chess-Master

A lightweight chess engine built for playing games and analyzing positions from the command line or any UCI-compatible chess interface.

Give it a board position, pick a search depth, and it returns the strongest move it finds—ready for casual games, engine matches, or quick position checks.

## What You Can Do

- **Play against it** inside chess GUIs such as Cute Chess or Arena
- **Analyze any position** from the starting board or a custom FEN string
- **Control search depth** to trade off speed for stronger play
- **Follow along live** with score and depth updates as it thinks

## How to Use

### 1. Build the engine
Make sure you have CMake 3.20+ and a C++20 compiler installed, then run:

```bash
cmake -S src -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### 2. Run in a chess GUI
Add the compiled `ChessMaster` executable as a **UCI engine** in Cute Chess, Arena, or another UCI-compatible app, choose a fixed depth, and start a game.

### 3. Or run from the terminal
Start the executable and enter UCI commands directly:

```text
uci
isready
position startpos
go depth 6
quit
```

You can also load a custom position:

```text
position fen <your-fen-string>
go depth 6
```
