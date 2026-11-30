# Project Goal
Find the best tic tac toe strategy. Analyze and explain it.

# Idea
Explicit graph representation of tic tac toe with each node being a state and each edge being a move.

# Instructions
1. Clone the repository on your local device.
2. In the root directory, run `make` to update the executable.
3. Execute the executable by running `./main`.

# Milestones
1. Tic Tac Toe environment (player vs player).
2. Create graph data structure.
3. Build an explicit graph with recursion for tic tac toe.
4. Player vs Computer, computer follows the optimal path on the explicit graph.
5. Visualization of explicit graph.
6. Insights on optimal strategy and optimizing the algorithm used by the computer to determine the next best move.
7. Generalize to larger tic tac toe boards.

# Tech Stack
Language is C.
libc, maybe RayLib if I have time for UI.
Explicit graph is first stored in volatile RAM, but if time permits, it can instead be stored in a non-volatile binary file. However, it may be challenging to store a non-linear data structure such as a graph into a binary file.

# How it works: System Diagram
![System Diagram](https://github.com/godCoderXYZ/tictactoe/blob/main/System%20Diagram%20-%20CS193%20Tic%20Tac%20Toe%20Project.drawio.png)

# [Eisenhower Matrix](https://github.com/godCoderXYZ/tictactoe/blob/main/The%20Eisenhower%20Matrix%20-%20CS193%20Tic%20Tac%20Toe%20Project.pdf)

# Roadmap
- [x] Players can alternate circle and cross to play moves on empty tiles
- [x] Add win condition and draw condition so the game terminates
- [x] Create the file `graph.h` for graph-related declarations.
- [x] Create a function to construct the explicit graph
- [x] Use the explicit graph to determine cpu moves
- [x] A player can play against the cpu.
- [x] Players can peek at the win condition associated with each move (i.e. if each player plays the optimal move from here, who wins?).
- [ ] Store the explicit graph in a binary file so it is non-volatile and does not need to be re-generated on each run.
- [ ] Transition from command line interface (CLI) to graphical user interface (GUI) with the RayLib library.

# [Demo](https://youtu.be/6tbTBYBcgF4)
