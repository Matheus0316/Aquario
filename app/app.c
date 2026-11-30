#include "app.h"

#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "estado/estado.h"
#include "camera/camera.h"
#include "luz/luz.h"
#include "textura/textura.h"
#include "curvas/curvas.h"
#include "peixe/peixe.h"
#include "cenario/cenario.h"
#include "hud/hud.h"

#define PI 3.14159265358979323846f

static EstadoAquario estado = {
    .largura_janela   = 1024,
    .altura_janela    = 768,

    /* Câmera orbital */
    .cam_angulo_y     = 25.0f,
    .cam_distancia    = 22.0f,
    .cam_altura       = 5.0f,

    /* Peixe */
    .peixe_x          = 0.0f,
    .peixe_y          = 0.0f,
    .peixe_z          = 0.0f,
    .peixe_angulo     = 0.0f,
    .tempo_nado       = 0.0f,

    /* Jogo de Ração */
    .pontuacao        = 0,
    .racoes_pegas     = 0,
    .racoes_perdidas  = 0,

    /* Iluminação */
    .luz_spot_ativa   = 1,

    /* Animações */
    .fase_correnteza  = 0.0f,
    .tempo_agua       = 0.0f
};

static void soltar_racao_topo(void) {
    for (int i = 0; i < MAX_RACOES; i++) {
        if (!estado.racoes[i].ativa) {
            float rx = ((float)rand() / (float)RAND_MAX) * 14.0f - 7.0f;
            float rz = ((float)rand() / (float)RAND_MAX) * 8.0f - 4.0f;

            estado.racoes[i].x = rx;
            estado.racoes[i].y = 4.8f;
            estado.racoes[i].z = rz;
            estado.racoes[i].vel_y = 0.035f + (((float)rand() / (float)RAND_MAX) * 0.02f);
            estado.racoes[i].ativa = 1;
            break;
        }
    }
}

static void atualizar_jogo(void) {
    float rad = estado.peixe_angulo * (PI / 180.0f);
    float boca_x = estado.peixe_x + 1.25f * cosf(rad);
    float boca_y = estado.peixe_y;
    float boca_z = estado.peixe_z - 1.25f * sinf(rad);

    const float raio_captura = 1.1f;

    for (int i = 0; i < MAX_RACOES; i++) {
        if (estado.racoes[i].ativa) {
            estado.racoes[i].y -= estado.racoes[i].vel_y;

            float dx = estado.racoes[i].x - boca_x;
            float dy = estado.racoes[i].y - boca_y;
            float dz = estado.racoes[i].z - boca_z;
            float dist_sq = dx * dx + dy * dy + dz * dz;

            if (dist_sq < (raio_captura * raio_captura)) {
                estado.racoes[i].ativa = 0;
                estado.pontuacao += 100;
                estado.racoes_pegas++;
            } else if (estado.racoes[i].y <= -4.8f) {
                estado.racoes[i].ativa = 0;
                estado.racoes_perdidas++;
                if (estado.pontuacao >= 20) estado.pontuacao -= 20;
            }
        }
    }
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_aplicar(&estado);
    luz_atualizar(&estado);
    cenario_desenhar(&estado);
    curvas_desenhar_algas(&estado);
    peixe_desenhar(&estado);
    hud_desenhar(&estado);

    glutSwapBuffers();
}

static void reshape(int w, int h) {
    estado.largura_janela = w;
    estado.altura_janela = h;
    camera_redimensionar(w, h);
}

static void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    const float passo_rot = 5.0f;
    const float passo_zoom = 1.0f;
    const float passo_vert = 0.5f;

    switch (key) {
        case ' ':
            soltar_racao_topo();
            break;
        case 'l':
        case 'L':
            estado.luz_spot_ativa = !estado.luz_spot_ativa;
            break;
        case 'w':
        case 'W':
            if (estado.peixe_y < 3.8f) estado.peixe_y += 0.35f;
            break;
        case 'x':
        case 'X':
            if (estado.peixe_y > -4.0f) estado.peixe_y -= 0.35f;
            break;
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
        case 27:
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
    glutPostRedisplay();
}

static void special_keys(int key, int x, int y) {
    (void)x; (void)y;
    const float velocidade = 0.45f;
    float rad = estado.peixe_angulo * (PI / 180.0f);

    switch (key) {
        case GLUT_KEY_UP: {
            float prox_x = estado.peixe_x + velocidade * cosf(rad);
            float prox_z = estado.peixe_z - velocidade * sinf(rad);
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
            estado.peixe_angulo += 6.0f;
            if (estado.peixe_angulo >= 360.0f) estado.peixe_angulo -= 360.0f;
            break;
        case GLUT_KEY_RIGHT:
            estado.peixe_angulo -= 6.0f;
            if (estado.peixe_angulo < 0.0f) estado.peixe_angulo += 360.0f;
            break;
    }
    glutPostRedisplay();
}

static void timer(int valor) {
    (void)valor;

    estado.tempo_nado += 0.12f;
    estado.fase_correnteza += 0.05f;
    estado.tempo_agua += 0.03f;

    textura_atualizar_agua(estado.tempo_agua);
    atualizar_jogo();

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void app_inicializar(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(estado.largura_janela, estado.altura_janela);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Aquario 3D - Jogo da Comida");

    glClearColor(0.02f, 0.08f, 0.18f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    luz_inicializar();
    textura_inicializar();

    soltar_racao_topo();
    soltar_racao_topo();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special_keys);
    glutTimerFunc(16, timer, 0);
}

void app_executar(void) {
    glutMainLoop();
}
