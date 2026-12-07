#ifndef TEXTURA_H
#define TEXTURA_H

#include <GL/glut.h>

/* Interface para geração, atualização e seleção das texturas do cenário. */

/* Gera texturas procedurais estilo água / cáusticas marinhas */
void textura_inicializar(void);

/* Atualiza os padrões dinâmicos de onda/cáustica da água com base no tempo */
void textura_atualizar_agua(float tempo);

/* Habilita GL_TEXTURE_2D e faz o bind da textura de água */
void textura_ativar_fundo(void);

/* Habilita GL_TEXTURE_2D e faz o bind da textura procedural de areia */
void textura_ativar_areia(void);

/* Desabilita GL_TEXTURE_2D */
void textura_desativar(void);

#endif /* TEXTURA_H */
