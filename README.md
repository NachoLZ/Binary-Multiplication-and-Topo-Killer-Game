# University Homework: Binary Multiplication and Topo Killer Game

This repository contains the source code for a university assignment that consists of two separate C/C++ projects:

1.  A binary number multiplier.
2.  A "Topo Killer" (Whack-a-Mole) game implemented using processes and pipes.

## 1. Binary Multiplication

This program multiplies two binary numbers of a given bit length.

### How it works

The program reads from an `input.txt` file. Each line of this file should contain three space-separated values:

1.  `N`: An integer representing the number of bits for the binary numbers.
2.  `num1`: The first binary number as a string of `N` bits.
3.  `num2`: The second binary number as a string of `N` bits.

The program performs multiplication using a matrix-based approach, simulating manual long multiplication, and then prints the binary result to the console.

### Source Code

*   `main.cpp`
*   `docmac.cpp` (Note: This is a duplicate of `main.cpp`)

### How to Compile and Run

You can compile the C++ source file using a C++ compiler like g++.

```bash
g++ main.cpp -o binary_multiplier
```

To run the program, you first need to create an `input.txt` file with the correct format.

**Example `input.txt`:**

```
4 1011 1101
8 11110000 10101010
```

Then, execute the compiled program:

```bash
./binary_multiplier
```

The program will read `input.txt`, perform the multiplications, and print the results to standard output.

## 2. Topo Killer Game

This is a simple console-based "Whack-a-Mole" style game where the player has to hit "topos" (moles) that appear in a 5x5 grid.

### How it works

The game uses multiple processes (`fork()`) and communicates between them using pipes (`pipe()`). This demonstrates inter-process communication (IPC) concepts.

*   **Parent Process**: Manages the game board, user input, and scoring.
*   **Child Processes**: Work in a chain to randomly determine the number of moles, their lifespan, and their position on the board, passing this information back to the parent process.

The game offers two modes:
1.  **Normal Game**: The player manually enters coordinates (x, y) to hit a mole. The game continues for an indeterminate number of rounds until the player decides to exit.
2.  **Fast Game**: The player specifies a number of rounds, and the game runs automatically, showing the results of each round.

### Gameplay Details

*   The game board is a 5x5 grid. Moles are represented by an `X` and empty holes by a `0`.
*   The grid has coordinate axes (`x` and `y`) displayed to help with aiming.
*   Each round, every mole on the board loses 1 point of life.
*   Sometimes, a mole with 1 life point might disappear just as you hit it, simulating the real-life game.
*   There may be rounds where no moles appear. The player must continue entering coordinates until a mole (`X`) appears on the board.

### Source Code

*   `main.c`

### How to Compile and Run

You can compile the game using the provided `makefile`. Open a terminal in the project directory and run:

```bash
make
```

This will create an executable named `TopoKiller`. To run the game, use:

```bash
./TopoKiller
```

The game will display a menu in the console to start a new game, a fast game, or exit.