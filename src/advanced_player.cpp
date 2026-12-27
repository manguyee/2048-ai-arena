#include "board.h"
#include <algorithm>
#include <chrono>
#include <iostream>
using namespace std;

struct Result { int score; int max_tile; };

Board move_dir(const Board& b, int d, int* gained)
{
    if (d == 0) return move_up(b, gained);
    if (d == 1) return move_left(b, gained);
    if (d == 2) return move_down(b, gained);
    return move_right(b, gained);
}

// 큰 수가 왼쪽 위부터 뱀 모양으로 늘어설수록 높은 점수
double evaluate(const Board& b)
{
    static const int W[4][4] = {
        {15, 14, 13, 12}, {8, 9, 10, 11}, {7, 6, 5, 4}, {0, 1, 2, 3}};
    double v = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) v += b[i][j] * W[i][j];
    return v;
}

double chance_value(const Board& b, int depth);

// 내 차례: 가장 좋은 방향의 값
double best_value(const Board& b, int depth)
{
    if (depth == 0) return evaluate(b);
    double best = 0;   // 움직일 수 없으면 0
    // TODO 1: 네 방향을 각각 move_dir(b, d, nullptr)로 움직여 본다.
    //         보드가 그대로면 건너뛴다.
    //         chance_value(움직인 보드, depth - 1) 중 가장 큰 값을 best에 넣는다.
    for (int d = 0; d < 4; d++) {
        Board next = move_dir(b,d,nullptr);            
        if (next==b) continue;           
        double v = chance_value(next,depth-1);              
        best = max(best, v);
    }
    return best;
}

// 새 숫자 차례: 모든 경우의 평균
double chance_value(const Board& b, int depth)
{
    // TODO 2: 빈칸마다 보드를 복사해서
    //         2를 놓은 보드의 best_value(…, depth)에 0.9를 곱해 더하고
    //         4를 놓은 보드의 best_value(…, depth)에 0.1을 곱해 더한다.
    //         마지막에 빈칸 수로 나눠 돌려준다.
    double total = 0;
    int empty = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (b[i][j]!=0) continue;       // 빈칸이 아니면 건너뛰기
            empty++;
            Board t = b;             // 원본은 두고 복사본에 놓기
            t[i][j] = 2;
            total += 0.9 * best_value(t, depth);      // 이다음은 내 차례. depth는 그대로
            t[i][j] = 4;
            total += 0.1 * best_value(t, depth);
        }
    }
    return total/empty; 
}

int choose_move(const Board& b, int depth)
{
    int best_d = -1;
    double best = -1;
    for (int d = 0; d < 4; d++) {
        Board next = move_dir(b, d, nullptr);
        if (next == b) continue;
        double v = chance_value(next, depth - 1);
        if (v > best) { best = v; best_d = d; }
    }
    return best_d;
}

Result play_one_game(int depth)
{
    Board board{};
    int score = 0;
    place_random_num(board);
    place_random_num(board);
    while (!is_game_over(board)) {
        int gained = 0;
        board = move_dir(board, choose_move(board, depth), &gained);
        score += gained;
        place_random_num(board);
    }
    int max_tile = 0;
    for (const Row& r : board)
        for (int x : r) max_tile = max(max_tile, x);
    return {score, max_tile};
}

int main()
{
    const int GAMES = 100, DEPTH = 3;
    long long total = 0;
    int best_score = 0, best_tile = 0, wins = 0;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < GAMES; i++) {
        cout<<"games: "<<i<<endl;
        Result r = play_one_game(DEPTH);
        total += r.score;
        best_score = max(best_score, r.score);
        best_tile = max(best_tile, r.max_tile);
        if (r.max_tile >= 2048) wins++;
    }
    chrono::duration<double> sec = chrono::steady_clock::now() - start;
    cout << "games: " << GAMES << ", depth: " << DEPTH << endl;
    cout << "average score: " << total / GAMES << endl;
    cout << "best score: " << best_score << endl;
    cout << "best tile: " << best_tile << endl;
    cout << "reached 2048: " << wins << "/" << GAMES << endl;
    cout << "seconds: " << sec.count() << endl;
}