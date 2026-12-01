/*  board.h  */
/* board.h - Board & Game rules (Serhii) */

#define BOARD_SIZE 3
#define CELL_COUNT 9
#define EMPTY      ' '
#define PLAYER_X   'X'      /* cross  - blue   */
#define PLAYER_O   'O'      /* nought - yellow */

/* Square number n (1-9) is stored in struct cells[n-1]. */
typedef struct {
    char cells[CELL_COUNT];
} Board;

Board board_init(void);
int   board_is_valid_move(Board b, int pos);          /* on the board and free */
Board board_make_move(Board b, int pos, char player); /* returns the new board (unchanged if refused) */
Board board_undo_move(Board b, int pos);
char  board_check_winner(Board b);                    /* 'X', 'O' or EMPTY */
int   board_is_full(Board b);

/* Choose a square (1..9) for 'me'. The board must have a free cell.
   The board is changed temporarily while thinking but is restored. */
int computer_get_move(Board b, char me);

/* ================= board.c ================= */
/* board.c - Board & Game Rules (Serhii) */

/* The 8 winning lines (3 rows, 3 columns, 2 diagonals) as cell indexes. */
static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};
//Serhii
Board board_init(void)
{
    Board b;
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        b.cells[i] = EMPTY;
    return b;
}
//Serhii check if the cell is empty, can do the move
int board_is_valid_move(Board b, int pos)
{
    return pos >= 1 && pos <= CELL_COUNT && b.cells[pos - 1] == EMPTY;
}
//Serhii
/* Make a valid move and return the updated board; otherwise return the original board unchanged. */
Board board_make_move(Board b, int pos, char player)
{
    if (!board_is_valid_move(b, pos))
        return b;
    b.cells[pos - 1] = player;
    return b;
}
//Serhii
/* Remove a move by setting the specified board position back to EMPTY. */
Board board_undo_move(Board b, int pos)
{
    b.cells[pos - 1] = EMPTY;
    return b;
}
//Serhii
/* Check every possible winning combination and return the winner if found. */
char board_check_winner(Board b)
{
    int i;
    for (i = 0; i < 8; i++) {
        char c = b.cells[LINES[i][0]];
        if (c != EMPTY && c == b.cells[LINES[i][1]] && c == b.cells[LINES[i][2]])
            return c;
    }
    return EMPTY;
}
//Serhii
/* Return 1 if all board cells are occupied, otherwise return 0. */
int board_is_full(Board b)
{
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        if (b.cells[i] == EMPTY)
            return 0;
    return 1;
}

