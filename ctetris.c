#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
    // WebAssembly build
    #include <emscripten.h>
    #define WASM_BUILD
#else
    // Terminal build
    #include <ncurses.h>
    #include <unistd.h>
    #define TERMINAL_BUILD
#endif

#define WIDTH 10
#define HEIGHT 20
#define BLOCK_SIZE 1

// Color pairs for different tetromino types
#define COLOR_I 1  // Cyan
#define COLOR_O 2  // Yellow
#define COLOR_T 3  // Purple
#define COLOR_S 4  // Green
#define COLOR_Z 5  // Red
#define COLOR_J 6  // Blue
#define COLOR_L 7  // Orange
#define COLOR_BOARD 8  // White on black for board
#define COLOR_BORDER 9  // Bright white for borders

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

// Color mapping for each tetromino type
int tetromino_colors[7] = {COLOR_I, COLOR_O, COLOR_T, COLOR_S, COLOR_Z, COLOR_J, COLOR_L};

// Function prototypes
void init_game();
void spawn_piece();
int check_collision(int dx, int dy, int rot);
void place_piece();
void clear_lines();
void drop_piece();
int get_drop_delay();

#ifdef TERMINAL_BUILD
void init_colors();
void draw_board();
void handle_input();
#endif

#ifdef WASM_BUILD
// Export functions for JavaScript
EMSCRIPTEN_KEEPALIVE int* get_board();
EMSCRIPTEN_KEEPALIVE int get_board_cell(int x, int y);
EMSCRIPTEN_KEEPALIVE char* get_board_string();
EMSCRIPTEN_KEEPALIVE int get_current_piece_info(int index);
EMSCRIPTEN_KEEPALIVE int move_left();
EMSCRIPTEN_KEEPALIVE int move_right();
EMSCRIPTEN_KEEPALIVE int move_down();
EMSCRIPTEN_KEEPALIVE int rotate_piece();
EMSCRIPTEN_KEEPALIVE void drop_piece_wasm();
EMSCRIPTEN_KEEPALIVE int get_score();
EMSCRIPTEN_KEEPALIVE int get_level();
EMSCRIPTEN_KEEPALIVE int get_lines();
EMSCRIPTEN_KEEPALIVE int is_game_over();
EMSCRIPTEN_KEEPALIVE void update_game();
EMSCRIPTEN_KEEPALIVE void init_game_wasm();
#endif

#ifdef TERMINAL_BUILD
int main() {
    srand(time(NULL));
    init_game();
    initscr();
    
    // Initialize colors
    if (has_colors()) {
        start_color();
        init_colors();
    }
    
    noecho();
    keypad(stdscr, TRUE);
    timeout(0);  // Non-blocking input
    curs_set(0); // Hide cursor

    while (!game_over) {
        draw_board();
        handle_input();
        static int counter = 0;
        if (++counter >= get_drop_delay()) {
            drop_piece();
            counter = 0;
        }
        usleep(10000);  // 10ms sleep for responsiveness
    }

    endwin();
    printf("\033[1;32mGame Over! Score: %d\033[0m\n", score);
    return 0;
}
#endif

#ifdef WASM_BUILD
int main() {
    // WASM version doesn't need a main loop
    return 0;
}
#endif

#ifdef TERMINAL_BUILD
void init_colors() {
    // Initialize color pairs with background colors for better visibility
    init_pair(COLOR_I, COLOR_BLACK, COLOR_CYAN);      // I piece - Cyan background
    init_pair(COLOR_O, COLOR_BLACK, COLOR_YELLOW);    // O piece - Yellow background
    init_pair(COLOR_T, COLOR_BLACK, COLOR_MAGENTA);   // T piece - Purple background
    init_pair(COLOR_S, COLOR_BLACK, COLOR_GREEN);     // S piece - Green background
    init_pair(COLOR_Z, COLOR_BLACK, COLOR_RED);       // Z piece - Red background
    init_pair(COLOR_J, COLOR_BLACK, COLOR_BLUE);      // J piece - Blue background
    init_pair(COLOR_L, COLOR_BLACK, COLOR_WHITE);     // L piece - White background
    init_pair(COLOR_BOARD, COLOR_WHITE, COLOR_BLACK); // Board - White on black
    init_pair(COLOR_BORDER, COLOR_WHITE, COLOR_BLACK); // Border - White on black
}
#endif

