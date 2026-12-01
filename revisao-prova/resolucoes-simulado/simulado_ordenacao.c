#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Resoluções Práticas em C — Simulado 3: Algoritmos de Ordenação
 * Cobre as questões práticas/rastreamento Q2, Q3, Q4, Q5, Q6, Q7 e Q8.
 * ========================================================================= */

static void trocar_int(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* --- Q2: Estabilidade com Structs --- */
typedef struct {
    char nome[20];
    int prioridade;
} Tarefa;

static void ordenar_tarefas_estavel(Tarefa v[], int n) {
    for (int i = 1; i < n; i++) {
        Tarefa atual = v[i];
        int j = i - 1;
        /* '>' estrito (não '>=') preserva a ordem relativa dos empates */
        while (j >= 0 && v[j].prioridade > atual.prioridade) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = atual;
    }
}

static void testar_q2_estabilidade(void) {
    Tarefa t[] = {
        {"Lia", 2}, {"Bruno", 1}, {"Caio", 2}, {"Ana", 1}, {"Duda", 2}
    };
    int n = 5;

    ordenar_tarefas_estavel(t, n);

    const char *esperado[] = {"Bruno", "Ana", "Lia", "Caio", "Duda"};
    for (int i = 0; i < n; i++) {
        assert(strcmp(t[i].nome, esperado[i]) == 0);
    }
    printf("[OK] Ordenacao Q2: estabilidade preservada em prioridades repetidas\n");
}

/* --- Q3 & Q7: Insertion Sort (corrigido) vs Selection Sort --- */
void insertion_sort(int v[], int n) {
    if (v == NULL || n <= 1) {
        return;
    }
    for (int i = 1; i < n; i++) {
        int atual = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > atual) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = atual;
    }
}

static void testar_q3_e_q7_insertion_selection(void) {
    /* Rastreamento do Insertion Sort passo a passo em [12, 5, 9, 3, 8] */
    int v_ins[] = {12, 5, 9, 3, 8};
    int esp_ins[4][5] = {
        {5, 12, 9, 3, 8},
        {5, 9, 12, 3, 8},
        {3, 5, 9, 12, 8},
        {3, 5, 8, 9, 12}
    };

    for (int i = 1; i < 5; i++) {
        int atual = v_ins[i];
        int j = i - 1;
        while (j >= 0 && v_ins[j] > atual) {
            v_ins[j + 1] = v_ins[j];
            j--;
        }
        v_ins[j + 1] = atual;
        assert(memcmp(v_ins, esp_ins[i - 1], sizeof(v_ins)) == 0);
    }

    /* Rastreamento do Selection Sort em [12, 5, 9, 3, 8] */
    int v_sel[] = {12, 5, 9, 3, 8};
    int esp_sel[4][5] = {
        {3, 5, 9, 12, 8},
        {3, 5, 9, 12, 8},
        {3, 5, 8, 12, 9},
        {3, 5, 8, 9, 12}
    };
    int trocas_efetivas = 0;

    for (int i = 0; i < 4; i++) {
        int min_idx = i;
        for (int j = i + 1; j < 5; j++) {
            if (v_sel[j] < v_sel[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            trocar_int(&v_sel[i], &v_sel[min_idx]);
            trocas_efetivas++;
        }
        assert(memcmp(v_sel, esp_sel[i], sizeof(v_sel)) == 0);
    }
    assert(trocas_efetivas == 3);

    /* Q7: contraexemplo [10, 2] que falhava com 'j > 0' */
    int par[] = {10, 2};
    insertion_sort(par, 2);
    assert(par[0] == 2 && par[1] == 10);

    int um[] = {42};
    insertion_sort(um, 1);
    insertion_sort(NULL, 3);

    printf("[OK] Ordenacao Q3/Q7: Insertion e Selection validados (3 trocas efetivas)\n");
}

/* --- Q4: Bubble Sort Otimizado com Parada Antecipada --- */
static int bubble_sort_otimizado(int v[], int n) {
    int passagens = 0;
    for (int i = 0; i < n - 1; i++) {
        int houveTroca = 0;
        passagens++;
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                trocar_int(&v[j], &v[j + 1]);
                houveTroca = 1;
            }
        }
        if (!houveTroca) {
            break;
        }
    }
    return passagens;
}

