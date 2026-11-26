#include <stdio.h>

#define SIZE 3

char board[SIZE * SIZE];

/* Fill the board with the numbers '1'..'9'. */
void init_board(void)
{
    int i;
    for (i = 0; i < SIZE * SIZE; i++)
        board[i] = '1' + i;
}

/* Print the board as a 3x3 grid. */
void print_board(void)
{
    int r;
    printf("\n");
    for (r = 0; r < SIZE; r++) {
        printf(" %c | %c | %c\n", board[r * 3], board[r * 3 + 1], board[r * 3 + 2]);
        if (r < SIZE - 1)
            printf("---+---+---\n");
    }
    printf("\n");
}

/* Return 1 if 'player' has three in a row, otherwise 0. */
int check_win(char player)
{
    int i;
    for (i = 0; i < SIZE; i++) {
        /* rows */
        if (board[i * 3] == player && board[i * 3 + 1] == player && board[i * 3 + 2] == player)
            return 1;
        /* columns */
        if (board[i] == player && board[i + 3] == player && board[i + 6] == player)
            return 1;
    }
    /* diagonal */
    if (board[0] == player && board[4] == player && board[8] == player)
        return 1;
    return 0;
}

int main(void)
{
    int move, moves;
    char player = 'X';

    init_board();
    printf("=== TIC TAC TOE ===\n");

    for (moves = 0; moves < 8; moves++) {
        print_board();
        printf("Player %c, choose a square (1-9): ", player);
        scanf("%d", &move);

        board[move - 1] = player;

        if (check_win(player)) {
            print_board();
            printf("Player %c wins!\n", player);
            return 0;
        }
        player = (player == 'X') ? 'O' : 'X';
    }

    print_board();
    printf("It's a draw!\n");
    return 0;
}
