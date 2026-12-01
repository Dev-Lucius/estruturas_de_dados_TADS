#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Bloco 3 — Implementação de Funções em C (Exercícios 8 a 10)
 * ========================================================================= */

/* --- Exercício 8: Remover todas as ocorrências em Lista Encadeada --- */
typedef struct No {
    int dado;
    struct No *prox;
} No;

static void inserirNoInicio(No **inicio, int dado) {
    No *novo = malloc(sizeof(No));
    assert(novo != NULL);
    novo->dado = dado;
    novo->prox = *inicio;
    *inicio = novo;
}

static void liberarLista(No **inicio) {
    if (inicio == NULL) {
        return;
    }
    No *atual = *inicio;
    while (atual != NULL) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    *inicio = NULL;
}

int removerTodos(No **inicio, int alvo) {
    if (inicio == NULL) {
        return 0;
    }

    int removidos = 0;
    No *atual = *inicio;
    No *anterior = NULL;

    while (atual != NULL) {
        if (atual->dado == alvo) {
            No *temp = atual;
            if (anterior == NULL) {
                /* Remoção no início da lista */
                *inicio = atual->prox;
                atual = *inicio;
            } else {
                /* Remoção no meio ou no fim */
                anterior->prox = atual->prox;
                atual = anterior->prox;
            }
            free(temp);
            removidos++;
        } else {
            anterior = atual;
            atual = atual->prox;
        }
    }

    return removidos;
}

/* --- Exercício 9: Fila Circular Estática com Vetor --- */
#define CAP 5

typedef struct {
    int dados[CAP];
    int inicio;
    int fim;
    int qtd;
} FilaCircular;

void inicializarFila(FilaCircular *f) {
    if (f == NULL) {
        return;
    }
    f->inicio = 0;
    f->fim = 0;
    f->qtd = 0;
}

int enfileirarCircular(FilaCircular *f, int valor) {
    if (f == NULL || f->qtd == CAP) {
        return 0;
    }
    f->dados[f->fim] = valor;
    f->fim = (f->fim + 1) % CAP;
    f->qtd++;
    return 1;
}

int desenfileirarCircular(FilaCircular *f, int *removido) {
    if (f == NULL || f->qtd == 0) {
        return 0;
    }
    if (removido != NULL) {
        *removido = f->dados[f->inicio];
    }
    f->inicio = (f->inicio + 1) % CAP;
    f->qtd--;
    return 1;
}

/* --- Exercício 10: Tabela Hash com Encadeamento Separado --- */
#define TAM_HASH 11

typedef struct Entrada {
    int matricula;
    char nome[40];
    struct Entrada *prox;
} Entrada;

typedef struct {
    Entrada *buckets[TAM_HASH];
} TabelaHash;

static void inicializarTabela(TabelaHash *th) {
    if (th == NULL) {
        return;
    }
    for (int i = 0; i < TAM_HASH; i++) {
        th->buckets[i] = NULL;
    }
}

