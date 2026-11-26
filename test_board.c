/* test_board.c - Serhii: checks for board.c (using it for the debugger evidence)
   Build: gcc -o test_board test_board.c board.c */
#include <stdio.h>
#include "board.h"
 
static int failures = 0;
 
static void check(const char *what, int ok)
{
    printf("%-42s %s\n", what, ok ? "PASS" : "FAIL");
    if (!ok) failures++;
}
 
/* Fill the board from a 9-character string such as "XXXOO    ". */
static void load(Board *b, const char *s)
{
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        b->cells[i] = s[i];
}
 
int main(void)
{
    Board b;
    int i;
    const char *x_wins[8] = {
        "XXX      ", "   XXX   ", "      XXX",     /* rows      */
        "X  X  X  ", " X  X  X ", "  X  X  X",     /* columns   */
        "X   X   X", "  X X X  "                   /* diagonals */
    };
 
    board_init(&b);
    check("new board has no winner", board_check_winner(&b) == EMPTY);
    check("new board is not full", !board_is_full(&b));
 
    for (i = 0; i < 8; i++) {
        char name[48];
        load(&b, x_wins[i]);
        snprintf(name, sizeof name, "X wins on line %d", i + 1);
        check(name, board_check_winner(&b) == PLAYER_X);
    }
 
    load(&b, "OOO      ");
    check("O wins with the top row", board_check_winner(&b) == PLAYER_O);
 
    load(&b, "XOXXOOOXX");
    check("draw board is full", board_is_full(&b));
    check("draw board has no winner", board_check_winner(&b) == EMPTY);
 
    board_init(&b);
    check("square 5 is valid on an empty board", board_is_valid_move(&b, 5));
    check("square 0 is refused", !board_is_valid_move(&b, 0));
    check("square 10 is refused", !board_is_valid_move(&b, 10));
    check("first move on square 5 is accepted", board_make_move(&b, 5, PLAYER_X));
    check("second move on square 5 is refused", !board_make_move(&b, 5, PLAYER_O));
    check("square 5 still holds X", b.cells[4] == PLAYER_X);
    board_undo_move(&b, 5);
    check("undo frees square 5", board_is_valid_move(&b, 5));
 
    printf("\n%s (%d failed)\n", failures ? "SOME TESTS FAILED" : "ALL TESTS PASSED", failures);
    return failures != 0;
}
