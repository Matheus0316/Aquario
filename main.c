#include "app/app.h"

/* Ponto de entrada: prepara a aplicação e entrega o controle ao loop do GLUT. */
int main(int argc, char **argv) {
    app_inicializar(argc, argv);
    app_executar();
    return 0;
}