static void testar_q4_bubble(void) {
    int v[] = {4, 2, 7, 5, 9};
    int passagens = bubble_sort_otimizado(v, 5);
    int esp[] = {2, 4, 5, 7, 9};

    assert(passagens == 2); /* Encerra na 2ª passagem */
    assert(memcmp(v, esp, sizeof(esp)) == 0);

    int ja_ordenado[] = {1, 2, 3, 4, 5};
    assert(bubble_sort_otimizado(ja_ordenado, 5) == 1);
    printf("[OK] Ordenacao Q4: Bubble Sort otimizado encerrou na %da passagem\n",
           passagens);
}

/* --- Q5: Merge Sort e Quick Sort (Mediana de Três) --- */
static void merge(int v[], int ini, int meio, int fim) {
    int n1 = meio - ini + 1;
    int n2 = fim - meio;
    int *L = malloc((size_t)n1 * sizeof(int));
    int *R = malloc((size_t)n2 * sizeof(int));
    assert(L != NULL && R != NULL);

    for (int i = 0; i < n1; i++) L[i] = v[ini + i];
    for (int j = 0; j < n2; j++) R[j] = v[meio + 1 + j];

    int i = 0, j = 0, k = ini;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { /* '<=' mantém estabilidade */
            v[k++] = L[i++];
        } else {
            v[k++] = R[j++];
        }
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];

    free(L);
    free(R);
}

static void merge_sort(int v[], int ini, int fim) {
    if (ini >= fim) {
        return;
    }
    int meio = ini + (fim - ini) / 2;
    merge_sort(v, ini, meio);
    merge_sort(v, meio + 1, fim);
    merge(v, ini, meio, fim);
}

static int mediana_de_tres(int v[], int ini, int fim) {
    int meio = ini + (fim - ini) / 2;
    if (v[ini] > v[meio]) trocar_int(&v[ini], &v[meio]);
    if (v[ini] > v[fim]) trocar_int(&v[ini], &v[fim]);
    if (v[meio] > v[fim]) trocar_int(&v[meio], &v[fim]);
    trocar_int(&v[meio], &v[fim]); /* Coloca mediana como pivô em v[fim] */
    return v[fim];
}

static int particionar(int v[], int ini, int fim) {
    int pivo = mediana_de_tres(v, ini, fim);
    int i = ini - 1;
    for (int j = ini; j < fim; j++) {
        if (v[j] <= pivo) {
            i++;
            trocar_int(&v[i], &v[j]);
        }
    }
    trocar_int(&v[i + 1], &v[fim]);
    return i + 1;
}

static void quick_sort(int v[], int ini, int fim) {
    if (ini < fim) {
        int p = particionar(v, ini, fim);
        quick_sort(v, ini, p - 1);
        quick_sort(v, p + 1, fim);
    }
}

static void testar_q5_merge_e_quick(void) {
    int vm[] = {6, 1, 8, 4, 7, 2};
    merge_sort(vm, 0, 5);
    int esp[] = {1, 2, 4, 6, 7, 8};
    assert(memcmp(vm, esp, sizeof(esp)) == 0);

    int vq1[] = {1, 2, 3, 4, 5, 6};
    int vq2[] = {6, 5, 4, 3, 2, 1};
    int vq3[] = {4, 2, 4, 1, 4, 3};
    quick_sort(vq1, 0, 5);
    quick_sort(vq2, 0, 5);
    quick_sort(vq3, 0, 5);

    int esp12[] = {1, 2, 3, 4, 5, 6};
    int esp3[] = {1, 2, 3, 4, 4, 4};
    assert(memcmp(vq1, esp12, sizeof(esp12)) == 0);
    assert(memcmp(vq2, esp12, sizeof(esp12)) == 0);
    assert(memcmp(vq3, esp3, sizeof(esp3)) == 0);
    printf("[OK] Ordenacao Q5: Merge Sort e Quick Sort (mediana de 3) validados\n");
}

