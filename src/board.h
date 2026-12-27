#pragma once
#include <array>

using Row=std::array<int, 4>;
using Board=std::array<Row, 4>;

Row push_merge_left(Row r,int* gained=nullptr);
Board move_up(Board b,int* gained=nullptr);
Board move_down(Board b,int* gained=nullptr);
Board move_left(Board b,int* gained=nullptr);
Board move_right(Board b,int* gained=nullptr);
bool is_game_over(const Board& b);
void place_random_num(Board& b);