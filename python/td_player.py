import time
import game2048


GROUPS = []
for i in range(4):
    GROUPS.append([(i, 0), (i, 1), (i, 2), (i, 3)])   
    GROUPS.append([(0, i), (1, i), (2, i), (3, i)])   
for i in range(3):
    for j in range(3):
        GROUPS.append([(i, j), (i, j + 1), (i + 1, j), (i + 1, j + 1)]) 

tables = [{} for _ in GROUPS]  
ALPHA = 0.5                   


def get_keys(board):
    return [tuple(board[y][x] for y, x in g) for g in GROUPS]


def value(board):
    total = 0
    for table, key in zip(tables, get_keys(board)):
        total+=table.get(key,0)
    return total


def update(board, target):
    error = target-value(board)   
    step = ALPHA * error / len(GROUPS)   
    for table, key in zip(tables, get_keys(board)):
        table[key] = table.get(key, 0) + step


def choose_move(board):
    best_total = None  
    best_board = None
    best_gained = 0
    for d in range(4):
        next_board, gained = game2048.move(board, d)
        if next_board==board:
            continue
        total=gained+value(next_board)
        if best_total==None or best_total<total:
            best_board=next_board
            best_total=total
            best_gained=gained
    return best_board, best_gained


def play_one_game(learn = True):
    board = [[0] * 4 for _ in range(4)]
    board = game2048.add_random(board)
    board = game2048.add_random(board)
    score = 0
    last = None  

    while not game2048.is_game_over(board):
        next_board, gained = choose_move(board)
        if learn and last is not None:
            update(last, gained + value(next_board))
        score += gained
        last = next_board
        board = game2048.add_random(next_board)
    if learn:
        update(last, 0)   
    best_tile = max(max(row) for row in board)
    return score,best_tile


if __name__ == "__main__":
    start = time.time()
    total = 0
    for game in range(1, 5001):
        score, tile = play_one_game()
        total += score
        if game % 500 == 0:
            seconds = round(time.time() - start)
            print(game, "games, average:", total / 500, "seconds:", seconds)
            total = 0

 
    TESTS = 200
    total = 0
    reached = 0
    best = 0
    for _ in range(TESTS):
        score, tile = play_one_game(False)  
        total += score
        best = max(best, tile)
        if tile>=2048:
            reached+=1
    print("test average:", total / TESTS)
    print("best tile:", best)
    print("reached 2048:", reached, "/", TESTS)