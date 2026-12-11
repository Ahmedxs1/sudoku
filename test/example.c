#include "raylib.h"

int main(void)
{
    // Initialization
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib - basic movement example");
    SetTargetFPS(60);

    Vector2 ballPosition = { (float)screenWidth / 2, (float)screenHeight / 2 };
    float ballRadius = 20.0f;
    float ballSpeed = 300.0f;

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        float dt = GetFrameTime();

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) ballPosition.x += ballSpeed * dt;
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) ballPosition.x -= ballSpeed * dt;
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) ballPosition.y -= ballSpeed * dt;
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) ballPosition.y += ballSpeed * dt;

        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("Move the ball with arrow keys or WASD", 10, 10, 20, DARKGRAY);
            DrawCircleV(ballPosition, ballRadius, MAROON);
            DrawFPS(screenWidth - 90, 10);

        EndDrawing();
    }

    // De-Initialization
    CloseWindow();        // Close window and OpenGL context

    return 0;
}
