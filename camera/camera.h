#ifndef CAMERA_H
#define CAMERA_H

#include "estado/estado.h"

/* Configura a viewport e a projeção perspectiva (gluPerspective) */
void camera_redimensionar(int w, int h);

/* Aplica a matriz de visualização da câmera (gluLookAt) na GL_MODELVIEW */
void camera_aplicar(const EstadoAquario *e);

#endif /* CAMERA_H */
