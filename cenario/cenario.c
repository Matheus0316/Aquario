#include "cenario.h"
#include "textura/textura.h"
#include <GL/glut.h>
#include <math.h>

/* Elementos visuais do tanque: bolhas, superfícies, pedras e moldura. */

/* Desenha bolhas translúcidas que sobem e oscilam levemente pelo aquário. */
static void bolhas_desenhar(float tempo) {
    /* Cada registro contém X, Z, raio, fase inicial e velocidade de subida. */
    static const struct {
        float x, z, raio, fase, velocidade;
    } bolhas[] = {
        {-8.0f, -4.8f, 0.16f, 0.0f, 0.58f},
        {-6.4f,  4.7f, 0.22f, 3.1f, 0.72f},
        {-4.2f, -5.1f, 0.13f, 6.4f, 0.82f},
        {-2.0f,  5.0f, 0.19f, 1.7f, 0.62f},
        { 1.0f, -5.0f, 0.14f, 5.2f, 0.76f},
        { 3.1f,  4.8f, 0.23f, 0.8f, 0.54f},
        { 5.2f, -4.9f, 0.17f, 4.0f, 0.68f},
        { 7.8f,  4.6f, 0.14f, 7.3f, 0.88f},
        {-8.3f,  1.8f, 0.20f, 5.8f, 0.64f},
        {-5.0f,  0.2f, 0.15f, 2.4f, 0.80f},
        { 4.8f,  1.6f, 0.18f, 7.8f, 0.60f},
        { 8.2f, -1.5f, 0.13f, 3.6f, 0.74f}
    };
    const float altura = 9.2f;
    const int total = (int)(sizeof(bolhas) / sizeof(bolhas[0]));

    /* Mantém as bolhas transparentes sem gravar profundidade no buffer. */
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT |
                 GL_LINE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glLineWidth(1.2f);

    for (int i = 0; i < total; i++) {
        /* A fase controla a subida; seno e cosseno acrescentam deriva lateral. */
        float fase = bolhas[i].fase + tempo * bolhas[i].velocidade;
        float y = -4.6f + fmodf(fase, altura);
        float x = bolhas[i].x + sinf(tempo * 1.4f + bolhas[i].fase) * 0.12f;
        float z = bolhas[i].z + cosf(tempo * 1.1f + bolhas[i].fase) * 0.10f;
        float raio = bolhas[i].raio;

        glPushMatrix();
        glTranslatef(x, y, z);

        glColor4f(0.20f, 0.78f, 0.96f, 0.18f);
        glutSolidSphere(raio, 12, 12);
        glColor4f(0.65f, 0.94f, 1.0f, 0.78f);
        glutWireSphere(raio, 10, 8);

        glPushMatrix();
        glTranslatef(-raio * 0.28f, raio * 0.32f, raio * 0.78f);
        glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
        glutSolidSphere(raio * 0.12f, 6, 6);
        glPopMatrix();

        glPopMatrix();
    }

    glPopAttrib();
}

/* Monta o cenário 3D e aplica uma textura diferente ao piso e às paredes. */
void cenario_desenhar(void) {
    /* Dimensões do aquário (Meio-tamanho: X [-10, 10], Y [-5, 5], Z [-6, 6]) */
    const float x_max = 10.0f;
    const float y_max =  5.0f;
    const float y_min = -5.0f;
    const float z_max =  6.0f;

    /* --- 1. Piso de areia e paredes com textura dinâmica de água --- */
    glColor3f(1.0f, 1.0f, 1.0f);

    /* Chão do aquário com textura granular de areia. */
    textura_ativar_areia();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-x_max, y_min,  z_max);
    glTexCoord2f(4.0f, 0.0f); glVertex3f( x_max, y_min,  z_max);
    glTexCoord2f(4.0f, 4.0f); glVertex3f( x_max, y_min, -z_max);
    glTexCoord2f(0.0f, 4.0f); glVertex3f(-x_max, y_min, -z_max);
    glEnd();
    textura_desativar();

    /* Paredes permanecem com a textura azul animada da água. */
    textura_ativar_fundo();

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

    /* --- Superfície superior: lâmina d'água translúcida com textura animada --- */
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    /* A transparência mistura a lâmina d'água com o que está atrás dela. */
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

    /* --- 2. Pedras centrais: volumes sólidos com brilho especular --- */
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

    /* --- 3. Estrutura do vidro: linhas que delimitam as arestas do tanque --- */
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

/* Desenha as bolhas depois dos objetos opacos para compor a transparência corretamente. */
void cenario_desenhar_bolhas(const EstadoAquario *e) {
    bolhas_desenhar(e->tempo_agua);
}
