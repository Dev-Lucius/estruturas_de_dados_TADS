#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Bloco 1 — Caça aos Bugs e Gerenciamento de Memória (Exercícios 1 a 4)
 * ========================================================================= */

/* --- Exercício 1: Inserção no início com ponteiro duplo --- */
typedef struct No {
    int valor;
    struct No *prox;
} No;

/* Recebe No **inicio para conseguir alterar o ponteiro original da main. */
void inserirInicio(No **inicio, int v) {
    if (inicio == NULL) {
        return;
    }

    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        return;
    }

    novo->valor = v;
    novo->prox = *inicio;
    *inicio = novo;
}

/* --- Exercício 3: Limpeza segura sem Use-After-Free --- */
void limparFila(No *inicio) {
    No *atual = inicio;
    while (atual != NULL) {
        No *temp = atual->prox; /* Salva o próximo ANTES de liberar atual */
        free(atual);
        atual = temp;
    }
}

/* --- Exercício 2: Destruição completa de pilha sem Memory Leak --- */
typedef struct Nodo {
    int dado;
    struct Nodo *prox;
} Nodo;

typedef struct {
    Nodo *topo;
} Pilha;

static void pushEx2(Pilha *p, int dado) {
    if (p == NULL) {
        return;
    }
    Nodo *novo = malloc(sizeof(Nodo));
    if (novo == NULL) {
        return;
    }
    novo->dado = dado;
    novo->prox = p->topo;
    p->topo = novo;
}

void destruirPilha(Pilha *p) {
    if (p == NULL) {
        return;
    }

    Nodo *atual = p->topo;
    while (atual != NULL) {
        Nodo *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    free(p);
}

/* --- Exercício 4: Alocação segura e proteção contra Buffer Overflow --- */
typedef struct {
    int codigo;
    char nome[10];
} Produto;

Produto *criarProduto(int cod, const char *descricao) {
    Produto *p = malloc(sizeof(Produto));
    if (p == NULL) {
        return NULL;
    }

    p->codigo = cod;
    if (descricao != NULL) {
        strncpy(p->nome, descricao, sizeof(p->nome) - 1);
        p->nome[sizeof(p->nome) - 1] = '\0'; /* Garante terminador nulo */
    } else {
        p->nome[0] = '\0';
    }
    return p;
}

/* --- Testes do Bloco 1 --- */
static void testar_ex1_e_ex3(void) {
    No *lista = NULL;

    inserirInicio(NULL, 99); /* Não deve falhar */
    inserirInicio(&lista, 10);
    inserirInicio(&lista, 20);
    inserirInicio(&lista, 30);

    assert(lista != NULL);
    assert(lista->valor == 30);
    assert(lista->prox->valor == 20);
    assert(lista->prox->prox->valor == 10);
    assert(lista->prox->prox->prox == NULL);

    limparFila(lista);
    limparFila(NULL);
    printf("[OK] Exercicio 1 e 3: inserirInicio (**) e limparFila sem leaks/UAF\n");
}

static void testar_ex2(void) {
    Pilha *p = malloc(sizeof(Pilha));
    assert(p != NULL);
    p->topo = NULL;

    pushEx2(p, 100);
    pushEx2(p, 200);
    pushEx2(p, 300);

    destruirPilha(p);
    destruirPilha(NULL);
    printf("[OK] Exercicio 2: destruirPilha liberou todos os nos e a struct Pilha\n");
}

static void testar_ex4(void) {
    Produto *curto = criarProduto(1, "Caneta");
    assert(curto != NULL);
    assert(curto->codigo == 1);
    assert(strcmp(curto->nome, "Caneta") == 0);

    /* String maior que 10 bytes: deve truncar em 9 caracteres + '\0' */
    Produto *longo = criarProduto(2, "Teclado Mecanico RGB");
    assert(longo != NULL);
    assert(longo->codigo == 2);
    assert(strlen(longo->nome) == 9);
    assert(strcmp(longo->nome, "Teclado M") == 0);

    Produto *nulo = criarProduto(3, NULL);
    assert(nulo != NULL);
    assert(strcmp(nulo->nome, "") == 0);

    free(curto);
    free(longo);
    free(nulo);
    printf("[OK] Exercicio 4: criarProduto seguro contra NULL e buffer overflow\n");
}

int main(void) {
    testar_ex1_e_ex3();
    testar_ex2();
    testar_ex4();
    printf("Todos os testes do Bloco 1 passaram!\n");
    return 0;
}
