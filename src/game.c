
#include "game.h"
#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



static const int initial[NINE][NINE] = {
    {6, 0, 4, 0, 3, 0, 0, 8, 0},
    {0, 8, 0, 6, 0, 2, 3, 0, 5},
    {5, 0, 3, 0, 7, 0, 0, 2, 0},
    {0, 3, 0, 7, 0, 9, 5, 0, 4},
    {4, 0, 5, 0, 2, 0, 8, 9, 0},
    {0, 9, 8, 0, 5, 6, 0, 3, 0},
    {3, 0, 0, 2, 0, 4, 9, 0, 8},
    {0, 7, 9, 0, 6, 0, 1, 4, 0},
    {2, 0, 1, 8, 0, 7, 0, 5, 3}
};

static const int solution[NINE][NINE] = {
    {6, 2, 4, 5, 3, 1, 7, 8, 9},
    {9, 8, 7, 6, 4, 2, 3, 1, 5},
    {5, 1, 3, 9, 7, 8, 4, 2, 6},
    {1, 3, 2, 7, 8, 9, 5, 6, 4},
    {4, 6, 5, 1, 2, 3, 8, 9, 7},
    {7, 9, 8, 4, 5, 6, 2, 3, 1},
    {3, 5, 6, 2, 1, 4, 9, 7, 8},
    {8, 7, 9, 3, 6, 5, 1, 4, 2},
    {2, 4, 1, 8, 9, 7, 6, 5, 3}
};


// =========================
// INITIALIZATION
// =========================

void init_game(Game* g) {
    
    const int screen_width = GetScreenWidth(); 

    g->exit_rec = (Rectangle){10, 10, (float)screen_width / 10, (float)screen_width / 10};



    g->board = calloc(NINE, sizeof(int*));
    g->solved_board = calloc(NINE, sizeof(int*));
    g->highlighted_cells = calloc(NINE, sizeof(bool*));


    if (!g->board || !g->solved_board ||
        !g->highlighted_cells) {
        free_game(g);
        return;
    }

    for (int i = 0; i < NINE; ++i) {

        g->board[i] = malloc(NINE * sizeof(int));
        g->solved_board[i] = malloc(NINE * sizeof(int));
        g->highlighted_cells[i] = calloc(NINE, sizeof(bool));

        if (!g->board[i] || !g->solved_board[i] ||
            !g->highlighted_cells[i]) {
            free_game(g);
            return;
        }

        for (int j = 0; j < NINE; ++j) {
            g->board[i][j] = initial[i][j];
            g->solved_board[i][j] = solution[i][j];
        }
    }

    g->endofgame = false;
    g->has_won = false;

    g->bg_image = LoadTexture("../dev_data/bg.png"); 

}


// =========================
// FREE MEMORY
// =========================

void free_game(Game* g) {

    if (!g) return;

    if (g->board) {
        for (int i = 0; i < NINE; ++i)
            free(g->board[i]);

        free(g->board);
        g->board = NULL;
    }

    if (g->solved_board) {
        for (int i = 0; i < NINE; ++i)
            free(g->solved_board[i]);

        free(g->solved_board);
        g->solved_board = NULL;
    }

    if (g->highlighted_cells) {
        for (int i = 0; i < NINE; ++i)
            free(g->highlighted_cells[i]);

        free(g->highlighted_cells);
        g->highlighted_cells = NULL;
    }
}


void draw_game(Game* g) {

    const int screen_height = GetScreenHeight();
    const int screen_width = GetScreenWidth();

    const Color transparent_color = (Color){100, 100, 100, 150};



    // bg image
    // TODO : remove harcoded 1920 1080

    Rectangle srcrec = {0, 0, 1920, 1080};
    Rectangle dstrec = {0, 0, screen_width, screen_height};

    DrawTexturePro(g->bg_image, srcrec, dstrec, (Vector2){0, 0}, 0.0f, WHITE);

    // game board
    //
    
    int cell_size = g->cell_size;

    // const int margin = cell_size * 0.1;

    const int board_x =
      screen_width / 2 - (cell_size * NINE) / 2;

    const int board_y =
        screen_height / 2 - (cell_size * NINE) / 2;

    Vector2 mouse = GetMousePosition();


    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {

            
            Rectangle cell_rec = GET_CELL_REC(i, j);


            Color cell_color = WHITE;

            if (CheckCollisionPointRec(mouse, cell_rec) || g->highlighted_cells[i][j]) {
                cell_color = LIGHTGRAY;
            }

            DrawRectangleRec(cell_rec, cell_color);

            int cell_val = g->board[i][j];

            char cell_content[2] = {
                cell_val == 0 ? ' ' : (char)('0' + cell_val),
                '\0'
            };

            const int fontSize = cell_size * 0.45;

            const int horizontal_pad = cell_size / 2 - MeasureText(cell_content, fontSize) / 2;

            const int vertical_pad = cell_size / 2 - fontSize / 2;

            DrawText(
                cell_content,
                board_x + j * cell_size + g->margin / 2 + horizontal_pad,
                board_y + i * cell_size + g->margin / 2 + vertical_pad,
                fontSize,
                BLACK
            );
        }
    }


    // const float line_thickness = 12.0f;
    const float line_thickness = cell_size * 0.2;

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


    // exit rec
    DrawRectangleRec( g->exit_rec, RED);

    
    // title text
    const char title[] = "Sudoku Game";
    const int titleFontSize = 42;

    const int text_width = MeasureText(title, titleFontSize); 

    DrawText(title, screen_width/2 - text_width/2, 33, titleFontSize, WHITE);


}

