# Simulado 1 — Pilhas (Stacks) em C

> **Revisão separada por tópico** para acompanhar a [Super Revisão](./README.md#4-pilhas-stacks) e complementar o [Caderno de Exercícios](./Questoes.md#parte-4--pilhas-stacks).
>
> - **Tempo sugerido:** 45 minutos
> - **Pontuação total:** 10,0 pontos (8 questões)
> - **Como usar:** tente resolver toda a **Parte 1** no papel (sem consultar o material) antes de abrir a **Parte 2**, onde cada questão traz a resposta oficial, diagramas de memória e comentários didáticos sobre as pegadinhas mais comuns de prova.

---

## Mapa rápido antes de começar

- **Regra central:** **LIFO** (*Last-In, First-Out*) — o último elemento que entra é o primeiro que sai.
- **Operações clássicas:** `PUSH` (inserir no topo), `POP` (remover do topo), `TOP`/`PEEK` (consultar o topo sem remover), `isEmpty` e `isFull`.
- **Custo esperado:** `PUSH`, `POP` e `TOP` são **O(1)** tanto em vetor (com índice `topo`) quanto em lista encadeada (inserindo e removendo no `topo`).

---

# Parte 1 — Questões do Simulado

### Questão 1 — Conceitos, TAD e Complexidade `(1,0 ponto)`

Sobre a estrutura de dados **Pilha**, assinale a alternativa **CORRETA**:

- **a)** Uma pilha implementada com vetor deixa de seguir o comportamento LIFO porque seus elementos ficam contíguos na memória.
- **b)** Em uma pilha simplesmente encadeada sem ponteiro para a base, todas as operações fundamentais (`push`, `pop`, `top`) têm custo `O(1)`, enquanto exibir todos os elementos custa `O(n)`.
- **c)** A operação `TOP` remove o elemento do topo da pilha e o retorna ao chamador, reduzindo `qtd` em 1.
- **d)** Uma pilha encadeada possui capacidade fixa definida na compilação e exige deslocamento de elementos a cada `POP`.

---

### Questão 2 — Rastreamento passo a passo com Underflow `(1,5 ponto)`

Considere uma pilha inicialmente vazia (`topo = NULL`, `qtd = 0`). Execute a sequência abaixo na ordem exata:

```text
1. PUSH(15)
2. PUSH(25)
3. TOP()
4. POP()
5. PUSH(35)
6. POP()
7. POP()
8. POP()
9. PUSH(50)
```

Determine:
- **a)** O retorno de cada operação `TOP()` e `POP()` (indique quando ocorrer falha/pilha vazia).
- **b)** O estado da pilha (do topo para a base) após as operações **2**, **5** e **9**.
- **c)** O valor final de `qtd` ao término da operação 9.

---

### Questão 3 — Depuração: Encontre os erros no código C `(1,5 ponto)`

Um estudante escreveu as funções `push` e `pop` para uma pilha encadeada usando as `struct`s abaixo, mas o programa entra em loop infinito ou acessa memória inválida:

```c
typedef struct No {
    int valor;
    struct No *proximo;
} No;

typedef struct Pilha {
    No *topo;
    int qtd;
} Pilha;

int push(Pilha *p, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->valor = valor;
    p->topo = novo;
    novo->proximo = p->topo;
    p->qtd++;
    return 1;
}

int pop(Pilha *p, int *removido) {
    if (p->topo == NULL) return 0;

    *removido = p->topo->valor;
    free(p->topo);
    p->topo = p->topo->proximo;
    p->qtd--;
    return 1;
}
```

Identifique **3 erros distintos** nesse código e reescreva as duas funções corrigidas em C11.

---

### Questão 4 — Verdadeiro ou Falso `(1,0 ponto)`

Classifique cada afirmação em **V** (Verdadeira) ou **F** (Falsa) e justifique brevemente:

1. `(   )` Se implementarmos uma pilha usando uma lista simplesmente encadeada inserindo e removendo sempre no **final** da lista (sem ponteiro `fim`), o `PUSH` e o `POP` passam a custar `O(n)`.
2. `(   )` Em uma pilha com vetor de capacidade `CAP`, usando a convenção `topo = -1` para pilha vazia, a condição de pilha cheia é `topo == CAP`.
3. `(   )` Na pilha encadeada, quando há apenas um elemento, `p->topo->proximo` aponta para `NULL`; após um `POP`, `p->topo` passa a ser `NULL`.
4. `(   )` Ao chamar `pop()` que retorna apenas o ponteiro `No *removido` (sem `free`), o chamador é responsável por liberar a memória quando não precisar mais do nó.

