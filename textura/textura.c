#include "textura.h"
#include <stdio.h>
#include <math.h>

#define TEX_LARGURA 128
#define TEX_ALTURA 128

/* Texturas do projeto: água animada e areia estática, ambas geradas em memória. */
static GLuint id_textura = 0;
static GLuint id_textura_areia = 0;
static GLubyte imagem_agua[TEX_ALTURA][TEX_LARGURA][4];
static GLubyte imagem_areia[TEX_ALTURA][TEX_LARGURA][4];

/* Mistura as coordenadas para obter um padrão repetível de grãos. */
static unsigned int hash_areia(unsigned int x, unsigned int y) {
    unsigned int valor = x * 374761393u + y * 668265263u;
    valor = (valor ^ (valor >> 13)) * 1274126177u;
    return valor ^ (valor >> 16);
}

/* Converte o hash em um valor contínuo no intervalo aproximado de -1 a 1. */
static float ruido_areia(unsigned int x, unsigned int y) {
    return ((float)(hash_areia(x, y) & 0xffffu) / 32767.5f) - 1.0f;
}

/* Gera uma textura estática em tons de areia com variações de grão. */
static void gerar_mapa_areia(void) {
    for (int y = 0; y < TEX_ALTURA; y++) {
        for (int x = 0; x < TEX_LARGURA; x++) {
            unsigned int ux = (unsigned int)x;
            unsigned int uy = (unsigned int)y;
            float ruido = 0.55f * ruido_areia(ux, uy)
                        + 0.30f * ruido_areia(ux / 8u, uy / 8u)
                        + 0.15f * ruido_areia(ux / 32u, uy / 32u);
            int vermelho = (int)(212.0f + ruido * 24.0f);
            int verde = (int)(174.0f + ruido * 22.0f);
            int azul = (int)(105.0f + ruido * 17.0f);

            /* Alguns grãos mais escuros dão relevo visual à superfície. */
            if ((hash_areia(ux + 193u, uy + 71u) & 0x1fu) == 0u) {
                vermelho -= 34;
                verde -= 29;
                azul -= 19;
            }

            imagem_areia[y][x][0] = (GLubyte)vermelho;
            imagem_areia[y][x][1] = (GLubyte)verde;
            imagem_areia[y][x][2] = (GLubyte)azul;
            imagem_areia[y][x][3] = 255;
        }
    }
}

/* Gera cáusticas animadas combinando ondas senoidais em quatro frequências. */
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

/* Cria as texturas OpenGL e define repetição e filtragem para ambas. */
void textura_inicializar(void) {
    gerar_mapa_agua(0.0f);
    gerar_mapa_areia();

    glGenTextures(1, &id_textura);
    glBindTexture(GL_TEXTURE_2D, id_textura);

    /* Repete a água nas superfícies e suaviza a amostragem entre texels. */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEX_LARGURA, TEX_ALTURA,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, imagem_agua);

    /* A textura de areia é estática e só precisa ser enviada na inicialização. */
    glGenTextures(1, &id_textura_areia);
    glBindTexture(GL_TEXTURE_2D, id_textura_areia);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEX_LARGURA, TEX_ALTURA,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, imagem_areia);

    glBindTexture(GL_TEXTURE_2D, 0);
}

/* Recalcula os pixels da água e envia o novo quadro à textura já criada. */
void textura_atualizar_agua(float tempo) {
    gerar_mapa_agua(tempo);
    glBindTexture(GL_TEXTURE_2D, id_textura);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, TEX_LARGURA, TEX_ALTURA,
                    GL_RGBA, GL_UNSIGNED_BYTE, imagem_agua);
    glBindTexture(GL_TEXTURE_2D, 0);
}

/* Ativa o mapeamento 2D e seleciona a textura animada da água. */
void textura_ativar_fundo(void) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_textura);
}

/* Ativa o mapeamento 2D e seleciona a textura estática de areia. */
void textura_ativar_areia(void) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_textura_areia);
}

/* Desvincula a textura atual e desativa o mapeamento 2D. */
void textura_desativar(void) {
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}
