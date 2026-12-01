/*  Serhii: board.c/.h | Yurii: computer.c/.h | Rostyslav: main.c, ui.c/.h
   Build: gcc -o tictactoe tic_tac_toe_all_in_one.c */


/*  board.h  */
/* board.h - Board & Game rules (Serhii) */

#define BOARD_SIZE 3
#define CELL_COUNT 9
#define EMPTY      ' '
#define PLAYER_X   'X'      /* cross  - blue   */
#define PLAYER_O   'O'      /* nought - yellow */

/* Square number n (1-9) is stored in struct cells[n-1]. */
typedef struct {
    char cells[CELL_COUNT];
} Board;

Board board_init(void);
int   board_is_valid_move(Board b, int pos);          /* on the board and free */
Board board_make_move(Board b, int pos, char player); /* returns the new board (unchanged if refused) */
Board board_undo_move(Board b, int pos);
char  board_check_winner(Board b);                    /* 'X', 'O' or EMPTY */
int   board_is_full(Board b);


/*                 computer.h             */
/* computer.h - Computer Opponent (Yurii) */


/* Choose a square (1..9) for 'me'. The board must have a free cell.
   The board is changed temporarily while thinking but is restored. */
int computer_get_move(Board b, char me);

/* ================= board.c ================= */
/* board.c - Board & Game Rules (Serhii) */

/* The 8 winning lines (3 rows, 3 columns, 2 diagonals) as cell indexes. */
static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};
//Serhii
Board board_init(void)
{
    Board b;
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        b.cells[i] = EMPTY;
    return b;
}
//Serhii check if the cell is empty, can do the move
int board_is_valid_move(Board b, int pos)
{
    return pos >= 1 && pos <= CELL_COUNT && b.cells[pos - 1] == EMPTY;
}
//Serhii
/* Make a valid move and return the updated board; otherwise return the original board unchanged. */
Board board_make_move(Board b, int pos, char player)
{
    if (!board_is_valid_move(b, pos))
        return b;
    b.cells[pos - 1] = player;
    return b;
}
//Serhii
/* Remove a move by setting the specified board position back to EMPTY. */
Board board_undo_move(Board b, int pos)
{
    b.cells[pos - 1] = EMPTY;
    return b;
}
//Serhii
/* Check every possible winning combination and return the winner if found. */
char board_check_winner(Board b)
{
    int i;
    for (i = 0; i < 8; i++) {
        char c = b.cells[LINES[i][0]];
        if (c != EMPTY && c == b.cells[LINES[i][1]] && c == b.cells[LINES[i][2]])
            return c;
    }
    return EMPTY;
}
//Serhii
/* Return 1 if all board cells are occupied, otherwise return 0. */
int board_is_full(Board b)
{
    int i;
    for (i = 0; i < CELL_COUNT; i++)
        if (b.cells[i] == EMPTY)
            return 0;
    return 1;
}


/*                computer.c                  */
/* computer.c - Computer Opponent (Yurii)
   Minimax: the computer tries every possible continuation of the game and
   picks the move with the best guaranteed result. On 3x3 this is fast, and
   it means the computer never loses. */
//Yurii
static char other(char p) { return (p == PLAYER_X)
                                    ? PLAYER_O
                                    : PLAYER_X; }

/* Value of the board for 'me' if 'turn' moves next, assuming both sides play
   perfectly: +1 = 'me' wins, 0 = draw, -1 = 'me' loses. */
//Yurii
static int minimax(Board b, char turn, char me) // comp play in virtual board
{
    char winner = board_check_winner(b); //check board for win
    int p, score, best;     // p - cell 1-9, score - specifics move rating, score - best score

    if (winner == me)     return 1; //won comp (me - SIGN X,0)
    if (winner != EMPTY) return -1; //won player, lose comp
    if (board_is_full(b)) return 0; //draw

    best = (turn == me) ? -2 : 2;                 // worse than any real score
    for (p = 1; p <= CELL_COUNT; p++) {           //Trying All Possible Moves
        if (!board_is_valid_move(b, p)) continue; //check cells empty & 1-9
        b = board_make_move(b, p, turn);          //INSERT me, make move
        score = minimax(b, other(turn), me);      //recursive function, and change sign 0>X>0
        b = board_undo_move(b, p); //
        if (turn == me
            ? score > best
            : score < best)
            best = score;                   /* 'me' maximizes, opponent minimizes */
    }
    return best;
}
//Yurii, real turn
int computer_get_move(Board b, char me)
{   //declare p-cell 1-9
    int p, score, best = -2, best_move = 0;

    for (p = 1; p <= CELL_COUNT; p++) {
        if (!board_is_valid_move(b, p)) continue;
        b = board_make_move(b, p, me);
        score = minimax(b, other(me), me);
        b = board_undo_move(b, p);
        if (score > best) { best = score; best_move = p; }
    }
    return best_move;
}


