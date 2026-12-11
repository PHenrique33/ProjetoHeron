#include "raylib.h"

int LoopInterface(){

    InitWindow(600, 420, "Tetris foda");
    SetTargetFPS(60);
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Chaser Tetris", 150, 40, 40, BLACK);
        DrawRectangleLines(200, 100, 200, 50, BLACK); DrawText("Jogar Runner", 220, 115, 25, BLACK);
        DrawRectangleLines(200, 160, 200, 50, BLACK); DrawText("Jogar Tetris", 225, 175, 25, BLACK);
        DrawRectangleLines(200, 220, 200, 50, BLACK); DrawText("Controles", 242, 235, 25, BLACK);
        DrawRectangleLines(200, 280, 200, 50, BLACK); DrawText("Recordes", 245, 295, 25, BLACK);
        EndDrawing();

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(mouse.x>200 && mouse.x<400 && mouse.y>100 && mouse.y<150){
                CloseWindow();
                return 2;
            }
            if(mouse.x>200 && mouse.x<400 && mouse.y>160 && mouse.y<210){
                CloseWindow();
                return 3;
            }
            if(mouse.x>200 && mouse.x<400 && mouse.y>220 && mouse.y<270){
                CloseWindow();
                return 4;
            }
        }
    }
    CloseWindow();
    return 0;
}