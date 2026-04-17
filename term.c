#include <stdio.h>
#include <string.h>
#include "term.h"

struct termios orig_termios;

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enable_raw_mode(){
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    // Disable canonical mode and echo
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main() {
    enable_raw_mode();
    atexit(disable_raw_mode);

    char c;
    while (1) {
        char c;
        read(STDIN_FILENO, &c, 1);

        if (c == 'q') break;

        if (c == '\x1b') {
            char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);

            if (seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': if (cursor_y > 0) cursor_y--; break;
                    case 'B': if (cursor_y < SCREEN_HEIGHT - 1) cursor_y++; break;
                    case 'C': if (cursor_x < SCREEN_WIDTH - 1) cursor_x++; break;
                    case 'D': if (cursor_x > 0) cursor_x--; break;
                }
            }
        }

        else if (c == 127) { // BACKSPACE
            if (cursor_x > 0) {
                cursor_x--;

                for (int i = cursor_x; i < SCREEN_WIDTH - 1; i++) {
                    screen[cursor_y][i] = screen[cursor_y][i + 1];
                }

                screen[cursor_y][SCREEN_WIDTH - 1] = ' ';
            }
        }

        else if (c >= 32 && c <= 126) {
            // SHIFT RIGHT (INSERT MODE)
            for (int i = SCREEN_WIDTH - 1; i > cursor_x; i--) {
                screen[cursor_y][i] = screen[cursor_y][i - 1];
            }

            screen[cursor_y][cursor_x] = c;
            cursor_x++;
        }
       

        render_screen();
         printf("CursorX: %d\n", cursor_x);

        
    }

    return 0;
}