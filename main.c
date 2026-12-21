#include "Headers/fila.h"

#include "Loops/loopRunner.h"
#include "Loops/loopTetris.h"
#include "Loops/loopInterface.h"
#include "Loops/loopControles.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){
    char nome[3]; printf("digite seu nome (MAX: 3 CARACTERES): "); scanf("%3s", nome);
    recorde player; strcpy(player.nome, nome);

    recorde recordes[10];
    recorde recentes[10];

    reader(recentes, 2);

    fila *queue = malloc(sizeof(fila));
    fila temp;
    for(int i=0; i<10; i++){
        if(i==0){
            inicializar(queue, recentes[i].nome, recentes[i].recorde);
        }
        else{
            push(queue, recentes[i].nome, recentes[i].recorde);
        }
    }
    int jogo = 1;
    while(jogo!=0){
        if(jogo==1) jogo = LoopInterface();
        else if(jogo==2) jogo = LoopRunner();
        else if(jogo==3) jogo = LoopTetris(player, recordes, queue);
        else if(jogo==4) jogo = LoopControles();

        temp = *queue;
        clear();
        while(temp.ptrProximo != NULL){
            writerRecentes(temp);
            printf("%s: %d\n", temp.nome, temp.pontuacao);
            temp = *temp.ptrProximo;
            if(temp.ptrProximo == NULL){
                writerRecentes(temp);
                printf("%s: %d\n", temp.nome, temp.pontuacao);
                break;
            }
        }
    }
}