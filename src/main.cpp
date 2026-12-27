#include<iostream>
#include<string>
#include<random>
#include<array>
using namespace std;

using Row=array<int, 4>;
using Board=array<Row, 4>;


void display2048(const Board& b)
{
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++) cout<<b[i][j]<<" ";
        cout<<endl;
    }

}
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
bool is_game_over(const Board& b)
{
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            if(b[i][j]==0) return false;
        }
    }
    return true;
}
Row push_merge_left(Row r)
{
    for(int i=0;i<4;i++){
        int tmp=i;
        while(tmp!=0&&r[tmp-1]==0){
            r[tmp-1]=r[tmp];
            r[tmp]=0;
            tmp--;
        }
    }

    for(int i=3;i>0;i--){
        if(r[i]==r[i-1]){
            r[i]*=2;
            r[i-1]=0;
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
Board move_up(Board b)
{
    b=rotate_ccw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i]);
    b=rotate_cw(b);
    return b;
}
Board move_down(Board b)
{
    b=rotate_cw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i]);
    b=rotate_ccw(b);
    return b;
}
Board move_left(Board b)
{
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i]);
    return b;
}
Board move_right(Board b)
{
    b=rotate_ccw(b);
    b=rotate_ccw(b);
    for(int i=0;i<4;i++) b[i]=push_merge_left(b[i]);
    b=rotate_cw(b);
    b=rotate_cw(b);
    return b;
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