static void destruirTabela(TabelaHash *th) {
    if (th == NULL) {
        return;
    }
    for (int i = 0; i < TAM_HASH; i++) {
        Entrada *atual = th->buckets[i];
        while (atual != NULL) {
            Entrada *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        th->buckets[i] = NULL;
    }
}

int funcaoHash(int matricula) {
    int h = matricula % TAM_HASH;
    return (h < 0) ? h + TAM_HASH : h;
}

Entrada *buscarAluno(TabelaHash *th, int matricula) {
    if (th == NULL) {
        return NULL;
    }
    int idx = funcaoHash(matricula);
    Entrada *atual = th->buckets[idx];

    while (atual != NULL) {
        if (atual->matricula == matricula) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

int inserirAluno(TabelaHash *th, int matricula, const char *nome) {
    if (th == NULL || nome == NULL) {
        return -1;
    }

    Entrada *existente = buscarAluno(th, matricula);
    if (existente != NULL) {
        strncpy(existente->nome, nome, sizeof(existente->nome) - 1);
        existente->nome[sizeof(existente->nome) - 1] = '\0';
        return 0; /* Atualizou registro existente */
    }

    Entrada *novo = malloc(sizeof(Entrada));
    if (novo == NULL) {
        return -1;
    }

    novo->matricula = matricula;
    strncpy(novo->nome, nome, sizeof(novo->nome) - 1);
    novo->nome[sizeof(novo->nome) - 1] = '\0';

    int idx = funcaoHash(matricula);
    novo->prox = th->buckets[idx];
    th->buckets[idx] = novo;
    return 1; /* Novo registro inserido */
}

/* --- Testes do Bloco 3 --- */
static void testar_ex8(void) {
    No *lista = NULL;
    assert(removerTodos(&lista, 7) == 0);
    assert(removerTodos(NULL, 7) == 0);

    /* Lista (do inicio ao fim): 7 -> 7 -> 2 -> 7 -> 5 -> 7 -> 7 */
    int valores[] = {7, 7, 5, 7, 2, 7, 7};
    for (int i = 0; i < 7; i++) {
        inserirNoInicio(&lista, valores[i]);
    }

    int qtd = removerTodos(&lista, 7);
    assert(qtd == 5);
    assert(lista != NULL && lista->dado == 2);
    assert(lista->prox != NULL && lista->prox->dado == 5);
    assert(lista->prox->prox == NULL);

    /* Remover o que restou */
    assert(removerTodos(&lista, 99) == 0);
    assert(removerTodos(&lista, 2) == 1);
    assert(removerTodos(&lista, 5) == 1);
    assert(lista == NULL);

    liberarLista(&lista);
    printf("[OK] Exercicio 8: removerTodos validado em inicio, meio, fim e lista vazia\n");
}

static void testar_ex9(void) {
    FilaCircular f;
    int val = -1;

    inicializarFila(&f);
    assert(desenfileirarCircular(&f, &val) == 0); /* Vazia */

    /* Enche até CAP = 5 */
    for (int i = 1; i <= CAP; i++) {
        assert(enfileirarCircular(&f, i * 10) == 1);
    }
    assert(enfileirarCircular(&f, 60) == 0); /* Cheia */

    /* Remove 2 (10 e 20) */
    assert(desenfileirarCircular(&f, &val) == 1 && val == 10);
    assert(desenfileirarCircular(&f, &val) == 1 && val == 20);

    /* Insere 2 dando a volta no vetor (wrap-around) */
    assert(enfileirarCircular(&f, 60) == 1);
    assert(enfileirarCircular(&f, 70) == 1);
    assert(f.qtd == CAP);

    int esperado[] = {30, 40, 50, 60, 70};
    for (int i = 0; i < CAP; i++) {
        assert(desenfileirarCircular(&f, &val) == 1);
        assert(val == esperado[i]);
    }
    assert(desenfileirarCircular(&f, &val) == 0);
    printf("[OK] Exercicio 9: FilaCircular validada (cheia, vazia e wrap-around)\n");
}

static void testar_ex10(void) {
    TabelaHash th;
    inicializarTabela(&th);

    /* Hash seguro para chaves negativas */
    assert(funcaoHash(-1) == 10);
    assert(funcaoHash(22) == 0);

    /* Inserções com colisão no bucket 3 (3, 14, 25 -> mod 11 == 3) */
    assert(inserirAluno(&th, 3, "Ana") == 1);
    assert(inserirAluno(&th, 14, "Bruno") == 1);
    assert(inserirAluno(&th, 25, "Caio") == 1);

    /* Atualização de matrícula existente retorna 0 */
    assert(inserirAluno(&th, 14, "Bruno Silva") == 0);

    Entrada *e1 = buscarAluno(&th, 14);
    assert(e1 != NULL && strcmp(e1->nome, "Bruno Silva") == 0);

    Entrada *e2 = buscarAluno(&th, 3);
    assert(e2 != NULL && strcmp(e2->nome, "Ana") == 0);

    assert(buscarAluno(&th, 999) == NULL);

    destruirTabela(&th);
    printf("[OK] Exercicio 10: TabelaHash (hash, busca, colisao, update e free)\n");
}

int main(void) {
    testar_ex8();
    testar_ex9();
    testar_ex10();
    printf("Todos os testes do Bloco 3 passaram!\n");
    return 0;
}
