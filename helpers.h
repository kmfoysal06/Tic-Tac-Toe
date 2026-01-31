void render_grid(SDL_Renderer *renderer, const SDL_Color *color) {
    SDL_SetRenderDrawColor(renderer, color->r, color->g, color->b, 255);

    for(int i = 0; i < N; i++) {
        SDL_RenderDrawLine(renderer, 
                            i * CELL_WIDTH, 0,
                            i * CELL_HEIGHT, SCREEN_HEIGHT);
        SDL_RenderDrawLine(
                            renderer, 
                            0, i * CELL_WIDTH,
                            SCREEN_HEIGHT, i * CELL_HEIGHT
                        );
    }
}

void DrawCircle(SDL_Renderer * renderer, int32_t centreX, int32_t centreY, int32_t radius)
{
   const int32_t diameter = (radius * 2);

   int32_t x = (radius - 1);
   int32_t y = 0;
   int32_t tx = 1;
   int32_t ty = 1;
   int32_t error = (tx - diameter);

   while (x >= y)
   {
      //  Each of the following renders an octant of the circle
      SDL_RenderDrawPoint(renderer, centreX + x, centreY - y);
      SDL_RenderDrawPoint(renderer, centreX + x, centreY + y);
      SDL_RenderDrawPoint(renderer, centreX - x, centreY - y);
      SDL_RenderDrawPoint(renderer, centreX - x, centreY + y);
      SDL_RenderDrawPoint(renderer, centreX + y, centreY - x);
      SDL_RenderDrawPoint(renderer, centreX + y, centreY + x);
      SDL_RenderDrawPoint(renderer, centreX - y, centreY - x);
      SDL_RenderDrawPoint(renderer, centreX - y, centreY + x);

      if (error <= 0)
      {
         ++y;
         error += ty;
         ty += 2;
      }

      if (error > 0)
      {
         --x;
         tx += 2;
         error += (tx - diameter);
      }
   }
}


void render_x(SDL_Renderer *renderer, int row, int column, const SDL_Color *player_color) {
    const float half_box_side = fmin(CELL_WIDTH, CELL_HEIGHT) / 4;
    const float center_x = (CELL_WIDTH / 2) + (column * CELL_WIDTH);
    const float center_y = (CELL_HEIGHT / 2) + (row * CELL_HEIGHT);

        SDL_SetRenderDrawColor(renderer, player_color->r, player_color->g, player_color->b, 255);

        SDL_RenderDrawLine(
            renderer, 
            center_x - half_box_side,center_y - half_box_side,
            center_x + half_box_side, center_y + half_box_side
        );

        SDL_RenderDrawLine(
            renderer, 
            center_x + half_box_side, center_y - half_box_side,
            center_x - half_box_side,center_y + half_box_side
        );

}
void render_o(SDL_Renderer *renderer, int row, int column, const SDL_Color *player_color) {
    const float half_box_side = fmin(CELL_WIDTH, CELL_HEIGHT) / 4;
    const float center_x = (CELL_WIDTH / 2) + (column * CELL_WIDTH);
    const float center_y = (CELL_HEIGHT / 2) + (row * CELL_HEIGHT);

    SDL_SetRenderDrawColor(renderer, player_color->r, player_color->g, player_color->b, 255);
    DrawCircle(renderer, center_x, center_y, half_box_side);
}
void render_board(SDL_Renderer *renderer, const int *board, const SDL_Color *player_x_color, const SDL_Color *player_o_color) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            switch(board[i * N + j]) {
                case PLAYER_X:
                    render_x(renderer, i, j , player_x_color);
                    break;
                case PLAYER_O:
                    render_o(renderer, i, j , player_o_color);
                    break;
                default: {};
            }
        }
    }
}

void render_game_over_state(SDL_Renderer *renderer, const game_t *game, const SDL_Color *won_color) {
    render_grid(renderer, won_color);   
    render_board(renderer, 
                game->board,
                won_color,
                won_color);
}

void render_running_state(SDL_Renderer *renderer, const game_t *game) {
    render_grid(renderer, &GRID_COLOR);   
    render_board(renderer, 
                game->board,
                &PLAYER_X_COLOR,
                &PLAYER_O_COLOR);
}


void render_game(SDL_Renderer *renderer, const game_t *game) {
    switch(game->state) {
        case RUNNING_STATE:
            render_running_state(renderer, game);
            break;
        case PLAYER_X_WON_STATE:
            render_game_over_state(renderer, game, &PLAYER_X_COLOR);
            break;
        case PLAYER_O_WON_STATE:
            render_game_over_state(renderer, game, &PLAYER_O_COLOR);
            break;
        case TIE_STATE:
            render_game_over_state(renderer, game, &TIE_COLOR);
            break;
        default: {}

    }
}

void switch_player(game_t *game) {
    if(game->player == PLAYER_O) {
        game->player = PLAYER_X;
    }else if(game->player == PLAYER_X) {
        game->player = PLAYER_O;
    }
}

int check_player_won(game_t *game, int player) {
    int row_count = 0;
    int column_count = 0;
    int diag1_count = 0;
    int diag2_count = 0;

    for(int i = 0; i < N ; i++) {
        for(int j = 0; j < N; j++) {
            if(game->board[i*N + j] == player) {
                row_count++;
            }
            if(game->board[j*N + i] == player) {
                column_count++;
            }
        }
        if(row_count >= N || column_count >=N) {
            return 1;
        }
        row_count = 0;
        column_count = 0;

        if(game->board[i * N  +  i] == player) {
            diag1_count++;
        }
        if(game->board[i*N+N-i-1] == player) {
            diag2_count++;
        }
    }
    return diag1_count >= N || diag2_count >= N;
}

int count_cells(const int *board, int cell) {
    int count = 0;
    for(int i = 0;i < (N * N); i++) {
        if(board[i] == cell) {
            count++;
        }
    }
    return count;
}
void game_over_condition(game_t *game) {
    if(check_player_won(game, PLAYER_X)) {
        game->state = PLAYER_X_WON_STATE;
    }else if(check_player_won(game, PLAYER_O)) {
        game->state = PLAYER_O_WON_STATE;
    } else if (count_cells(game->board, EMPTY) == 0) {
        game->state = TIE_STATE;
    }
}

void player_turn(game_t *game, int row, int column) {
    if(game->board[row * N + column] == EMPTY) {
        game->board[row * N + column] = game->player;
        switch_player(game);
        game_over_condition(game);
    }

}
void reset_game(game_t *game) {

    game->player = PLAYER_X;
    game->state = RUNNING_STATE;
    for(int i = 0; i < N * N; i++) {
        game->board[i] = EMPTY;
    }
}

void click_on_cell(game_t *game, int row, int column) {
    if(game->state == RUNNING_STATE) {
        player_turn(game, row, column);
    }else{
        reset_game(game);
    }
}