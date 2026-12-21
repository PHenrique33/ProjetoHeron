#include "raylib.h"
#include <math.h>

void blocoT(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoL(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoI(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoZ(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoBug(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoQuadrado(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoLInvertido(int x, int y, float giro, int blocosAtuais[4][2]);
void blocoZInvertido(int x, int y, float giro, int blocosAtuais[4][2]);

#ifndef RECORDE_H
#define RECORDE_H

typedef struct RECORDE
{
    char nome[4];
    int recorde;
} recorde;

#endif