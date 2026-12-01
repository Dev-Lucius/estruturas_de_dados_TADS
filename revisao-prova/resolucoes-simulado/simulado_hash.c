#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Resoluções Práticas em C — Simulado 2: Tabelas Hash
 * Cobre as questões práticas/rastreamento Q2, Q3, Q4, Q5, Q6 e Q8.
 * ========================================================================= */

typedef struct No {
    int chave;
    int valor;
    struct No *proximo;
} No;

typedef struct TabelaHash {
    No **baldes;
    int tamanho;
} TabelaHash;

static int calcular_indice(int chave, int tamanho) {
    int r = chave % tamanho;
    /* Em C, (-5) % 7 == -5; somar tamanho garante índice em [0, tamanho - 1] */
    return (r < 0) ? r + tamanho : r;
}

static TabelaHash *hash_criar(int tamanho) {
    assert(tamanho > 0);
    TabelaHash *t = malloc(sizeof(TabelaHash));
    assert(t != NULL);
    t->tamanho = tamanho;
    t->baldes = calloc((size_t)tamanho, sizeof(No *));
    assert(t->baldes != NULL);
    return t;
}

static void hash_inserir_inicio(TabelaHash *t, int chave, int valor) {
    int idx = calcular_indice(chave, t->tamanho);
    No *novo = malloc(sizeof(No));
    assert(novo != NULL);
    novo->chave = chave;
    novo->valor = valor;
    novo->proximo = t->baldes[idx];
    t->baldes[idx] = novo;
}

