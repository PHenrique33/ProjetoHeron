#include "../Headers/blocos.h"
#include "../Headers/runner.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>


int LoopRunner() {
    srand(time(NULL));
    struct sobrevivente jogador = {.x = 140, .y = 500, .largura = 20, .altura = 20, 
                                .velocidade = 300, .velocidadey = 200, .estado = caindo, 
                                .limite_pulo = 0,};

    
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
    float tempoParado = 0;
    float anterior[2] = {0};

    while (!WindowShouldClose()) {
        if(anterior[0]!= floorf(jogador.y/20) ||
           anterior[1]!= floorf((jogador.x - 40)/20)){
        anterior[0] = floorf(jogador.y/20);
        anterior[1] = floorf((jogador.x - 40)/20);
        tempoParado = tempoAtual;
        }
        else{
            if(tempoAtual-tempoParado>6) perdeu = -1;
        }
        
            
        matriz[(int)jogador.y/20][(int)(jogador.x - 40)/20] = 2;
        if(perdeu == 0 && pausado == 0) tempoAtual = GetTime();
        if(pausado==0 && perdeu==0){
            if(IsKeyDown(83)){tempoPassadoTetris-=0.1;}
            if(IsKeyPressed(65)){posXTetris--;}
            if(IsKeyPressed(68)){posXTetris++;}
            if(IsKeyPressed(67)){rotacao+=0.5;}

            float dt = GetFrameTime();
            float x_anterior = jogador.x;
            jogador.x = Horizontal(jogador.x, dt, jogador.velocidade);
            jogador = ColisaoHorizontal(jogador, x_anterior, matriz);
            
            float pos_anterior = jogador.y + jogador.altura;
            jogador = Vertical(jogador, dt);

            jogador = ColisaoVertical(jogador, pos_anterior, matriz);

            jogador = VerificarApoio(jogador, matriz);

            
            if(jogadorTetris[0][0]< 0  || jogadorTetris[1][0]< 0  || jogadorTetris[2][0]< 0  || jogadorTetris[3][0]< 0 ){posXTetris++;}
            if(jogadorTetris[0][0]>180 || jogadorTetris[1][0]>180 || jogadorTetris[2][0]>180 || jogadorTetris[3][0]>180){posXTetris--;}
            
            if(tempoAtual-tempoPassadoTetris>0.4){
                tempoPassadoTetris = tempoAtual;
                posYTetris++;
            }

            //desenhar a peça do jogador
            for(int i=0; i<4; i++){
                DrawRectangle(jogadorTetris[i][0]+40, jogadorTetris[i][1], 20, 20, BLACK);
                for(int j=0; j<4; j++){
                    if(matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20]!=matriz[0][4]){
                        if(matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20]==2){
                            if(jogador.y+20<400) jogador.y+=1;
                            
                        }
                    }
                }
                if(matriz[(jogadorTetris[i][1]/20)+1][(jogadorTetris[i][0]/20)] == 1){
                    posXTetris =4; posYTetris = 0;
                    blocoEscolhido = rand();
                    for(int j=0; j<4; j++){
                        if(matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20]==2) perdeu=-1;
                        matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20] = 1;if(matriz[jogadorTetris[j][1]/20][(jogadorTetris[j][0])/20]==2) perdeu=-1;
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
                if(matriz[i][j] != 1){
                    linhaCompleta = 0;
                }
                if(matriz[i][j] == 1){
                    DrawRectangle(j*20+40, i*20, 20, 20, BLACK);
                }
                else if(matriz[i][j] == matriz[(int)jogador.y/20][(int)(jogador.x - 40)/20] 
                        && perdeu!=-1){
                    DrawRectangle(j*20+40, i*20, 20, 20, GREEN);
                    DesenharPersonagem(jogador);
                }
                else{
                    matriz[i][j] = 0;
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


    