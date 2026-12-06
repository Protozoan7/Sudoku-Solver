# Sudoku Solver and Game in C

A menu-driven Sudoku game written in C. Load a puzzle from a file, play it in the terminal with every move checked against the rules, or let the program solve it instantly using recursive backtracking.

## Features

- **Load a puzzle** from a text file
- **Play in the terminal**: enter moves as `row column number`
- **Move checking**: a move that repeats a number in its row, column or 3×3 box is rejected
- **Protected cells**: the numbers given in the puzzle can't be overwritten
- **Auto-solve** any valid puzzle using backtracking
- **Save your progress** back to the puzzle file
- **Input handling**: typing letters or out-of-range values won't crash or freeze the program

## Demo

```
---------------------------------------------
                  SUDOKU
---------------------------------------------
Enter option number to play
1.Load puzzle
2.Display puzzle
3.Play
4.Solve puzzle
5.Exit
---------------------------------------------
Enter option number:4
---------------------------------------------
Solved:
5 3 4 | 6 7 8 | 9 1 2
6 7 2 | 1 9 5 | 3 4 8
1 9 8 | 3 4 2 | 5 6 7
------+-------+------
8 5 9 | 7 6 1 | 4 2 3
4 2 6 | 8 5 3 | 7 9 1
7 1 3 | 9 2 4 | 8 5 6
------+-------+------
9 6 1 | 5 3 7 | 2 8 4
2 8 7 | 4 1 9 | 6 3 5
3 4 5 | 2 8 6 | 1 7 9
```

## Getting Started

### Requirements

- A C compiler such as GCC, or an IDE like Code::Blocks or Dev-C++
- No external libraries, only `stdio.h` and `stdbool.h`

### Build and run

```bash
git clone <your-repo-url>
cd <your-repo-folder>
gcc sudoku.c -o sudoku
./sudoku
```

On Windows, run `sudoku.exe` instead.

`grids.txt` must be in the same folder the program runs from. If you see `Could not open file`, the program can't find it.

## How to Play

1. Choose **1** to load the puzzle from `grids.txt`.
2. Choose **3** to start playing.
3. Enter a move as `row column number`, with rows and columns numbered 1 to 9:
   ```
   Your move: 1 3 4
   ```
4. Use `0` as the number to clear a cell you filled, for example `1 3 0`.
5. Enter `0 0 0` to stop playing. The program then asks whether to save your grid to `grids.txt`.

Choose **4** at any time to have the program solve the puzzle.

> **Note:** saving overwrites `grids.txt`. Keep a backup copy of the original puzzle if you want to replay it.

## Puzzle File Format

`grids.txt` holds one puzzle: 9 rows of 9 digits separated by spaces, with `0` for an empty cell.

```
5 3 0 0 7 0 0 0 0
6 0 0 1 9 5 0 0 0
0 9 8 0 0 0 0 6 0
8 0 0 0 6 0 0 0 3
4 0 0 8 0 3 0 0 1
7 0 0 0 2 0 0 0 6
0 6 0 0 0 0 2 8 0
0 0 0 4 1 9 0 0 5
0 0 0 0 8 0 0 7 9
```

To try a different puzzle, replace the contents of this file.

## How the Solver Works

The solver uses **backtracking**, a trial-and-error method built on recursion:

1. Find the first empty cell.
2. Try the numbers 1 to 9 in it.
3. If a number is valid, place it and recursively solve the rest of the grid.
4. If that leads to a dead end, erase the number and try the next one.
5. If no number fits, return failure so the previous cell can change its choice.
6. When no empty cells are left, the puzzle is solved.

A number is valid if it doesn't already appear in the same row, column or 3×3 box. The box's top-left corner is found with:

```c
startrow = row - row % 3;
startcol = col - col % 3;
```

## Code Structure

| Function | Purpose |
|---|---|
| `loadpuzzle()` | Reads the grid from `grids.txt` |
| `displaygrid()` | Prints the grid with lines between the 3×3 boxes |
| `isvalid()` | Checks whether a number can go in a cell |
| `solve()` | Solves the puzzle with recursive backtracking |
| `playmanually()` | Runs the interactive play mode |
| `iscomplete()` | Checks whether every cell is filled |
| `savepuzzle()` | Writes the grid back to `grids.txt` |

The grid is a `9×9` integer array, passed to every function through a pointer, `int (*gridp)[9][9]`.

## C Concepts Used

- 2D arrays
- Functions
- Pointers
- Recursion
- File handling (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Loops and conditional statements
- Input validation with `scanf`'s return value

## Possible Improvements

- Choose from several puzzles in one file
- A 4×4 mode for quicker games
- A hint option that fills in one correct cell
- Generating new random puzzles
