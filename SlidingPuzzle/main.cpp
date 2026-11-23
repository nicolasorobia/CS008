#include "raylib.h"
#include <algorithm>

int main()
{
    // grid board settings
    const int GRID      = 3;                    // 3 x 3 puzzle (have player input size in a game menu)

    // the board: reads from left to right, top to bottom, 0 = blank
    int board[9] = { 1, 2, 3,
                     4, 5, 6,
                     7, 8, 0 };

    // game setup
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(900, 900, "Sliding Puzzle"); // Starting size of window
    SetWindowMinSize(300, 300);
    SetTargetFPS(60);

    // game loop
    while (!WindowShouldClose())
    {
        // recalcuate size from current window
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();

        int boardSize = (std::min(screenW, screenH) * 9) / 10;
        int tileSize  = boardSize / GRID;
        boardSize     = tileSize * GRID;
        int gap       = std::max(2, tileSize / 25);

        int offsetX = (screenW - boardSize) / 2;
        int offsetY = (screenH - boardSize) / 2;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i = 0; i < 9; i++)
        {
            if (board[i] == 0) continue; // don't draw the blank tile

            int row  = i / GRID;
            int col  = i % GRID;
            int x    = offsetX + col * tileSize + gap / 2;
            int y    = offsetY + row * tileSize + gap / 2;
            int size = tileSize - gap;

            DrawRectangle(x, y, size, size, SKYBLUE);
            DrawRectangleLines(x, y, size, size, DARKBLUE);

            const char* text = TextFormat("%d", board[i]);
            int fontSize = tileSize * 2 / 5;
            int textWidth = MeasureText(text, fontSize);
            DrawText(text, x + (size - textWidth) / 2, y + (size - fontSize) / 2, fontSize, DARKBLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}