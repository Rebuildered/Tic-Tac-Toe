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
//Tournament game
static void run_tournament(int vs_computer, const char *name_x, const char *name_o)
{
    int games = ui_menu_series_length();
    int wins_x = 0, wins_o = 0, draws = 0, i;
    char result;

    for (i = 1; i <= games; i++) {
        printf("\n===== GAME %d of %d =====\n", i, games);
        result = play_game(vs_computer, (i % 2)
                           ? PLAYER_X
                           : PLAYER_O, name_x, name_o);
        if (result == PLAYER_X)      wins_x++;
        else if (result == PLAYER_O) wins_o++;
        else                         draws++;
        ui_show_scoreboard(name_x, name_o, wins_x, wins_o, draws);
    }

    if (wins_x == wins_o)
        printf("\nThe tournament is tied!\n"); //drawn
    else
        printf("\n%s wins the tournament!\n", //won some one
               wins_x > wins_o\
               ? name_x         //True
               : name_o);       //False
}
