#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct FILA{
    char nome[4];
    int pontuacao;
    struct FILA *ptrProximo;
} fila;

void inicializar(fila *Fila, char nome[4], int pontuacao);
void push(fila *Fila, char nome[4], int pontuacao);
fila pop(fila *Fila);





void inicializar(fila *Struct, char nome[4], int pontuacao){
    strcpy(Struct->nome, nome);
    Struct->pontuacao = pontuacao;
    Struct->ptrProximo = NULL;
}

void push(fila *Fila, char nome[4], int pontuacao){
    fila *novo = malloc(sizeof(fila));
    strcpy(novo->nome, nome);
    novo->pontuacao = pontuacao;
    novo->ptrProximo = NULL;

    fila *temp = Fila;
    while(temp->ptrProximo!=NULL){
        temp = temp->ptrProximo;
    }
    temp->ptrProximo = novo;
}

fila pop(fila *Fila){
    if(strcmp(Fila->nome, "INV")==0 && Fila->ptrProximo!=NULL){
        *Fila = *Fila->ptrProximo;
    }
    if(Fila->ptrProximo == NULL){
        fila temp = *Fila;
        strcpy(Fila->nome, "INV");
        Fila->pontuacao = 0;
        return temp;
    }

    fila temp = {.pontuacao=Fila->pontuacao, .ptrProximo=NULL};
    strcpy(temp.nome, Fila->nome);
    *Fila = *Fila->ptrProximo;
    return temp;
    
}



