#include "textura.h"
#include <stdio.h>
#include <math.h>

#define TEX_LARGURA 128
#define TEX_ALTURA 128

static GLuint id_textura = 0;
static GLubyte imagem_agua[TEX_ALTURA][TEX_LARGURA][4];

/* Gera uma textura de cáustica de água fluida usando sobreposição de ondas senoidais */
static void gerar_mapa_agua(float t) {
    for (int y = 0; y < TEX_ALTURA; y++) {
        float ny = (float)y / (float)TEX_ALTURA * 6.2831853f * 2.0f;
        for (int x = 0; x < TEX_LARGURA; x++) {
            float nx = (float)x / (float)TEX_LARGURA * 6.2831853f * 2.0f;

            /* Sobreposição de múltiplas frequências de ondas cáusticas */
            float v1 = sinf(nx + t * 1.5f);
            float v2 = sinf(ny + t * 1.2f);
            float v3 = sinf((nx + ny) * 0.7f + t * 1.8f);
            float v4 = sinf(sqrtf(nx * nx + ny * ny + 1.0f) * 1.2f - t * 2.0f);

            float soma = (v1 + v2 + v3 + v4) * 0.25f; /* Normalizado em [-1, 1] */
            float intensidade = (soma + 1.0f) * 0.5f; /* [0, 1] */

            /* Efeito de caustics: eleva a potência para criar linhas nítidas de refração */
            intensidade = powf(intensidade, 2.2f);

            /* Gradiente de água: azul oceânico profundo com cristas de luz ciano/branca */
            GLubyte r = (GLubyte)(20  + intensidade * 150);
            GLubyte g = (GLubyte)(90  + intensidade * 145);
            GLubyte b = (GLubyte)(180 + intensidade * 75);

            imagem_agua[y][x][0] = r;
            imagem_agua[y][x][1] = g;
            imagem_agua[y][x][2] = b;
            imagem_agua[y][x][3] = 255;
        }
    }
}

void textura_inicializar(void) {
    gerar_mapa_agua(0.0f);

    glGenTextures(1, &id_textura);
    glBindTexture(GL_TEXTURE_2D, id_textura);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEX_LARGURA, TEX_ALTURA,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, imagem_agua);

    glBindTexture(GL_TEXTURE_2D, 0);
}

void textura_atualizar_agua(float tempo) {
    gerar_mapa_agua(tempo);
    glBindTexture(GL_TEXTURE_2D, id_textura);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, TEX_LARGURA, TEX_ALTURA,
                    GL_RGBA, GL_UNSIGNED_BYTE, imagem_agua);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void textura_ativar_fundo(void) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_textura);
}

void textura_desativar(void) {
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}
