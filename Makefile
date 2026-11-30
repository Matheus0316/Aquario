CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LIBS = -lGL -lGLU -lglut -lm

TARGET = aquario
SRCS = main.c camera.c luz.c textura.c curvas.c peixe.c cenario.c hud.c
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
