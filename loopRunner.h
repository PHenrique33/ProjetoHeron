#include "blocos.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>


int LoopRunner() {
    srand(time(NULL));

    InitWindow(600, 420, "Tetris foda");
    SetTargetFPS(60);
    float rotacao = 0.0f;
    int blocoEscolhido = 0, linhaCompleta = 1, perdeu = 0;
    int posXTetris = 4, posYTetris = 0;
    int jogadorTetris[4][2] = {0};
    float tempoAtual;

    int pausado = 0;
    int posXRunner = 4, posYRunner = 1;
    int matriz[22][10] = {0};
    for(int i=0; i<10; i++){
        matriz[21][i] = 1;
    }

    float tempoPassadoTetris = 0;

    while (!WindowShouldClose()) {
        if(perdeu == 0 && pausado == 0) tempoAtual = GetTime();
        if(pausado==0 && perdeu==0){
            if(IsKeyDown(83)){tempoPassadoTetris-=0.1;}
            if(IsKeyPressed(65)){posXTetris--;}
            if(IsKeyPressed(68)){posXTetris++;}
            if(IsKeyPressed(67)){rotacao+=0.5;}

            
            if(jogadorTetris[0][0]< 0  || jogadorTetris[1][0]< 0  || jogadorTetris[2][0]< 0  || jogadorTetris[3][0]< 0 ){posXTetris++;}
            if(jogadorTetris[0][0]>180 || jogadorTetris[1][0]>180 || jogadorTetris[2][0]>180 || jogadorTetris[3][0]>180){posXTetris--;}
            
            if(tempoAtual-tempoPassadoTetris>0.4){
                tempoPassadoTetris = tempoAtual;
                posYTetris++;
            }

        //desenhar a peça do jogador
        for(int i=0; i<4; i++){
            DrawRectangle(jogadorTetris[i][0]+40, jogadorTetris[i][1], 20, 20, BLACK);
            if(matriz[(jogadorTetris[i][1]/20)+1][(jogadorTetris[i][0]/20)] == 1){
                posXTetris =4; posYTetris = 0;
                blocoEscolhido = rand();
                for(int j=0; j<4; j++){
                    if(matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20]==2) perdeu=-1;
                    matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20] = 1;
                    
                }
            }
        }
        //as peças possiveis do jogador Tetris
        if(1){
        if(blocoEscolhido%8 == 0) blocoT(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 1) blocoL(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 2) blocoI(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 3) blocoZ(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 4) blocoBug(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 5) blocoQuadrado(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 6) blocoLInvertido(posXTetris, posYTetris, rotacao, jogadorTetris);
        if(blocoEscolhido%8 == 7) blocoZInvertido(posXTetris, posYTetris, rotacao, jogadorTetris);
        }
        }

        matriz[21-posYRunner][posXRunner] = 2;
        if(IsKeyPressed(KEY_RIGHT) && matriz[21-posYRunner][posXRunner+1]!=1){
            posXRunner++;
            matriz[21-posYRunner][posXRunner-1] = 0;
            if(matriz[21-posYRunner+1][posXRunner]==0) posYRunner--;
        }
        if(IsKeyPressed(KEY_LEFT) && matriz[21-posYRunner][posXRunner-1]!=1){
            posXRunner--;
            matriz[21-posYRunner][posXRunner+1] = 0;
            if(matriz[21-posYRunner+1][posXRunner]==0) posYRunner--;
        }
        if(IsKeyPressed(KEY_UP) && matriz[21-posYRunner-1][posXRunner]!=1){
            if(matriz[21-posYRunner+1][posXRunner]==0 && matriz[21-posYRunner+2][posXRunner]==0) posYRunner--;
            posYRunner++;
            matriz[21-posYRunner+1][posXRunner] = 0; 
        }
        if(IsKeyPressed(KEY_DOWN) && matriz[21-posYRunner+1][posXRunner]!=1){
            posYRunner--;
            matriz[21-posYRunner-1][posXRunner] = 0; 
        }
        printf("%d, %d, %d\n", matriz[21-posYRunner][posXRunner+1],matriz[21-posYRunner][posXRunner-1],matriz[21-posYRunner+1][posXRunner]);
        

        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        //botão de pausa
        DrawText("Pausar",450, 20, 20, BLACK);
        DrawRectangleLines(540, 10, 40, 40, BLUE);
        DrawRectangle(550, 20, 20, 20, BLACK);

        DrawText("Fechar", 450, 370, 20, BLACK);
        DrawRectangleLines(540, 360, 40, 40, BLUE);
        DrawRectangle(550, 370, 20, 20, BLACK);

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Vector2 mouse = GetMousePosition();
            if(mouse.x>540 && mouse.x<580 && mouse.y>10 && mouse.y<50){
                if     (pausado==0) pausado=1;
                else if(pausado==1) pausado=0;
            }
            if(mouse.x>540 && mouse.x<580 && mouse.y>360 && mouse.y<400) {
                CloseWindow();
                return 1;
            }
        }
        //ver se perdeu
        if(matriz[0][4]) perdeu=1;

        //desenhar a matriz do jogo
        DrawText(TextFormat("tempo: %d", (int)tempoAtual), 440, 60, 20, BLACK);
        DrawRectangleLines(40,0,200,420,BLACK);
        for(int i=0; i<21; i++){
            linhaCompleta = 1;
            for(int j=0; j<10; j++){
                if(matriz[i][j] == 0){
                    linhaCompleta = 0;
                }
                if(matriz[i][j] == 1){
                    DrawRectangle(j*20+40, i*20, 20, 20, BLACK);
                }
                if(matriz[i][j] == 2 && perdeu!=-1){
                    DrawRectangle(j*20+40, i*20, 20, 20, RED);
                }
            }
            if(linhaCompleta == 1){
                for(int j = i; j > 0; j--){
                    for(int k = 0; k < 10; k++){
                        matriz[j][k] = matriz[j-1][k];
                    }
                }

                //limpa a primeira linha
                for(int k = 0; k < 10; k++){
                    matriz[0][k] = 0;
                }
            }
        }
        if(IsKeyPressed(82)){
            CloseWindow();
            return 2;
        }

        if(pausado==1){
            Color corFoda = {0, 0, 0, 120};
            DrawRectangle(0,0,600,420, corFoda);
            DrawText("Pausado", 250, 180, 20, WHITE);
        }
        if(perdeu==1){
            Color corFoda = {0, 0, 0, 120};
            DrawRectangle(0,0,600,420, corFoda);
            DrawText("Perdeu. Aperte R para recomeçar", 200, 180, 20, WHITE);
        }
        if(perdeu==-1){
            Color corFoda = {0, 0, 0, 120};
            DrawRectangle(0,0,600,420, corFoda);
            DrawText("Ganhou. Aperte R para recomeçar", 200, 180, 20, WHITE);
        }
        EndDrawing();
    }
    CloseWindow();

    if(WindowShouldClose()) return 0;
}


    