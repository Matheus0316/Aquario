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

/* Fator de conversão usado para passar ângulos em graus às funções trigonométricas. */
#define PI 3.14159265358979323846f

/* Controlador central: mantém o estado do jogo e registra os callbacks do GLUT. */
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

/* A cada 100 pontos, soma 0.004 à queda por atualização, até o limite de 0.045. */
static float calcular_bonus_velocidade_racao(void) {
    const float bonus_maximo = 0.045f;
    float bonus = (float)estado.pontuacao * 0.00004f;

    if (bonus < 0.0f) bonus = 0.0f;
    if (bonus > bonus_maximo) bonus = bonus_maximo;
    return bonus;
}

/* Ativa uma ração livre em uma posição aleatória próxima ao topo do aquário. */
static void soltar_racao_topo(void) {
    for (int i = 0; i < MAX_RACOES; i++) {
        if (!estado.racoes[i].ativa) {
            float rx = ((float)rand() / (float)RAND_MAX) * 14.0f - 7.0f;
            float rz = ((float)rand() / (float)RAND_MAX) * 8.0f - 4.0f;

            estado.racoes[i].x = rx;
            estado.racoes[i].y = 4.8f;
            estado.racoes[i].z = rz;
            estado.racoes[i].vel_y = 0.014f + (((float)rand() / (float)RAND_MAX) * 0.006f);
            estado.racoes[i].ativa = 1;
            break;
        }
    }
}

/* Atualiza queda, captura e perda das rações que estão ativas. */
static void atualizar_jogo(void) {
    /* A posição da boca acompanha a orientação horizontal do peixe principal. */
    float bonus_velocidade = calcular_bonus_velocidade_racao();
    float rad = estado.peixe_angulo * (PI / 180.0f);
    float boca_x = estado.peixe_x + 1.25f * cosf(rad);
    float boca_y = estado.peixe_y;
    float boca_z = estado.peixe_z - 1.25f * sinf(rad);

    const float raio_captura = 1.1f; /* Distância máxima entre a boca e a ração. */

    for (int i = 0; i < MAX_RACOES; i++) {
        if (estado.racoes[i].ativa) {
            estado.racoes[i].y -= estado.racoes[i].vel_y + bonus_velocidade;

            /* Compara a distância ao quadrado para detectar uma captura sem raiz quadrada. */
            float dx = estado.racoes[i].x - boca_x;
            float dy = estado.racoes[i].y - boca_y;
            float dz = estado.racoes[i].z - boca_z;
            float dist_sq = dx * dx + dy * dy + dz * dz;

            if (dist_sq < (raio_captura * raio_captura)) {
                /* Capturas retiram a ração do tanque e recompensam a pontuação. */
                estado.racoes[i].ativa = 0;
                estado.pontuacao += 100;
                estado.racoes_pegas++;
            } else if (estado.racoes[i].y <= -4.8f) {
                /* Rações que chegam ao fundo contam como perdidas. */
                estado.racoes[i].ativa = 0;
                estado.racoes_perdidas++;
                if (estado.pontuacao >= 20) estado.pontuacao -= 20;
            }
        }
    }
}

/* Desenha cenário e objetos opacos antes das bolhas transparentes e do HUD. */
static void display(void) {
    /* Limpa o quadro anterior antes de desenhar o novo. */
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_aplicar(&estado);
    luz_atualizar(&estado);
    cenario_desenhar();
    curvas_desenhar_algas(&estado);
    peixe_desenhar(&estado);
    cenario_desenhar_bolhas(&estado);
    hud_desenhar(&estado);

    /* Exibe o buffer traseiro já desenhado sem mostrar a montagem do quadro. */
    glutSwapBuffers();
}

/* Atualiza as dimensões da janela e a projeção quando a janela muda de tamanho. */
static void reshape(int w, int h) {
    estado.largura_janela = w;
    estado.altura_janela = h;
    camera_redimensionar(w, h);
}

