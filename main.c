#define SDL_MAIN_HANDLED
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>
#include "game.h"
#include "helpers.h"


int main(int argc, char *argv[]) {
    if(SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Tic Tac Toe of kmfoysal06", 100,100, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    if(window == NULL) {
        fprintf(stderr, "SDL Create Window Error: %s \n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if(renderer == NULL) {
        SDL_DestroyWindow(window);
        fprintf(stderr, "SDL_Create Renderer Error %s \n ", SDL_GetError());
        return 1;
    }

    game_t game = {
        .board = {
            EMPTY, EMPTY, EMPTY, 
            EMPTY, EMPTY, EMPTY, 
            EMPTY, EMPTY, EMPTY, 
        },
        .player = PLAYER_X,
        .state = RUNNING_STATE
    };

    

    SDL_Event e;
    while(game.state != QUIT_STATE) {
       while(SDL_PollEvent(&e)) {
        switch(e.type) {
            case SDL_QUIT:
                game.state = QUIT_STATE;
                break;
            case SDL_MOUSEBUTTONDOWN:
                click_on_cell(&game, e.button.y/CELL_HEIGHT,e.button.x/CELL_WIDTH);
                break;
            default: {}
        }
       }
       SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
       SDL_RenderClear(renderer);
       render_game(renderer, &game);
       SDL_RenderPresent(renderer);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();



    return 0;
}