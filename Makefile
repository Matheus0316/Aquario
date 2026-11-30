CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -I.
LIBS = -lGL -lGLU -lglut -lm

TARGET = aquario
SRCS = main.c \
       app/app.c \
       camera/camera.c \
       luz/luz.c \
       textura/textura.c \
       curvas/curvas.c \
       peixe/peixe.c \
       cenario/cenario.c \
       hud/hud.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