/* ================= ui.c ================= */
/* ui.c - Console user interface (Rostyslav)
   Board numbers use the Irish flag colours (green | white | orange columns),
   X is blue and O is yellow. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define RESET  "\033[0m"
#define GREEN  "\033[1;32m"
#define WHITE  "\033[1;97m"
#define ORANGE "\033[1;38;5;208m"
#define YELLOW "\033[1;93m"
#define BLUE   "\033[1;94m"

#ifndef TURN_TIME_SECONDS
#define TURN_TIME_SECONDS 30        /* time allowed for each human move */
#endif
#define UI_TIMEOUT 0                /* returned by ui_get_move when time is up */

void ui_enable_colors(void);
void ui_show_welcome(void);
void ui_show_tutorial(void);
void ui_print_board(Board b);
void ui_print_mark(char mark);                       /* X in blue, O in yellow */

int  ui_get_move(Board b, char player, int time_limit); /* 1..9 or UI_TIMEOUT */

int  ui_menu_main(void);            /* 1 single game, 2 tournament, 3 help, 4 quit */
int  ui_menu_vs_computer(void);     /* 1 = play the computer, 0 = two players */
int  ui_menu_series_length(void);   /* 3, 5 or 7 */

void ui_show_game_result(char winner, const char *name_x, const char *name_o);
void ui_show_scoreboard(const char *name_x, const char *name_o,
                        int wins_x, int wins_o, int draws);
