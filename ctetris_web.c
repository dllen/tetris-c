#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 20

// Tetromino shapes (4 rotations each)
const int tetrominoes[7][4][4][2] = {
    // I
    {{{0,0},{1,0},{2,0},{3,0}}, {{0,0},{0,1},{0,2},{0,3}}, {{0,0},{1,0},{2,0},{3,0}}, {{0,0},{0,1},{0,2},{0,3}}},
    // O
    {{{0,0},{0,1},{1,0},{1,1}}, {{0,0},{0,1},{1,0},{1,1}}, {{0,0},{0,1},{1,0},{1,1}}, {{0,0},{0,1},{1,0},{1,1}}},
    // T
    {{{0,0},{1,0},{2,0},{1,1}}, {{0,0},{0,1},{0,2},{1,1}}, {{0,1},{1,1},{2,1},{1,0}}, {{0,1},{1,0},{1,1},{1,2}}},
    // S
    {{{0,1},{0,2},{1,0},{1,1}}, {{0,0},{1,0},{1,1},{2,1}}, {{0,1},{0,2},{1,0},{1,1}}, {{0,0},{1,0},{1,1},{2,1}}},
    // Z
    {{{0,0},{0,1},{1,1},{1,2}}, {{0,1},{1,0},{1,1},{2,0}}, {{0,0},{0,1},{1,1},{1,2}}, {{0,1},{1,0},{1,1},{2,0}}},
    // J
    {{{0,0},{1,0},{2,0},{2,1}}, {{0,0},{0,1},{1,1},{2,1}}, {{0,0},{0,1},{1,0},{2,0}}, {{0,0},{1,0},{0,1},{0,2}}},
    // L
    {{{0,1},{1,1},{2,1},{2,0}}, {{0,0},{1,0},{2,0},{2,1}}, {{0,0},{0,1},{1,1},{2,1}}, {{0,0},{0,1},{1,0},{2,0}}}
};

int board[HEIGHT][WIDTH] = {0};
int current_x, current_y, current_type, current_rotation;
int score = 0;
int level = 1;
int lines_cleared = 0;
int game_over = 0;

// Export functions for JavaScript
__attribute__((export_name("init_game"))) void init_game();
__attribute__((export_name("spawn_piece"))) void spawn_piece();
__attribute__((export_name("get_board"))) int* get_board();
__attribute__((export_name("get_current_piece"))) int get_current_piece_info(int index);
__attribute__((export_name("move_left"))) int move_left();
__attribute__((export_name("move_right"))) int move_right();
__attribute__((export_name("move_down"))) int move_down();
__attribute__((export_name("rotate_piece"))) int rotate_piece();
__attribute__((export_name("drop_piece"))) void drop_piece();
__attribute__((export_name("get_score"))) int get_score();
__attribute__((export_name("get_level"))) int get_level();
__attribute__((export_name("get_lines"))) int get_lines();
__attribute__((export_name("is_game_over"))) int is_game_over();
__attribute__((export_name("update_game"))) void update_game();

// Internal functions
int check_collision(int dx, int dy, int rot);
void place_piece();
void clear_lines();

void init_game() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = 0;
        }
    }
    score = 0;
    level = 1;
    lines_cleared = 0;
    game_over = 0;
    spawn_piece();
}

void spawn_piece() {
    current_type = rand() % 7;
    current_rotation = 0;
    current_x = WIDTH / 2 - 2;
    current_y = 0;
    if (check_collision(0, 0, 0)) {
        game_over = 1;
    }
}

int* get_board() {
    return (int*)board;
}

int get_current_piece_info(int index) {
    switch(index) {
        case 0: return current_x;
        case 1: return current_y;
        case 2: return current_type;
        case 3: return current_rotation;
        default: return 0;
    }
}

int move_left() {
    if (!check_collision(-1, 0, 0)) {
        current_x--;
        return 1;
    }
    return 0;
}

int move_right() {
    if (!check_collision(1, 0, 0)) {
        current_x++;
        return 1;
    }
    return 0;
}

int move_down() {
    if (!check_collision(0, 1, 0)) {
        current_y++;
        return 1;
    }
    return 0;
}

int rotate_piece() {
    if (!check_collision(0, 0, 1)) {
        current_rotation = (current_rotation + 1) % 4;
        return 1;
    }
    return 0;
}

void drop_piece() {
    while (!check_collision(0, 1, 0)) {
        current_y++;
    }
    place_piece();
}

int get_score() {
    return score;
}

int get_level() {
    return level;
}

int get_lines() {
    return lines_cleared;
}

int is_game_over() {
    return game_over;
}

void update_game() {
    if (!move_down()) {
        place_piece();
    }
}

int check_collision(int dx, int dy, int rot) {
    int new_rot = (current_rotation + rot + 4) % 4;
    for (int i = 0; i < 4; i++) {
        int px = current_x + dx + tetrominoes[current_type][new_rot][i][0];
        int py = current_y + dy + tetrominoes[current_type][new_rot][i][1];
        if (px < 0 || px >= WIDTH || py >= HEIGHT || (py >= 0 && board[py][px])) {
            return 1;
        }
    }
    return 0;
}

void place_piece() {
    for (int i = 0; i < 4; i++) {
        int px = current_x + tetrominoes[current_type][current_rotation][i][0];
        int py = current_y + tetrominoes[current_type][current_rotation][i][1];
        if (py >= 0) {
            board[py][px] = current_type + 1;
        }
    }
    clear_lines();
    spawn_piece();
}

void clear_lines() {
    int lines = 0;
    for (int y = HEIGHT - 1; y >= 0; y--) {
        int full = 1;
        for (int x = 0; x < WIDTH; x++) {
            if (!board[y][x]) {
                full = 0;
                break;
            }
        }
        if (full) {
            lines++;
            for (int yy = y; yy > 0; yy--) {
                for (int x = 0; x < WIDTH; x++) {
                    board[yy][x] = board[yy - 1][x];
                }
            }
            for (int x = 0; x < WIDTH; x++) {
                board[0][x] = 0;
            }
            y++;
        }
    }
    if (lines > 0) {
        score += (lines * lines) * 100 * level;
        lines_cleared += lines;
        level = 1 + lines_cleared / 10;
    }
}