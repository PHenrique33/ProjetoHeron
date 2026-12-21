#ifndef FILA_H
#define FILA_H

typedef struct FILA{
    char nome[4];
    int pontuacao;
    struct FILA *ptrProximo;
} fila;

void inicializar(fila *Fila, char nome[4], int pontuacao);
void push(fila *Fila, char nome[4], int pontuacao);
fila pop(fila *Fila);

#endif