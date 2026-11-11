#include "raylib.h"
#include "game.h"

#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 960
#define SCREEN_HEIGHT 960
#define FPS 60
#define WINDOW_LABEL "Sudoku Game"
#define MIN_WINDOW_SIZE 550

int main() 
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_LABEL);

    SetWindowMinSize(MIN_WINDOW_SIZE, MIN_WINDOW_SIZE);
    SetTargetFPS(FPS); 


    Game* g = malloc(sizeof(Game));
    init_game(g);
    

    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {
            printf("%d ", g->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    printf("\n");
    for (int i = 0; i < NINE; ++i) {
        for (int j = 0; j < NINE; ++j) {
            printf("%d ", g->solved_board[i][j]);
        }
        printf("\n");
    }


    while (!WindowShouldClose()) 
    {
        update_game(g);

        if (g->endofgame) {
            break;
        }

        BeginDrawing();
            ClearBackground(BLACK);   
            draw_game(g);
        EndDrawing();
    }

    CloseWindow();
    free_game(g);
     

    return 0;
}
