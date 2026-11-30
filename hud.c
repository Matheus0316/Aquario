#include "hud.h"
#include <GL/glut.h>
#include <stdio.h>

/* Desenha uma string de texto usando fontes bitmap do GLUT */
static void desenhar_texto_bitmap(float x, float y, const char *texto) {
    glRasterPos2f(x, y);
    while (*texto) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *texto);
        texto++;
    }
}

void hud_desenhar(const EstadoAquario *e) {
    /* 1. Salva todos os atributos de renderização (iluminação, texturas, testes) */
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);

    /* Habilita transparência alpha para o painel */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    /* 2. Salva matrizes e entra em Projeção Ortográfica 2D */
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, (GLdouble)e->largura_janela, 0.0, (GLdouble)e->altura_janela);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    /* 3. Desenho de Painel no canto superior esquerdo */
    float painel_x = 15.0f;
    float painel_y = (float)e->altura_janela - 150.0f;
    float painel_largura = 330.0f;
    float painel_altura = 135.0f;

    /* Fundo translúcido (GL_POLYGON) */
    glColor4f(0.05f, 0.12f, 0.22f, 0.75f);
    glBegin(GL_POLYGON);
    glVertex2f(painel_x, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y + painel_altura);
    glVertex2f(painel_x, painel_y + painel_altura);
    glEnd();

    /* Borda do painel (GL_LINE_LOOP) */
    glColor3f(0.2f, 0.75f, 0.95f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(painel_x, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y);
    glVertex2f(painel_x + painel_largura, painel_y + painel_altura);
    glVertex2f(painel_x, painel_y + painel_altura);
    glEnd();

    /* Barra indicadora colorida de status no topo do painel */
    glColor3f(0.0f, 0.85f, 0.65f);
    glBegin(GL_POLYGON);
    glVertex2f(painel_x + 2.0f, painel_y + painel_altura - 18.0f);
    glVertex2f(painel_x + painel_largura - 2.0f, painel_y + painel_altura - 18.0f);
    glVertex2f(painel_x + painel_largura - 2.0f, painel_y + painel_altura - 2.0f);
    glVertex2f(painel_x + 2.0f, painel_y + painel_altura - 2.0f);
    glEnd();

    /* Textos informativos de status dentro do painel */
    glColor3f(0.05f, 0.15f, 0.25f);
    desenhar_texto_bitmap(painel_x + 10.0f, painel_y + painel_altura - 14.0f, "AQUARIO 3D - PAINEL DE CONTROLE");

    char buffer[128];
    glColor3f(0.9f, 0.95f, 1.0f);

    snprintf(buffer, sizeof(buffer), "Shading (S): %s", e->modo_smooth ? "GL_SMOOTH" : "GL_FLAT");
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 90.0f, buffer);

    snprintf(buffer, sizeof(buffer), "Spotlight (L): %s", e->luz_spot_ativa ? "LIGADO" : "DESLIGADO");
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 70.0f, buffer);

    snprintf(buffer, sizeof(buffer), "Racao (ESPACO): %s", e->segurando_racao ? "NA BOCA DO PEIXE" : "NO FUNDO");
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 50.0f, buffer);

    snprintf(buffer, sizeof(buffer), "Pos Peixe: (%.1f, %.1f, %.1f)", e->peixe_x, e->peixe_y, e->peixe_z);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 30.0f, buffer);

    glColor3f(0.55f, 0.80f, 0.95f);
    desenhar_texto_bitmap(painel_x + 12.0f, painel_y + 10.0f, "Setas/W,S: Mover Peixe | A,D,R,F: Camera");

    /* 4. Restaura matrizes e atributos originais */
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glPopAttrib();
}
