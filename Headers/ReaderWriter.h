#include <stdio.h>
#include <string.h>
#include "blocos.h"

int reader(recorde *recordes, int tipo){

    //reader
    FILE *pRecordeLeitor = 0;
    if(tipo==1) pRecordeLeitor = fopen("Memoria/Recorde.csv", "r");
    if(tipo==2) pRecordeLeitor = fopen("Memoria/Recente.csv", "r");
    int i = 0;
    while(i<10){
        if(pRecordeLeitor == NULL){
            printf("deu merda chefe");
            return 1;
        }
        fscanf(pRecordeLeitor, "%3[^,],%d\n", recordes[i].nome, &recordes[i].recorde);
        i++;
    }
    fclose(pRecordeLeitor);
}

void sorterRecorde(recorde *recordes, recorde atual){
    
    
    for(int i = 9; i>0; i--){
        if(atual.recorde<recordes[i].recorde) break;
        else{
            if(atual.recorde<=recordes[i-1].recorde){
                strcpy(recordes[i].nome, atual.nome); 
                recordes[i].recorde = atual.recorde;
                break;
            }
            else{
                strcpy(recordes[i].nome, recordes[i-1].nome);
                recordes[i].recorde = recordes[i-1].recorde;
                if(i==1){
                    strcpy(recordes[i-1].nome, atual.nome); 
                    recordes[i-1].recorde = atual.recorde;
                    break;
                }
            }
        }
    }
}


int writer(recorde *recordes){
    

    FILE *pRecordeEscritor = fopen("Memoria/Recorde.csv", "w");
    int i = 0;
    while(i<10){
        fprintf(pRecordeEscritor, "%s, %d\n", recordes[i].nome, recordes[i].recorde);
        i++;
    }
    fclose(pRecordeEscritor);
    return 0;
}
void clear(){
    FILE *pRecordeEscritor = fopen("Memoria/Recente.csv", "w");
    fclose(pRecordeEscritor);
}
int writerRecentes(fila recente){
    FILE *pRecordeEscritor = fopen("Memoria/Recente.csv", "a");
    fprintf(pRecordeEscritor, "%s, %d\n", recente.nome, recente.pontuacao);
    fclose(pRecordeEscritor);
    return 0;
}