/* --- Q6: Heap Sort (construção do max-heap e extração) --- */
static void heapify(int v[], int n, int i) {
    while (1) {
        int maior = i;
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;

        if (esq < n && v[esq] > v[maior]) maior = esq;
        if (dir < n && v[dir] > v[maior]) maior = dir;
        if (maior == i) {
            break;
        }
        trocar_int(&v[i], &v[maior]);
        i = maior;
    }
}

static void testar_q6_heap_sort(void) {
    int v[] = {3, 9, 2, 14, 7, 5};
    int n = 6;

    /* Construção do max-heap de baixo para cima: i = 2, 1, 0 */
    heapify(v, n, 2);
    int apos_i2[] = {3, 9, 5, 14, 7, 2};
    assert(memcmp(v, apos_i2, sizeof(v)) == 0);

    heapify(v, n, 1);
    int apos_i1[] = {3, 14, 5, 9, 7, 2};
    assert(memcmp(v, apos_i1, sizeof(v)) == 0);

    heapify(v, n, 0);
    int max_heap[] = {14, 9, 5, 3, 7, 2};
    assert(memcmp(v, max_heap, sizeof(v)) == 0);

    /* 1ª extração: troca raiz (0) com último (5) e restaura para n=5 */
    trocar_int(&v[0], &v[5]);
    heapify(v, 5, 0);
    int apos_ext1[] = {9, 7, 5, 3, 2, 14};
    assert(memcmp(v, apos_ext1, sizeof(v)) == 0);

    /* Conclui as extrações restantes */
    for (int fim = n - 2; fim > 0; fim--) {
        trocar_int(&v[0], &v[fim]);
        heapify(v, fim, 0);
    }
    int ordenado[] = {2, 3, 5, 7, 9, 14};
    assert(memcmp(v, ordenado, sizeof(v)) == 0);
    printf("[OK] Ordenacao Q6: max-heap, 1a extracao e Heap Sort completo validados\n");
}

/* --- Q8: Counting Sort para notas inteiras [0..100] --- */
static void counting_sort_notas(int v[], int n) {
    if (v == NULL || n <= 1) {
        return;
    }
    int cont[101] = {0};
    int *saida = malloc((size_t)n * sizeof(int));
    assert(saida != NULL);

    for (int i = 0; i < n; i++) {
        assert(v[i] >= 0 && v[i] <= 100);
        cont[v[i]]++;
    }
    for (int k = 1; k <= 100; k++) {
        cont[k] += cont[k - 1];
    }
    /* Percorre de trás para frente para preservar estabilidade */
    for (int i = n - 1; i >= 0; i--) {
        int val = v[i];
        saida[--cont[val]] = val;
    }
    memcpy(v, saida, (size_t)n * sizeof(int));
    free(saida);
}

static void testar_q8_counting(void) {
    int notas[] = {85, 100, 0, 72, 85, 40, 100, 12};
    int esp[] = {0, 12, 40, 72, 85, 85, 100, 100};
    counting_sort_notas(notas, 8);
    assert(memcmp(notas, esp, sizeof(esp)) == 0);
    printf("[OK] Ordenacao Q8: Counting Sort O(n + k) para notas [0..100] validado\n");
}

int main(void) {
    testar_q2_estabilidade();
    testar_q3_e_q7_insertion_selection();
    testar_q4_bubble();
    testar_q5_merge_e_quick();
    testar_q6_heap_sort();
    testar_q8_counting();
    printf("Todos os testes do Simulado de Ordenacao passaram!\n");
    return 0;
}
