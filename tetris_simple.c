#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <emscripten.h>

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

// 函数声明
void spawn_piece();
int check_collision(int dx, int dy, int rot);
void place_piece();
void clear_lines();

// 导出的函数
EMSCRIPTEN_KEEPALIVE void init_game() {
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

EMSCRIPTEN_KEEPALIVE void spawn_piece() {
    current_type = rand() % 7;
    current_rotation = 0;
    current_x = WIDTH / 2 - 2;
    current_y = 0;
    if (check_collision(0, 0, 0)) {
        game_over = 1;
    }
}

EMSCRIPTEN_KEEPALIVE int check_collision(int dx, int dy, int rot) {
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

EMSCRIPTEN_KEEPALIVE void place_piece() {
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

EMSCRIPTEN_KEEPALIVE void clear_lines() {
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

// 简单的访问函数
EMSCRIPTEN_KEEPALIVE int get_cell(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return board[y][x];
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE int get_current_x() { return current_x; }
EMSCRIPTEN_KEEPALIVE int get_current_y() { return current_y; }
EMSCRIPTEN_KEEPALIVE int get_current_type() { return current_type; }
EMSCRIPTEN_KEEPALIVE int get_current_rotation() { return current_rotation; }
EMSCRIPTEN_KEEPALIVE int get_score() { return score; }
EMSCRIPTEN_KEEPALIVE int get_level() { return level; }
EMSCRIPTEN_KEEPALIVE int get_lines() { return lines_cleared; }
EMSCRIPTEN_KEEPALIVE int is_game_over() { return game_over; }

// 移动函数
EMSCRIPTEN_KEEPALIVE int move_left() {
    if (!check_collision(-1, 0, 0)) {
        current_x--;
        return 1;
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE int move_right() {
    if (!check_collision(1, 0, 0)) {
        current_x++;
        return 1;
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE int move_down() {
    if (!check_collision(0, 1, 0)) {
        current_y++;
        return 1;
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE int rotate_piece() {
    if (!check_collision(0, 0, 1)) {
        current_rotation = (current_rotation + 1) % 4;
        return 1;
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE void drop_piece() {
    while (!check_collision(0, 1, 0)) {
        current_y++;
    }
    place_piece();
}

EMSCRIPTEN_KEEPALIVE void update_game() {
    if (!move_down()) {
        place_piece();
    }
}

// 获取方块形状数据
EMSCRIPTEN_KEEPALIVE int get_piece_block(int piece_type, int rotation, int block_index, int coord) {
    if (piece_type >= 0 && piece_type < 7 && rotation >= 0 && rotation < 4 && 
        block_index >= 0 && block_index < 4 && coord >= 0 && coord < 2) {
        return tetrominoes[piece_type][rotation][block_index][coord];
    }
    return 0;
}