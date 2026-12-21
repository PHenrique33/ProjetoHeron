#include "raylib.h"

int LoopControles(){

    InitWindow(600, 420, "Controles");
    SetTargetFPS(60);

    while(!WindowShouldClose()){

        Vector2 mouse = GetMousePosition();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("CONTROLES", 190, 30, 35, BLACK);

        DrawText("TETRIS", 80, 100, 25, BLUE);
        DrawText("A - Mover para esquerda", 80, 135, 18, BLACK);
        DrawText("D - Mover para direita", 80, 160, 18, BLACK);
        DrawText("S - Acelerar descida", 80, 185, 18, BLACK);
        DrawText("C - Rotacionar bloco", 80, 210, 18, BLACK);

        DrawText("RUNNER", 350, 100, 25, BLUE);
        DrawText("Seta direita - Direita", 350, 135, 18, BLACK);
        DrawText("Seta esquerda - Esquerda", 350, 160, 18, BLACK);
        DrawText("Seta cima - Pular", 350, 185, 18, BLACK);
        DrawText("Seta baixo - Descer", 350, 210, 18, BLACK);

        DrawRectangleLines(200, 330, 200, 50, BLACK);
        DrawText("VOLTAR", 255, 345, 20, BLACK);

        EndDrawing();

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){

            if(mouse.x > 200 && mouse.x < 400 &&
               mouse.y > 330 && mouse.y < 380){

                CloseWindow();
                return 1;
            }
        }
    }

    CloseWindow();
    return 1;
}