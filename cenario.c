#include "cenario.h"
#include "textura.h"
#include <GL/glut.h>

void cenario_desenhar(const EstadoAquario *e) {
    (void)e; /* Usado caso parâmetros dinâmicos futuros sejam necessários */

    /* Dimensões do aquário (Meio-tamanho: X [-10, 10], Y [-5, 5], Z [-6, 6]) */
    const float x_max = 10.0f;
    const float y_max =  5.0f;
    const float y_min = -5.0f;
    const float z_max =  6.0f;

    /* --- 1. Chão e Parede do Fundo com Textura Procedural Repetida (0.0 a 6.0) --- */
    textura_ativar_fundo();
    glColor3f(1.0f, 1.0f, 1.0f);

    /* Chão do aquário */
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min,  z_max);
    glTexCoord2f(6.0f, 0.0f); glVertex3f( x_max, y_min,  z_max);
    glTexCoord2f(6.0f, 6.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(0.0f, 6.0f); glVertex3f(-x_max, y_min, -z_max);
    glEnd();

    /* Parede traseira do aquário (-Z) */
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min, -z_max);
    glTexCoord2f(6.0f, 0.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(6.0f, 6.0f); glVertex3f( x_max, y_max, -z_max);
    glTexCoord2f(0.0f, 6.0f); glVertex3f(-x_max, y_max, -z_max);
    glEnd();

    textura_desativar();

    /* --- 2. Pedra Central (Oclusão via Z-Buffer & Demonstração FLAT vs. SMOOTH) --- */
    /* Desenhada com baixa contagem de fatias (12x10) para evidenciar facetas no GL_FLAT */
    glPushMatrix();
    glTranslatef(0.0f, -2.8f, 0.0f);
    glScalef(2.2f, 2.0f, 1.8f);
    glColor3f(0.50f, 0.50f, 0.55f); /* Cinza rocha */
    glutSolidSphere(1.0, 12, 10);
    glPopMatrix();

    /* Pequena pedra secundária adjacente */
    glPushMatrix();
    glTranslatef(2.2f, -3.8f, 0.8f);
    glScalef(1.2f, 1.1f, 1.0f);
    glColor3f(0.40f, 0.42f, 0.45f);
    glutSolidSphere(1.0, 10, 8);
    glPopMatrix();

    /* --- 3. Estrutura do Vidro e Moldura do Aquário --- */
    glPushAttrib(GL_LIGHTING_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(0.2f, 0.65f, 0.85f); /* Moldura ciano translúcida */
    glLineWidth(2.0f);

    /* Desenha os 12 segmentos de borda do paralelepípedo do tanque */
    glBegin(GL_LINES);
    /* Retângulo do fundo (y_min) */
    glVertex3f(-x_max, y_min, -z_max); glVertex3f( x_max, y_min, -z_max);
    glVertex3f( x_max, y_min, -z_max); glVertex3f( x_max, y_min,  z_max);
    glVertex3f( x_max, y_min,  z_max); glVertex3f(-x_max, y_min,  z_max);
    glVertex3f(-x_max, y_min,  z_max); glVertex3f(-x_max, y_min, -z_max);

    /* Retângulo do topo (y_max) */
    glVertex3f(-x_max, y_max, -z_max); glVertex3f( x_max, y_max, -z_max);
    glVertex3f( x_max, y_max, -z_max); glVertex3f( x_max, y_max,  z_max);
    glVertex3f( x_max, y_max,  z_max); glVertex3f(-x_max, y_max,  z_max);
    glVertex3f(-x_max, y_max,  z_max); glVertex3f(-x_max, y_max, -z_max);

    /* 4 Pilares verticais conectando base e topo */
    glVertex3f(-x_max, y_min, -z_max); glVertex3f(-x_max, y_max, -z_max);
    glVertex3f( x_max, y_min, -z_max); glVertex3f( x_max, y_max, -z_max);
    glVertex3f( x_max, y_min,  z_max); glVertex3f( x_max, y_max,  z_max);
    glVertex3f(-x_max, y_min,  z_max); glVertex3f(-x_max, y_max,  z_max);
    glEnd();

    glPopAttrib();
}
