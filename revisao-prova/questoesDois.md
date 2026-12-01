# Lista Prática 2 — Estruturas de Dados e Programação em C

> Este caderno de exercícios complementa a revisão anterior com foco **prático em linguagem C**: manipulação de ponteiros duplos (`**`), alocação dinâmica (`malloc`/`free`), prevenção de vazamentos de memória (*memory leaks*), rastreamento de código e implementação completa de operações em estruturas de dados.

---

## Sumário

- [Bloco 1 — Caça aos Bugs e Gerenciamento de Memória](#bloco-1--caça-aos-bugs-e-gerenciamento-de-memória)
- [Bloco 2 — Rastreamento de Código em C](#bloco-2--rastreamento-de-código-em-c)
- [Bloco 3 — Implementação de Funções em C](#bloco-3--implementação-de-funções-em-c)
- [Bloco 4 — Desafios de Algoritmos e Estruturas](#bloco-4--desafios-de-algoritmos-e-estruturas)
- [Gabarito Comentado e Soluções em C](#gabarito-comentado-e-soluções-em-c)

---

## Bloco 1 — Caça aos Bugs e Gerenciamento de Memória

Analise cada trecho de código abaixo, identifique o erro (de lógica, ponteiro ou gerenciamento de memória) e explique como corrigi-lo.

### Exercício 1 — Inserção no início que não altera a lista

```c
typedef struct No {
    int valor;
    struct No *prox;
} No;

void inserirInicio(No *inicio, int v) {
    No *novo = malloc(sizeof(No));
    if (novo != NULL) {
        novo->valor = v;
        novo->prox = inicio;
        inicio = novo;
    }
}
```
**Pergunta:** Ao chamar `inserirInicio(lista, 10);` na função `main`, por que `lista` continua sendo `NULL`? Como corrigir a assinatura e a chamada dessa função?

---

### Exercício 2 — Vazamento de memória (*Memory Leak*) ao liberar a pilha

```c
typedef struct Nodo {
    int dado;
    struct Nodo *prox;
} Nodo;

typedef struct {
    Nodo *topo;
} Pilha;

void destruirPilha(Pilha *p) {
    free(p);
}
```
**Pergunta:** O que acontece com os nós empilhados quando `destruirPilha(p)` é executada? Escreva a versão correta da função para liberar toda a memória alocada sem deixar vazamentos.

---

### Exercício 3 — Acesso inválido após liberação (*Use-After-Free*)

```c
void limparFila(No *inicio) {
    No *atual = inicio;
    while (atual != NULL) {
        free(atual);
        atual = atual->prox;
    }
}
```
**Pergunta:** Por que esse laço apresenta comportamento indefinido? Reescreva o `while` corrigindo a ordem das operações.

---

### Exercício 4 — Estouro de buffer com strings em `struct`

```c
typedef struct {
    int codigo;
    char nome[10];
} Produto;

Produto* criarProduto(int cod, const char *descricao) {
    Produto *p = malloc(sizeof(Produto));
    p->codigo = cod;
    strcpy(p->nome, descricao);
    return p;
}
```
**Pergunta:** Aponte **dois** problemas graves de segurança/estabilidade na função `criarProduto` e reescreva-a de forma segura utilizando `strncpy` (garantindo o terminador `\0`) e verificação de alocação.

---

## Bloco 2 — Rastreamento de Código em C

Simule a execução dos trechos abaixo na memória (pilha e *heap*) e determine exatamente o que será impresso na saída padrão (`stdout`).

### Exercício 5 — Aritmética e manipulação de ponteiros

```c
#include <stdio.h>

void misturar(int *a, int **b) {
    **b = *a + 5;
    *a = **b * 2;
    *b = a;
}

int main() {
    int x = 3, y = 10;
    int *px = &x;
    int *py = &y;

    misturar(px, &py);
    printf("x = %d | y = %d | *px = %d | *py = %d\n", x, y, *px, *py);
    return 0;
}
```
**Pergunta:** Qual será a linha exata impressa pelo `printf`?

---

### Exercício 6 — Operações combinadas de Pilha e Fila

Considere que `pilha` e `fila` começam vazias e possuem as operações clássicas (`push`, `pop`, `isEmptyPilha`, `enqueue`, `dequeue`, `isEmptyFila`).

```c
int v[] = {4, 8, 15, 16, 23, 42};

for (int i = 0; i < 6; i++) {
    if (v[i] % 2 == 0) {
        enqueue(fila, v[i]);
    } else {
        push(pilha, v[i]);
    }
}

while (!isEmptyPilha(pilha)) {
    enqueue(fila, pop(pilha));
}

while (!isEmptyFila(fila)) {
    printf("%d ", dequeue(fila));
}
```
**Pergunta:** Qual será a sequência numérica impressa ao final da execução?

---

### Exercício 7 — Sondagem Linear em Tabela Hash

Considere uma tabela Hash de tamanho $m = 7$ com endereçamento aberto e sondagem linear:
$$h_i(k) = ((k \bmod 7) + i) \bmod 7, \quad i = 0, 1, 2, \dots$$

As chaves são inseridas nesta ordem: `14`, `21`, `8`, `15`, `28`.

**Pergunta:** Preencha o estado final do array da tabela (índices `0` a `6`) e informe quantas colisões ocorreram ao todo durante as inserções.

---

## Bloco 3 — Implementação de Funções em C

Escreva as funções solicitadas em C padrão, respeitando as estruturas definidas e tratando todos os casos de borda (estrutura vazia, alocação falha, único elemento, etc.).

### Exercício 8 — Remover todas as ocorrências de um valor em Lista Simplesmente Encadeada

```c
typedef struct No {
    int dado;
    struct No *prox;
} No;
```
**Tarefa:** Implemente a função `int removerTodos(No **inicio, int alvo)` que remove **todos** os nós cujo campo `dado` seja igual a `alvo`, libera a memória de cada nó removido com `free()` e retorna a quantidade total de nós removidos.

---

### Exercício 9 — Fila Circular Estática com Vetor

```c
#define CAP 5

typedef struct {
    int dados[CAP];
    int inicio;
    int fim;
    int qtd;
} FilaCircular;
```
**Tarefa:** Implemente as três funções abaixo para a `FilaCircular`:
1. `void inicializarFila(FilaCircular *f)`
2. `int enfileirarCircular(FilaCircular *f, int valor)` — retorna `1` em caso de sucesso ou `0` se a fila estiver cheia.
3. `int desenfileirarCircular(FilaCircular *f, int *removido)` — grava o valor removido em `*removido` e retorna `1` em caso de sucesso, ou retorna `0` se a fila estiver vazia.

---

### Exercício 10 — Tabela Hash com Encadeamento Separado

```c
#define TAM_HASH 11

typedef struct Entrada {
    int matricula;
    char nome[40];
    struct Entrada *prox;
} Entrada;

typedef struct {
    Entrada *buckets[TAM_HASH];
} TabelaHash;
```
**Tarefa:** Implemente:
1. `int funcaoHash(int matricula)` usando o método da divisão.
2. `Entrada* buscarAluno(TabelaHash *th, int matricula)` que retorna o ponteiro para o registro encontrado ou `NULL` caso não exista.
3. `int inserirAluno(TabelaHash *th, int matricula, const char *nome)` que insere no início da lista do *bucket* correspondente (caso a matrícula ainda não exista; se já existir, apenas atualiza o nome e retorna `0`; se inserir novo nó, retorna `1`).

---

## Bloco 4 — Desafios de Algoritmos e Estruturas

### Exercício 11 — Verificador de Parênteses e Colchetes Balanceados

**Tarefa:** Utilizando uma pilha de caracteres em C, escreva a função `int expressaoBalanceada(const char *expr)` que recebe uma string como `"{[a + b] * (c - d)}"` e retorna `1` se os delimitadores `( )`, `[ ]` e `{ }` estiverem corretamente balanceados e aninhados, ou `0` caso contrário. Lembre-se de liberar a memória da pilha antes de qualquer `return`.

---

### Exercício 12 — Insertion Sort Adaptado para Structs (Ordenação Estável)

```c
typedef struct {
    char nome[30];
    float nota;
} Aluno;
```
**Tarefa:** Implemente `void ordenarPorNotaDecrescente(Aluno turma[], int n)` utilizando **Insertion Sort** para ordenar os alunos da **maior nota para a menor**, garantindo **estabilidade** (se dois alunos tiverem exatamente a mesma nota, quem aparecia antes no vetor original deve continuar antes).

---
---

## Gabarito Comentado e Soluções em C

### Respostas do Bloco 1

#### Solução 1
* **Problema:** Em C, a passagem de parâmetros é feita **por valor**. O ponteiro `inicio` dentro de `inserirInicio` é apenas uma cópia local do ponteiro `lista` da `main`. Alterar `inicio = novo` modifica apenas a cópia local, deixando `lista` inalterada (`NULL`).
* **Correção:** Utilizar **ponteiro para ponteiro** (`No **inicio`):
```c
void inserirInicio(No **inicio, int v) {
    if (inicio == NULL) return;
    No *novo = malloc(sizeof(No));
    if (novo != NULL) {
        novo->valor = v;
        novo->prox = *inicio;
        *inicio = novo;
    }
}
// Chamada na main: inserirInicio(&lista, 10);
```

#### Solução 2
* **Problema:** Executar `free(p)` libera apenas a estrutura descritora `Pilha` (que guarda o ponteiro `topo`), deixando todos os nós `Nodo` alocados na *heap* sem referência para serem liberados (**vazamento de memória**).
* **Correção:** Percorrer e liberar todos os nós antes de liberar `p`:
```c
void destruirPilha(Pilha *p) {
    if (p == NULL) return;
    Nodo *atual = p->topo;
    while (atual != NULL) {
        Nodo *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    free(p);
}
```

#### Solução 3
* **Problema:** Após `free(atual)`, o bloco de memória de `atual` é devolvido ao sistema e não pertence mais ao programa. Ler `atual->prox` na linha seguinte caracteriza **uso após liberação (*use-after-free*)**, gerando comportamento indefinido.
* **Correção:** Salvar o endereço do próximo nó em um ponteiro auxiliar antes de chamar `free`:
```c
void limparFila(No *inicio) {
    No *atual = inicio;
    while (atual != NULL) {
        No *temp = atual->prox;
        free(atual);
        atual = temp;
    }
}
```

#### Solução 4
* **Problemas identificados:**
  1. Falta verificar se `p == NULL` após `malloc` antes de desreferenciar `p->codigo`.
  2. Uso inseguro de `strcpy` em um buffer de 10 bytes: se `descricao` tiver 10 ou mais caracteres, ocorre **estouro de buffer (*buffer overflow*)**.
* **Correção:**
```c
Produto* criarProduto(int cod, const char *descricao) {
    Produto *p = malloc(sizeof(Produto));
    if (p == NULL) return NULL;

    p->codigo = cod;
    if (descricao != NULL) {
        strncpy(p->nome, descricao, sizeof(p->nome) - 1);
        p->nome[sizeof(p->nome) - 1] = '\0';
    } else {
        p->nome[0] = '\0';
    }
    return p;
}
```

---

### Respostas do Bloco 2

#### Solução 5
* Estado inicial: `x = 3`, `y = 10`, `px` aponta para `x`, `py` aponta para `y`.
* Dentro de `misturar(px, &py)`:
  - `a` recebe o endereço de `x` (`*a` é `x`).
  - `b` recebe o endereço de `py` (`*b` é `py`, e `**b` é `y`).
  1. `**b = *a + 5;` $\rightarrow$ `y = 3 + 5 = 8`.
  2. `*a = **b * 2;` $\rightarrow$ `x = 8 * 2 = 16`.
  3. `*b = a;` $\rightarrow$ `py` passa a apontar para `x`!
* **Saída impressa:**
  `x = 16 | y = 8 | *px = 16 | *py = 16`

#### Solução 6
1. Laço `for` separa pares na `fila` (FIFO) e ímpares na `pilha` (LIFO):
   - `fila`: `inicio -> [4, 8, 16, 42] <- fim`
   - `pilha`: `topo -> [23, 15]` (23 entrou por último, está no topo)
2. Primeiro `while` desempilha e enfileira:
   - `pop(pilha)` remove `23` $\rightarrow$ `enqueue(fila, 23)`
   - `pop(pilha)` remove `15` $\rightarrow$ `enqueue(fila, 15)`
   - `fila` fica: `[4, 8, 16, 42, 23, 15]`
3. Segundo `while` desenfileira e imprime:
   - **Saída:** `4 8 16 42 23 15 `

#### Solução 7
* `14`: $14 \bmod 7 = 0 \rightarrow$ índice `0` livre. Insere `14` em `[0]`. (0 colisões)
* `21`: $21 \bmod 7 = 0 \rightarrow$ ocupado (`14`). Tenta `(0 + 1) % 7 = 1` $\rightarrow$ livre. Insere `21` em `[1]`. (1 colisão)
* `8`: $8 \bmod 7 = 1 \rightarrow$ ocupado (`21`). Tenta `(1 + 1) % 7 = 2` $\rightarrow$ livre. Insere `8` em `[2]`. (1 colisão)
* `15`: $15 \bmod 7 = 1 \rightarrow$ ocupado (`21`). Tenta `2` $\rightarrow$ ocupado (`8`). Tenta `3` $\rightarrow$ livre. Insere `15` em `[3]`. (2 colisões)
* `28`: $28 \bmod 7 = 0 \rightarrow$ ocupado (`14`). Tenta `1`, `2`, `3` (todos ocupados). Tenta `4` $\rightarrow$ livre. Insere `28` em `[4]`. (4 colisões)

* **Estado final da tabela:**
  - `[0]: 14` | `[1]: 21` | `[2]: 8` | `[3]: 15` | `[4]: 28` | `[5]: VAZIO` | `[6]: VAZIO`
* **Total de colisões (tentativas falhas):** $0 + 1 + 1 + 2 + 4 = \mathbf{8\text{ colisões}}$.

---

### Respostas do Bloco 3

#### Solução 8 — Remover todas as ocorrências

```c
int removerTodos(No **inicio, int alvo) {
    if (inicio == NULL) return 0;

    int removidos = 0;
    No *atual = *inicio;
    No *anterior = NULL;

    while (atual != NULL) {
        if (atual->dado == alvo) {
            No *temp = atual;
            if (anterior == NULL) {
                /* O nó removido está no início da lista */
                *inicio = atual->prox;
                atual = *inicio;
            } else {
                /* O nó removido está no meio ou fim */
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
```

#### Solução 9 — Fila Circular Estática

```c
void inicializarFila(FilaCircular *f) {
    if (f == NULL) return;
    f->inicio = 0;
    f->fim = 0;
    f->qtd = 0;
}

int enfileirarCircular(FilaCircular *f, int valor) {
    if (f == NULL || f->qtd == CAP) {
        return 0; /* Fila cheia ou inválida */
    }
    f->dados[f->fim] = valor;
    f->fim = (f->fim + 1) % CAP;
    f->qtd++;
    return 1;
}

int desenfileirarCircular(FilaCircular *f, int *removido) {
    if (f == NULL || f->qtd == 0) {
        return 0; /* Fila vazia */
    }
    if (removido != NULL) {
        *removido = f->dados[f->inicio];
    }
    f->inicio = (f->inicio + 1) % CAP;
    f->qtd--;
    return 1;
}
```

#### Solução 10 — Tabela Hash com Encadeamento Separado

```c
int funcaoHash(int matricula) {
    int h = matricula % TAM_HASH;
    return (h < 0) ? h + TAM_HASH : h;
}

Entrada* buscarAluno(TabelaHash *th, int matricula) {
    if (th == NULL) return NULL;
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
    if (th == NULL || nome == NULL) return -1;

    Entrada *existente = buscarAluno(th, matricula);
    if (existente != NULL) {
        strncpy(existente->nome, nome, sizeof(existente->nome) - 1);
        existente->nome[sizeof(existente->nome) - 1] = '\0';
        return 0; /* Atualizado */
    }

    Entrada *novo = malloc(sizeof(Entrada));
    if (novo == NULL) return -1; /* Falha de alocação */

    novo->matricula = matricula;
    strncpy(novo->nome, nome, sizeof(novo->nome) - 1);
    novo->nome[sizeof(novo->nome) - 1] = '\0';

    int idx = funcaoHash(matricula);
    novo->prox = th->buckets[idx];
    th->buckets[idx] = novo;
    return 1; /* Novo registro inserido */
}
```

---

### Respostas do Bloco 4

#### Solução 11 — Verificador de Delimitadores Balanceados

```c
#include <stdlib.h>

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
    if (expr == NULL) return 0;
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
                liberarPilhaChar(topo);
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
```

#### Solução 12 — Insertion Sort Decrescente Estável

```c
void ordenarPorNotaDecrescente(Aluno turma[], int n) {
    for (int i = 1; i < n; i++) {
        Aluno atual = turma[i];
        int j = i - 1;

        /* Usa '<' estrito (e não '<=') para preservar a estabilidade
           quando dois alunos tiverem notas iguais */
        while (j >= 0 && turma[j].nota < atual.nota) {
            turma[j + 1] = turma[j];
            j--;
        }
        turma[j + 1] = atual;
    }
}
```