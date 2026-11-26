#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
 
#ifdef _WIN32
#include <windows.h>
#endif
 
#define RESET  "\033[0m"
#define GREEN  "\033[1;32m"
#define WHITE  "\033[1;97m"
#define ORANGE "\033[1;38;5;208m"
#define YELLOW "\033[1;93m"
#define BLUE   "\033[1;94m"
 
void ui_enable_colors(void)
{
#ifdef _WIN32       /* Windows consoles need ANSI colours switched on */
   HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
   DWORD mode = 0;
   if (GetConsoleMode(h, &mode))
       SetConsoleMode(h, mode | 0x0004);   /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
#endif
}
 
void ui_show_welcome(void)
{
   int i;
   printf("\n");
   for (i = 0; i < 2; i++)     /* little Irish flag */
       printf("  \033[42m        \033[107m        \033[48;5;208m        " RESET "\n");
   printf("\n  === TIC TAC TOE ===\n");
}
 
void ui_print_mark(char mark)
{
   printf("%s%c" RESET, mark == PLAYER_X ? BLUE : YELLOW, mark);
}
 
void ui_print_board(const Board *b)
{
   const char *column_color[BOARD_SIZE] = { GREEN, WHITE, ORANGE };
   int r, c;
 
   printf("\n");
   for (r = 0; r < BOARD_SIZE; r++) {
       printf("  ");
       for (c = 0; c < BOARD_SIZE; c++) {
           char cell = b->cells[r * BOARD_SIZE + c];
           printf(" ");
           if (cell == EMPTY)
               printf("%s%d" RESET, column_color[c], r * BOARD_SIZE + c + 1);
           else
               ui_print_mark(cell);
           printf(" %s", c < BOARD_SIZE - 1 ? "|" : "");
       }
       printf("\n%s", r < BOARD_SIZE - 1 ? "  ---+---+---\n" : "");
   }
   printf("\n");
}
 
/* Asks until the player types one whole number from min to max. */
static int read_number(const char *prompt, int min, int max)
{
   char line[64], *end;
   long value;
   int c, no_digits;
 
   for (;;) {
       printf("%s", prompt);
       if (!fgets(line, sizeof line, stdin)) {     /* input closed */
           printf("\nGoodbye!\n");
           exit(0);
       }
       if (!strchr(line, '\n'))                    /* line too long: drop the rest */
           while ((c = getchar()) != '\n' && c != EOF) { }
 
       value = strtol(line, &end, 10);
       no_digits = (end == line);
       while (*end == ' ') end++;
 
       if (no_digits || (*end != '\n' && *end != '\0'))
           printf("  Please type a whole number.\n");
       else if (value < min || value > max)
           printf("  Please enter a number from %d to %d.\n", min, max);
       else
           return (int)value;
   }
}
 
int ui_get_move(const Board *b, char player, int time_limit)
{
   char prompt[64];
   time_t start = time(NULL);
   int pos;
 
   snprintf(prompt, sizeof prompt, "%s%c" RESET " - choose a square (1-%d): ",
            player == PLAYER_X ? BLUE : YELLOW, player, CELL_COUNT);
   for (;;) {
       pos = read_number(prompt, 1, CELL_COUNT);
       if (difftime(time(NULL), start) > time_limit) {
           printf("Time's up! That took longer than %d seconds.\n", time_limit);
           return UI_TIMEOUT;
       }
       if (board_is_valid_move(b, pos))
           return pos;
       printf("  Square %d is already taken.\n", pos);
   }
}
 
int ui_menu_main(void)
{
   printf("\nMAIN MENU\n  1) Single game\n  2) Tournament\n  3) How to play\n  4) Quit\n");
   return read_number("Choice: ", 1, 4);
}
 
int ui_menu_vs_computer(void)
{
   printf("\nOpponent\n  1) Two players\n  2) Computer\n");
   return read_number("Choice: ", 1, 2) == 2;
}
 
void ui_show_game_result(char winner, const char *name_x, const char *name_o)
{
   if (winner == EMPTY) {
       printf("It's a draw!\n");
   } else {
       printf("Winner: ");
       ui_print_mark(winner);
       printf(" (%s)\n", winner == PLAYER_X ? name_x : name_o);
   }
}

void ui_show_tutorial(void)
{
   printf("\n--- HOW TO PLAY ---\n");
   printf("Player 1 is "); ui_print_mark(PLAYER_X);
   printf(", Player 2 (or the computer) is "); ui_print_mark(PLAYER_O);
   printf(".\nType the number of a free square and press Enter.\n");
   printf("Get 3 in a row (row, column or diagonal) to win.\n");
   printf("You have %d seconds for each move, or you lose the game.\n", TURN_TIME_SECONDS);
   printf("The computer never loses, so a draw against it is a good result.\n");
   printf("Tournament: a series of games, the most wins takes it. The starter alternates.\n");
}
 
int ui_menu_series_length(void)
{
   printf("\nSeries length\n  1) 3 games\n  2) 5 games\n  3) 7 games\n");
   return 1 + 2 * read_number("Choice: ", 1, 3);   /* 1->3, 2->5, 3->7 */
}
 
void ui_show_scoreboard(const char *name_x, const char *name_o,
                       int wins_x, int wins_o, int draws)
{
   printf("\n--- SCOREBOARD ---\n");
   ui_print_mark(PLAYER_X); printf(" %-10s %d\n", name_x, wins_x);
   ui_print_mark(PLAYER_O); printf(" %-10s %d\n", name_o, wins_o);
   printf("  Draws      %d\n", draws);
}