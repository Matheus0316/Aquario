#include "luz.h"
#include <GL/glut.h>

/* Configuração das fontes de luz e dos materiais da cena. */

/* Prepara iluminação fixa, materiais coloridos e o holofote do aquário. */
void luz_inicializar(void) {
    /* Habilita iluminação, normalização e controle de materiais */
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);

    /* Usa GL_SMOOTH para interpolar as cores dos vértices sobre as faces. */
    glShadeModel(GL_SMOOTH);

    /* Define brilho especular e expoente de reflexão padrão dos materiais. */
    GLfloat mat_especular[] = { 0.9f, 0.95f, 1.0f, 1.0f };
    GLfloat mat_brilho[]    = { 64.0f }; /* Expoente de brilho especular (Shininess) */
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_especular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_brilho);

    /* Modelo de luz: visualizador local para reflexos especulares precisos */
    glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);

    /* --- GL_LIGHT0: Luz Ambiente & Difusa Subaquática Suave --- */
    GLfloat luz0_ambiente[] = { 0.12f, 0.22f, 0.35f, 1.0f };
    GLfloat luz0_difusa[]   = { 0.40f, 0.65f, 0.85f, 1.0f };
    GLfloat luz0_especular[]= { 0.60f, 0.80f, 1.0f,  1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz0_ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz0_difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz0_especular);
    glEnable(GL_LIGHT0);

    /* --- GL_LIGHT1: Holofote (Spotlight) do Topo com feixe brilhante e especular --- */
    GLfloat luz1_ambiente[] = { 0.05f, 0.08f, 0.10f, 1.0f };
    GLfloat luz1_difusa[]   = { 0.90f, 0.95f, 1.00f, 1.0f };
    GLfloat luz1_especular[]= { 1.00f, 1.00f, 1.00f, 1.0f };
    glLightfv(GL_LIGHT1, GL_AMBIENT, luz1_ambiente);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luz1_difusa);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luz1_especular);

    /* Parâmetros do cone do holofote */
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 42.0f);
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 15.0f);
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.02f);
}

void luz_atualizar(const EstadoAquario *e) {
    /* Luz geral fixa acima e à frente do tanque. */
    GLfloat pos_luz0[] = { 8.0f, 14.0f, 8.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, pos_luz0);

    /* Liga o holofote conforme o estado do jogo e aponta-o para baixo. */
    if (e->luz_spot_ativa) {
        glEnable(GL_LIGHT1);

        GLfloat pos_spot[] = { 0.0f, 9.5f, 0.0f, 1.0f };
        GLfloat dir_spot[] = { 0.0f, -1.0f, 0.0f };

        glLightfv(GL_LIGHT1, GL_POSITION, pos_spot);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, dir_spot);
    } else {
        glDisable(GL_LIGHT1);
    }
}
