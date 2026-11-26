/* computer.h - Computer Opponent (Yurii) */
#ifndef COMPUTER_H
#define COMPUTER_H
 
#include "board.h"
 
/* Choose a square (1..9) for 'me'. The board must have a free cell.
   The board is changed temporarily while thinking but is restored. */
int computer_get_move(Board *b, char me);
 
#endif
