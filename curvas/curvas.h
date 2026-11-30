#ifndef CURVAS_H
#define CURVAS_H

#include "estado/estado.h"

/* Desenha algas marinhas usando curvas paramétricas de Bézier (glMap1f e glEvalCoord1f) */
void curvas_desenhar_algas(const EstadoAquario *e);

#endif /* CURVAS_H */
