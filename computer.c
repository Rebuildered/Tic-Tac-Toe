/* computer.c - Computer Opponent (Yurii)
   Minimax: the computer tries every possible continuation of the game and
   picks the move with the best guaranteed result. On 3x3 this is fast, and
   it means the computer never loses. */
#include "computer.h"
 
static char other(char p) { return (p == PLAYER_X) ? PLAYER_O : PLAYER_X; }
 
/* Value of the board for 'me' if 'turn' moves next, assuming both sides play
   perfectly: +1 = 'me' wins, 0 = draw, -1 = 'me' loses. */
static int minimax(Board *b, char turn, char me)
{
    char winner = board_check_winner(b);
    int p, score, best;
 
    if (winner == me)    return 1;
    if (winner != EMPTY) return -1;
    if (board_is_full(b)) return 0;
 
    best = (turn == me) ? -2 : 2;           /* worse than any real score */
    for (p = 1; p <= CELL_COUNT; p++) {
        if (!board_is_valid_move(b, p)) continue;
        board_make_move(b, p, turn);
        score = minimax(b, other(turn), me);
        board_undo_move(b, p);
        if (turn == me ? score > best : score < best)
            best = score;                   /* 'me' maximizes, opponent minimizes */
    }
    return best;
}
 
/*  Week 3 version. */
int computer_get_move(Board *b, char me)
{
    int p, score, best = -2, best_move = 0;
 
    for (p = 1; p <= CELL_COUNT; p++) {
        if (!board_is_valid_move(b, p)) continue;
        board_make_move(b, p, me);
        score = minimax(b, other(me), me);
        board_undo_move(b, p);
        if (score > best) { best = score; best_move = p; }
    }
    return best_move;
}
