
#include <stdio.h>
#include "GUI.h"
#include "board.h"

int main(int argc, char *argv[])
{

    size_row = 8; // standaar grootte
    size_column = 8;
    char *filename = NULL;
    int option;

    while ((option = getopt(argc, argv, "w:h:f:")) != -1)

    // kijk als er argumenten bijgegeven zijn
    {
        switch (option)
        {
        case 'w':
            size_column = atoi(optarg); // breedte is als argument gegeven
            break;
        case 'h':
            size_row = atoi(optarg); // hoogte is als argument gegeven
            break;
        case 'f':
            filename = optarg; // tekstbestand is als argument gegeven
            break;
        }
    }

    if (filename)
    // als textbestand is gegeven moet je die inladen
    {
        scan_file(filename);
    }
    else
    // zoniet een bord aanmaken met de metingen
    {
        initializeBoard();
    }
    initialize_gui();
    while (should_continue)
    {
        if (check_full_board())
        {
            printBoard();
            check_winner();
            should_continue = 0;
        }
        else
        {
            draw_window();
            read_input();
            save_game_state(turn);
            printBoard();
        }
    }

    // Dealloceert geheugen

    freeBoard();
    free_gui();
    return 0;
}
