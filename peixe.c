#include "peixe.h"
#include <GL/glut.h>
#include <math.h>

/* Desenha a ração como uma esfera amarela brilhante */
static void desenhar_esfera_racao(void) {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glColor3f(1.0f, 0.85f, 0.1f);
    glutSolidSphere(0.22, 16, 16);
    glPopAttrib();
}

void peixe_desenhar(const EstadoAquario *e) {
    /* --- 1. Ração no chão (Sistema de Coordenadas do Mundo) se não estiver com o peixe --- */
    if (!e->segurando_racao) {
        glPushMatrix();
        glTranslatef(e->racao_chao_x, e->racao_chao_y, e->racao_chao_z);
        desenhar_esfera_racao();
        glPopMatrix();
    }

    /* --- 2. Modelagem Hierárquica do Peixe --- */
    glPushMatrix();

    /* Posição e orientação global do peixe no tanque */
    glTranslatef(e->peixe_x, e->peixe_y, e->peixe_z);
    glRotatef(e->peixe_angulo, 0.0f, 1.0f, 0.0f);

    /* Ângulo de oscilação senoidal das partes móveis */
    float angulo_cauda = sinf(e->tempo_nado) * 26.0f;
    float angulo_barbatana = sinf(e->tempo_nado * 1.5f) * 18.0f;

    /* --- Nó Raiz: Corpo do Peixe --- */
    glPushMatrix();
    glColor3f(1.0f, 0.45f, 0.10f); /* Cor de peixe-palhaço laranja */
    glScalef(1.2f, 0.65f, 0.35f);  /* Alongado em X, achatado nas laterais em Z */
    glutSolidSphere(1.0, 20, 20);
    glPopMatrix();

    /* Faixa decorativa branca no meio do corpo */
    glPushMatrix();
    glColor3f(0.95f, 0.95f, 0.95f);
    glScalef(0.35f, 0.67f, 0.36f);
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();

    /* Olhos (esquerdo e direito) */
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0.75f, 0.22f, 0.28f);
    glutSolidSphere(0.09, 10, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.75f, 0.22f, -0.28f);
    glutSolidSphere(0.09, 10, 10);
    glPopMatrix();

    /* --- Nó Filho: Ração Presa na Boca --- */
    if (e->segurando_racao) {
        glPushMatrix();
        /* Posicionada logo à frente da boca no referencial local */
        glTranslatef(1.40f, 0.0f, 0.0f);
        desenhar_esfera_racao();
        glPopMatrix();
    }

    /* --- Nó Filho: Nadadeira Dorsal (Topo) --- */
    glPushMatrix();
    glColor3f(0.9f, 0.35f, 0.05f);
    glTranslatef(-0.1f, 0.6f, 0.0f);
    glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.5f, 0.25f, 0.05f);
    glutSolidCone(0.5, 0.8, 10, 5);
    glPopMatrix();

    /* --- Nós Filhos: Nadadeiras Laterais Peitorais --- */
    /* Nadadeira Direita (+Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.5f, 0.15f);
    glTranslatef(0.2f, -0.1f, 0.35f);
    glRotatef(angulo_barbatana + 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 10, 10);
    glPopMatrix();

    /* Nadadeira Esquerda (-Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.5f, 0.15f);
    glTranslatef(0.2f, -0.1f, -0.35f);
    glRotatef(-angulo_barbatana - 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 10, 10);
    glPopMatrix();

    /* --- Nó Filho: Cauda Articulada (Base e Barbatana Caudal) --- */
    glPushMatrix();
    /* Articulação da cauda no quadril (-X) */
    glTranslatef(-1.15f, 0.0f, 0.0f);
    glRotatef(angulo_cauda, 0.0f, 1.0f, 0.0f);

    /* Haste caudal */
    glColor3f(0.95f, 0.40f, 0.08f);
    glPushMatrix();
    glScalef(0.4f, 0.3f, 0.15f);
    glutSolidSphere(0.6, 12, 12);
    glPopMatrix();

    /* Leque final da barbatana */
    glPushMatrix();
    glTranslatef(-0.45f, 0.0f, 0.0f);
    glRotatef(-angulo_cauda * 0.4f, 0.0f, 1.0f, 0.0f); /* Dobra secundária */
    glColor3f(1.0f, 0.3f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.75f, 0.55f, 0.0f);
    glVertex3f(-0.75f, -0.55f, 0.0f);
    glEnd();
    glPopMatrix();

    glPopMatrix(); /* Fim da cauda */

    glPopMatrix(); /* Fim do peixe */
}
