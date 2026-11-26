/* board.c - Board & Game Rules (Serhii) */
#include "board.h"
 
/* The 8 winning lines (3 rows, 3 columns, 2 diagonals) as cell indexes. */
static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};
 
void board_init(Board *b)
{
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        b->cells[i] = EMPTY;
}
 
int board_is_valid_move(const Board *b, int pos)
{
    return pos >= 1 && pos <= CELL_COUNT && b->cells[pos - 1] == EMPTY;
}
 
int board_make_move(Board *b, int pos, char player)
{
    if (!board_is_valid_move(b, pos))
        return 0;
    b->cells[pos - 1] = player;
    return 1;
}
 
void board_undo_move(Board *b, int pos)
{
    b->cells[pos - 1] = EMPTY;
}
 
char board_check_winner(const Board *b)
{
    int i;
    for (i = 0; i < 8; i++) {
        char c = b->cells[LINES[i][0]];
        if (c != EMPTY && c == b->cells[LINES[i][1]] && c == b->cells[LINES[i][2]])
            return c;
    }
    return EMPTY;
}
 
int board_is_full(const Board *b)
{
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        if (b->cells[i] == EMPTY)
            return 0;
    return 1;
}
