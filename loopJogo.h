#include "blocos.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>


int LoopJogo(void) {
    srand(time(NULL));

    InitWindow(600, 420, "Tetris foda");
    SetTargetFPS(60);
    float rotacao = 0.0f;
    int blocoEscolhido = 0, linhaCompleta = 1;
    int posX = 4, posY = 0;
    int jogadorTetris[4][2] = {0};

    int pontuacao = 0, pausado = 0;
    int matriz[21][10] = {0};
    for(int i=0; i<10; i++){
        matriz[21][i] = 1;
    }

    float tempoPassado = 0;

    while (!WindowShouldClose()) {
        float tempoAtual = GetTime();
        if(pausado==0){
            if(IsKeyDown(83)){tempoPassado-=0.1;}
            if(IsKeyPressed(65)){posX--;}
            if(IsKeyPressed(68)){posX++;}
            if(IsKeyPressed(67)){rotacao+=0.5;}

            
            if(jogadorTetris[0][0]< 0  || jogadorTetris[1][0]< 0  || jogadorTetris[2][0]< 0  || jogadorTetris[3][0]< 0 ){posX++;}
            if(jogadorTetris[0][0]>180 || jogadorTetris[1][0]>180 || jogadorTetris[2][0]>180 || jogadorTetris[3][0]>180){posX--;}
            
            if(tempoAtual-tempoPassado>0.4){
                tempoPassado = tempoAtual;
                posY++;
            }
        }
        if(blocoEscolhido%5 == 0) BlocoZ(posX, posY, rotacao, jogadorTetris);
        if(blocoEscolhido%5 == 1) blocoL(posX, posY, rotacao, jogadorTetris);
        if(blocoEscolhido%5 == 2) blocoI(posX, posY, rotacao, jogadorTetris);
        if(blocoEscolhido%5 == 3) blocoQuadrado(posX, posY, rotacao, jogadorTetris);
        if(blocoEscolhido%5 == 4) blocoLInvertido(posX, posY, rotacao, jogadorTetris);
        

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
            if(mouse.x>540 && mouse.x<580 && mouse.y>360 && mouse.y<400) break;
        }

        //desenhar a matriz do jogo
        DrawText(TextFormat("Pontuação: %d", pontuacao), 440, 60, 20, BLACK);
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
            }
            if(linhaCompleta == 1){
                pontuacao+=40;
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

        //desenhar a peça do jogador
        for(int i=0; i<4; i++){
            DrawRectangle(jogadorTetris[i][0]+40, jogadorTetris[i][1], 20, 20, BLACK);
            if(matriz[(jogadorTetris[i][1]/20)+1][(jogadorTetris[i][0]/20)] == 1){
                pontuacao++;
                posX =4; posY = 0;
                blocoEscolhido = rand();
                for(int j=0; j<4; j++){
                    matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20] = 1;
                }
            }
        }
        if(pausado==1){
            Color corFoda = {0, 0, 0, 120};
            DrawRectangle(0,0,600,420, corFoda);
        }
        DrawText("Pausado", 250, 180, 20, WHITE);
        EndDrawing();
    }
    CloseWindow();

    if(WindowShouldClose()) return 0;
}


    