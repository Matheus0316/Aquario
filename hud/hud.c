#include "hud.h"
#include <GL/glut.h>
#include <stdio.h>

static void desenhar_texto_bitmap(float x, float y, const char *texto) {
    glRasterPos2f(x, y);
    while (*texto) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *texto);
        texto++;
    }
}

void hud_desenhar(const EstadoAquario *e) {
    /* 1. Salva atributos de renderização */
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);

    /* Habilita transparência */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    /* 2. Projeção Ortográfica 2D */
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, (GLdouble)e->largura_janela, 0.0, (GLdouble)e->altura_janela);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    /* 3. Painel do Jogo no canto superior esquerdo */
    float painel_x = 15.0f;
    float painel_y = (float)e->altura_janela - 145.0f;
    float painel_largura = 330.0f;
    float painel_altura = 130.0f;

    /* Fundo translúcido (GL_POLYGON) */
    glColor4f(0.03f, 0.10f, 0.20f, 0.80f);
    glBegin(GL_POLYGON);
    glVertex2f(painel_x, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y + painel_altura);
    glVertex2f(painel_x, painel_y + painel_altura);
    glEnd();

    /* Borda neon do painel (GL_LINE_LOOP) */
    glColor3f(0.0f, 0.85f, 0.95f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(painel_x, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y + painel_altura);
    glVertex2f(painel_x, painel_y + painel_altura);
    glEnd();

    /* Barra de destaque de título */
    glColor3f(0.0f, 0.75f, 0.65f);
    glBegin(GL_POLYGON);
    glVertex2f(painel_x + 2.0f, painel_y + painel_altura - 20.0f);
    glVertex2f(painel_x + painel_largura - 2.0f, painel_y + painel_altura - 20.0f);
    glVertex2f(painel_x + painel_largura - 2.0f, painel_y + painel_altura - 2.0f);
    glVertex2f(painel_x + 2.0f, painel_y + painel_altura - 2.0f);
    glEnd();

    glColor3f(0.02f, 0.12f, 0.18f);
    desenhar_texto_bitmap(painel_x + 10.0f, painel_y + painel_altura - 15.0f, "AQUARIO 3D - JOGO DA COMIDA");

    char buffer[128];

    /* Placar de pontuação e estatísticas */
    glColor3f(1.0f, 0.90f, 0.20f);
    snprintf(buffer, sizeof(buffer), "PONTUACAO: %d", e->pontuacao);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 82.0f, buffer);

    glColor3f(0.85f, 0.95f, 1.0f);
    snprintf(buffer, sizeof(buffer), "Pegas: %d  |  Perdidas no Fundo: %d", e->racoes_pegas, e->racoes_perdidas);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 62.0f, buffer);

    snprintf(buffer, sizeof(buffer), "Holofote (L): %s  |  Shading: Phong", e->luz_spot_ativa ? "ON" : "OFF");
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 42.0f, buffer);

    glColor3f(0.45f, 0.85f, 0.95f);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 22.0f, "[ESPACO]: Soltar Racao do Topo!");

    glColor3f(0.60f, 0.75f, 0.85f);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 7.0f, "Setas/W,X: Mover Peixe | A,D,R,F: Camera");

    /* 4. Restaura matrizes e atributos */
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glPopAttrib();
}
