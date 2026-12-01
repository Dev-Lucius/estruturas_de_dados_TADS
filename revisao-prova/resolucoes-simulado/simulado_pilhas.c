#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Resoluções Práticas em C — Simulado 1: Pilhas (Stacks)
 * Cobre as questões práticas/rastreamento Q2, Q3, Q5, Q6, Q7 e Q8.
 * ========================================================================= */

typedef struct No {
    int valor;
    struct No *proximo;
} No;

typedef struct Pilha {
    No *topo;
    int qtd;
} Pilha;

static void pilha_inicializar(Pilha *p) {
    if (p == NULL) {
        return;
    }
    p->topo = NULL;
    p->qtd = 0;
}

/* --- Q3: push e pop corrigidos (ordem segura de ponteiros e sem UAF) --- */
int push(Pilha *p, int valor) {
    if (p == NULL) {
        return 0;
    }

    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        return 0;
    }

    novo->valor = valor;
    novo->proximo = p->topo; /* 1º: aponta para o antigo topo */
    p->topo = novo;          /* 2º: atualiza o topo */
    p->qtd++;
    return 1;
}

int pop(Pilha *p, int *removido) {
    if (p == NULL || removido == NULL || p->topo == NULL) {
        return 0;
    }

    No *noRemovido = p->topo;      /* 1º: salva o endereço antes de alterar */
    *removido = noRemovido->valor; /* 2º: copia o valor */
    p->topo = noRemovido->proximo; /* 3º: avança o topo */
    free(noRemovido);              /* 4º: libera o nó antigo */
    p->qtd--;
    return 1;
}

/* --- Q6: Consulta ao topo (const) e destruição segura --- */
int pilha_topo(const Pilha *p, int *destino) {
    if (p == NULL || destino == NULL || p->topo == NULL) {
        return 0;
    }

    *destino = p->topo->valor;
    return 1;
}

void pilha_destruir(Pilha *p) {
    if (p == NULL) {
        return;
    }

    No *atual = p->topo;
    while (atual != NULL) {
        No *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    p->topo = NULL;
    p->qtd = 0;
}

/* --- Q2: Rastreamento completo de PUSH / TOP / POP com underflow --- */
static void testar_q2_rastreamento(void) {
    Pilha p;
    int x = -1;

    pilha_inicializar(&p);

    assert(push(&p, 15) == 1);
    assert(push(&p, 25) == 1);
    /* Após op. 2: topo -> [25] -> [15] */
    assert(p.qtd == 2 && p.topo->valor == 25 && p.topo->proximo->valor == 15);

    assert(pilha_topo(&p, &x) == 1 && x == 25); /* op. 3: TOP() -> 25 */
    assert(pop(&p, &x) == 1 && x == 25);        /* op. 4: POP() -> 25 */
    assert(push(&p, 35) == 1);                  /* op. 5: PUSH(35) */
    assert(p.qtd == 2 && p.topo->valor == 35 && p.topo->proximo->valor == 15);

    assert(pop(&p, &x) == 1 && x == 35);        /* op. 6: POP() -> 35 */
    assert(pop(&p, &x) == 1 && x == 15);        /* op. 7: POP() -> 15 */
    assert(pop(&p, &x) == 0);                   /* op. 8: Underflow! */
    assert(push(&p, 50) == 1);                  /* op. 9: PUSH(50) */

    assert(p.qtd == 1);
    assert(pilha_topo(&p, &x) == 1 && x == 50);

    pilha_destruir(&p);
    assert(p.topo == NULL && p.qtd == 0);
    printf("[OK] Pilhas Q2/Q3/Q6: rastreamento com underflow, push/pop e destruir\n");
}

/* --- Q5: Balanceamento de delimitadores indicando posição do erro --- */
static int casa_delimitador(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

static int verificar_balanceamento(const char *expr, int *indice_erro) {
    if (expr == NULL) {
        return 0;
    }

    Pilha p;
    pilha_inicializar(&p);

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!push(&p, (int)c)) {
                pilha_destruir(&p);
                return 0;
            }
        } else if (c == ')' || c == ']' || c == '}') {
            int topo_char = 0;
            if (!pop(&p, &topo_char) || !casa_delimitador((char)topo_char, c)) {
                if (indice_erro != NULL) {
                    *indice_erro = i;
                }
                pilha_destruir(&p);
                return 0;
            }
        }
    }

    int valida = (p.qtd == 0);
    if (!valida && indice_erro != NULL) {
        *indice_erro = (int)strlen(expr); /* Sobra abertura no fim */
    }
    pilha_destruir(&p);
    return valida;
}

