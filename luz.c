#include "luz.h"
#include <GL/glut.h>

void luz_inicializar(void) {
    /* Habilita o pipeline de iluminação e normalização automática de vetores normais */
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);

    /* --- GL_LIGHT0: Luz Direcional/Ambiente Subaquática Suave (Tons azulados) --- */
    GLfloat luz0_ambiente[] = { 0.10f, 0.20f, 0.35f, 1.0f };
    GLfloat luz0_difusa[]   = { 0.35f, 0.55f, 0.75f, 1.0f };
    GLfloat luz0_especular[]= { 0.20f, 0.40f, 0.60f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz0_ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz0_difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz0_especular);
    glEnable(GL_LIGHT0);

    /* --- GL_LIGHT1: Holofote (Spotlight) no Topo do Aquário apontando para baixo --- */
    GLfloat luz1_ambiente[] = { 0.05f, 0.05f, 0.05f, 1.0f };
    GLfloat luz1_difusa[]   = { 0.95f, 0.95f, 0.85f, 1.0f };
    GLfloat luz1_especular[]= { 1.00f, 1.00f, 1.00f, 1.0f };
    glLightfv(GL_LIGHT1, GL_AMBIENT, luz1_ambiente);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luz1_difusa);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luz1_especular);

    /* Configuração cônica do holofote */
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 38.0f);      /* Abertura angular do cone de luz */
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 12.0f);     /* Concentração do feixe luminoso */
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.02f);
}

void luz_atualizar(const EstadoAquario *e) {
    /* Alterna modelo de sombreamento: GL_SMOOTH (Gouraud) vs GL_FLAT (Facetado) */
    if (e->modo_smooth) {
        glShadeModel(GL_SMOOTH);
    } else {
        glShadeModel(GL_FLAT);
    }

    /* Posição da luz global ambiente/direcional (no alto à direita) */
    GLfloat pos_luz0[] = { 10.0f, 15.0f, 10.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, pos_luz0);

    /* Controle e posicionamento do holofote (Spotlight) */
    if (e->luz_spot_ativa) {
        glEnable(GL_LIGHT1);

        /* Posição do holofote no teto do aquário */
        GLfloat pos_spot[] = { 0.0f, 9.0f, 0.0f, 1.0f };
        /* Direção apontando para baixo em direção ao fundo */
        GLfloat dir_spot[] = { 0.0f, -1.0f, 0.0f };

        glLightfv(GL_LIGHT1, GL_POSITION, pos_spot);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, dir_spot);
    } else {
        glDisable(GL_LIGHT1);
    }
}
