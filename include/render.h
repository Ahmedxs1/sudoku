#include "game.h"
#include "raylib.h"

#ifndef RENDER_H  
#define RENDER_H  

#define ACTIVE_CELL_COLOR  (Color){ 50, 190, 255, 205 }
#define HIGLIGHTED_CELL_COLOR (Color){ 50, 190, 255, 125 }
#define TEXT_COLOR  (Color) {0, 0, 0, 175}

typedef struct {
    Texture2D bg_image;
    Texture2D exit_image;
    Texture2D exit_image_active;
    Font font;
    bool** highlighted_cells;
        
}Renderer;

Renderer *init_renderer();
void free_renderer(Renderer *r);
void render_game(Renderer *r, Game* g);
void clear_all_highlighted_cells(Renderer* g);
void highlight_region(Renderer *r, Vector2 active_cel);


void debug_print_board(int **board, const char *title);


#endif



