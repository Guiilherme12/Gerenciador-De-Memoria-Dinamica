#include <stdio.h>
#include "heap.h"

int main() {
    printf("Teste do heap customizado\n");

    char *p1 = alocar(100);
    if (p1 == NULL) {
        printf("Falha ao alocar 100 bytes\n");
        return 1;
    } else {
        printf("Alocou 100 bytes em %p\n", p1);
    }

    char *p2 = alocar(200);
    if (p2 == NULL) {
        printf("Falha ao alocar 200 bytes\n");
        return 1;
    } else {
        printf("Alocou 200 bytes em %p\n", p2);
    }

    printf("Liberando o primeiro bloco...\n");
    liberar(p1);

    printf("Tentando alocar 50 bytes...\n");
    char *p3 = alocar(50);
    if (p3 == NULL) {
        printf("Falha ao alocar 50 bytes\n");
    } else {
        printf("Alocou 50 bytes em %p\n", p3);
    }

    return 0;
}
