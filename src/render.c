#include "render.h"
#include <raylib.h>
#include <stdlib.h>
#include <stdio.h>

 
Renderer *init_renderer() {
    Renderer *r = malloc(sizeof(Renderer));



    r->font = LoadFont("../dev_data/interfont/Inter-VariableFont_opsz,wght.ttf");
    r->bg_image = LoadTexture("../dev_data/bg.png"); 
    r->exit_image = LoadTexture("../dev_data/dark_close.png"); 
    r->exit_image_active = LoadTexture("../dev_data/dark_close_active.png"); 

    r->highlighted_cells = calloc(NINE, sizeof(bool*));

    for (int i = 0; i < NINE; ++i) {
        r->highlighted_cells[i] = calloc(NINE, sizeof(bool));
    }

    return r;
}

void free_renderer(Renderer *r) {
    for (int i = 0; i < NINE; ++i) {
        free(r->highlighted_cells[i]);

    } 
    free(r->highlighted_cells);

    UnloadTexture(r->bg_image);
    UnloadTexture(r->exit_image);
    UnloadTexture(r->exit_image_active);
    UnloadFont(r->font);

    free(r);

}

void render_game(Renderer *r, Game* g) {

    const int screen_height = GetScreenHeight();
    const int screen_width = GetScreenWidth();

    const Color transparent_color = (Color){100, 100, 100, 150};



    // bg image
    // TODO : remove harcoded 1920 1080

    Rectangle srcrec = {0, 0, 1920, 1080};
    Rectangle dstrec = {0, 0, screen_width, screen_height};

    DrawTexturePro(r->bg_image, srcrec, dstrec, (Vector2){0, 0}, 0.0f, WHITE);
   
  



    // board drawing
    const int cell_size = g->cell_size;

    const int board_x = screen_width / 2 - (cell_size * NINE) / 2;
    const int board_y = screen_height / 2 - (cell_size * NINE) / 2;

    Vector2 mouse = GetMousePosition();

    Vector2 active_cell = g->current_active_cell;
    if (active_cell.x >= 0 && active_cell.y >= 0) {
        highlight_region(r, active_cell);
    }else {
        clear_all_highlighted_cells(r); 
    }

    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {

            
            Rectangle cell_rec = GET_CELL_REC(i, j);


            Color cell_color = WHITE;

            if (CheckCollisionPointRec(mouse, cell_rec) || r->highlighted_cells[i][j]) {
               cell_color = HIGLIGHTED_CELL_COLOR;
            } 
            if (active_cell.x == i && active_cell.y == j) {
               cell_color = ACTIVE_CELL_COLOR;
            }
            DrawRectangleRec(cell_rec, cell_color);

            
            // draw text
            const int cell_val = g->board[i][j];
            const char cell_content[2] = {
                cell_val == 0 ? ' ' : (char)(cell_val + '0'),
                '\0'
            };

            const int fontSize = cell_size * 0.65;
            const int horizontal_pad = cell_size / 2 - MeasureText(cell_content, fontSize) / 2;
            const int vertical_pad = cell_size / 2 - fontSize / 2;
            Color text_color = TEXT_COLOR;

            if (r->highlighted_cells[i][j] || CheckCollisionPointRec(mouse, cell_rec)) {
                text_color = WHITE;
            }
           
            DrawTextEx(
                    r->font,
                    cell_content,
                    (Vector2){board_x + j * cell_size + g->margin / 2 + horizontal_pad, board_y + i * cell_size + g->margin / 2 + vertical_pad},
                    fontSize,
                    1.0,
                    text_color
            );

            // DrawText(
            //     cell_content,
            //     board_x + j * cell_size + g->margin / 2 + horizontal_pad,
            //     board_y + i * cell_size + g->margin / 2 + vertical_pad,
            //     fontSize,
            //     text_color
            // );
        }
    }

    // separation lines
    const float line_thickness = cell_size * 0.15;

    DrawLineEx(
        (Vector2) {board_x + (float)g->margin/2, 3 * cell_size + board_y},
        (Vector2) {board_x + NINE * cell_size - (float)g->margin/2, 3 * cell_size + board_y},
        line_thickness,
        transparent_color
    );
    DrawLineEx(
        (Vector2) {board_x + (float)g->margin/2, 6 * cell_size + board_y},
        (Vector2) {board_x + NINE * cell_size - (float)g->margin/2, 6 * cell_size + board_y},
        line_thickness,
        transparent_color
    );
    DrawLineEx(
        (Vector2) {board_x + 3 * cell_size, board_y + (float)g->margin/2},
        (Vector2) {board_x + 3 * cell_size, board_y + NINE * cell_size - (float)g->margin/2},
        line_thickness,
        transparent_color
    );
    DrawLineEx(
        (Vector2) {board_x + 6 * cell_size, board_y + (float)g->margin/2},
        (Vector2) {board_x + 6 * cell_size, board_y + NINE * cell_size - (float)g->margin/2},
        line_thickness,
        transparent_color
    );


    // close image
    srcrec = (Rectangle){0, 0, 100, 100};
    Color exit_rec_shade_color = WHITE;

    Texture2D exit_image = r->exit_image;
    
    if (CheckCollisionPointRec(mouse, g->exit_rec)) {
        exit_image = r->exit_image_active;
    }

    DrawTexturePro(exit_image, srcrec, g->exit_rec, (Vector2){0, 0}, 0.0f, WHITE);
 

    
    // title text
    const char title[] = "Sudoku Game";
    const int titleFontSize = 42;

    const int text_width = MeasureText(title, titleFontSize); 

    // DrawText(title, screen_width/2 - text_width/2, 33, titleFontSize, WHITE);
    DrawTextEx(
        r->font,
        title,
        (Vector2) {screen_width/2 - text_width/2, 33},
        titleFontSize,
        1.0,
        WHITE
    );

    int score_rec_width = screen_height / 15;
    int score_rec_height = screen_height / 15;

    Rectangle score_rec = (Rectangle ){
        screen_width - score_rec_width - 2*g->margin,
        2*g->margin,
        score_rec_width,
        score_rec_height 
    };

    char score_str[2];
    score_str[0] = g->score + '0';
    score_str[1] = '\0';
    const int score_font_size = score_rec_height*0.75;

    Color score_color = WHITE;


    DrawRectangleRec(score_rec, ACTIVE_CELL_COLOR);

    DrawText(
            score_str,
            score_rec.x + MeasureText(score_str, score_font_size),
            score_rec.y + score_rec.height / 2 - score_font_size / 2,
            score_rec_height*0.75,
            score_color        
    );



}

void clear_all_highlighted_cells(Renderer *r) {

    if (!r) return;

    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {
            r->highlighted_cells[i][j] = false;
        }
    }
}


void highlight_region(Renderer *r, Vector2 active_cell){
    clear_all_highlighted_cells(r);

    for (int k = 0; k < NINE; ++k) {
        r->highlighted_cells[k][(int)active_cell.y] = true;
        r->highlighted_cells[(int)active_cell.x][k] = true;
    }

    int x = active_cell.x - (int)active_cell.x % 3;
    int y = active_cell.y - (int)active_cell.y % 3;

    for (int i = x; i < x + 3; ++i) {
        for (int j = y; j < y + 3; ++j) {
            r->highlighted_cells[i][j] = true;
        }
    }



}

void debug_print_board(int **board, const char *title){
    printf("\n==> %s:\n\n", title);

    for (int i = 0; i < NINE; ++i) {
        if (i > 0 && i % 3 == 0)
            printf("------+-------+------\n");
        for (int j = 0; j < NINE; ++j) {
            if (j > 0 && j % 3 == 0) printf("| ");

            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}