// =========================
// UPDATE
// =========================

void update_game(Game* g) {

    if (!g || g->endofgame) return;

    const int screen_width = GetScreenWidth();
    g->cell_size = screen_width/13; 
    const int cell_size = g->cell_size;
    g->margin = cell_size * 0.1;


    const int board_x =
        GetScreenWidth() / 2 - (cell_size * NINE) / 2;

    const int board_y =
        GetScreenHeight() / 2 - (cell_size * NINE) / 2;

    // Mouse selection
    // if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    //
    //     Vector2 mouse = GetMousePosition();
    //
    //     clear_all_highlighted_cells(g);
    //
    //     for (int i = 0; i < NINE; ++i) {
    //         for (int j = 0; j < NINE; ++j) {
    //
    //             Rectangle cell_rec = {
    //                 board_x + j * cell_size + (float)margin / 2,
    //                 board_y + i * cell_size + (float)margin / 2,
    //                 cell_size - margin,
    //                 cell_size - margin
    //             };
    //
    //             // Only select empty cells
    //             if (CheckCollisionPointRec(mouse, cell_rec) /* &&g->board[i][j] == 0 */) {
    //                 printf("%d\n", g->board[i][j]);
    //                 g->highlighted_cells[i][j] = true;
    //                 // highlight_block(i, j)
    //                 // highlight_col(j)
    //                 // highlight_row(i)
    //                 break;
    //             }
    //         }
    //     }
    // }
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse_pos = GetMousePosition();
        for (int i = 0; i < NINE; ++i) {
            for (int j = 0; j < NINE; ++j) {

                Rectangle cell_rec = GET_CELL_REC(i, j);

                if (CheckCollisionPointRec(mouse_pos, cell_rec) && g->board[i][j] == 0) {
                    clear_all_highlighted_cells(g);
                    g->highlighted_cells[i][j] = true;
                }
             } 
        }

    }



    // exit_buttoon action
    g->exit_rec.height = (float)screen_width / 16;  
    g->exit_rec.width = g->exit_rec.height; 

    if (CheckCollisionPointRec(GetMousePosition(), g->exit_rec) && IsMouseButtonPressed(0)) {
        printf("SURRENDER DX \n");
        g->endofgame = true;
        return;
    }

    // Get selected position
    Vector2 pos = get_highlighted_cell_pos(g);

    int i = (int)pos.x;
    int j = (int)pos.y;

    // Keyboard input
    int key = GetKeyPressed();

    if (key == 0) return;

    // Erase
    if (key == KEY_BACKSPACE || key == KEY_DELETE) {

        if (i >= 0 && j >= 0 && initial[i][j] == 0) {
            g->board[i][j] = 0;
        }

        return;
    }

    int val_played = 0;

    // Main keyboard
    if (key >= KEY_ONE && key <= KEY_NINE) {
        val_played = key - KEY_ZERO;
    }

    // Numeric keypad
    else if (key >= KEY_KP_1 && key <= KEY_KP_9) {
        val_played = key - KEY_KP_1 + 1;
    }

    if (val_played == 0) return;

    // No selected cell
    if (i < 0 || j < 0) return;

    // Don't overwrite original/correct clues
    if (g->board[i][j] != 0) return;

    // Check answer
    if (g->solved_board[i][j] == val_played) {
        g->board[i][j] = val_played;
    }

    // Check victory
    bool won = true;

    for (int row = 0; row < NINE; ++row) {
        for (int col = 0; col < NINE; ++col) {

            if (g->board[row][col] != g->solved_board[row][col]) {
                won = false;
                break;
            }
        }

        if (!won) break;
    }

    if (won) {
        g->has_won = true;
        g->endofgame = true;
    }
}


// =========================
// CLEAR SELECTION
// =========================

void clear_all_highlighted_cells(Game* g) {

    if (!g) return;

    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {
            g->highlighted_cells[i][j] = false;
        }
    }
}


// =========================
// GET SELECTED POSITION
// =========================

Vector2 get_highlighted_cell_pos(Game* g) {

    if (!g) return (Vector2){-1, -1};

    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {

            if (g->highlighted_cells[i][j]) {
                return (Vector2){i, j};
            }
        }
    }

    return (Vector2){-1, -1};
}
