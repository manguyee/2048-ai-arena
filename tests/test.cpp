#include "../src/board.h"
#include <iostream>
using namespace std;

int passed = 0, failed = 0;

void check(const char* name, bool ok)
{
    if (ok) passed++;
    else failed++;
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
}

int main()
{
    check("empty row",        push_merge_left({0, 0, 0, 0}) == Row{0, 0, 0, 0});
    check("slide only",       push_merge_left({0, 2, 0, 4}) == Row{2, 4, 0, 0});
    check("merge pair",       push_merge_left({2, 2, 0, 0}) == Row{4, 0, 0, 0});
    check("merge across gap", push_merge_left({2, 0, 0, 2}) == Row{4, 0, 0, 0});
    check("three equal",      push_merge_left({2, 2, 2, 0}) == Row{4, 2, 0, 0});
    check("merge once",       push_merge_left({2, 2, 4, 0}) == Row{4, 4, 0, 0});

    Board b     = {{{2, 0, 0, 2}, {0, 4, 0, 4}, {0, 0, 0, 0}, {2, 4, 8, 16}}};
    Board left  = {{{4, 0, 0, 0}, {8, 0, 0, 0}, {0, 0, 0, 0}, {2, 4, 8, 16}}};
    Board right = {{{0, 0, 0, 4}, {0, 0, 0, 8}, {0, 0, 0, 0}, {2, 4, 8, 16}}};
    Board up    = {{{4, 8, 8, 2}, {0, 0, 0, 4}, {0, 0, 0, 16}, {0, 0, 0, 0}}};
    Board down  = {{{0, 0, 0, 0}, {0, 0, 0, 2}, {0, 0, 0, 4}, {4, 8, 8, 16}}};
    check("move left",  move_left(b) == left);
    check("move right", move_right(b) == right);
    check("move up",    move_up(b) == up);
    check("move down",  move_down(b) == down);

    Board stuck = {{{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 2}}};
    Board full  = {{{2, 2, 4, 8}, {4, 8, 2, 4}, {2, 4, 8, 2}, {4, 2, 4, 8}}};
    check("game over when stuck",      is_game_over(stuck));
    check("not over if merge remains", !is_game_over(full));

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}