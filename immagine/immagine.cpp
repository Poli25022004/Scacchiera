#include "raylib.h"
#include <stdio.h>
#define BOARD_SIZE 8
#define CELL_SIZE 64

int main()
{
    const int MARGIN = 40;
    const int WIN_SIZE = BOARD_SIZE * CELL_SIZE + 2 * MARGIN;
    InitWindow(WIN_SIZE, WIN_SIZE, "Scacchiera cliccabile");
    SetTargetFPS(60);

    const char* letters = "ABCDEFGH";
    const int fontSize = 32;

    int selectedX = -1;
    int selectedY = -1; 
    while (!WindowShouldClose())
    {
      
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();
           
            if (mouse.x >= MARGIN && mouse.x < MARGIN + BOARD_SIZE * CELL_SIZE &&
                mouse.y >= MARGIN && mouse.y < MARGIN + BOARD_SIZE * CELL_SIZE)
            {
                selectedX = (mouse.x - MARGIN) / CELL_SIZE;
                selectedY = (mouse.y - MARGIN) / CELL_SIZE;
                printf("Cella cliccata: %c%d\n", letters[selectedX], BOARD_SIZE - selectedY);
            }
        }
        BeginDrawing();
        ClearBackground(LIME);

        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                Color color = ((x + y) % 2 == 0) ? RAYWHITE : BLACK;
                if (x == selectedX && y == selectedY) color = RED; 
                DrawRectangle(MARGIN + x * CELL_SIZE, MARGIN + y * CELL_SIZE, CELL_SIZE, CELL_SIZE, color);
            }
        }
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            char letter[2] = { letters[i], '\0' };
            int textWidth = MeasureText(letter, fontSize);
            int xPos = MARGIN + i * CELL_SIZE + (CELL_SIZE - textWidth) / 2;
            DrawText(letter, xPos, 5, fontSize, BLACK);
            DrawText(letter, xPos, MARGIN + BOARD_SIZE * CELL_SIZE + 5, fontSize, BLACK);
        }
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            char number[2] = { '0' + (BOARD_SIZE - i), '\0' };
            int yPos = MARGIN + i * CELL_SIZE + (CELL_SIZE - fontSize) / 2;
            DrawText(number, 5, yPos, fontSize, BLACK);
            DrawText(number, MARGIN + BOARD_SIZE * CELL_SIZE + 5, yPos, fontSize, BLACK);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
