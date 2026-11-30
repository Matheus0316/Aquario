#include "curvas.h"
#include <GL/glut.h>
#include <math.h>

/* Função auxiliar para renderizar uma única folha de alga via Bézier cúbica */
static void desenhar_haste_alga(float base_x, float base_z, float altura, float oscilacao) {
    /* 4 Pontos de controle para curva de Bézier cúbica */
    GLfloat pontos_controle[4][3];

    /* P0: Raiz ancorada no chão do aquário */
    pontos_controle[0][0] = base_x;
    pontos_controle[0][1] = -5.0f;
    pontos_controle[0][2] = base_z;

    /* P1: Altura baixa com leve deflexão */
    pontos_controle[1][0] = base_x + 0.3f * oscilacao;
    pontos_controle[1][1] = -5.0f + altura * 0.35f;
    pontos_controle[1][2] = base_z + 0.15f * oscilacao;

    /* P2: Meia-altura com deflexão média */
    pontos_controle[2][0] = base_x + 0.8f * oscilacao;
    pontos_controle[2][1] = -5.0f + altura * 0.70f;
    pontos_controle[2][2] = base_z - 0.2f * oscilacao;

    /* P3: Ponta superior com máxima amplitude de oscilação da correnteza */
    pontos_controle[3][0] = base_x + 1.4f * oscilacao;
    pontos_controle[3][1] = -5.0f + altura;
    pontos_controle[3][2] = base_z + 0.3f * oscilacao;

    /* Define o mapa 1D de Bézier com GL_MAP1_VERTEX_3 */
    glMap1f(GL_MAP1_VERTEX_3, 0.0f, 1.0f, 3, 4, &pontos_controle[0][0]);
    glEnable(GL_MAP1_VERTEX_3);

    /* Avalia a curva gerando uma fita de linhas (GL_LINE_STRIP) */
    glBegin(GL_LINE_STRIP);
    int segmentos = 24;
    for (int i = 0; i <= segmentos; i++) {
        float u = (float)i / (float)segmentos;
        glEvalCoord1f(u);
    }
    glEnd();

    glDisable(GL_MAP1_VERTEX_3);
}

void curvas_desenhar_algas(const EstadoAquario *e) {
    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING); /* Algas com coloração própria vibrante */
    glLineWidth(3.0f);

    /* Posições das touceiras de algas distribuídas pelo fundo do tanque */
    static const float bases[][3] = {
        { -7.0f, -4.0f, 5.5f },
        { -6.3f, -3.2f, 7.0f },
        { -7.8f, -4.5f, 4.8f },
        {  7.0f, -4.0f, 6.0f },
        {  6.2f, -3.5f, 5.0f },
        {  7.5f, -4.8f, 7.2f },
        { -5.5f,  3.5f, 6.2f },
        {  5.8f,  3.0f, 5.8f }
    };

    int num_algas = (int)(sizeof(bases) / sizeof(bases[0]));

    for (int i = 0; i < num_algas; i++) {
        float base_x = bases[i][0];
        float base_z = bases[i][1];
        float altura = bases[i][2];

        /* Variação de fase para movimentação assíncrona natural */
        float oscilacao = sinf(e->fase_correnteza + (float)i * 0.75f);

        /* Variação sutil de tonalidade verde */
        if (i % 2 == 0) {
            glColor3f(0.12f, 0.78f, 0.28f);
        } else {
            glColor3f(0.18f, 0.90f, 0.38f);
        }

        desenhar_haste_alga(base_x, base_z, altura, oscilacao);
    }

    glPopAttrib();
}
