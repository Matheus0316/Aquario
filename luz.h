#ifndef LUZ_H
#define LUZ_H

#include "estado.h"

/* Inicializa os parâmetros de iluminação, materiais e fontes de luz */
void luz_inicializar(void);

/* Atualiza o modo de sombreamento (FLAT/SMOOTH), estado e posição das luzes */
void luz_atualizar(const EstadoAquario *e);

#endif /* LUZ_H */
