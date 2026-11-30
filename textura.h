#ifndef TEXTURA_H
#define TEXTURA_H

#include <GL/glut.h>

/* Gera a textura procedural quadriculada e configura os parâmetros no OpenGL */
void textura_inicializar(void);

/* Habilita GL_TEXTURE_2D e faz o bind da textura gerada */
void textura_ativar_fundo(void);

/* Desabilita GL_TEXTURE_2D para isolamento de estado */
void textura_desativar(void);

#endif /* TEXTURA_H */