/* --- Q8: Busca em encadeamento separado tratando chaves negativas --- */
No *hash_buscar(const TabelaHash *t, int chave) {
    if (t == NULL || t->baldes == NULL || t->tamanho <= 0) {
        return NULL;
    }

    int idx = calcular_indice(chave, t->tamanho);
    No *atual = t->baldes[idx];

    while (atual != NULL) {
        if (atual->chave == chave) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

static No *hash_buscar_contando(const TabelaHash *t, int chave, int *comparacoes) {
    int comps = 0;
    int idx = calcular_indice(chave, t->tamanho);
    No *atual = t->baldes[idx];

    while (atual != NULL) {
        comps++;
        if (atual->chave == chave) {
            if (comparacoes != NULL) {
                *comparacoes = comps;
            }
            return atual;
        }
        atual = atual->proximo;
    }

    if (comparacoes != NULL) {
        *comparacoes = comps;
    }
    return NULL;
}

static void hash_destruir(TabelaHash *t) {
    if (t == NULL) {
        return;
    }
    for (int i = 0; i < t->tamanho; i++) {
        No *atual = t->baldes[i];
        while (atual != NULL) {
            No *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
    }
    free(t->baldes);
    free(t);
}

/* --- Q2 & Q8: Encadeamento separado (m = 7), contagem de comparações e chave negativa --- */
static void testar_q2_e_q8(void) {
    TabelaHash *t = hash_criar(7);
    int chaves[] = {15, 22, 8, 19, 26, 10};

    for (int i = 0; i < 6; i++) {
        hash_inserir_inicio(t, chaves[i], chaves[i] * 10);
    }

    /* Índice 1: 8 -> 22 -> 15 */
    assert(t->baldes[1] != NULL && t->baldes[1]->chave == 8);
    assert(t->baldes[1]->proximo->chave == 22);
    assert(t->baldes[1]->proximo->proximo->chave == 15);
    assert(t->baldes[1]->proximo->proximo->proximo == NULL);

    /* Índice 3: 10 */
    assert(t->baldes[3] != NULL && t->baldes[3]->chave == 10 &&
           t->baldes[3]->proximo == NULL);

    /* Índice 5: 26 -> 19 */
    assert(t->baldes[5] != NULL && t->baldes[5]->chave == 26);
    assert(t->baldes[5]->proximo->chave == 19 &&
           t->baldes[5]->proximo->proximo == NULL);

    int comps = -1;
    No *achado = hash_buscar_contando(t, 15, &comps);
    assert(achado != NULL && achado->valor == 150 && comps == 3);

    achado = hash_buscar_contando(t, 9, &comps);
    assert(achado == NULL && comps == 0);

    /* Fator de carga alpha = 6 / 7 */
    double alpha = 6.0 / (double)t->tamanho;
    assert(alpha > 0.85 && alpha < 0.86);

    /* Q8: chave negativa (-5 % 7 + 7 == 2) e ponteiros nulos */
    hash_inserir_inicio(t, -5, 999);
    No *neg = hash_buscar(t, -5);
    assert(neg != NULL && neg->valor == 999);
    assert(hash_buscar(NULL, 10) == NULL);

    hash_destruir(t);
    printf("[OK] Hash Q2/Q8: encadeamento separado (m=7), comps(15)=3, comps(9)=0, chave negativa\n");
}

/* --- Q3 & Q5: Sondagem Linear (m = 8), Agrupamento Primário e Tombstone --- */
typedef enum {
    CEL_VAZIA = 0,
    CEL_OCUPADA = 1,
    CEL_REMOVIDA = 2
} EstadoCelula;

typedef struct {
    int chave;
    EstadoCelula estado;
} Slot;

static void oa_inserir(Slot tab[], int m, int chave) {
    int base = calcular_indice(chave, m);
    int primeiro_removido = -1;

    for (int i = 0; i < m; i++) {
        int pos = (base + i) % m;
        if (tab[pos].estado == CEL_OCUPADA) {
            if (tab[pos].chave == chave) {
                return; /* Evita duplicar chave existente */
            }
        } else if (tab[pos].estado == CEL_REMOVIDA) {
            if (primeiro_removido == -1) {
                primeiro_removido = pos;
            }
        } else { /* CEL_VAZIA */
            int destino = (primeiro_removido != -1) ? primeiro_removido : pos;
            tab[destino].chave = chave;
            tab[destino].estado = CEL_OCUPADA;
            return;
        }
    }

    if (primeiro_removido != -1) {
        tab[primeiro_removido].chave = chave;
        tab[primeiro_removido].estado = CEL_OCUPADA;
    }
}

static int oa_buscar(const Slot tab[], int m, int chave) {
    int base = calcular_indice(chave, m);
    for (int i = 0; i < m; i++) {
        int pos = (base + i) % m;
        if (tab[pos].estado == CEL_VAZIA) {
            return -1; /* Nunca ocupada -> chave não existe */
        }
        if (tab[pos].estado == CEL_OCUPADA && tab[pos].chave == chave) {
            return pos;
        }
        /* Se CEL_REMOVIDA, continua sondando! */
    }
    return -1;
}

static void testar_q3_e_q5_sondagem_linear(void) {
    const int m = 8;
    Slot tab[8];
    for (int i = 0; i < m; i++) {
        tab[i].chave = 0;
        tab[i].estado = CEL_VAZIA;
    }

    int chaves[] = {18, 26, 10, 34, 19};
    for (int i = 0; i < 5; i++) {
        oa_inserir(tab, m, chaves[i]);
    }

    /* Vetor final esperado: [V, V, 18, 26, 10, 34, 19, V] */
    assert(tab[0].estado == CEL_VAZIA && tab[1].estado == CEL_VAZIA);
    assert(tab[2].estado == CEL_OCUPADA && tab[2].chave == 18);
    assert(tab[3].estado == CEL_OCUPADA && tab[3].chave == 26);
    assert(tab[4].estado == CEL_OCUPADA && tab[4].chave == 10);
    assert(tab[5].estado == CEL_OCUPADA && tab[5].chave == 34);
    assert(tab[6].estado == CEL_OCUPADA && tab[6].chave == 19);
    assert(tab[7].estado == CEL_VAZIA);

    /* Q5(a): Simula o BUG de marcar posição 3 como VAZIA ao remover 26 */
    tab[3].estado = CEL_VAZIA;
    assert(oa_buscar(tab, m, 19) == -1); /* Falso negativo demonstrado! */

    /* Q5(b): Corrige usando CEL_REMOVIDA (tombstone) */
    tab[3].estado = CEL_REMOVIDA;
    assert(oa_buscar(tab, m, 19) == 6);  /* Agora encontra 19 corretamente */

    /* Inserir uma nova chave que passa por 3 reaproveita o tombstone sem duplicar 19 */
    oa_inserir(tab, m, 19); /* Já existe no índice 6 -> não duplica no índice 3 */
    assert(tab[3].estado == CEL_REMOVIDA);

    oa_inserir(tab, m, 11); /* h(11) = 3 -> reutiliza tombstone no índice 3 */
    assert(tab[3].estado == CEL_OCUPADA && tab[3].chave == 11);

    printf("[OK] Hash Q3/Q5: sondagem linear (m=8) e remocao com tombstone\n");
}

/* --- Q4: Hashing Duplo (m = 11, k = 25) --- */
static void testar_q4_hashing_duplo(void) {
    int m = 11;
    int k = 25;
    int h1 = k % 11;          /* 3 */
    int h2 = 1 + (k % 9);     /* 1 + 7 = 8 */

    int seq[4];
    for (int i = 0; i < 4; i++) {
        seq[i] = (h1 + i * h2) % m;
    }

    int esperado[4] = {3, 0, 8, 5};
    assert(memcmp(seq, esperado, sizeof(esperado)) == 0);
    printf("[OK] Hash Q4: hashing duplo para k=25 -> %d, %d, %d, %d\n",
           seq[0], seq[1], seq[2], seq[3]);
}

/* --- Q6: Fator de Carga e Rehashing (m=16 -> m'=37) --- */
static TabelaHash *rehash(TabelaHash *antiga, int novo_tamanho) {
    TabelaHash *nova = hash_criar(novo_tamanho);
    for (int i = 0; i < antiga->tamanho; i++) {
        No *atual = antiga->baldes[i];
        while (atual != NULL) {
            hash_inserir_inicio(nova, atual->chave, atual->valor);
            atual = atual->proximo;
        }
    }
    hash_destruir(antiga);
    return nova;
}

static void testar_q6_rehashing(void) {
    TabelaHash *t = hash_criar(16);
    int n = 12;
    for (int i = 1; i <= n; i++) {
        hash_inserir_inicio(t, i * 17, i);
    }

    double alpha = (double)n / (double)t->tamanho; /* 12 / 16 = 0.75 */
    assert(alpha > 0.70);

    t = rehash(t, 37);
    assert(t->tamanho == 37);
    for (int i = 1; i <= n; i++) {
        No *achado = hash_buscar(t, i * 17);
        assert(achado != NULL && achado->valor == i);
    }

    hash_destruir(t);
    printf("[OK] Hash Q6: fator de carga 0.75 e rehashing (16 -> 37) sem leaks\n");
}

int main(void) {
    testar_q2_e_q8();
    testar_q3_e_q5_sondagem_linear();
    testar_q4_hashing_duplo();
    testar_q6_rehashing();
    printf("Todos os testes do Simulado de Hash passaram!\n");
    return 0;
}
