# Gomoku (Five-in-a-Row) Console Game

A fully operational command-line simulation of the traditional strategic board game **Gomoku**, compiled in pure structural C++. Players compete on a custom-decorated 10x10 grid matrix to align exactly five continuous tokens horizontally, vertically, or diagonally.

### Project Context

This application emphasizes algorithmic grid-traversal logic. It maps dynamic multi-dimensional user matrix moves straight into a flattened 1-dimensional array buffer using custom spatial transformations.

### Technical Features

* **Advanced Boundary Scanning:** Features optimization matrices to verify winning states in 8 directions (Horizontal, Vertical, Diagonals, and Sub-diagonals) within a 100-cell field space.
* **Win/Draw Detection:** Built-in calculation engines track total available tracking slots to evaluate instant terminal win declarations or state draws.
* **Console Graphic Controls:** Manipulates hardware screen handles (`windows.h`) to position character coordinates without triggering heavy UI framework processes.


### How to Compile and Run Locally

Ensure you are utilizing a Windows development ecosystem containing a standard C++ compiler configuration (like `g++`).

1. **Clone the repository:**
   git clone https://github.com

2. **Compile the source file:**
   g++ Gomoku_Game.cpp -o GomokuGame.exe

3. **Execute the application:**
   .\GomokuGame.exe

