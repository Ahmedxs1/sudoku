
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

Game *init_game() {
    Game *g = malloc(sizeof(Game));

    const int screen_width = GetScreenWidth(); 

    g->exit_rec = (Rectangle){10, 10, (float)screen_width / 10, (float)screen_width / 10};



    g->board = calloc(NINE, sizeof(int*));
    g->solved_board = calloc(NINE, sizeof(int*));


    if (!g->board || !g->solved_board ) {
        free_game(g);
        return g;
    }

    for (int i = 0; i < NINE; ++i) {

        g->board[i] = malloc(NINE * sizeof(int));
        g->solved_board[i] = malloc(NINE * sizeof(int));

        if (!g->board[i] || !g->solved_board[i]) {
            free_game(g);
            return g;
        }

        for (int j = 0; j < NINE; ++j) {
            g->board[i][j] = initial[i][j];
            g->solved_board[i][j] = solution[i][j];
        }
    }

    g->endofgame = false;
    g->has_won = false;

    g->current_active_cell = (Vector2){-1, -1};

    g->score = INITIAL_SCORE;

    return g;
}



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


    free(g);
}



void update_game(Game* g) {

    if (!g || g->endofgame) return;

    const int screen_height = GetScreenHeight();
    const int screen_width = GetScreenWidth();

    g->cell_size = screen_height/13; 
    const int cell_size = g->cell_size;
    
    g->margin = cell_size * 0.05;


    const int board_x = screen_width / 2 - (cell_size * NINE) / 2;

    const int board_y = screen_height / 2 - (cell_size * NINE) / 2;


    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        bool has_clicked_a_cell = false;
        Vector2 mouse_pos = GetMousePosition();
        for (int i = 0; i < NINE; ++i) {
            for (int j = 0; j < NINE; ++j) {

                Rectangle cell_rec = GET_CELL_REC(i, j);

                if (CheckCollisionPointRec(mouse_pos, cell_rec) && g->board[i][j] == 0) {
                    g->current_active_cell = (Vector2){i, j};
                    has_clicked_a_cell = true;
                }
             } 
        }
        if ( !has_clicked_a_cell ) {
            g->current_active_cell = (Vector2){-1, -1};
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


    handle_player_number_input(g);

    if (g->score == 0) {
        g->endofgame = true;
        return;
    }
}




void handle_player_number_input(Game *g) {

    // Get selected position
    int i = g->current_active_cell.x;
    int j = g->current_active_cell.y;

    if (i == -1 || j == -1) return;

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
    }else {
        g->score--;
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



void foo(){}
