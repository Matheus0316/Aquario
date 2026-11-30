#include "textura.h"
#include <stdio.h>

#define TEX_LARGURA 64
#define TEX_ALTURA 64

static GLuint id_textura = 0;
static GLubyte imagem_textura[TEX_ALTURA][TEX_LARGURA][4];

void textura_inicializar(void) {
    /* Geração de um padrão procedural quadriculado (xadrez decorativo de azulejos marinhos) */
    for (int i = 0; i < TEX_ALTURA; i++) {
        for (int j = 0; j < TEX_LARGURA; j++) {
            /* Alterna cores em blocos de 8x8 pixels */
            int c = ((((i & 0x8) == 0) ^ ((j & 0x8) == 0))) * 255;
            if (c == 255) {
                /* Azulejo azul claro / ciano */
                imagem_textura[i][j][0] = (GLubyte) 120;
                imagem_textura[i][j][1] = (GLubyte) 180;
                imagem_textura[i][j][2] = (GLubyte) 220;
                imagem_textura[i][j][3] = (GLubyte) 255;
            } else {
                /* Azulejo azul escuro / marinho profundo */
                imagem_textura[i][j][0] = (GLubyte) 40;
                imagem_textura[i][j][1] = (GLubyte) 80;
                imagem_textura[i][j][2] = (GLubyte) 130;
                imagem_textura[i][j][3] = (GLubyte) 255;
            }
        }
    }

    glGenTextures(1, &id_textura);
    glBindTexture(GL_TEXTURE_2D, id_textura);

    /* Configura modo de repetição para coordenadas além de [0, 1] */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    /* Filtros de minificação e magnificação */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    /* Interação com a cor do vértice e iluminação */
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    /* Carrega os dados na memória de textura da GPU */
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEX_LARGURA, TEX_ALTURA,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, imagem_textura);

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
