#include <assert.h>
#include <stdio.h>
#include <string.h>

/* =========================================================================
 * Bloco 2 — Rastreamento de Código em C (Exercícios 5 a 7)
 * ========================================================================= */

/* --- Exercício 5: Aritmética e manipulação de ponteiros --- */
static void misturar(int *a, int **b) {
    **b = *a + 5;
    *a = **b * 2;
    *b = a;
}

static void testar_ex5(void) {
    int x = 3, y = 10;
    int *px = &x;
    int *py = &y;

    misturar(px, &py);

    printf("Exercicio 5 -> x = %d | y = %d | *px = %d | *py = %d\n",
           x, y, *px, *py);

    assert(x == 16);
    assert(y == 8);
    assert(px == &x && *px == 16);
    assert(py == &x && *py == 16);
    printf("[OK] Exercicio 5: rastreamento de ponteiros confirmado\n");
}

/* --- Exercício 6: Operações combinadas de Pilha e Fila --- */
#define MAX_ESTRUTURA 10

typedef struct {
    int dados[MAX_ESTRUTURA];
    int topo;
} PilhaSimples;

typedef struct {
    int dados[MAX_ESTRUTURA];
    int inicio;
    int fim;
    int qtd;
} FilaSimples;

static void push(PilhaSimples *p, int valor) {
    assert(p->topo < MAX_ESTRUTURA - 1);
    p->dados[++p->topo] = valor;
}

static int pop(PilhaSimples *p) {
    assert(p->topo >= 0);
    return p->dados[p->topo--];
}

static int isEmptyPilha(const PilhaSimples *p) {
    return p->topo < 0;
}

static void enqueue(FilaSimples *f, int valor) {
    assert(f->qtd < MAX_ESTRUTURA);
    f->dados[f->fim] = valor;
    f->fim = (f->fim + 1) % MAX_ESTRUTURA;
    f->qtd++;
}

static int dequeue(FilaSimples *f) {
    assert(f->qtd > 0);
    int v = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_ESTRUTURA;
    f->qtd--;
    return v;
}

static int isEmptyFila(const FilaSimples *f) {
    return f->qtd == 0;
}

static void testar_ex6(void) {
    PilhaSimples pilha = {.topo = -1};
    FilaSimples fila = {.inicio = 0, .fim = 0, .qtd = 0};

    int v[] = {4, 8, 15, 16, 23, 42};
    for (int i = 0; i < 6; i++) {
        if (v[i] % 2 == 0) {
            enqueue(&fila, v[i]);
        } else {
            push(&pilha, v[i]);
        }
    }

    while (!isEmptyPilha(&pilha)) {
        enqueue(&fila, pop(&pilha));
    }

    int saida[6];
    int idx = 0;
    printf("Exercicio 6 -> ");
    while (!isEmptyFila(&fila)) {
        int val = dequeue(&fila);
        saida[idx++] = val;
        printf("%d ", val);
    }
    printf("\n");

    int esperado[] = {4, 8, 16, 42, 23, 15};
    assert(idx == 6);
    assert(memcmp(saida, esperado, sizeof(esperado)) == 0);
    printf("[OK] Exercicio 6: sequencia FIFO + LIFO confirmada\n");
}

/* --- Exercício 7: Sondagem Linear em Tabela Hash (m = 7) --- */
#define M_HASH 7
#define VAZIO -1

static void testar_ex7(void) {
    int tabela[M_HASH];
    for (int i = 0; i < M_HASH; i++) {
        tabela[i] = VAZIO;
    }

    int chaves[] = {14, 21, 8, 15, 28};
    int total_colisoes = 0;

    for (int k_idx = 0; k_idx < 5; k_idx++) {
        int k = chaves[k_idx];
        int base = k % M_HASH;
        int i = 0;
        int pos = (base + i) % M_HASH;

        while (tabela[pos] != VAZIO) {
            total_colisoes++;
            i++;
            pos = (base + i) % M_HASH;
        }
        tabela[pos] = k;
    }

    printf("Exercicio 7 -> Tabela final: [");
    for (int i = 0; i < M_HASH; i++) {
        if (tabela[i] == VAZIO) {
            printf("VAZIO");
        } else {
            printf("%d", tabela[i]);
        }
        if (i < M_HASH - 1) {
            printf(", ");
        }
    }
    printf("] | Colisoes: %d\n", total_colisoes);

    int esperado[M_HASH] = {14, 21, 8, 15, 28, VAZIO, VAZIO};
    assert(memcmp(tabela, esperado, sizeof(esperado)) == 0);
    assert(total_colisoes == 8);
    printf("[OK] Exercicio 7: sondagem linear e contagem de 8 colisoes confirmadas\n");
}

int main(void) {
    testar_ex5();
    testar_ex6();
    testar_ex7();
    printf("Todos os testes do Bloco 2 passaram!\n");
    return 0;
}
