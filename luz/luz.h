#ifndef LUZ_H
#define LUZ_H

#include "estado/estado.h"

/* Configura luz ambiente, difusa e especular, além do holofote. */
void luz_inicializar(void);

/* Atualiza a posição das fontes de luz e estado do holofote */
void luz_atualizar(const EstadoAquario *e);

#endif /* LUZ_H */
