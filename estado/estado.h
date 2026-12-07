#ifndef ESTADO_H
#define ESTADO_H

/* Quantidade máxima de porções de ração que podem estar ativas simultaneamente. */
#define MAX_RACOES 10

/* Estado de uma porção de ração: posição, velocidade vertical e disponibilidade. */
typedef struct {
    float x, y, z; /* Posição da porção de ração no espaço do aquário. */
    float vel_y;   /* Deslocamento vertical aplicado a cada atualização do jogo. */
    int ativa;     /* Indica se a posição contém uma porção ainda em jogo. */
} Racao;

/* Dados compartilhados entre o controlador e os módulos de desenho do aquário. */
typedef struct EstadoAquario {
    /* Dimensões atuais da janela, usadas para ajustar câmera e HUD. */
    int largura_janela;
    int altura_janela;

    /* Ângulo, distância e altura da câmera que observa o centro do tanque. */
    float cam_angulo_y;
    float cam_distancia;
    float cam_altura;

    /* Posição, orientação e fase de nado do peixe principal. */
    float peixe_x;
    float peixe_y;
    float peixe_z;
    float peixe_angulo;
    float tempo_nado;

    /* Jogo: itens ativos, pontuação interna e contadores de captura/perda. */
    Racao racoes[MAX_RACOES];
    int pontuacao;
    int racoes_pegas;
    int racoes_perdidas;

    /* Estado liga/desliga do holofote controlado pelo usuário. */
    int luz_spot_ativa;

    float fase_correnteza; /* Fase da correnteza usada para oscilar as algas. */
    float tempo_agua;      /* Controla as cáusticas da água e o movimento das bolhas. */
} EstadoAquario;

#endif /* ESTADO_H */
