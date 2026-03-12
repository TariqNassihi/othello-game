#ifndef GUI_H_
#define GUI_H_

#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <unistd.h>
#include <getopt.h>

#define IMAGE_HEIGHT 50
#define IMAGE_WIDTH 50

#define WINDOW_HEIGHT IMAGE_HEIGHT *size_row
#define WINDOW_WIDTH IMAGE_WIDTH *size_column

extern int should_continue;

extern char turn;

void initialize_gui();

void free_gui();

void read_input();

void clear_window();

void draw_rectangle(SDL_Texture *image, int x, int y, int width, int height);

void update_board(int x, int y, char player);

void change_player(char player);

void scan_file(const char *filename);

void draw_window();
void draw_board();

#endif
