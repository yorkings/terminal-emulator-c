#ifndef  TERM_H
#define  TERM_H
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 10

// Shared variables
extern char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
extern int cursor_x;
extern int cursor_y;

// Function prototypes
void enable_raw_mode();
void disable_raw_mode();

void clear_screen();
void render_screen();

#endif // TERM_H