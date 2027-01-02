# 2048 AI Arena

A 2048 game engine in C++17 with AI players, built from scratch.

## Results

| Player | Games | Average score | Best tile | Reached 2048 |
| --- | --- | --- | --- | --- |
| Random | 1,000 | 1,107 | 256 | 0% |
| TD learning (5,000 training games) | 200 | 20,635 | 4096 | 38% |
| Expectimax (depth 2) | 100 | 28,886 | 4096 | 63% |

Expectimax took 7.2 seconds for 100 games in GitHub Codespaces.

## How it works

- `src/board.cpp`: game rules, with no input or output code
- `src/random_player.cpp`: random baseline
- `src/advanced_player.cpp`: expectimax search
- `src/bindings.cpp`: connects the C++ engine to Python with pybind11
- `python/td_player.py`: TD learning player

The expectimax player looks two steps ahead. In Player's turn, it calculates the best score among the four moves(up,down,left,right) and when it comes to create random number, it calculates expected value of the empty spaces(90% of 2, 10% of 4). At the end of the search, it scores board with weighted board that rewards more if the larger number is in the corner, then plays the move the highest score

The TD learning player learns by playing 5,000 games, without any hand-written strategy. It estimates the value of a board with 17 lookup tables, one for each row, column, and 2x2 square. On every move, it tries all four directions(up, down, left, right) and picks the one with the highest sum of points gained and estimated value of the resulting board. It then updates its estimate for the previous board toward a target: the points just gained plus the estimated value of the new board. After training, learning is turned off and the player is tested on 200 new games.

## Build and run

```
g++ -std=c++17 -O2 src/advanced_player.cpp src/board.cpp -o advanced_player
./advanced_player
```
