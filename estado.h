#ifndef ESTADO_H
#define ESTADO_H

typedef struct EstadoAquario {
    /* Dimensões da janela (usadas pelo HUD) */
    int largura_janela;
    int altura_janela;

    /* Câmera orbital */
    float cam_angulo_y;    /* Ângulo azimutal em graus */
    float cam_distancia;   /* Distância ao centro do aquário */
    float cam_altura;      /* Altura (Y) da câmera */

    /* Peixe e Interação */
    float peixe_x;
    float peixe_y;
    float peixe_z;
    float peixe_angulo;    /* Ângulo de rotação do peixe no plano XZ em graus */
    float tempo_nado;      /* Parâmetro de animação da cauda e nadadeiras */
    int segurando_racao;   /* 1 se o peixe carrega a ração, 0 se está no chão */

    /* Posição estática da ração no chão quando solta */
    float racao_chao_x;
    float racao_chao_y;
    float racao_chao_z;

    /* Iluminação e Sombreamento */
    int luz_spot_ativa;    /* 1: holofote GL_LIGHT1 ligado, 0: desligado */
    int modo_smooth;       /* 1: GL_SMOOTH (Gouraud), 0: GL_FLAT */

    /* Curvas Paramétricas e Animação */
    float fase_correnteza; /* Fase da onda para ondulação das algas */
} EstadoAquario;

#endif /* ESTADO_H */
