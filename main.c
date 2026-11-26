#include <stdio.h>
#include "board.h"
#include "ui.h"
 
/* Plays one two-player game and returns the winner's mark (EMPTY = draw). */
static char play_game(void)
{
   Board b;
   char current = PLAYER_X, winner = EMPTY;
   int pos;
 
   board_init(&b);
   for (;;) {
       ui_print_board(&b);
       pos = ui_get_move(&b, current, 0);
       board_make_move(&b, pos, current);
 
       if (board_check_winner(&b) != EMPTY) { winner = current; break; }
       if (board_is_full(&b)) break;               /* draw */
       current = (current == PLAYER_X) ? PLAYER_O : PLAYER_X;
   }
 
   ui_print_board(&b);
   ui_show_game_result(winner, "Player 1", "Player 2");
   return winner;
}
 
int main(void)
{
   int choice;
 
   ui_enable_colors();
   ui_show_welcome();
 
   for (;;) {
       choice = ui_menu_main();
       if (choice == 4) break;
       if (choice == 1) play_game();
       else             printf("Coming in Week 3.\n");
   }
   printf("Thanks for playing!\n");
   return 0;
}