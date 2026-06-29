# Sokoban Solver

This program will solve Sokoban puzzles using the `Puzzles.txt` file. Please use the following format:

```python
OOOOOOOO
O  B SRO
O B  OSO
OSSB BBO
OSSB   O
OOOOOOOO
```
    
**Legend:** `O` = Obstacles | `R` = Robot | `B` = Box | `S` = Storage

---

## Core Search Algorithms

This program will attempt to solve the puzzle using **BFS**, **DFS**, **A\***, and **IDA\*** algorithms, which will generate their respective output files:
* `BFS_Output.txt`
* `DFS_Output.txt`
* `AStar_Output.txt`
* `IDAStar_Output.txt`

Inside the output files, you will find the entire path used by the algorithm to arrive at the solution, as well as the amount of time it took. 

---

## How to Build and Run

### Prerequisites
Ensure you have a modern C++ compiler configured (e.g., `g++` supporting C++11 or higher).

### 1. Compilation
Compile all source files together using terminal optimization flags:

```python
g++ -std=c++11 main.cpp Sokoban.cpp Moving.cpp BFS.cpp DFS.cpp Astar.cpp IDAstar.cpp -o solver
```

## Execution
Launch the executable:

```python
./solver
```

