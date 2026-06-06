# Tower of Hanoi

A Tower of Hanoi implementation in two versions: a text-based terminal game written in C++, and a fully interactive browser-based GUI built with HTML/CSS/JS.

---

## Project Structure

```
Tower of Hanoi/
├── Tower_of_Hanoi.cpp        # Terminal game (C++)
├── tower_of_hanoi.html       # Web GUI (single HTML file)
└── README.md
```

---

## How to Play

Move all discs from peg **A** to peg **C** following two rules:

- Only one disc may be moved at a time.
- A larger disc may never be placed on top of a smaller one.

The minimum number of moves to solve *n* discs is **2ⁿ − 1**.

---

## C++ Version

### Requirements

- A C++ compiler with C++17 support (`g++` recommended)

### Compile

```bash
g++ -std=c++17 -o Tower_of_Hanoi Tower_of_Hanoi.cpp
```

> **Note:** Do not use `gcc` — it will not link the C++ standard library. Always use `g++` for `.cpp` files.

### Run

```bash
./Tower_of_Hanoi
```

### Commands

| Input | Action |
|---|---|
| `A C` / `AC` / `A->C` | Move top disc from peg A to peg C |
| `solve` | Watch the auto-solver play through the optimal solution |
| `reset` / `r` | Restart with the same number of discs |
| `quit` / `q` | Exit the game |

### Features

- Choose 1–8 discs at startup
- ASCII board redrawn after every move
- Move counter with optimal move count always displayed
- Step-by-step auto-solver
- Input validation — illegal moves are rejected with an error message

---

## Web GUI Version

### Requirements

Any modern web browser. No server, no dependencies, no installation.

### Run

Open `tower_of_hanoi.html` directly in a browser:

```bash
# Linux / macOS
xdg-open tower_of_hanoi.html   # Linux
open tower_of_hanoi.html        # macOS

# Or just double-click the file in your file manager
```

### Controls

**Mouse:**
- Click a peg to select it (the top disc lifts to indicate selection)
- Click another peg to move the disc there
- Click the same peg again to deselect

**Keyboard shortcuts:**

| Key | Action |
|---|---|
| `1` / `2` / `3` | Select peg A / B / C |
| `R` | Reset game |
| `Ctrl + Z` | Undo last move |

**Buttons:**

| Button | Action |
|---|---|
| ↺ Reset | Restart the current disc count |
| ▶ Auto-Solve | Animate the optimal solution step by step |
| ↩ Undo | Step back one move |
| Discs dropdown | Change number of discs (1–8) |

### Features

- 1–8 discs with a dropdown selector
- Animated disc movement with visual lift effect on selection
- Color-coded discs (each size has a unique color)
- Live move counter and optimal move count
- Undo support — step back any number of moves
- Auto-solver with animated playback and a scrollable move log
- Win screen showing your moves vs the optimal count
- Fully self-contained — works offline, no internet required after load

---

## Rules Recap

1. Only the top disc on a peg can be moved.
2. A disc can only be placed on an empty peg or on top of a larger disc.
3. Goal: move the entire tower from peg A to peg C.

---

## License

This project is released for personal and educational use.
