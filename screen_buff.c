
#include <stdio.h>
#include "term.h"

char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
int cursor_x = 0;
int cursor_y = 0;

void clear_screen() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void render_screen() {
    write(STDOUT_FILENO, "\x1b[2J", 4); // clear screen
    write(STDOUT_FILENO, "\x1b[H", 3);  // move cursor to top-left
    for(int y=0;y<SCREEN_HEIGHT;y++){
        write(STDOUT_FILENO, screen[y], SCREEN_WIDTH);
        write(STDOUT_FILENO, "\n", 1);
    }
}

