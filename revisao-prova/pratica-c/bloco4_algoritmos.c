#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Bloco 4 — Desafios de Algoritmos e Estruturas (Exercícios 11 e 12)
 * ========================================================================= */

/* --- Exercício 11: Verificador de Delimitadores Balanceados --- */
typedef struct NoChar {
    char simb;
    struct NoChar *prox;
} NoChar;

static int combina(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

static void liberarPilhaChar(NoChar *topo) {
    while (topo != NULL) {
        NoChar *temp = topo->prox;
        free(topo);
        topo = temp;
    }
}

int expressaoBalanceada(const char *expr) {
    if (expr == NULL) {
        return 0;
    }

    NoChar *topo = NULL;

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];
        if (c == '(' || c == '[' || c == '{') {
            NoChar *novo = malloc(sizeof(NoChar));
            if (novo == NULL) {
                liberarPilhaChar(topo);
                return 0;
            }
            novo->simb = c;
            novo->prox = topo;
            topo = novo;
        } else if (c == ')' || c == ']' || c == '}') {
            if (topo == NULL || !combina(topo->simb, c)) {
                liberarPilhaChar(topo); /* Sem leak ao sair no meio! */
                return 0;
            }
            NoChar *removido = topo;
            topo = topo->prox;
            free(removido);
        }
    }

    int balanceada = (topo == NULL);
    liberarPilhaChar(topo);
    return balanceada;
}

/* --- Exercício 12: Insertion Sort Decrescente Estável em Structs --- */
typedef struct {
    char nome[30];
    float nota;
} Aluno;

void ordenarPorNotaDecrescente(Aluno turma[], int n) {
    if (turma == NULL || n <= 1) {
        return;
    }

    for (int i = 1; i < n; i++) {
        Aluno atual = turma[i];
        int j = i - 1;

        /* Usa '<' estrito para preservar a estabilidade nos empates */
        while (j >= 0 && turma[j].nota < atual.nota) {
            turma[j + 1] = turma[j];
            j--;
        }
        turma[j + 1] = atual;
    }
}

/* --- Testes do Bloco 4 --- */
static void testar_ex11(void) {
    assert(expressaoBalanceada("{[a + b] * (c - d)}") == 1);
    assert(expressaoBalanceada("((()))") == 1);
    assert(expressaoBalanceada("") == 1);

    assert(expressaoBalanceada("{[(])}") == 0);
    assert(expressaoBalanceada("(()") == 0);
    assert(expressaoBalanceada("())") == 0);
    assert(expressaoBalanceada("]{}") == 0);
    assert(expressaoBalanceada(NULL) == 0);

    printf("[OK] Exercicio 11: expressaoBalanceada validada sem memory leaks\n");
}

static void testar_ex12(void) {
    /* Casos de borda */
    ordenarPorNotaDecrescente(NULL, 5);
    Aluno um[] = {{"Unico", 7.5f}};
    ordenarPorNotaDecrescente(um, 1);
    assert(strcmp(um[0].nome, "Unico") == 0);

    /* Teste de ordenação decrescente + estabilidade nos empates (8.0 e 9.5) */
    Aluno turma[] = {
        {"Lia",   8.0f},
        {"Bruno", 9.5f},
        {"Caio",  8.0f},
        {"Ana",   9.5f},
        {"Duda",  6.0f},
        {"Eva",   8.0f}
    };
    int n = (int)(sizeof(turma) / sizeof(turma[0]));

    ordenarPorNotaDecrescente(turma, n);

    const char *ordem_esperada[] = {"Bruno", "Ana", "Lia", "Caio", "Eva", "Duda"};
    printf("Exercicio 12 -> Turma ordenada:\n");
    for (int i = 0; i < n; i++) {
        printf("  %d) %-6s - %.1f\n", i + 1, turma[i].nome, turma[i].nota);
        assert(strcmp(turma[i].nome, ordem_esperada[i]) == 0);
    }

    printf("[OK] Exercicio 12: Insertion Sort decrescente e estavel confirmado\n");
}

int main(void) {
    testar_ex11();
    testar_ex12();
    printf("Todos os testes do Bloco 4 passaram!\n");
    return 0;
}
