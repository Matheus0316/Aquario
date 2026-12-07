#ifndef CENARIO_H
#define CENARIO_H

#include "estado/estado.h"

/* Desenha piso de areia, paredes e superfície d'água, pedras e moldura. */
void cenario_desenhar(void);

/* Desenha as bolhas translúcidas depois dos elementos opacos da cena. */
void cenario_desenhar_bolhas(const EstadoAquario *e);

#endif /* CENARIO_H */
