#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include <math.h>

typedef struct {                //estrutura basica da bola
    float x, y;
    float vx, vy;
    float raio, massa;
    unsigned char cor[3];
} bola;

typedef struct {                //configuracoes iniciais
    int n_bolas;
    int largura;
    int altura;
    float vmedia;
    float dt;
} config;
void ler_comando (config *config);
int main()
{
    int i, j, tentativas;
    float dis, dx, dy; //variaveis para calcular as distancias
    config config;  //cria uma variavel do tipo config para poder dar as configuracoes
    printf("Carregando configuracoes na linha de comando...\n");
    ler_comando(&config);  //chama a funcao ler_comando para poder definir as configuracoes

    InitWindow(config.largura, config.altura, "Simulador de Colisoes"); //cria uma janela de interface usando as configs
    SetTargetFPS(60);  //frames por segundo
    bola* bolas;    //cria um vetor do tipo bola para armazenar um certo numero de bolas
    bolas = (bola*) malloc (config.n_bolas*sizeof(bola)); //coloca o numero de memori do vetor = ao numero de bolas dadas na config
    for (i = 0; i < config.n_bolas; i++) //loop para posicionar todas as bolas
    {
        int posicao_valida = 0;
        bolas[i].raio = GetRandomValue(10, 30); //da um raio aleatorio de tamanho 10 a 30
        bolas[i].massa = (bolas[i].raio * bolas[i].raio) * 0.1f; //cria uma massa proporcional ao raio da bolinha
        tentativas = 0; //contador para evitar loop infinito
        while(!posicao_valida)
        {
            tentativas++; 
            //sorteio da posicao
            bolas[i].x = GetRandomValue(bolas[i].raio, config.largura - bolas[i].raio);
            bolas[i].y = GetRandomValue(bolas[i].raio, config.altura - bolas[i].raio);
            posicao_valida = 1;
            //loop que verifica se a posicao pode ser usada
            for (j = 0; j < i; j++)
            {
                dx = bolas[i].x - bolas[j].x;
                dy = bolas[i].y - bolas[j].y;
                dis = sqrt((dx*dx) + (dy * dy));
                if (dis <= bolas[i].raio + bolas[j].raio) //esse if verifica se a bola criada na posicao nao esta dentro do diametro de outra bola
                {
                    j = i;
                    posicao_valida = 0;
                }
            }
            if (tentativas > 1000) //if para caso depois de 1000 tentativas ainda nao achar uma posicao encerrar o loop pois nao tem mais espaco
                break;
        }
        int soma_cores = 0;
        while (soma_cores <= 300 || soma_cores > 650) //loop para sortear a corda bola sem que ela seja proximo de preto ou branco
        {
            bolas[i].cor[0] = GetRandomValue(50, 255);
            bolas[i].cor[1] = GetRandomValue(50, 255);
            bolas[i].cor[2] = GetRandomValue(50, 255);

            soma_cores = bolas[i].cor[0] + bolas[i].cor[1] + bolas[i].cor[2];
        }
        float angulo = GetRandomValue(0, 360) * (3.14159265f / 180.0f); //sorteia o angulo que o vetor velocidade aponta
        //coloca a velocidae das bolas = a velocidade media das config mas com angulos diferentes
        bolas[i].vx = config.vmedia * cos(angulo);
        bolas[i].vy = config.vmedia * sin(angulo);
    }
    while (!WindowShouldClose())    //loop continuara enquanto o usuario nao fechar a janela do simulador
    {
        for (i = 0; i < config.n_bolas; i++)
        {
            //faz o deslocamento da bola em dt da config
            bolas[i].x += bolas[i].vx * config.dt;
            bolas[i].y += bolas[i].vy * config.dt;

            //verifica se a bola bate na parede
            if (bolas[i].x - bolas[i].raio <= 0)
            {
                bolas[i].vx = -bolas[i].vx;
                bolas[i].x = bolas[i].raio;
            }
            else if (bolas[i].x + bolas[i].raio >= config.largura)
            {
                bolas[i].vx = -bolas[i].vx;
                bolas[i].x = config.largura - bolas[i].raio;
            }
            if (bolas[i].y - bolas[i].raio <= 0)
            {
                bolas[i].vy = -bolas[i].vy;
                bolas[i].y = bolas[i].raio;
            }
            else if (bolas[i].y + bolas[i].raio >= config.altura)
            {
                bolas[i].vy = -bolas[i].vy;
                bolas[i].y = config.altura - bolas[i].raio;
            }
        }
        //loop para verificar em todas as bolas se ha colisoes
        for (i = 0; i < config.n_bolas; i++)
        {
            for (j = i + 1; j < config.n_bolas; j++)
            {
                dx = bolas[i].x - bolas[j].x;
                dy = bolas[i].y - bolas[j].y;
                dis = sqrt((dx * dx) + (dy * dy)); // distancia de uma bola e a outra
                //se a distancia for = ou menor que a soma dos raios da bola elas colidem:
                if (dis <= bolas[i].raio + bolas[j].raio)
                {
                    //ver o quanto uma bola se sobrepos com a outra para evitar que els se grudem
                    float sobre = 0.5f * (bolas[i].raio + bolas[j].raio - dis);
                    //acha o x e o y do vetor de colisao com tamanho 1 para funcionar como um molde direcional
                    float nx = dx/dis; //equivalente ao cosseno do angulo entre dx e dis
                    float ny = dy/dis; //equivalente ao seno do angulo entre dx e dis
                    
                    //ajusta as posicoes das bolinhas para que elas nao grudem
                    bolas[i].x += sobre * nx;
                    bolas[i].y += sobre * ny;
                    bolas[j].x -= sobre * nx;
                    bolas[j].y -= sobre * ny;

                    float dvx = bolas[i].vx - bolas[j].vx;
                    float dvy = bolas[i].vy - bolas[j].vy;

                    float v_aproximacao = (dvx * nx) + (dvy * ny);
                    float cr = 1.0; //coeficiente de restituicao perfeitamente elastico
                    /*velocidade de aproximacao negativa indica que ha aproximacao,
                    pois foi calculado de j -> i e a distancia de i -> j*/
                    if (v_aproximacao < 0)
                    {
                        //calculo das velocidade usando o metodo do impulso

                        //calculo do impulso
                        float impulso = -((1 + cr)* v_aproximacao)/((1.0f/bolas[i].massa)+(1.0f/bolas[j].massa));
                        //acha a nova velocidade de cada eixo em cadaum das 2 bolas
                        //as bolas i e j terao sinais invertidos pois vao se repelir na colisao
                        bolas[i].vx += (impulso/bolas[i].massa) * nx;
                        bolas[j].vx -= (impulso/bolas[j].massa) * nx;
                        bolas[i].vy += (impulso/bolas[i].massa) * ny;
                        bolas[j].vy -= (impulso/bolas[j].massa) * ny;
                    }
                }
            }

        }
        BeginDrawing();
        ClearBackground(WHITE); //cria uma janela branca
        for (i = 0; i < config.n_bolas; i++) 
        {
            //variavel do tipo color para poder passar a cor gerada para o raylib
            Color cor = {bolas[i].cor[0], bolas[i].cor[1], bolas[i].cor[2], 255}; //o 255 serve para bola nao ser transparente
            //desenha a bola na posicao sorteada com o raio sorteado e a cor sorteada
            DrawCircle((int)bolas[i].x, (int)bolas[i].y, bolas[i].raio, cor); 
        }
        //coloca o texto no canto da tela
        DrawText("Simulação em andamento...", 20, 20, 20, BLACK);
        //termina do desenho do frame e repete o ciclo
        EndDrawing();
    }

    CloseWindow(); //fecha a janela

    free(bolas); //libera o vetor bolas alocado dinamicamente para liberar memoria
    return 0; //encerra o programa e retorna 0
}

void ler_comando (config *config)
{
    printf("Digite o numero de Bolas (ex: 50): ");
    scanf("%d", &config->n_bolas);

    printf("Digite a largura da tela (ex: 1280): ");
    scanf("%d", &config->largura);

    printf("Digite a altura da tela (ex: 720): ");
    scanf("%d", &config->altura);

    printf("Digite a velocidade media (ex: 150.0): ");
    scanf("%f", &config->vmedia);

    printf("Digite o Delta t (tempo, ex: 0.016): ");
    scanf("%f", &config->dt);
}