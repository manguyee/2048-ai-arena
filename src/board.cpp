#include "board.h"
#include <random>
using namespace std;
void place_random_num(Board& b)
{
    static mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist1(0, 3);
    discrete_distribution<int> dist2({90, 10});
    int z = dist2(gen);
    while(1){
        int x=dist1(gen),y=dist1(gen);
        if(b[y][x]!=0) continue;
        b[y][x]=(z+1)*2;
        break;
    }
}
Row push_merge_left(Row r,int* gained)
{
    for(int i=0;i<4;i++){
        int tmp=i;
        while(tmp!=0&&r[tmp-1]==0){
            r[tmp-1]=r[tmp];
            r[tmp]=0;
            tmp--;
        }
    }

    for(int i=0;i<3;i++){
        if(r[i]==r[i+1]){
            r[i]*=2;
            r[i+1]=0;
            if(gained) *gained+=r[i];
        }
    }

    for(int i=0;i<4;i++){
        int tmp=i;
        while(tmp!=0&&r[tmp-1]==0){
            r[tmp-1]=r[tmp];
            r[tmp]=0;
            tmp--;
        }
    }
    return r;
}
Board rotate_cw(Board b)
{
    Board tmp;
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            tmp[i][j]=b[3-j][i];
        }
    }
    return tmp;
}
Board rotate_ccw(Board b)
{
    Board tmp;
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            tmp[i][j]=b[j][3-i];
        }
    }
    return tmp;
}
Board move_up(Board b,int* gained)
{
    b=rotate_ccw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i],gained);
    b=rotate_cw(b);
    return b;
}
Board move_down(Board b,int* gained)
{
    b=rotate_cw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i],gained);
    b=rotate_ccw(b);
    return b;
}
Board move_left(Board b,int* gained)
{
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i],gained);
    return b;
}
Board move_right(Board b,int* gained)
{
    b=rotate_ccw(b);
    b=rotate_ccw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i],gained);
    b=rotate_cw(b);
    b=rotate_cw(b);
    return b;
}
bool is_game_over(const Board& b)
{
    return move_left(b)==b&&move_right(b)==b&&move_up(b)==b&&move_down(b)==b;
}