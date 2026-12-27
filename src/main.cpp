#include "board.h"
#include <iostream>
#include <string>
using namespace std;
void display2048(const Board& b)
{
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++) cout<<b[i][j]<<" ";
        cout<<endl;
    }

}
int main()
{
    Board board{};
    string s;
    place_random_num(board);
    place_random_num(board);

    while(1){
        display2048(board);
        if(is_game_over(board)){
            cout<<"game over"<<endl;
            break;
        }

        cout<<"move: ";
        cin>>s;
        Board next=board;

        if(s[0]=='q') break;
        else if(s[0]=='w') next=move_up(board);
        else if(s[0]=='a') next=move_left(board);
        else if(s[0]=='s') next=move_down(board);
        else if(s[0]=='d') next=move_right(board);

        if(next!=board) {
            board=next;
            place_random_num(board);
        }
    }
}