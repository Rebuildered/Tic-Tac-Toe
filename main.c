#include <stdio.h>
#include "board.h"
#include "computer.h"
#include "ui.h"
 
/* Plays one game and returns the winner's mark, or EMPTY for a draw.
  If vs_computer is 1, O is the computer. Running out of time loses the game. */
static char play_game(int vs_computer, char current,
                     const char *name_x, const char *name_o)
{
   Board b;
   char winner = EMPTY;
   int pos;
 
   board_init(&b);
   for (;;) {
       ui_print_board(&b);
 
       if (vs_computer && current == PLAYER_O) {
           pos = computer_get_move(&b, PLAYER_O);
           printf("Computer plays square %d.\n", pos);
       } else {
           pos = ui_get_move(&b, current, TURN_TIME_SECONDS);
           if (pos == UI_TIMEOUT) {                /* the other player wins */
               winner = (current == PLAYER_X) ? PLAYER_O : PLAYER_X;
               break;
           }
       }
 
       board_make_move(&b, pos, current);
       if (board_check_winner(&b) != EMPTY) { winner = current; break; }
       if (board_is_full(&b)) break;               /* draw */
       current = (current == PLAYER_X) ? PLAYER_O : PLAYER_X;
   }
 
   ui_print_board(&b);
   ui_show_game_result(winner, name_x, name_o);
   return winner;
}
 
static void run_tournament(int vs_computer, const char *name_x, const char *name_o)
{
   int games = ui_menu_series_length();
   int wins_x = 0, wins_o = 0, draws = 0, i;
   char result;
 
   for (i = 1; i <= games; i++) {
       printf("\n===== GAME %d of %d =====\n", i, games);
       result = play_game(vs_computer, (i % 2) ? PLAYER_X : PLAYER_O, name_x, name_o);
       if (result == PLAYER_X)      wins_x++;
       else if (result == PLAYER_O) wins_o++;
       else                         draws++;
       ui_show_scoreboard(name_x, name_o, wins_x, wins_o, draws);
   }
 
   if (wins_x == wins_o)
       printf("\nThe tournament is tied!\n");
   else
       printf("\n%s wins the tournament!\n", wins_x > wins_o ? name_x : name_o);
}
 
int main(void)
{
   int choice, vs_computer;
   const char *name_x = "Player 1", *name_o;
 
   ui_enable_colors();
   ui_show_welcome();
 
   for (;;) {
       choice = ui_menu_main();
       if (choice == 4) break;
       if (choice == 3) { ui_show_tutorial(); continue; }
 
       vs_computer = ui_menu_vs_computer();
       name_o = vs_computer ? "Computer" : "Player 2";
       if (choice == 1) play_game(vs_computer, PLAYER_X, name_x, name_o);
       else             run_tournament(vs_computer, name_x, name_o);
   }
   printf("Thanks for playing!\n");
   return 0;
}