/* Trata teclas comuns: ração, iluminação, altura do peixe e controles da câmera. */
static void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    const float passo_rot = 5.0f;
    const float passo_zoom = 1.0f;
    const float passo_vert = 0.5f;

    switch (key) {
        /* Ações do jogo e controle do holofote. */
        case ' ':
            soltar_racao_topo();
            break;
        case 'l':
        case 'L':
            estado.luz_spot_ativa = !estado.luz_spot_ativa;
            break;
        /* W e X alteram a altura do peixe principal dentro do tanque. */
        case 'w':
        case 'W':
            if (estado.peixe_y < 3.8f) estado.peixe_y += 0.35f;
            break;
        case 'x':
        case 'X':
            if (estado.peixe_y > -4.0f) estado.peixe_y -= 0.35f;
            break;
        /* A, D, R, F, T e G ajustam ângulo, distância e altura da câmera. */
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
        /* Q ou Escape encerram o loop principal do programa. */
        case 27:
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
    glutPostRedisplay();
}

/* Trata as setas: avançar/recuar o peixe ou girá-lo no plano horizontal. */
static void special_keys(int key, int x, int y) {
    (void)x; (void)y;
    const float velocidade = 0.45f;
    float rad = estado.peixe_angulo * (PI / 180.0f);

    switch (key) {
        case GLUT_KEY_UP: {
            /* Converte o avanço na direção atual para deslocamentos em X e Z. */
            float prox_x = estado.peixe_x + velocidade * cosf(rad);
            float prox_z = estado.peixe_z - velocidade * sinf(rad);
            /* Limita a posição horizontal para manter o peixe dentro da área navegável. */
            if (prox_x > -8.5f && prox_x < 8.5f) estado.peixe_x = prox_x;
            if (prox_z > -4.5f && prox_z < 4.5f) estado.peixe_z = prox_z;
            break;
        }
        case GLUT_KEY_DOWN: {
            /* O recuo é mais lento que o avanço e usa a direção oposta. */
            float prox_x = estado.peixe_x - (velocidade * 0.6f) * cosf(rad);
            float prox_z = estado.peixe_z + (velocidade * 0.6f) * sinf(rad);
            if (prox_x > -8.5f && prox_x < 8.5f) estado.peixe_x = prox_x;
            if (prox_z > -4.5f && prox_z < 4.5f) estado.peixe_z = prox_z;
            break;
        }
        case GLUT_KEY_LEFT:
            /* As setas laterais alteram o ângulo sem mudar a posição do peixe. */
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

/* Atualiza animações e jogo em intervalos do GLUT e solicita um novo quadro. */
static void timer(int valor) {
    (void)valor;

    /* Avança fases de animação; o callback é reagendado a cada 16 ms. */
    estado.tempo_nado += 0.12f;
    estado.fase_correnteza += 0.05f;
    estado.tempo_agua += 0.03f;

    textura_atualizar_agua(estado.tempo_agua);
    atualizar_jogo();

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

/* Cria a janela OpenGL, inicializa recursos e registra os callbacks da aplicação. */
void app_inicializar(int argc, char **argv) {
    glutInit(&argc, argv);
    /* Usa janela dupla para apresentar quadros completos e teste de profundidade. */
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(estado.largura_janela, estado.altura_janela);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Aquario 3D - Jogo da Comida");

    glClearColor(0.02f, 0.08f, 0.18f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    /* Prepara recursos de cena antes de registrar e iniciar os callbacks. */
    luz_inicializar();
    textura_inicializar();

    /* Coloca duas porções iniciais para o jogo começar com alvos disponíveis. */
    soltar_racao_topo();
    soltar_racao_topo();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special_keys);
    glutTimerFunc(16, timer, 0);
}

/* Entra no loop de eventos do GLUT; a execução segue pelos callbacks registrados. */
void app_executar(void) {
    glutMainLoop();
}
