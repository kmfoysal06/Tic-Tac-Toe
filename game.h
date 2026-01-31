#ifndef GAME_H_
#define GAME_H_

#define N 3
#define SCREEN_WIDTH 300
#define SCREEN_HEIGHT 300

#define EMPTY 0
#define PLAYER_X 1
#define PLAYER_O 2

#define RUNNING_STATE 0
#define PLAYER_X_WON_STATE 1
#define PLAYER_O_WON_STATE 2
#define TIE_STATE 3
#define QUIT_STATE 4

#define CELL_WIDTH (SCREEN_WIDTH / N)
#define CELL_HEIGHT (SCREEN_HEIGHT / N)

typedef struct {
    int board[N*N];
    int player;
    int state;
} game_t;


const SDL_Color GRID_COLOR = {.r = 255, .g = 255, .b = 255};
const SDL_Color PLAYER_X_COLOR = {.r = 255, .g = 0, .b = 0};
const SDL_Color PLAYER_O_COLOR = {.r = 0, .g = 0, .b = 255};
const SDL_Color TIE_COLOR = {.r = 100, .g = 100, .b = 100};

#endif
