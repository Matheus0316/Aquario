#include "camera.h"
#include <GL/glut.h>
#include <GL/glu.h>
#include <math.h>

#define PI 3.14159265358979323846f

/* Ajusta viewport e projeção perspectiva para as dimensões atuais da janela. */
void camera_redimensionar(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    /* Troca para matriz de projeção para definir o frustum */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    /* Campo de visão de 60 graus, proporção w/h, planos near 1.0 e far 100.0 */
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 100.0);

    /* Retorna para a matriz Modelview padrão */
    glMatrixMode(GL_MODELVIEW);
}

/* Posiciona a câmera em órbita ao redor da origem e olha para o centro do tanque. */
void camera_aplicar(const EstadoAquario *e) {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Converte o ângulo azimutal da câmera para coordenadas cartesianas */
    float rad = e->cam_angulo_y * (PI / 180.0f);
    float eye_x = e->cam_distancia * sinf(rad);
    float eye_z = e->cam_distancia * cosf(rad);
    float eye_y = e->cam_altura;

    /* A câmera orbita olhando para o centro do aquário (0, 0, 0) com vetor UP (0, 1, 0) */
    gluLookAt(eye_x, eye_y, eye_z,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
}
