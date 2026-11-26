/* board.h - Board & Game Rules (Serhii) */
#ifndef BOARD_H
#define BOARD_H
 
#define BOARD_SIZE 3
#define CELL_COUNT 9
#define EMPTY      ' '
#define PLAYER_X   'X'      /* cross  - blue   */
#define PLAYER_O   'O'      /* nought - yellow */
 
/* Square number n (1..9) is stored in cells[n-1]. */
typedef struct {
    char cells[CELL_COUNT];
} Board;
 
void board_init(Board *b);
int  board_is_valid_move(const Board *b, int pos);    /* on the board and free */
int  board_make_move(Board *b, int pos, char player); /* 1 = placed, 0 = refused */
void board_undo_move(Board *b, int pos);
char board_check_winner(const Board *b);              /* 'X', 'O' or EMPTY */
int  board_is_full(const Board *b);
 
#endif