---

### Questão 5 — Aplicação: Balanceamento de Delimitadores `(1,5 ponto)`

Mostre o conteúdo da pilha (da base para o topo) após processar **cada delimitador** (`(`, `[`, `{`, `)`, `]`, `}`) da expressão abaixo e diga se ela é **válida** ou **inválida**:

```text
{[a + (b * c)] - (d}
```

Se for inválida, indique **exatamente em qual caractere** o algoritmo detecta o erro e explique o motivo.

---

### Questão 6 — Implementação em C: Consulta ao Topo e Destruição Segura `(1,5 ponto)`

Utilizando as mesmas `struct No` e `struct Pilha` da Questão 3, implemente em C11:

1. `int pilha_topo(const Pilha *p, int *destino);` — copia o valor do topo para `*destino` **sem remover** o elemento. Retorna `1` em caso de sucesso e `0` se `p` for `NULL`, `destino` for `NULL` ou a pilha estiver vazia.
2. `void pilha_destruir(Pilha *p);` — libera todos os nós alocados na memória, zera `qtd` e garante `p->topo = NULL` (tratando `p == NULL` com segurança).

---

### Questão 7 — Implementação em C: Pilha Estática com Vetor `(1,0 ponto)`

Considere uma pilha implementada sobre vetor com capacidade fixa:

```c
#define CAP 5

typedef struct {
    int dados[CAP];
    int topo; /* convenção: -1 indica pilha vazia */
} PilhaVetor;
```

Implemente a função `int push_vetor(PilhaVetor *p, int valor);` que insere `valor` no topo, retornando `1` se inseriu ou `0` se `p == NULL` ou houver **overflow** (pilha cheia).

---

### Questão 8 — Aplicação: Avaliação de Expressão Pós-fixa (RPN) `(1,0 ponto)`

Pilhas são usadas por compiladores e calculadoras para avaliar expressões em **Notação Polonesa Reversa (pós-fixa)**, nas quais o operador aparece após seus operandos.

Avalie a expressão abaixo utilizando uma pilha e mostre o estado da pilha após cada token lido:

```text
5 3 2 + * 4 -
```

Qual é o resultado final? *(Atenção especial à ordem dos operandos na subtração!)*

---
---

# Parte 2 — Gabarito e Comentários Didáticos

## Resposta da Questão 1 — Alternativa **b)**

**Por que a (b) está correta:**
Em uma pilha encadeada, tanto o `push` quanto o `pop` e o `top` atuam diretamente sobre `p->topo`, realizando um número constante de atribuições de ponteiros (`O(1)`). Já para exibir todos os elementos, é obrigatório percorrer do topo até `NULL`, visitando os `n` nós (`O(n)`).

**Comentário didático sobre os erros das demais opções:**
- **a) Incorreta:** distingue **TAD (estrutura lógica)** de **representação física**. Se o código só permite inserir e remover pelo índice `topo`, a estrutura continua sendo uma pilha LIFO, mesmo usando vetor.
- **c) Incorreta:** `TOP` (ou `PEEK`) apenas **consulta** o topo sem removê-lo e **não altera** `qtd`. Quem remove e decrementa `qtd` é `POP`.
- **d) Incorreta:** descreve características distorcidas (capacidade fixa na compilação pertence a vetor estático, e nem vetor nem lista encadeada exigem deslocar todos os elementos no `POP` de uma pilha — basta mover `topo`).

---

## Resposta da Questão 2 — Rastreamento

| Passo | Operação | Retorno / Observação | Estado da Pilha (Topo → Base) | `qtd` |
|---:|---|---|---|---:|
| 1 | `PUSH(15)` | Inserido | `[15]` | 1 |
| **2** | `PUSH(25)` | Inserido | **`[25] -> [15]`** | 2 |
| 3 | `TOP()` | **Retorna `25`** (não remove) | `[25] -> [15]` | 2 |
| 4 | `POP()` | **Remove e retorna `25`** | `[15]` | 1 |
| **5** | `PUSH(35)` | Inserido | **`[35] -> [15]`** | 2 |
| 6 | `POP()` | **Remove e retorna `35`** | `[15]` | 1 |
| 7 | `POP()` | **Remove e retorna `15`** | *(vazia)* | 0 |
| 8 | `POP()` | **Falha / Underflow** (pilha vazia) | *(vazia)* | 0 |
| **9** | `PUSH(50)` | Inserido | **`[50]`** | **1** |

