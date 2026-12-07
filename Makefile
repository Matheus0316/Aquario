# Compilador C e opções comuns de compilação.
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -I.

# OpenGL, GLU, FreeGLUT e matemática usados pelos módulos do projeto.
LIBS = -lGL -lGLU -lglut -lm

# Nome do executável e lista dos módulos compilados.
TARGET = aquario
# Mantém todos os fontes explícitos para que o Makefile seja simples de ajustar.
SRCS = main.c \
       app/app.c \
       camera/camera.c \
       luz/luz.c \
       textura/textura.c \
       curvas/curvas.c \
       peixe/peixe.c \
       cenario/cenario.c \
       hud/hud.c

# Deriva os nomes dos objetos a partir dos caminhos dos fontes.
OBJS = $(SRCS:.c=.o)

# Alvo padrão: compila e liga todos os módulos.
all: $(TARGET)

# Liga o executável a partir dos arquivos objeto.
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Regra genérica para compilar cada arquivo C em um objeto.
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Remove os objetos e o executável gerados pela compilação.
clean:
	rm -f $(OBJS) $(TARGET)

# Compila (se necessário) e inicia o aquário.
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
