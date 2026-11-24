ui.h
/* ui.h - Console user interface (Rosyslav) */
#ifndef UI_H
#define UI_H
 
#include "board.h"
 
#ifndef TURN_TIME_SECONDS
#define TURN_TIME_SECONDS 60        /* time allowed for each human move */
#endif
#define UI_TIMEOUT 0                /* returned by ui_get_move when time is up */
 
void ui_enable_colors(void);
void ui_show_welcome(void);
void ui_show_tutorial(void);
void ui_print_board(const Board *b);
void ui_print_mark(char mark);                       /* X in blue, O in yellow */
 
int  ui_get_move(const Board *b, char player, int time_limit); /* 1..9 or UI_TIMEOUT */
 
int  ui_menu_main(void);            /* 1 single game, 2 tournament, 3 help, 4 quit */
int  ui_menu_vs_computer(void);     /* 1 = play the computer, 0 = two players */
int  ui_menu_series_length(void);   /* 3, 5 or 7 */
 
void ui_show_game_result(char winner, const char *name_x, const char *name_o);
void ui_show_scoreboard(const char *name_x, const char *name_o,
                        int wins_x, int wins_o, int draws);