#pragma once
#include <array>

using Row=std::array<int, 4>;
using Board=std::array<Row, 4>;

Row push_merge_left(Row r);
Board move_up(Board b);
Board move_down(Board b);
Board move_left(Board b);
Board move_right(Board b);
bool is_game_over(const Board& b);
void place_random_num(Board& b);