//ROST
void ui_enable_colors(void)
{
#ifdef _WIN32       /* Windows consoles need ANSI colours switched on */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004);
    /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
#endif
}
//ROST
void ui_show_welcome(void)
{
    int i;
    printf("\n");
    for (i = 0; i < 4; i++)     /* little Irish flag */
        printf("  \033[42m        \033[107m        \033[48;5;208m        " RESET "\n");

    printf("\n  === TIC TAC TOE ===\n");
}
//ROST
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
//ROST
/* Print X in blue or O in yellow, then restore the terminal's default color. */
void ui_print_mark(char mark)
{
    printf("%s%c" RESET, mark == PLAYER_X ? BLUE : YELLOW, mark);
}
//ROST
void ui_print_board(Board b)
{
    const char *column_color[BOARD_SIZE] = { GREEN, WHITE, ORANGE };
    int r, c;

    printf("\n");
    for (r = 0; r < BOARD_SIZE; r++) {
        printf("  ");
        for (c = 0; c < BOARD_SIZE; c++) {
            char cell = b.cells[r * BOARD_SIZE + c];
            printf(" ");
            if (cell == EMPTY)
                printf("%s%d" RESET, column_color[c], r * BOARD_SIZE + c + 1);
            else
                ui_print_mark(cell);
            printf(" %s", c < BOARD_SIZE - 1
                   ? "|"
                   : "");
        }
        printf("\n%s", r < BOARD_SIZE - 1
               ? "  ---+---+---\n"
               : "");
    }
    printf("\n");
}
//ROST & SERHII
/* Asks until the player types one whole number from min to max. */
static int read_number(const char prompt[], int min, int max)
{
    char line[64];
    int value;
    int c;

    for (;;)
    {
        printf("%s", prompt);

        if (!fgets(line, sizeof(line), stdin))
        {
            printf("\nGoodbye!\n");
            return min;
        }

        if (!strchr(line, '\n'))
        {
            while ((c = getchar()) != '\n')
            {
            }
        }

        if (sscanf(line, "%d", &value) != 1)
        {
            printf("Please type a whole number.\n");
        }
        else if (value < min || value > max)
        {
            printf("Please enter a number from %d to %d.\n", min, max);
        }
        else
        {
            return value;
        }
    }
}
//ROST & SERHII
/* The clock runs from the first prompt, including wrong entries. */
int ui_get_move(Board b, char player, int time_limit)
{
    char prompt[64];
    time_t start = time(NULL);
    int pos;
    //snprintf() is used to format text into a character array (string) safely.
    //snprintf(destination, size, format, values);
    snprintf(prompt, sizeof prompt, "%s%c" RESET " - choose a square (1-%d): ",
             player == PLAYER_X
             ? BLUE
             : YELLOW,
             player, CELL_COUNT);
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
//ROST
int ui_menu_main(void)
{
    printf("\nMAIN MENU\n  1) Single game\n  2) Tournament\n  3) How to play\n  4) Quit\n");
    return read_number("Choice: ", 1, 4);
}
//ROST
int ui_menu_vs_computer(void)
{
    printf("\nOpponent\n  1) Two players\n  2) Computer\n");
    return read_number("Choice: ", 1, 2) == 2;
}
//ROST
int ui_menu_series_length(void)
{
    printf("\nSeries length\n  1) 3 games\n  2) 5 games\n  3) 7 games\n");
    return 1 + 2 * read_number("Choice: ", 1, 3);   /* 1->3, 2->5, 3->7 */
}
//ROST
void ui_show_game_result(char winner, const char *name_x, const char *name_o)
{
    if (winner == EMPTY) {
        printf("It's a draw!\n");
    } else {
        printf("Winner: ");
        ui_print_mark(winner);
        printf(" (%s)\n", winner == PLAYER_X
               ? name_x
               : name_o);
    }
}
//ROST
void ui_show_scoreboard(const char *name_x, const char *name_o,
                        int wins_x, int wins_o, int draws)
{
    printf("\n--- SCOREBOARD ---\n");
    ui_print_mark(PLAYER_X); printf(" %-10s %d\n", name_x, wins_x);
    ui_print_mark(PLAYER_O); printf(" %-10s %d\n", name_o, wins_o);
    printf("  Draws      %d\n", draws);
}


//          main.c
// main.c - Program flow, game loop and tournament mode (ROST)

#include <stdio.h>

/* Plays one game and returns the winner's mark, or EMPTY for a draw.
   If vs_computer is 1, O is the computer. Running out of time loses the game. */

//Serhii & ROST
// Run a complete game and return the winner (or EMPTY for a draw). */
static char play_game(int vs_computer, char current,
                      const char *name_x, const char *name_o)
{
    Board b;
    char winner = EMPTY;
    int pos;

    /* Create an empty board. */
    b = board_init();

    /* Main game loop. */
    for (;;)
    {
        /* Display the current board. */
        ui_print_board(b);

        /* Computer's turn. */
        if (vs_computer && current == PLAYER_O)
        {
            pos = computer_get_move(b, PLAYER_O);
            printf("Computer plays square %d.\n", pos);
        }
        else
        {
            /* Get move from the current player. */
            pos = ui_get_move(b, current, TURN_TIME_SECONDS);

            /* If the player runs out of time, the other player wins. */
            if (pos == UI_TIMEOUT)
            {
                winner = (current == PLAYER_X)
                       ? PLAYER_O
                       : PLAYER_X;
                break;
            }
        }

        /* Apply the move to the board. */
        b = board_make_move(b, pos, current);

        /* Check if the current player has won. */
        if (board_check_winner(b) != EMPTY)
        {
            winner = current;
            break;
        }

        /* If no empty cells remain, the game is a draw. */
        if (board_is_full(b))
            break;

        /* Switch turns between X and O. */
        current = (current == PLAYER_X)
                ? PLAYER_O
                : PLAYER_X;
    }

    /* Show the final board. */
    ui_print_board(b);

    /* Display the game result. */
    ui_show_game_result(winner, name_x, name_o);

    return winner;
}
//YURII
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
        printf("\nThe tournament is tied!\n");
    else
        printf("\n%s wins the tournament!\n",
               wins_x > wins_o
               ? name_x         //True
               : name_o);       //False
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
        name_o = vs_computer //ternary operator
               ? "Computer"  //True
               : "Player 2"; //False
        if (choice == 1) play_game(vs_computer, PLAYER_X, name_x, name_o);
        else             run_tournament(vs_computer, name_x, name_o);
    }
    printf("Thanks for playing!\n");
    return 0;
}