**Respostas objetivas:**
- **a)** `TOP()` → `25`; `POP()` (op. 4) → `25`; `POP()` (op. 6) → `35`; `POP()` (op. 7) → `15`; `POP()` (op. 8) → falha (underflow).
- **b)** Após op. 2: `25, 15`; após op. 5: `35, 15`; após op. 9: `50` (sempre lendo do topo para a base).
- **c)** `qtd` final = `1`.

> **Dica de prova:** nunca "pare" a simulação quando ocorre um underflow no passo 8; uma pilha vazia continua válida e pronta para receber novos `PUSH` normalmente no passo 9!

---

## Resposta da Questão 3 — Os 3 erros e a correção

### Os 3 erros presentes no código

1. **Ordem invertida de ponteiros em `push` (perda do antigo topo e ciclo em si mesmo):**
   ```c
   p->topo = novo;          /* ERRO: sobrescreve p->topo antes de salvá-lo! */
   novo->proximo = p->topo; /* novo->proximo aponta para o próprio novo (loop infinito!) */
   ```
   Ao fazer `p->topo = novo` primeiro, o endereço do resto da pilha se perde (vazamento de memória) e `novo->proximo` passa a apontar para `novo`.
2. **Uso após liberação (*use-after-free*) em `pop`:**
   ```c
   free(p->topo);
   p->topo = p->topo->proximo; /* ERRO: acessa p->topo->proximo depois do free()! */
   ```
   Depois de `free(p->topo)`, a memória foi devolvida ao sistema; ler `p->topo->proximo` é **comportamento indefinido** (*Undefined Behavior*). É obrigatório guardar `No *removido = p->topo;` antes.
3. **Falta de validação para ponteiro `p == NULL` (e `removido == NULL` em `pop`):**
   Se `push(NULL, 10)` ou `pop(NULL, &x)` for chamado, desreferenciar `p->topo` causa falha de segmentação (*segmentation fault*).

### Código corrigido em C11

```c
int push(Pilha *p, int valor) {
    if (p == NULL) return 0;

    No *novo = malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->valor = valor;
    novo->proximo = p->topo; /* 1º: novo aponta para o antigo topo */
    p->topo = novo;          /* 2º: topo passa a ser o novo nó */
    p->qtd++;
    return 1;
}

int pop(Pilha *p, int *removido) {
    if (p == NULL || removido == NULL || p->topo == NULL) {
        return 0;
    }

    No *noRemovido = p->topo;        /* 1º: guarda o endereço antes de alterar */
    *removido = noRemovido->valor;   /* 2º: copia o dado para o chamador */
    p->topo = noRemovido->proximo;   /* 3º: avança o topo */
    free(noRemovido);                /* 4º: só agora libera o nó antigo */
    p->qtd--;
    return 1;
}
```

---

## Resposta da Questão 4 — Verdadeiro ou Falso

1. **`V` (Verdadeira):** Sem ponteiro para o último elemento, chegar ao final exige percorrer `n` nós (`O(n)`). Mesmo que houvesse ponteiro `fim`, remover o último nó em uma lista **simplesmente** encadeada ainda custaria `O(n)` para encontrar o penúltimo nó! Por isso o topo fica no **início** da lista.
2. **`F` (Falsa):** Com índice inicial `-1`, as posições válidas do vetor vão de `0` até `CAP - 1`. Portanto, a pilha está cheia quando `topo == CAP - 1` (e não `CAP`).
3. **`V` (Verdadeira):** No único elemento da pilha, seu `proximo` é `NULL`. Quando o `pop` executa `p->topo = noRemovido->proximo`, `p->topo` recebe `NULL`, indicando pilha vazia corretamente sem precisar de `if` especial.
4. **`V` (Verdadeira):** Se `pop` desconecta e devolve o `No *`, a memória continua alocada no *heap*. Quem recebeu o ponteiro deve usar e depois chamar `free(removido)` para evitar *memory leak*.

---

## Resposta da Questão 5 — Rastreamento do Balanceamento

Expressão: `{[a + (b * c)] - (d}`

O algoritmo ignora letras, números, espaços e operadores, empilhando aberturas (`{`, `[`, `(`) e desempilhando para comparar a cada fechamento (`}`, `]`, `)`):

