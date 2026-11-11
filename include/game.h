#include "raylib.h"

#ifndef GAME_H  
#define GAME_H  

#define NINE 9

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
    bool** highlighted_cells;
    bool endofgame;
    bool has_won;

    Rectangle exit_rec;

    Texture2D bg_image;

    int margin;
    int cell_size;

    
} Game;


void init_game(Game* g);
void free_game(Game* g);
void draw_game(Game* g);
void update_game(Game* g);
void clear_all_highlighted_cells(Game* g);
Vector2 get_highlighted_cell_pos(Game* g);
// void prompt_to_surrender(Game* g);

#endif 
