#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

#include "estado.h"
#include "camera.h"
#include "luz.h"
#include "textura.h"
#include "curvas.h"
#include "peixe.h"
#include "cenario.h"
#include "hud.h"

#define PI 3.14159265358979323846f

/* Estado centralizado da simulação */
static EstadoAquario estado = {
    .largura_janela   = 1024,
    .altura_janela    = 768,

    /* Câmera */
    .cam_angulo_y     = 25.0f,
    .cam_distancia    = 22.0f,
    .cam_altura       = 5.0f,

    /* Peixe e Interação */
    .peixe_x          = -2.5f,
    .peixe_y          = 0.0f,
    .peixe_z          = 0.0f,
    .peixe_angulo     = 0.0f,
    .tempo_nado       = 0.0f,
    .segurando_racao  = 1, /* Inicia segurando a ração */

    /* Posição da ração caso seja solta no chão */
    .racao_chao_x     = 3.0f,
    .racao_chao_y     = -4.75f,
    .racao_chao_z     = 2.0f,

    /* Iluminação */
    .luz_spot_ativa   = 1,
    .modo_smooth      = 1,

    /* Animação de correnteza */
    .fase_correnteza  = 0.0f
};

/* --- Callback de Renderização --- */
static void display(void) {
    /* Limpa os buffers de cor e de profundidade (Z-Buffer) */
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* 1. Aplica matriz de visualização da câmera (gluLookAt) */
    camera_aplicar(&estado);

    /* 2. Atualiza estado e posição das fontes de luz */
    luz_atualizar(&estado);

    /* 3. Desenha o cenário (chão/paredes texturizadas, pedra de oclusão e aquário) */
    cenario_desenhar(&estado);

    /* 4. Desenha algas marinhas usando curvas paramétricas de Bézier */
    curvas_desenhar_algas(&estado);

    /* 5. Desenha o peixe articulado e a ração associada */
    peixe_desenhar(&estado);

    /* 6. Desenha a sobreposição 2D ortográfica (HUD) */
    hud_desenhar(&estado);

    /* Troca os buffers frontal e traseiro (Double Buffering) */
    glutSwapBuffers();
}

/* --- Callback de Redimensionamento da Janela --- */
static void reshape(int w, int h) {
    estado.largura_janela = w;
    estado.altura_janela = h;
    camera_redimensionar(w, h);
}

/* --- Callback de Teclado (ASCII) --- */
static void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    const float passo_rot = 5.0f;
    const float passo_zoom = 1.0f;
    const float passo_vert = 0.5f;

    switch (key) {
        /* Controle de Iluminação */
        case 'l':
        case 'L':
            estado.luz_spot_ativa = !estado.luz_spot_ativa;
            break;

        /* Alternar Shading: GL_SMOOTH vs GL_FLAT */
        case 's':
        case 'S':
            estado.modo_smooth = !estado.modo_smooth;
            break;

        /* Interação: Pegar / Soltar ração */
        case ' ':
            if (estado.segurando_racao) {
                /* Solta a ração na posição atual à frente da boca no chão */
                float rad = estado.peixe_angulo * (PI / 180.0f);
                estado.racao_chao_x = estado.peixe_x + 1.4f * cosf(rad);
                estado.racao_chao_y = -4.75f;
                estado.racao_chao_z = estado.peixe_z - 1.4f * sinf(rad);
                estado.segurando_racao = 0;
            } else {
                /* Recupera a ração */
                estado.segurando_racao = 1;
            }
            break;

        /* Movimentação do Peixe no plano Vertical (W = Subir, S = Descer) */
        case 'w':
        case 'W':
            if (estado.peixe_y < 3.8f) estado.peixe_y += 0.3f;
            break;
        case 'x':
        case 'X':
            if (estado.peixe_y > -4.0f) estado.peixe_y -= 0.3f;
            break;

        /* Controles de Câmera Orbital */
        case 'a':
        case 'A':
            estado.cam_angulo_y -= passo_rot;
            break;
        case 'd':
        case 'D':
            estado.cam_angulo_y += passo_rot;
            break;
        case 'r':
        case 'R':
            if (estado.cam_distancia > 8.0f) estado.cam_distancia -= passo_zoom;
            break;
        case 'f':
        case 'F':
            if (estado.cam_distancia < 45.0f) estado.cam_distancia += passo_zoom;
            break;
        case 't':
        case 'T':
            if (estado.cam_altura < 20.0f) estado.cam_altura += passo_vert;
            break;
        case 'g':
        case 'G':
            if (estado.cam_altura > -10.0f) estado.cam_altura -= passo_vert;
            break;

        /* Sair do programa */
        case 27: /* ESC */
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
    glutPostRedisplay();
}

/* --- Callback de Teclas Especiais (Setas do Teclado) --- */
static void special_keys(int key, int x, int y) {
    (void)x; (void)y;
    const float velocidade = 0.4f;
    float rad = estado.peixe_angulo * (PI / 180.0f);

    switch (key) {
        case GLUT_KEY_UP: {
            float prox_x = estado.peixe_x + velocidade * cosf(rad);
            float prox_z = estado.peixe_z - velocidade * sinf(rad);
            /* Delimitação dos limites internos do tanque */
            if (prox_x > -8.5f && prox_x < 8.5f) estado.peixe_x = prox_x;
            if (prox_z > -4.5f && prox_z < 4.5f) estado.peixe_z = prox_z;
            break;
        }
        case GLUT_KEY_DOWN: {
            float prox_x = estado.peixe_x - (velocidade * 0.6f) * cosf(rad);
            float prox_z = estado.peixe_z + (velocidade * 0.6f) * sinf(rad);
            if (prox_x > -8.5f && prox_x < 8.5f) estado.peixe_x = prox_x;
            if (prox_z > -4.5f && prox_z < 4.5f) estado.peixe_z = prox_z;
            break;
        }
        case GLUT_KEY_LEFT:
            estado.peixe_angulo += 5.0f;
            if (estado.peixe_angulo >= 360.0f) estado.peixe_angulo -= 360.0f;
            break;
        case GLUT_KEY_RIGHT:
            estado.peixe_angulo -= 5.0f;
            if (estado.peixe_angulo < 0.0f) estado.peixe_angulo += 360.0f;
            break;
    }
    glutPostRedisplay();
}

/* --- Callback de Timer para Animação Fluida (60 FPS) --- */
static void timer(int valor) {
    (void)valor;

    /* Incrementa parâmetros de oscilação contínua */
    estado.tempo_nado += 0.12f;
    estado.fase_correnteza += 0.05f;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); /* ~60 FPS */
}

/* --- Inicialização do Contexto OpenGL --- */
static void inicializar(void) {
    /* Cor de fundo azul escuro profundo simulando profundidade da água */
    glClearColor(0.04f, 0.10f, 0.20f, 1.0f);

    /* Habilita o teste de profundidade para oclusão correta */
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    /* Inicializa submódulos */
    luz_inicializar();
    textura_inicializar();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(estado.largura_janela, estado.altura_janela);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Simulacao de Aquario 3D - Computacao Grafica");

    inicializar();

    /* Registro dos callbacks do GLUT */
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special_keys);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
