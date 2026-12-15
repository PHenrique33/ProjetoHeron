#ifndef RUNNER_H
#define RUNNER_H

enum pos {
        no_chao,
        subindo,
        caindo
    };
struct sobrevivente{
    float x;
    float y;
    float largura;
    float altura;
    float velocidade;
    float velocidadey;
    enum pos estado;
    float limite_pulo;
    };
struct indices{
    int linha_inicial;
    int linha_final;
    int coluna_inicial;
    int coluna_final;
    int linha_de_apoio;
};

#endif

float Horizontal(float a, float b, float c);
float queda(float a, float b, float c);
float subida(float a, float b, float c, float d);

struct sobrevivente Vertical(struct sobrevivente jogador, float dt);
struct indices calcularindices(struct sobrevivente jogador);
struct sobrevivente ColisaoHorizontal(struct sobrevivente jogador, float x_anterior, int matriz[22][10]);
struct sobrevivente ColisaoVertical(struct sobrevivente jogador,float pos_anterior, int matriz[22][10]);
struct sobrevivente VerificarApoio(struct sobrevivente jogador, int matriz [22][10]);
void DesenharPersonagem(struct sobrevivente jogador);
void DesenharMatriz(int matriz[22][10]);

