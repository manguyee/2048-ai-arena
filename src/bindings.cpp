#include "board.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>   
#include <utility>


std::pair<Board, int> move(Board b, int d)
{
    int gained = 0;
    Board next = b;
    if (d == 0) next = move_up(b, &gained);
    else if (d == 1) next = move_left(b, &gained);
    else if (d == 2) next = move_down(b, &gained);
    else if (d == 3) next = move_right(b, &gained);
    return {next, gained};
}

Board add_random(Board b)
{
    place_random_num(b);
    return b;
}

PYBIND11_MODULE(game2048, m)   
{
    m.def("move", &move);      
    m.def("add_random", &add_random);
    m.def("is_game_over", &is_game_over);
}