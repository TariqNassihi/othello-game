#include "board.h"
#include "GUI.h"

// deze array bevat alle directies waar je naartoe kunt gaan (boven, beneden, diagonaal, ...)
int directions[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

// variabel voor de grootte van het bord, ze worden geïnitialiseerd in main functie

int size_row;
int size_column;

char **board;

void initializeBoard()
{

    // Dynamisch geheugen toewijzen voor het bord
    board = (char **)malloc(size_row * sizeof(char *));

    for (int i = 0; i < size_row; i++)
    {
        board[i] = (char *)malloc(size_column * sizeof(char));
    }
    // bord wordt geïnitialiseerd door op elke positie een leeg vakje te plaatsen
    for (int i = 0; i < size_row; i++)
    {
        for (int j = 0; j < size_column; j++)
        {
            board[i][j] = empty;
        }
    }

    // 4 middelste stenen plaatsen
    int center_row = size_row / 2;
    int center_col = size_column / 2;

    board[center_row][center_col] = white;
    board[center_row - 1][center_col - 1] = white;
    board[center_row][center_col - 1] = black;
    board[center_row - 1][center_col] = black;
}

void freeBoard()
{

    for (int i = 0; i < size_row; i++)
    {
        free(board[i]);
    }
    free(board);
}

void printBoard() // Bord afdrukken
{

    for (int i = 0; i < size_row; i++)
    {
        for (int j = 0; j < size_column; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int place_stone(char player, int x, int y) // steen op positie plaatsen
{
    board[x][y] = player;
    return 1;
}

int test_valid(char player, int x, int y) // Kijk of een steen op een positie geplaatst mag worden
{

    if (x < 0 || x >= size_row || y < 0 || y >= size_column || board[x][y] != empty) // Buiten het bereik van het bord
    {

        return 0;
    }

    char opponent = (player == black) ? white : black;

    int valid_move = 0;

    for (int i = 0; i < 8; i++)
    {

        // Doorloopt de vector met alle richtingen en probeert elke richting totdat een steen van de tegenstander is
        // gevonden en de volgende steen van de speler is.

        int new_x = x + directions[i][0];
        int new_y = y + directions[i][1];
        int oppenent_found = 0;

        while (new_x >= 0 && new_x < size_row && new_y >= 0 && new_y < size_column) // Buiten het bereik van het bord
        {
            if (board[new_x][new_y] == opponent) // steen van tegenstander gevonden
            {
                oppenent_found = 1;
            }
            else if (board[new_x][new_y] == player && oppenent_found)
            // steen van tegenstander is gevonden en de volgende steen is van de speler dus is het een geldig zet
            {
                valid_move = 1;
                switch_color(player, opponent, new_x, new_y, i); // stenen van de tegenstander van kleur veranderen
                break;
            }
            else
            {
                break; // Geen lijn van tegenstander stenen
            }

            new_x += directions[i][0]; // nog verder met dezelfde directie zoeken
            new_y += directions[i][1];
        }
    }

    return valid_move;
}

void switch_color(char player, char opponent, int x, int y, int i)

// Terugkeren naar de oorspronkelijke positie van de zet door de omgekeerde richting van de gegeven
// directie te volgen (aangegeven door de index i in de array van richtingen) en de kleur van de stenen wijzigen.
{

    int opposite_x = x - directions[i][0];
    int opposite_y = y - directions[i][1];

    while (board[opposite_x][opposite_y] != empty)
    {
        board[opposite_x][opposite_y] = player;
        update_board(opposite_x, opposite_y, player);
        opposite_x -= directions[i][0];
        opposite_y -= directions[i][1];
    }
}

int check_full_board() // kijk als het bord vol is (= geen empty vakjes)
{
    for (int i = 0; i < size_row; i++)
    {
        for (int j = 0; j < size_column; j++)
        {
            if (board[i][j] == empty)
            {
                return 0;
            }
        }
    }
    return 1;
}

void check_winner() // zegt wie heeft gewonnen door het aantal stenen van elke speler te tellen
{
    int white_count = 0;
    int black_count = 0;

    for (int i = 0; i < size_row; i++)
    {
        for (int j = 0; j < size_column; j++)
        {
            if (board[i][j] == white)
            {
                white_count++;
            }
            else if (board[i][j] == black)
            {
                black_count++;
            }
        }
    }

    if (white_count > black_count)
    {
        printf("white won:%d\n", white_count);
    }
    else if (black_count > white_count)
    {
        printf("black won:%d\n", black_count);
    }
    else
    {
        printf("equal\n");
    }
}

void save_game_state(char player) // game state op een apart file bijhouden
{
    FILE *file = fopen("game_state.txt", "w");
    fprintf(file, "%d\n", size_row);
    fprintf(file, "%d\n", size_column);
    fprintf(file, "%c\n", player);

    print_to_file(file);
    fclose(file);
}

void print_to_file(FILE *file) // print huidige bord naar deze file
{
    for (int i = 0; i < size_row; i++)
    {
        for (int j = 0; j < size_column; j++)
        {
            fprintf(file, "%c ", board[i][j]);
        }
        fprintf(file, "\n");
    }
    fprintf(file, "\n");
}