void init_game() {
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

#ifdef WASM_BUILD
void init_game_wasm() {
    srand(time(NULL));
    init_game();
}
#endif

void spawn_piece() {
    current_type = rand() % 7;
    current_rotation = 0;
    current_x = WIDTH / 2 - 2;
    current_y = 0;
    if (check_collision(0, 0, 0)) {
        game_over = 1;
    }
}

#ifdef TERMINAL_BUILD
void draw_board() {
    clear();
    
    // Draw board with colors
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x]) {
                // Use different colors for placed pieces based on their type
                int piece_type = (board[y][x] - 1) % 7;
                if (has_colors()) {
                    attron(COLOR_PAIR(tetromino_colors[piece_type]));
                    mvprintw(y, x * 2, "  ");
                    attroff(COLOR_PAIR(tetromino_colors[piece_type]));
                } else {
                    mvprintw(y, x * 2, "##");
                }
            } else {
                if (has_colors()) {
                    attron(COLOR_PAIR(COLOR_BOARD));
                    mvprintw(y, x * 2, "  ");
                    attroff(COLOR_PAIR(COLOR_BOARD));
                } else {
                    mvprintw(y, x * 2, "..");
                }
            }
        }
    }
    
    // Draw current piece with its specific color
    if (has_colors()) {
        attron(COLOR_PAIR(tetromino_colors[current_type]) | A_BOLD);
    }
    for (int i = 0; i < 4; i++) {
        int px = current_x + tetrominoes[current_type][current_rotation][i][0];
        int py = current_y + tetrominoes[current_type][current_rotation][i][1];
        if (py >= 0 && py < HEIGHT && px >= 0 && px < WIDTH) {
            if (has_colors()) {
                mvprintw(py, px * 2, "  ");
            } else {
                mvprintw(py, px * 2, "##");
            }
        }
    }
    if (has_colors()) {
        attroff(COLOR_PAIR(tetromino_colors[current_type]) | A_BOLD);
    }
    
    // Draw borders with color
    if (has_colors()) {
        attron(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
    }
    for (int y = 0; y <= HEIGHT; y++) {
        mvprintw(y, WIDTH * 2, "|");
        mvprintw(y, -1, "|");
    }
    for (int x = -1; x <= WIDTH; x++) {
        mvprintw(HEIGHT, x * 2, "--");
    }
    if (has_colors()) {
        attroff(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
    }
    
    // Draw score and level with colors
    if (has_colors()) {
        attron(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        mvprintw(0, WIDTH * 2 + 2, "Score: ");
        attroff(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        attron(COLOR_PAIR(COLOR_O) | A_BOLD);
        printw("%d", score);
        attroff(COLOR_PAIR(COLOR_O) | A_BOLD);
        
        attron(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        mvprintw(1, WIDTH * 2 + 2, "Level: ");
        attroff(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        attron(COLOR_PAIR(COLOR_S) | A_BOLD);
        printw("%d", level);
        attroff(COLOR_PAIR(COLOR_S) | A_BOLD);
        
        attron(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        mvprintw(2, WIDTH * 2 + 2, "Lines: ");
        attroff(COLOR_PAIR(COLOR_BORDER) | A_BOLD);
        attron(COLOR_PAIR(COLOR_I) | A_BOLD);
        printw("%d", lines_cleared);
        attroff(COLOR_PAIR(COLOR_I) | A_BOLD);
    } else {
        mvprintw(0, WIDTH * 2 + 2, "Score: %d", score);
        mvprintw(1, WIDTH * 2 + 2, "Level: %d", level);
        mvprintw(2, WIDTH * 2 + 2, "Lines: %d", lines_cleared);
    }
    
    // Add controls info
    if (has_colors()) {
        attron(COLOR_PAIR(COLOR_BORDER));
        mvprintw(4, WIDTH * 2 + 2, "Controls:");
        mvprintw(5, WIDTH * 2 + 2, "Arrow Keys: Move/Rotate");
        mvprintw(6, WIDTH * 2 + 2, "Space   : Drop");
        mvprintw(7, WIDTH * 2 + 2, "Q       : Quit");
        attroff(COLOR_PAIR(COLOR_BORDER));
    } else {
        mvprintw(4, WIDTH * 2 + 2, "Controls:");
        mvprintw(5, WIDTH * 2 + 2, "<- -> v ^ : Move/Rotate");
        mvprintw(6, WIDTH * 2 + 2, "Space     : Drop");
        mvprintw(7, WIDTH * 2 + 2, "Q         : Quit");
    }
    
    refresh();
}
#endif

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
            // Store the piece type + 1 so we can identify the color later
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
            y++;  // Re-check the same line after shift
        }
    }
    if (lines > 0) {
        score += (lines * lines) * 100 * level;
        lines_cleared += lines;
        level = 1 + lines_cleared / 10;
    }
}

#ifdef TERMINAL_BUILD
void handle_input() {
    int ch = getch();
    switch (ch) {
        case KEY_LEFT:
            if (!check_collision(-1, 0, 0)) current_x--;
            break;
        case KEY_RIGHT:
            if (!check_collision(1, 0, 0)) current_x++;
            break;
        case KEY_DOWN:
            if (!check_collision(0, 1, 0)) current_y++;
            break;
        case KEY_UP:
            if (!check_collision(0, 0, 1)) current_rotation = (current_rotation + 1) % 4;
            break;
        case ' ':
            while (!check_collision(0, 1, 0)) current_y++;
            place_piece();
            break;
        case 'q':
            game_over = 1;
            break;
    }
}
#endif

void drop_piece() {
    if (!check_collision(0, 1, 0)) {
        current_y++;
    } else {
        place_piece();
    }
}

int get_drop_delay() {
    // Delay in loop iterations (each ~10ms), so 100 = 1s
    return 100 / level;
}

#ifdef WASM_BUILD
// WebAssembly specific functions
int* get_board() {
    return (int*)board;
}

int get_board_cell(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return board[y][x];
    }
    return 0;
}

// 返回棋盘的字符串表示
char* get_board_string() {
    static char board_str[21 * 11]; // 20行 * (10字符 + 1换行符) + 1结束符
    int pos = 0;
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board_str[pos++] = board[y][x] > 0 ? '0' + board[y][x] : '0';
        }
        board_str[pos++] = '\n';
    }
    board_str[pos] = '\0';
    return board_str;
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

void drop_piece_wasm() {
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
#endif
