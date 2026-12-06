#include "raylib.h"
#include <math.h>

void blocoT(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = roundf((x - cosf(giro))*20); blocosAtuais[1][1] = roundf((y - sinf(giro))*20); // esquerda
    blocosAtuais[2][0] = roundf((x + cosf(giro))*20); blocosAtuais[2][1] = roundf((y + sinf(giro))*20); // direita
    blocosAtuais[3][0] = roundf((x + sinf(giro))*20); blocosAtuais[3][1] = roundf((y + cosf(giro))*20); // cima
}
void blocoL(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = roundf((x + sinf(giro))*20); blocosAtuais[1][1] = roundf((y + cosf(giro))*20); // baixo
    blocosAtuais[2][0] = (x + round(cosf(giro+0.25*PI)))*20; blocosAtuais[2][1] = (y + round(sinf(giro+0.25*PI)))*20; // baixo direita
    blocosAtuais[3][0] = roundf((x - sinf(giro))*20); blocosAtuais[3][1] = roundf((y - cosf(giro))*20); // cima
}
void blocoLInvertido(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = roundf((x + sinf(giro))*20); blocosAtuais[1][1] = roundf((y + cosf(giro))*20); // baixo
    blocosAtuais[2][0] = (x - round(cosf(giro+0.25*PI)))*20; blocosAtuais[2][1] = (y + round(sinf(giro+0.25*PI)))*20; // baixo direita
    blocosAtuais[3][0] = roundf((x - sinf(giro))*20); blocosAtuais[3][1] = roundf((y - cosf(giro))*20); // cima
}
void blocoI(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = (x+roundf(sinf(giro)))*20; blocosAtuais[1][1] = (y+roundf(cosf(giro)))*20;
    blocosAtuais[2][0] = (x-roundf(sinf(giro)))*20; blocosAtuais[2][1] = (y-roundf(cosf(giro)))*20;
    blocosAtuais[3][0] = (x+2*roundf(sinf(giro)))*20; blocosAtuais[3][1] = (y+2*roundf(cosf(giro)))*20;
}
void blocoZ(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = (x+roundf(cosf(giro)))*20; blocosAtuais[1][1] = (y+roundf(sinf(giro)))*20;
    blocosAtuais[2][0] = (x+roundf(sinf(giro)))*20; blocosAtuais[2][1] = (y-roundf(cosf(giro)))*20;
    blocosAtuais[3][0] = (x + round(cosf(giro+0.25*PI)))*20; blocosAtuais[3][1] = (y + round(sinf(giro+0.25*PI)))*20;
}
void blocoZInvertido(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI; 
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = (x-roundf(cosf(giro)))*20; blocosAtuais[1][1] = (y-roundf(sinf(giro)))*20;
    blocosAtuais[2][0] = (x+roundf(sinf(giro)))*20; blocosAtuais[2][1] = (y-roundf(cosf(giro)))*20;
    blocosAtuais[3][0] = (x + roundf(sinf(giro+0.25*PI)))*20; blocosAtuais[3][1] = (y - roundf(cosf(giro+0.25*PI)))*20;
}
void blocoBug(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = (x-roundf(cosf(giro)))*20; blocosAtuais[1][1] = (y-roundf(sinf(giro)))*20;
    blocosAtuais[2][0] = (x+roundf(sinf(giro)))*20; blocosAtuais[2][1] = (y-roundf(cosf(giro)))*20;
    blocosAtuais[3][0] = (x + roundf(cosf(giro+0.25*PI)))*20; blocosAtuais[3][1] = (y + roundf(sinf(giro+0.25*PI)))*20;  
}
void blocoQuadrado(int x, int y, float giro, int blocosAtuais[4][2]) {
    giro = -giro * PI;
    blocosAtuais[0][0] = x*20; blocosAtuais[0][1] = y*20; // centro
    blocosAtuais[1][0] = (x+1)*20; blocosAtuais[1][1] = y*20; 
    blocosAtuais[2][0] = x*20; blocosAtuais[2][1] = (y+1)*20; 
    blocosAtuais[3][0] = (x+1)*20; blocosAtuais[3][1] = (y+1)*20; 
}