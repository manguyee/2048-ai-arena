import random
import game2048

def play_one_game():
    board = [[0] * 4 for _ in range(4)]   
    score = 0
    board = game2048.add_random(board)
    board = game2048.add_random(board)

    while not game2048.is_game_over(board):
        d = random.randrange(4)           
        next_board, gained = game2048.move(board, d)
        if(next_board!=board):
            score+=gained
            next_board=game2048.add_random(next_board)
            board=next_board
        

    return score

GAMES = 1000
total = 0
for _ in range(GAMES):
    total += play_one_game()
print("average score:", total / GAMES)