#include "raylib.h"

#ifndef GAME_H  
#define GAME_H  

#define NINE 9
#define INITIAL_SCORE 5

#define GET_CELL_REC(i, j) \
     ((Rectangle) { \
            board_x + j * cell_size + (float)g->margin / 2, \
            board_y + i * cell_size + (float)g->margin / 2, \
            cell_size - g->margin, \
            cell_size - g->margin \
        }) 




typedef struct {

    int** board;
    int** solved_board;
    Vector2 current_active_cell;

    bool endofgame;
    bool has_won;
    int score;

    Rectangle exit_rec;


    int margin;
    int cell_size;

    
} Game;


void foo();


Game *init_game();
void free_game(Game* g);
void update_game(Game* g);
void handle_player_number_input(Game *g);

#endif 
