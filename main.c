#include "loopRunner.h"
#include "loopTetris.h"
#include "loopInterface.h"
#include "loopControles.h"

#include <stdio.h>
#include <string.h>

int main(){
    char nome[3]; printf("digite seu nome (MAX: 3 CARACTERES): "); scanf("%3s", nome);
    recorde player; strcpy(player.nome, nome);

    recorde recordes[10];
    recorde recentes[10];

    int jogo = 1;
    while(jogo!=0){
        if(jogo==1) jogo = LoopInterface();
        else if(jogo==2) jogo = LoopRunner();
        else if(jogo==3) jogo = LoopTetris(player, recordes, recentes);
        else if(jogo==4) jogo = LoopControles();
    }
}