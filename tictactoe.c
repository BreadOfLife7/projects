

#include <stdio.h>
#include <stdint.h>

#define STATUS_FAILURE (1)
#define STATUS_SUCCESS (0)

#define WIN_FOUND (1)
#define NO_WIN_FOUND (0)

#define DRAW_FOUND (1)
#define NO_DRAW_FOUND (0)


#define SIZE (3)

int32_t init_board(char board[SIZE][SIZE])
{
   char * p_board = &board[0][0];
   char square = '1'; 

   for (int32_t index = 0; index < (SIZE * SIZE); index++)
   {
        p_board[index] = square;
        square++;
   }

   return status; 
}

void view_board(char board[SIZE][SIZE])
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int colu = 0; colu < SIZE; colu++)
        {
            printf(" %c ", board[row][colu]); 

            if (colu < (SIZE - 1))
            {
                printf("|"); 
            }
        }

        printf("\n");

        if (row < SIZE - 1)
        {
            printf("---|---|---\n");
        }
    }

}

int32_t check_winner(char board[SIZE][SIZE], char player)
{
    int32_t result = NO_WIN_FOUND; 

    for (int index = 0; index < SIZE; index++)
    {

        // check each row
        if ((board[index][0] == player) &&
            (board[index][1] == player) &&
            (board[index][2] == player))
        {
            result = WIN_FOUND; 
        }
        // check each column 
        if ((board[0][index] == player) &&
            (board[1][index] == player) &&
            (board[2][index] == player))
        {
            result = WIN_FOUND; 
        }
    }
 // check diagnol left to right
    if ((board[0][0] == player) &&
        (board[1][1] == player) &&
        (board[2][2] == player))
    {
        result = WIN_FOUND; 
    }
// check diagnol right to left
    if ((board[0][2] == player) &&
        (board[1][1] == player) &&
        (board[2][0] == player))
    {
        result = WIN_FOUND;
    }

    return result;
}

int32_t check_draw(const char board[SIZE][SIZE])
{
    int32_t result = DRAW_FOUND; 

    for (int row = 0; row < SIZE; row++)
    {
        for(int colu = 0; colu < SIZE; colu++)
        {
            if ((board[row][colu] != 'X') &&
                (board[row][colu] != 'O'))
            {
                result = NO_DRAW_FOUND;
                goto END;
            }
        }
    }
END:
    return result;
}

static void clear_input_buffer(void)
{
    int32_t character = 0;

    do
    {
        character = getchar();
    } while ((character != '\n') && (character != EOF));
}

int32_t get_player_move(char board[SIZE][SIZE], char player)
{
    int32_t status = STATUS_FAILURE;
    char * p_board = &board[0][0];

    int32_t player_move;

    printf("Enter Move: (1-9): ");

    if (scanf("%d", &player_move) != 1)
    {
        printf("Input Must be a Number.\n");
        clear_input_buffer();
        goto END;
    }

    clear_input_buffer();

    if ((player_move < 1) || (player_move > 9))
    {
        printf("Pick Number between 1-9. \n");
        goto END;
    }

    if ((p_board[player_move - 1] == 'X') ||
        (p_board[player_move - 1] == 'O'))
    {
        printf("Square is already taken\n");
        goto END;
    }

    p_board[player_move - 1] = player; 

    status = STATUS_SUCCESS;
    
END:

    return status; 
}

int32_t main(void)
{
    int32_t status = STATUS_FAILURE;

    char board[SIZE][SIZE];
    char player = 'X';

    status = init_board(board);

    if (status != STATUS_SUCCESS)
    {
        goto END;
    }
    while (1)
    {
        status = view_board(board);

        if (status != STATUS_SUCCESS)
        {
            goto END;
        }

        printf("Player %c's turn\n", player);

        status = get_player_move(board, player);

        if (status != STATUS_SUCCESS)
        {
            printf("Try Again.\n");
            continue;
        }

        if (check_winner(board, player) == WIN_FOUND)
        {
            view_board(board);
            printf("Player %c Wins!\n", player);
            break;
        }

        if(check_draw(board) == DRAW_FOUND)
        {
            view_board(board);
            printf("The game is a draw.\n");
            break;
        }

        if (player == 'X')
        {
            player = 'O';
        }
        else
        {
            player = 'X';
        }
    }
status = STATUS_SUCCESS;

END:
    return status;
}
