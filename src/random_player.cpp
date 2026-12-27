#include "board.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
using namespace std;

struct Result{ 
    int score; 
    int max_tile; 
};

Result play_one_game(mt19937& gen)
{
    uniform_int_distribution<int> dist(0, 3);
    Board board{};
    int score = 0;
    place_random_num(board);
    place_random_num(board);

    while (!is_game_over(board)) {
        int gained = 0;
        Board next = board;
        int d = dist(gen); 
         
        if(d==0) next=move_up(board, &gained);
        else if(d==1) next=move_left(board, &gained);
        else if(d==2) next=move_down(board, &gained);
        else if(d==3) next=move_right(board, &gained);

        if(next!=board){
            score+=gained;
            board=next;
            place_random_num(board);
        }
    }

    int max_tile = 0;
    for (const Row& r : board)
        for (int x : r) max_tile = max(max_tile, x);
    return {score, max_tile};
}

int main()
{
    const int GAMES = 1000;
    mt19937 gen(42);
    long long total = 0;
    int best_score = 0, best_tile = 0;

    auto start = chrono::steady_clock::now();
    for (int i = 0; i < GAMES; i++) {
        Result r = play_one_game(gen);
        total += r.score;
        best_score = max(best_score, r.score);
        best_tile = max(best_tile, r.max_tile);
    }
    chrono::duration<double> sec = chrono::steady_clock::now() - start;

    cout << "games: " << GAMES << endl;
    cout << "average score: " << total / GAMES << endl;
    cout << "best score: " << best_score << endl;
    cout << "best tile: " << best_tile << endl;
    cout << "seconds: " << sec.count() << endl;
}