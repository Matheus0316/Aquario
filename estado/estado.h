#ifndef ESTADO_H
#define ESTADO_H

#define MAX_RACOES 10

typedef struct {
    float x, y, z;
    float vel_y;
    int ativa;
} Racao;

typedef struct EstadoAquario {
    /* Dimensões da janela */
    int largura_janela;
    int altura_janela;

    /* Câmera orbital */
    float cam_angulo_y;
    float cam_distancia;
    float cam_altura;

    /* Peixe */
    float peixe_x;
    float peixe_y;
    float peixe_z;
    float peixe_angulo;
    float tempo_nado;

    /* Jogo de Ração & Pontuação */
    Racao racoes[MAX_RACOES];
    int pontuacao;
    int racoes_pegas;
    int racoes_perdidas;

    /* Iluminação */
    int luz_spot_ativa;

    /* Curvas Paramétricas e Animação */
    float fase_correnteza;
    float tempo_agua; /* Para animação das cáusticas/ondas da água */
} EstadoAquario;

#endif /* ESTADO_H */
