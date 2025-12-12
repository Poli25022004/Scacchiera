#include "raylib.h"
#include <stdio.h>

#define BOARD_SIZE 8
#define CELL_SIZE 64
#define MAX_MOVES 200

int main()
{
    const int MARGIN = 40;
    const int WIN_SIZE = BOARD_SIZE * CELL_SIZE + 2 * MARGIN;

    InitWindow(WIN_SIZE + 200, WIN_SIZE, "Scacchiera cliccabile");
    SetTargetFPS(60);

    const char* letters = "ABCDEFGH";
    const int fontSize = 32;

  
    int selectedX = -1, selectedY = -1;
    int prevX = -1, prevY = -1;


    char moves[MAX_MOVES][20];
    int moveCount = 0;

 
    char from[4] = "";
    char to[4] = "";
    bool hasFrom = false;

    while (!WindowShouldClose())
    {

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();

            bool inside =
                mouse.x >= MARGIN &&
                mouse.x < MARGIN + BOARD_SIZE * CELL_SIZE &&
                mouse.y >= MARGIN &&
                mouse.y < MARGIN + BOARD_SIZE * CELL_SIZE;

            if (inside)
            {
               
                prevX = selectedX;
                prevY = selectedY;

                selectedX = (mouse.x - MARGIN) / CELL_SIZE;
                selectedY = (mouse.y - MARGIN) / CELL_SIZE;

                char coord[4];
                sprintf_s(coord, "%c%d", letters[selectedX], BOARD_SIZE - selectedY);

                if (!hasFrom)
                {
                   
                    sprintf_s(from, "%s", coord);
                    hasFrom = true;
                }
                else
                {
                  
                    sprintf_s(to, "%s", coord);

                    if (moveCount < MAX_MOVES)
                    {
                        sprintf_s(moves[moveCount], "%s --> %s", from, to);
                        moveCount++;
                    }

                    hasFrom = false; 
                }
            }
        }

        BeginDrawing();
        ClearBackground(BEIGE);

        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                Color color = ((x + y) % 2 == 0) ? RAYWHITE : BLACK;

                if (x == selectedX && y == selectedY)
                    color = RED;       // clic corrente
                else if (x == prevX && y == prevY)
                    color = YELLOW;    // clic precedente

                DrawRectangle(MARGIN + x * CELL_SIZE,
                    MARGIN + y * CELL_SIZE,
                    CELL_SIZE, CELL_SIZE,
                    color);
            }
        }


        for (int i = 0; i < BOARD_SIZE; i++)
        {
            char letter[2] = { letters[i], '\0' };
            int tw = MeasureText(letter, fontSize);
            int xPos = MARGIN + i * CELL_SIZE + (CELL_SIZE - tw) / 2;

            DrawText(letter, xPos, 5, fontSize, BLACK);
            DrawText(letter, xPos, MARGIN + BOARD_SIZE * CELL_SIZE + 5, fontSize, BLACK);
        }

        for (int i = 0; i < BOARD_SIZE; i++)
        {
            char num[2] = { '0' + (BOARD_SIZE - i), '\0' };
            int yPos = MARGIN + i * CELL_SIZE + (CELL_SIZE - fontSize) / 2;

            DrawText(num, 5, yPos, fontSize, BLACK);
            DrawText(num, MARGIN + BOARD_SIZE * CELL_SIZE + 5, yPos, fontSize, BLACK);
        }

      
       DrawText("Mosse:", WIN_SIZE + 20, 20, 28, BLACK);

        for (int i = 0; i < moveCount; i++)
        {
            DrawText(
                TextFormat("%2d: %s", i + 1, moves[i]),
                WIN_SIZE + 20,
                60 + i * 22,
                20,
                BLACK
            );
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
