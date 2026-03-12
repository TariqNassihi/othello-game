#ifndef BOARD_H
#define BOARD_H

#include <stdio.h>
#include <stdlib.h>

#define empty 'X'
#define white 'W'
#define black 'B'

extern int size_row;
extern int size_column;

extern char **board;

extern int directions[8][2];

void initializeBoard();
void freeBoard();

void printBoard();

int place_stone(char player, int x, int y);

int test_valid(char player, int x, int y);

void switch_color(char player, char opponent, int x, int y, int i);

int check_full_board();

void check_winner();

void print_to_file(FILE *file);
void save_game_state(char player);

#endif