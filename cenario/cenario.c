#include "cenario.h"
#include "textura/textura.h"
#include <GL/glut.h>

void cenario_desenhar(const EstadoAquario *e) {
    (void)e;

    /* Dimensões do aquário (Meio-tamanho: X [-10, 10], Y [-5, 5], Z [-6, 6]) */
    const float x_max = 10.0f;
    const float y_max =  5.0f;
    const float y_min = -5.0f;
    const float z_max =  6.0f;

    /* --- 1. Chão e Paredes com Textura Dinâmica de Água/Cáustica --- */
    textura_ativar_fundo();
    glColor3f(1.0f, 1.0f, 1.0f);

    /* Chão do aquário (leito de água com reflexos) */
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min,  z_max);
    glTexCoord2f(4.0f, 0.0f); glVertex3f( x_max, y_min,  z_max);
    glTexCoord2f(4.0f, 4.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(0.0f, 4.0f); glVertex3f(-x_max, y_min, -z_max);
    glEnd();

    /* Parede traseira do aquário (-Z) */
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min, -z_max);
    glTexCoord2f(4.0f, 0.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(4.0f, 3.0f); glVertex3f( x_max, y_max, -z_max);
    glTexCoord2f(0.0f, 3.0f); glVertex3f(-x_max, y_max, -z_max);
    glEnd();

    /* Parede lateral esquerda (-X) */
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min, -z_max);
    glTexCoord2f(3.0f, 0.0f); glVertex3f(-x_max, y_min,  z_max);
    glTexCoord2f(3.0f, 3.0f); glVertex3f(-x_max, y_max,  z_max);
    glTexCoord2f(0.0f, 3.0f); glVertex3f(-x_max, y_max, -z_max);
    glEnd();

    /* Parede lateral direita (+X) */
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( x_max, y_min,  z_max);
    glTexCoord2f(3.0f, 0.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(3.0f, 3.0f); glVertex3f( x_max, y_max, -z_max);
    glTexCoord2f(0.0f, 3.0f); glVertex3f( x_max, y_max,  z_max);
    glEnd();

    textura_desativar();

    /* --- Superfície Superior da Água (Lâmina d'água translúcida) --- */
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    textura_ativar_fundo();
    glColor4f(0.4f, 0.75f, 0.95f, 0.45f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_max, -z_max);
    glTexCoord2f(3.0f, 0.0f); glVertex3f( x_max, y_max, -z_max);
    glTexCoord2f(3.0f, 3.0f); glVertex3f( x_max, y_max,  z_max);
    glTexCoord2f(0.0f, 3.0f); glVertex3f(-x_max, y_max,  z_max);
    glEnd();
    textura_desativar();
    glPopAttrib();

    /* --- 2. Pedras Centrais (Oclusão e Material Phong Especular) --- */
    GLfloat mat_rocha_spec[] = { 0.4f, 0.4f, 0.45f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_rocha_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 30.0f);

    /* Pedra Principal */
    glPushMatrix();
    glTranslatef(0.0f, -2.8f, 0.0f);
    glScalef(2.4f, 2.2f, 2.0f);
    glColor3f(0.45f, 0.48f, 0.52f);
    glutSolidSphere(1.0, 20, 20);
    glPopMatrix();

    /* Pedra Secundária */
    glPushMatrix();
    glTranslatef(2.4f, -3.8f, 0.9f);
    glScalef(1.3f, 1.1f, 1.1f);
    glColor3f(0.38f, 0.40f, 0.43f);
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();

    /* --- 3. Estrutura do Vidro e Moldura do Tanque --- */
    glPushAttrib(GL_LIGHTING_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(0.15f, 0.70f, 0.90f);
    glLineWidth(2.0f);

    glBegin(GL_LINES);
    /* Retângulo da base */
    glVertex3f(-x_max, y_min, -z_max); glVertex3f( x_max, y_min, -z_max);
    glVertex3f( x_max, y_min, -z_max); glVertex3f( x_max, y_min,  z_max);
    glVertex3f( x_max, y_min,  z_max); glVertex3f(-x_max, y_min,  z_max);
    glVertex3f(-x_max, y_min,  z_max); glVertex3f(-x_max, y_min, -z_max);

    /* Retângulo do topo */
    glVertex3f(-x_max, y_max, -z_max); glVertex3f( x_max, y_max, -z_max);
    glVertex3f( x_max, y_max, -z_max); glVertex3f( x_max, y_max,  z_max);
    glVertex3f( x_max, y_max,  z_max); glVertex3f(-x_max, y_max,  z_max);
    glVertex3f(-x_max, y_max,  z_max); glVertex3f(-x_max, y_max, -z_max);

    /* Pilares verticais */
    glVertex3f(-x_max, y_min, -z_max); glVertex3f(-x_max, y_max, -z_max);
    glVertex3f( x_max, y_min, -z_max); glVertex3f( x_max, y_max, -z_max);
    glVertex3f( x_max, y_min,  z_max); glVertex3f( x_max, y_max,  z_max);
    glVertex3f(-x_max, y_min,  z_max); glVertex3f(-x_max, y_max, -z_max);
    glEnd();

    glPopAttrib();
}
