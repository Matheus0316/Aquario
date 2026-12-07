#include "curvas.h"
#include <GL/glut.h>
#include <math.h>

/* Geração procedural das hastes de alga por curvas cúbicas de Bézier. */

/* Calcula os quatro pontos de controle e desenha uma haste oscilante. */
static void desenhar_haste_alga(float base_x, float base_z, float altura, float oscilacao) {
    GLfloat pontos_controle[4][3];

    /* P0: Raiz ancorada no chão do aquário */
    pontos_controle[0][0] = base_x;
    pontos_controle[0][1] = -5.0f;
    pontos_controle[0][2] = base_z;

    /* P1: Altura baixa com leve deflexão */
    pontos_controle[1][0] = base_x + 0.35f * oscilacao;
    pontos_controle[1][1] = -5.0f + altura * 0.32f;
    pontos_controle[1][2] = base_z + 0.20f * oscilacao;

    /* P2: Meia-altura com deflexão média */
    pontos_controle[2][0] = base_x + 0.95f * oscilacao;
    pontos_controle[2][1] = -5.0f + altura * 0.68f;
    pontos_controle[2][2] = base_z - 0.25f * oscilacao;

    /* P3: Ponta superior com máxima amplitude de oscilação da correnteza */
    pontos_controle[3][0] = base_x + 1.6f * oscilacao;
    pontos_controle[3][1] = -5.0f + altura;
    pontos_controle[3][2] = base_z + 0.35f * oscilacao;

    /* Define o mapa 1D de Bézier com GL_MAP1_VERTEX_3 */
    glMap1f(GL_MAP1_VERTEX_3, 0.0f, 1.0f, 3, 4, &pontos_controle[0][0]);
    glEnable(GL_MAP1_VERTEX_3);

    /* Amostra u de 0 a 1 para aproximar a curva com segmentos de linha. */
    glBegin(GL_LINE_STRIP);
    int segmentos = 26;
    for (int i = 0; i <= segmentos; i++) {
        float u = (float)i / (float)segmentos;
        glEvalCoord1f(u);
    }
    glEnd();

    /* Desativa o avaliador para não interferir em outros desenhos. */
    glDisable(GL_MAP1_VERTEX_3);
}

/* Distribui as algas pelo tanque e varia fase/cor para evitar movimento uniforme. */
void curvas_desenhar_algas(const EstadoAquario *e) {
    /* Guarda iluminação e largura de linha antes de desenhar as hastes. */
    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glLineWidth(3.0f);

    /* Cada linha contém X, Z e altura da base de uma alga no piso. */
    static const float bases[][3] = {
        /* Canto Traseiro Esquerdo */
        { -8.2f, -4.2f, 6.2f },
        { -7.4f, -3.5f, 7.0f },
        { -6.8f, -4.8f, 5.5f },
        { -7.9f, -2.5f, 6.8f },
        { -8.5f, -3.8f, 5.0f },

        /* Canto Traseiro Direito */
        {  8.2f, -4.0f, 6.5f },
        {  7.5f, -3.2f, 7.2f },
        {  6.9f, -4.6f, 5.8f },
        {  7.8f, -2.6f, 6.7f },
        {  8.6f, -3.9f, 5.2f },

        /* Região Central ao redor das Pedras */
        { -3.2f, -1.8f, 4.8f },
        { -2.5f, -2.8f, 5.2f },
        {  3.0f, -2.0f, 5.0f },
        {  3.6f, -1.2f, 4.5f },

        /* Frente Esquerda */
        { -7.2f,  3.2f, 6.0f },
        { -6.4f,  4.0f, 6.8f },
        { -7.8f,  2.5f, 5.4f },

        /* Frente Direita */
        {  7.1f,  3.0f, 6.2f },
        {  6.3f,  3.8f, 6.9f },
        {  7.9f,  2.4f, 5.6f },

        /* Frente Centro / Meio */
        { -1.5f,  3.2f, 4.9f },
        {  1.2f,  3.4f, 5.1f }
    };

    int num_algas = (int)(sizeof(bases) / sizeof(bases[0]));

    for (int i = 0; i < num_algas; i++) {
        float base_x = bases[i][0];
        float base_z = bases[i][1];
        float altura = bases[i][2];

        /* Variação de fase para movimentação assíncrona natural */
        float oscilacao = sinf(e->fase_correnteza + (float)i * 0.65f);

        /* Gradientes vivos de verde marinho */
        if (i % 3 == 0) {
            glColor3f(0.08f, 0.85f, 0.35f);
        } else if (i % 3 == 1) {
            glColor3f(0.15f, 0.95f, 0.45f);
        } else {
            glColor3f(0.05f, 0.70f, 0.28f);
        }

        desenhar_haste_alga(base_x, base_z, altura, oscilacao);
    }

    /* Restaura o estado gráfico para os elementos desenhados em seguida. */
    glPopAttrib();
}
