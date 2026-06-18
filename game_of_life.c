#define _DEFAULT_SOURCE
#include <ncurses.h>
#include <stdio.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define START_DELAY 100000

void load_file(int field[HEIGHT][WIDTH]);
void draw_field(const int field[HEIGHT][WIDTH], int delay);
void update_field(int field[HEIGHT][WIDTH]);
int count_neighbors(const int field[HEIGHT][WIDTH], int y, int x);
int check_input(int *delay);
void init_ncurses(void);

int main(void) {
    int field[HEIGHT][WIDTH] = {{0}};
    int delay = START_DELAY;

    load_file(field);

    if (freopen("/dev/tty", "r", stdin)) {
        int running = 1;
        init_ncurses();
        while (running) {
            int i = 0;
            draw_field(field, delay);
            update_field(field);
            while (i < 20 && running) {
                if (!check_input(&delay)) {
                    running = 0;
                }
                usleep(delay / 20);
                i++;
            }
        }
        endwin();
    }
    return 0;
}

void init_ncurses(void) {
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
}

void load_file(int field[HEIGHT][WIDTH]) {
    int i = 0;
    int stop = 0;
    while (i < HEIGHT && !stop) {
        int j = 0;
        while (j < WIDTH && !stop) {
            int ch = getchar();
            if (ch == '0' || ch == '1') {
                field[i][j] = ch - '0';
                j++;
            } else if (ch == EOF) {
                stop = 1;
            }
        }
        i++;
    }
}

int check_input(int *delay) {
    int ch = getch();
    int res = 1;
    if (ch == 'a' || ch == 'A') {
        if (*delay > 20000) {
            *delay -= 10000;
        }
    } else if (ch == 'z' || ch == 'Z') {
        if (*delay < 1000000) {
            *delay += 10000;
        }
    } else if (ch == ' ') {
        res = 0;
    }
    return res;
}

void draw_field(const int field[HEIGHT][WIDTH], int delay) {
    int i = 0;
    clear();
    while (i < HEIGHT) {
        int j = 0;
        while (j < WIDTH) {
            if (field[i][j] == 1) {
                printw("#");
            } else {
                printw(" ");
            }
            j++;
        }
        printw("\n");
        i++;
    }
    printw("Speed: %d ms | A: Faster | Z: Slower | SPACE: Exit", delay / 1000);
    refresh();
}

int count_neighbors(const int field[HEIGHT][WIDTH], int y, int x) {
    int dy = -1;
    int count = 0;
    while (dy <= 1) {
        int dx = -1;
        while (dx <= 1) {
            if (dy != 0 || dx != 0) {
                int ny = (y + dy + HEIGHT) % HEIGHT;
                int nx = (x + dx + WIDTH) % WIDTH;
                count += field[ny][nx];
            }
            dx++;
        }
        dy++;
    }
    return count;
}

void update_field(int field[HEIGHT][WIDTH]) {
    int next[HEIGHT][WIDTH];
    int y = 0;
    while (y < HEIGHT) {
        int x = 0;
        while (x < WIDTH) {
            int n = count_neighbors(field, y, x);
            if (field[y][x]) {
                next[y][x] = (n == 2 || n == 3);
            } else {
                next[y][x] = (n == 3);
            }
            x++;
        }
        y++;
    }
    y = 0;
    while (y < HEIGHT) {
        int x = 0;
        while (x < WIDTH) {
            field[y][x] = next[y][x];
            x++;
        }
        y++;
    }
}