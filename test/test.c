#include <stdio.h>

#include "raylib.h"

int main () {

    InitWindow(900, 900, "WINDOW_LABEL");
    SetTargetFPS(100);
    
    
    int m[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9},
    };

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (m[i][j] < 10){
                printf("%d ", m[i][j]);
            }else{
                printf("%d", m[i][j]);                    
            }
        }
        printf("\n");
    }

    while (!WindowShouldClose()) 
    {



        BeginDrawing();
            ClearBackground(BLACK);

            // darw

            
            const Color rec_color = WHITE;
            const int  rec_size = 90;
            const int margin = 6;

            const int board_x = GetScreenWidth()/2 - (rec_size*3)/2;
            const int board_y = GetScreenHeight()/2 - (rec_size*3)/2;

            
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    
                    
                    const Rectangle rec = {
                        board_x + j * rec_size + margin/2,
                        board_y + i * rec_size + margin/2,
                        rec_size - margin/2,
                        rec_size - margin/2
                    };
                    
                    DrawRectangleRec(
                        rec,
                        rec_color
                    );
                    
                    // render text ..
                    const char cell_content[2] = {m[i][j] + '0', '\0'};
                    const int fontSize = 35;

                    const int text_width = MeasureText(cell_content, fontSize);
                    const int text_x = rec.x + (rec.width - text_width) / 2;
                    const int text_y = rec.y + (rec.height - fontSize) / 2;

                    DrawText(
                        cell_content,
                        text_x,
                        text_y,
                        fontSize,
                        RED
                    );

                }
            }



        EndDrawing();
    }

    CloseWindow();

    return 0;
}