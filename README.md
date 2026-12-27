# 2048 AI Arena

A 2048 game engine in C++17 with AI players, built from scratch.

## Results

| Player | Games | Average score | Best tile | Reached 2048 |
| --- | --- | --- | --- | --- |
| Random | 1,000 | 1,107 | 256 | 0% |
| Expectimax (depth 2) | 100 | 28,886 | 4096 | 63% |

Expectimax took 7.2 seconds for 100 games in GitHub Codespaces.

## How it works

- `src/board.cpp`: game rules, with no input or output code
- `src/random_player.cpp`: random baseline
- `src/advanced_player.cpp`: expectimax search

The expectimax player looks two steps ahead. In Player's turn, it calculates the best score among the four moves(up,down,left,right) and when it comes to create random number, it calculates expected value of the empty spaces(90% of 2, 10% of 4). At the end of the search, it scores board with weighted board that rewards more if the larger number is in the corner, then plays the move the highest score

## Build and run

```
g++ -std=c++17 -O2 src/advanced_player.cpp src/board.cpp -o advanced_player
./advanced_player
```