static void testar_q5_balanceamento(void) {
    const char *invalida = "{[a + (b * c)] - (d}";
    int idx_erro = -1;

    assert(verificar_balanceamento(invalida, &idx_erro) == 0);
    /* O '}' está no último índice da string (comprimento 19 -> índice 18) */
    assert(idx_erro == (int)strlen(invalida) - 1);
    assert(invalida[idx_erro] == '}');

    assert(verificar_balanceamento("{[a + (b * c)] - (d)}", NULL) == 1);
    int idx_sobra = -1;
    assert(verificar_balanceamento("(((", &idx_sobra) == 0);
    assert(idx_sobra == 3);
    printf("[OK] Pilhas Q5: erro em \"%s\" detectado no indice %d ('%c')\n",
           invalida, idx_erro, invalida[idx_erro]);
}

/* --- Q7: Pilha Estática com Vetor --- */
#define CAP 5

typedef struct {
    int dados[CAP];
    int topo; /* -1 indica pilha vazia */
} PilhaVetor;

int push_vetor(PilhaVetor *p, int valor) {
    if (p == NULL || p->topo >= CAP - 1) {
        return 0;
    }
    p->topo++;
    p->dados[p->topo] = valor;
    return 1;
}

static void testar_q7_pilha_vetor(void) {
    PilhaVetor pv = {.topo = -1};

    assert(push_vetor(NULL, 1) == 0);
    for (int i = 0; i < CAP; i++) {
        assert(push_vetor(&pv, (i + 1) * 10) == 1);
    }
    assert(pv.topo == CAP - 1);
    assert(push_vetor(&pv, 60) == 0); /* Overflow */
    assert(pv.dados[0] == 10 && pv.dados[4] == 50);
    printf("[OK] Pilhas Q7: push_vetor validado ate CAP=5 e overflow tratado\n");
}

/* --- Q8: Avaliação de Expressão Pós-fixa (RPN) --- */
static int avaliar_rpn(const char *expr, int *resultado) {
    if (expr == NULL || resultado == NULL) {
        return 0;
    }

    Pilha p;
    pilha_inicializar(&p);

    for (int i = 0; expr[i] != '\0'; i++) {
        if (isspace((unsigned char)expr[i])) {
            continue;
        }
        if (isdigit((unsigned char)expr[i])) {
            int num = 0;
            while (isdigit((unsigned char)expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            i--; /* Compensa o incremento do for */
            if (!push(&p, num)) {
                pilha_destruir(&p);
                return 0;
            }
        } else {
            int b = 0, a = 0;
            /* Primeiro pop é o operando direito (b); segundo pop é o esquerdo (a) */
            if (!pop(&p, &b) || !pop(&p, &a)) {
                pilha_destruir(&p);
                return 0;
            }
            int res = 0;
            switch (expr[i]) {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/':
                    if (b == 0) {
                        pilha_destruir(&p);
                        return 0;
                    }
                    res = a / b;
                    break;
                default:
                    pilha_destruir(&p);
                    return 0;
            }
            if (!push(&p, res)) {
                pilha_destruir(&p);
                return 0;
            }
        }
    }

    int ok = (p.qtd == 1 && pop(&p, resultado));
    pilha_destruir(&p);
    return ok;
}

static void testar_q8_rpn(void) {
    int res = 0;
    assert(avaliar_rpn("5 3 2 + * 4 -", &res) == 1);
    assert(res == 21);
    printf("[OK] Pilhas Q8: RPN \"5 3 2 + * 4 -\" = %d\n", res);
}

int main(void) {
    testar_q2_rastreamento();
    testar_q5_balanceamento();
    testar_q7_pilha_vetor();
    testar_q8_rpn();
    printf("Todos os testes do Simulado de Pilhas passaram!\n");
    return 0;
}
