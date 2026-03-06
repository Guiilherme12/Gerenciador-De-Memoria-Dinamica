#include <stdio.h>
#include "heap.h"

#define TAMANHO_HEAP 1024
static char g_heap[TAMANHO_HEAP];

typedef struct BlocoHeader {
    unsigned int tamanho;           // tamanho da área de dados
    int esta_livre;                 // 1 = livre, 0 = ocupado
    struct BlocoHeader *prox_bloco; // próximo bloco livre
} BlocoHeader;

static BlocoHeader *lista_livre = NULL;
static int heap_inicializado = 0;

#define TAM_HEADER sizeof(BlocoHeader)


// ------------------------------------------------------------
// Inicializa o heap criando um bloco livre gigante
// ------------------------------------------------------------
void inicializar_heap() {
    lista_livre = (BlocoHeader*) g_heap;

    lista_livre->tamanho = TAMANHO_HEAP - TAM_HEADER;
    lista_livre->esta_livre = 1;
    lista_livre->prox_bloco = NULL;

    heap_inicializado = 1;
}


// ------------------------------------------------------------
// Função alocar()
// ------------------------------------------------------------
char *alocar(unsigned int tamanho) {

    if (!heap_inicializado)
        inicializar_heap();

    BlocoHeader *anterior = NULL;
    BlocoHeader *atual = lista_livre;

    // First-fit: procura o primeiro bloco que caiba
    while (atual != NULL) {

        if (atual->tamanho >= tamanho) {

            unsigned int sobra = atual->tamanho - tamanho;

            // Se der para dividir o bloco
            if (sobra > TAM_HEADER) {

                char *endereco_novo_header = (char*) atual + TAM_HEADER + tamanho;
                BlocoHeader *novo = (BlocoHeader*) endereco_novo_header;

                novo->tamanho = sobra - TAM_HEADER;
                novo->esta_livre = 1;
                novo->prox_bloco = atual->prox_bloco;

                atual->tamanho = tamanho;
                atual->esta_livre = 0;
                atual->prox_bloco = NULL;

                if (anterior == NULL)
                    lista_livre = novo;
                else
                    anterior->prox_bloco = novo;

            } else {
                atual->esta_livre = 0;

                if (anterior == NULL)
                    lista_livre = atual->prox_bloco;
                else
                    anterior->prox_bloco = atual->prox_bloco;
            }

            return ((char*) atual + TAM_HEADER);
        }

        anterior = atual;
        atual = atual->prox_bloco;
    }

    return NULL;
}


// ------------------------------------------------------------
// Função liberar()
// ------------------------------------------------------------
int liberar(char *mem) {
    if (mem == NULL)
        return -1;

    BlocoHeader *header = (BlocoHeader*) (mem - TAM_HEADER);

    if (header->esta_livre == 1)
        return -1;

    header->esta_livre = 1;

    header->prox_bloco = lista_livre;
    lista_livre = header;

    return 0;
}
