#ifndef LUZ_H
#define LUZ_H

#include "estado/estado.h"

/* Inicializa os parâmetros de iluminação Phong/Blinn-Phong com especularidade rica */
void luz_inicializar(void);

/* Atualiza a posição das fontes de luz e estado do holofote */
void luz_atualizar(const EstadoAquario *e);

#endif /* LUZ_H */