| Caractere lido | Ação na Pilha | Pilha (Base → Topo) | Status |
|---|---|---|---|
| `{` | `PUSH('{')` | `[ '{' ]` | OK |
| `[` | `PUSH('[')` | `[ '{', '[' ]` | OK |
| `(` | `PUSH('(')` | `[ '{', '[', '(' ]` | OK |
| `)` | `POP()` → remove `'('`, casa com `')'` | `[ '{', '[' ]` | OK |
| `]` | `POP()` → remove `'['`, casa com `']'` | `[ '{' ]` | OK |
| `(` | `PUSH('(')` | `[ '{', '(' ]` | OK |
| `}` | `POP()` → topo é `'('`, mas veio `'}'`! | *(erro detectado)* | **INVÁLIDA** |

**Conclusão:** A expressão é **inválida**. O erro é detectado exatamente ao ler o caractere **`}`** (último caractere da expressão), pois o delimitador esperado no topo da pilha era `')'` para fechar o `'('` recém-aberto antes de `d`, e não `'}'`.

> **Atenção:** outro caso clássico de erro (que não ocorreu aqui, mas cai muito) é quando a string acaba e a pilha **não está vazia** (ex.: `"{[()]"`, onde sobra `'{'` na pilha ao final da leitura).

---

## Resposta da Questão 6 — `pilha_topo` e `pilha_destruir`

```c
int pilha_topo(const Pilha *p, int *destino) {
    if (p == NULL || destino == NULL || p->topo == NULL) {
        return 0;
    }

    *destino = p->topo->valor; /* apenas lê o topo, sem alterar p->topo nem qtd */
    return 1;
}

void pilha_destruir(Pilha *p) {
    if (p == NULL) {
        return;
    }

    No *atual = p->topo;
    while (atual != NULL) {
        No *proximo = atual->proximo; /* salva o próximo ANTES de dar free(atual) */
        free(atual);
        atual = proximo;
    }

    p->topo = NULL;
    p->qtd = 0;
}
```

**Por que usar `const Pilha *p` em `pilha_topo`?**
Porque consultar o topo não modifica a pilha. Usar `const` deixa o contrato explícito e permite que o compilador impeça alterações acidentais em `p->topo` ou `p->qtd`.

---

## Resposta da Questão 7 — `push_vetor`

```c
int push_vetor(PilhaVetor *p, int valor) {
    if (p == NULL) {
        return 0;
    }

    /* Como os índices válidos vão de 0 a CAP - 1,
       quando topo == CAP - 1 não há mais espaço no vetor. */
    if (p->topo >= CAP - 1) {
        return 0; /* overflow */
    }

    p->topo++;                 /* primeiro avança de -1 -> 0, 0 -> 1, etc. */
    p->dados[p->topo] = valor; /* depois grava na nova posição do topo */
    return 1;
}
```

**Pegadinha comum:** se você escrever `p->dados[p->topo++] = valor;`, quando a pilha estiver vazia (`topo == -1`), ele tentará escrever em `p->dados[-1]` — invasão de memória! A ordem correta com `topo = -1` é **incrementar antes** e escrever depois (`++p->topo`).

---

## Resposta da Questão 8 — Avaliação de Expressão Pós-fixa (RPN)

Expressão: `5 3 2 + * 4 -`

Regra:
- Número → `PUSH(número)`.
- Operador binário `op` → desempilha **primeiro o operando da direita (`b = POP()`)**, depois o **operando da esquerda (`a = POP()`)**, calcula `a op b` e faz `PUSH(resultado)`.

| Token | Ação | Pilha (Base → Topo) |
|---|---|---|
| `5` | `PUSH(5)` | `[5]` |
| `3` | `PUSH(3)` | `[5, 3]` |
| `2` | `PUSH(2)` | `[5, 3, 2]` |
| `+` | `b = 2`, `a = 3` → `3 + 2 = 5` → `PUSH(5)` | `[5, 5]` |
| `*` | `b = 5`, `a = 5` → `5 * 5 = 25` → `PUSH(25)` | `[25]` |
| `4` | `PUSH(4)` | `[25, 4]` |
| `-` | `b = 4`, `a = 25` → `25 - 4 = 21` → `PUSH(21)` | `[21]` |

**Resultado final:** **`21`** (`POP()` final após terminar a expressão).

> **Pegadinha clássica de prova:** se o aluno inverter `a` e `b` na subtração (`4 - 25 = -21`), erra a questão! Como `25` entrou antes e `4` entrou depois, `4` sai primeiro no `POP()`, logo `4` é o **subtraendo** (operando direito).
