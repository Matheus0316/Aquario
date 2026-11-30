#include "peixe.h"
#include <GL/glut.h>
#include <math.h>

/* Desenha uma esfera de ração flutuante / caindo */
static void desenhar_pellet_racao(float raio) {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glColor3f(1.0f, 0.82f, 0.15f); /* Amarelo dourado */

    /* Especularidade do pellet sob iluminação Phong */
    GLfloat mat_spec[] = { 1.0f, 1.0f, 0.8f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 50.0f);

    glutSolidSphere(raio, 14, 14);
    glPopAttrib();
}

void peixe_desenhar(const EstadoAquario *e) {
    /* --- 1. Renderização das Rações Caindo / Flutuando no Aquário --- */
    for (int i = 0; i < MAX_RACOES; i++) {
        if (e->racoes[i].ativa) {
            glPushMatrix();
            glTranslatef(e->racoes[i].x, e->racoes[i].y, e->racoes[i].z);
            desenhar_pellet_racao(0.25f);
            glPopMatrix();
        }
    }

    /* --- 2. Modelagem Hierárquica do Peixe --- */
    glPushMatrix();

    /* Posição e orientação global do peixe no tanque */
    glTranslatef(e->peixe_x, e->peixe_y, e->peixe_z);
    glRotatef(e->peixe_angulo, 0.0f, 1.0f, 0.0f);

    /* Ângulo de oscilação senoidal das partes móveis */
    float angulo_cauda = sinf(e->tempo_nado) * 28.0f;
    float angulo_barbatana = sinf(e->tempo_nado * 1.5f) * 20.0f;

    /* Configuração de material Phong brilhante para as escamas do peixe */
    GLfloat peixe_spec[] = { 0.8f, 0.8f, 0.9f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, peixe_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 70.0f);

    /* --- Nó Raiz: Corpo do Peixe --- */
    glPushMatrix();
    glColor3f(1.0f, 0.45f, 0.10f); /* Cor de peixe-palhaço laranja vibrante */
    glScalef(1.2f, 0.65f, 0.35f);  /* Alongado em X, esbelto em Z */
    glutSolidSphere(1.0, 24, 24);
    glPopMatrix();

    /* Faixas decorativas brancas no corpo */
    glPushMatrix();
    glColor3f(0.95f, 0.95f, 0.98f);
    glScalef(0.32f, 0.67f, 0.36f);
    glutSolidSphere(1.0, 18, 18);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.65f, 0.0f, 0.0f);
    glColor3f(0.95f, 0.95f, 0.98f);
    glScalef(0.22f, 0.52f, 0.28f);
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();

    /* Olhos (esquerdo e direito) */
    glColor3f(0.08f, 0.08f, 0.08f);
    glPushMatrix();
    glTranslatef(0.75f, 0.22f, 0.28f);
    glutSolidSphere(0.09, 12, 12);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.75f, 0.22f, -0.28f);
    glutSolidSphere(0.09, 12, 12);
    glPopMatrix();

    /* Pequena bolha ou efeito na boca */
    glPushMatrix();
    glColor3f(1.0f, 0.3f, 0.15f);
    glTranslatef(1.22f, 0.0f, 0.0f);
    glScalef(0.15f, 0.15f, 0.15f);
    glutSolidTorus(0.3, 0.6, 10, 10);
    glPopMatrix();

    /* --- Nó Filho: Nadadeira Dorsal (Topo) --- */
    glPushMatrix();
    glColor3f(0.95f, 0.35f, 0.05f);
    glTranslatef(-0.1f, 0.6f, 0.0f);
    glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.5f, 0.25f, 0.05f);
    glutSolidCone(0.5, 0.85, 12, 6);
    glPopMatrix();

    /* --- Nós Filhos: Nadadeiras Laterais Peitorais --- */
    /* Nadadeira Direita (+Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.52f, 0.15f);
    glTranslatef(0.2f, -0.1f, 0.35f);
    glRotatef(angulo_barbatana + 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 12, 12);
    glPopMatrix();

    /* Nadadeira Esquerda (-Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.52f, 0.15f);
    glTranslatef(0.2f, -0.1f, -0.35f);
    glRotatef(-angulo_barbatana - 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 12, 12);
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
    glutSolidSphere(0.6, 14, 14);
    glPopMatrix();

    /* Leque final da barbatana */
    glPushMatrix();
    glTranslatef(-0.45f, 0.0f, 0.0f);
    glRotatef(-angulo_cauda * 0.45f, 0.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 0.32f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.80f, 0.60f, 0.0f);
    glVertex3f(-0.80f, -0.60f, 0.0f);
    glEnd();
    glPopMatrix();

    glPopMatrix(); /* Fim da cauda */

    glPopMatrix(); /* Fim do peixe */
}
