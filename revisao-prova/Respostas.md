# Resoluções Comentadas e Exemplos Didáticos — Simulado de Estruturas de Dados em C

> Este documento apresenta as resoluções completas de todas as **109 questões** de [Questoes.md](./Questoes.md), acompanhadas de **exemplos didáticos**, rastreamentos passo a passo e implementações em C11.

---

# Parte 1 — Fundamentos de estruturas de dados e algoritmos

## A. Conceitos fundamentais

### Questão 1 `[Básico]`
**Resolução:**
Uma **estrutura de dados** é uma forma organizada de armazenar, relacionar e gerenciar informações na memória do computador para que possam ser acessadas e manipuladas com eficiência. A escolha da estrutura influencia diretamente o tempo de execução dos algoritmos e a quantidade de memória utilizada.

Três operações comuns sobre estruturas de dados:
1. **Inserção:** adicionar um novo elemento na estrutura (no início, no fim ou em posição específica).
2. **Busca:** localizar um elemento a partir de um valor ou chave.
3. **Remoção:** retirar um elemento existente mantendo a integridade da estrutura.
*(Outras operações frequentes incluem consulta/leitura, atualização e percurso.)*

**Exemplo didático:**
Imagine uma **lista de contatos no celular**. Se os contatos forem armazenados em um **vetor ordenado alfabeticamente**, é fácil usar busca binária para encontrar `"Marina"` rapidamente (operação de busca), mas inserir um novo contato `"Ana"` no início exige deslocar vários nomes. Já em uma **tabela Hash**, buscamos pelo nome diretamente via índice calculado. A mesma informação muda de desempenho conforme a estrutura escolhida.

---

### Questão 2 `[Básico]`
**Resolução:**
- **Estrutura de dados:** modelo de organização e relacionamento entre dados na memória (ex.: sequência ligada por ponteiros ou blocos contíguos).
- **Tipo Abstrato de Dados (TAD):** especificação conceitual de *o que* a estrutura faz — seus dados e operações permitidas (contrato/interface), sem detalhar *como* é construído internamente.
- **Implementação de uma estrutura de dados:** a concretização do TAD em código, definindo `struct`s, vetores, ponteiros e funções reais em memória.
- **Algoritmo:** sequência finita, clara e determinística de passos executados para resolver um problema ou realizar uma operação sobre os dados.

**Exemplo didático (envolvendo Pilha):**
- **TAD Pilha:** define o comportamento **LIFO** (*Last-In, First-Out*) e as operações `push(x)`, `pop()`, `top()` e `vazia()`.
- **Estrutura de dados / Implementação:** podemos implementar esse TAD usando um **vetor** (`int dados[100]; int topo;`) ou uma **lista encadeada** (`No *topo;`).
- **Algoritmo:** o passo a passo da função `push` (alocar nó → ligar `novo->proximo = topo` → atualizar `topo = novo`) ou o algoritmo de inversão de palavra usando a pilha.

---

### Questão 3 `[Básico]`
**Resolução:**
- **Vetor (Array) — Linear:** armazena elementos em posições contíguas de memória, indexados sequencialmente (`0` a `n - 1`). Finalidade: acesso direto por índice em `O(1)` quando o tamanho é conhecido ou varia pouco.
- **Lista encadeada — Linear:** sequência de nós onde cada nó guarda um dado e o endereço do próximo (e/ou anterior). Finalidade: permitir inserções e remoções flexíveis sem realocar todo o bloco em memória.
- **Pilha — Linear:** coleção sequencial restrita pela regra LIFO (entrada e saída apenas pelo topo). Finalidade: controle de chamadas de função, desfazer ações, avaliação de expressões.
- **Fila — Linear:** coleção sequencial restrita pela regra FIFO (entrada no fim, saída no início). Finalidade: filas de atendimento, buffers de impressão, escalonamento de tarefas.
- **Tabela Hash — Associativa:** associa uma **chave** a um índice/posição por meio de uma função de espalhamento (*hash*). Finalidade: buscas, inserções e remoções rápidas em tempo médio `O(1)` por chave.

**Exemplo didático:**
```text
Linear (ordem sequencial):
  Vetor: [10][20][30]        Pilha: topo -> [30] -> [20] -> [10]
  Fila:  inicio -> [10] -> [20] -> [30] <- fim

Associativa (chave -> posição calculada):
  Tabela Hash: h("RG-42") = 3  --->  índice [3]: ("RG-42", "Lucas")
```

---

### Questão 4 `[Básico]`
**Resolução:**
- **Estrutura lógica:** diz respeito às regras de organização e relacionamento entre os elementos vistas por quem usa a estrutura (ex.: na pilha, apenas o topo é acessível; na lista, há um primeiro elemento, um segundo, etc.).
- **Representação física:** diz respeito a *como os bytes estão dispostos na memória RAM* (ex.: endereços contíguos no vetor versus nós espalhados no *heap* conectados por ponteiros).

**Uma pilha implementada com vetor deixa de ser uma pilha?**
**Não.** Enquanto a interface e as operações respeitarem rigorosamente a disciplina **LIFO** (inserir e remover apenas pelo topo), ela continua sendo logicamente uma pilha. O vetor é apenas a representação física escolhida.

**Exemplo didático:**
Uma pilha de pratos pode ser apoiada dentro de um **tubo rígido numerado** (vetor com índice `topo`) ou ser formada por **caixas amarradas por barbantes** indicando qual vem abaixo (lista encadeada). Em ambos os casos, você só coloca e retira pratos pelo topo — logicamente, ambas são pilhas.

---

### Questão 5 `[Intermediário]`
**Resolução:**
- **a) Pilha:** segue o princípio **LIFO** — a última página visitada fica no topo e é a primeira a ser desempilhada quando o usuário clica em "Voltar".
- **b) Fila:** segue o princípio **FIFO** — o primeiro cliente que entra na fila é o primeiro a ser atendido, preservando a ordem justa de chegada.
- **c) Tabela Hash:** permite mapear diretamente a matrícula (chave) para uma posição da tabela, oferecendo busca em tempo médio **O(1)**.
- **d) Lista encadeada:** permite inserir e remover no início em **O(1)** apenas ajustando ponteiros, sem precisar deslocar os demais elementos como ocorreria em um vetor.
- **e) Algoritmo de ordenação (ex.: Merge Sort ou Quick Sort sobre vetor/lista):** reorganiza os números segundo a relação `<=` para produzir a sequência crescente.

**Exemplo didático:**
No navegador web (caso **a**): você visita `Inicio -> Noticias -> Artigo`. A pilha fica `[Inicio, Noticias, Artigo (topo)]`. Ao pressionar **Voltar**, o `pop()` remove `Artigo` e exibe `Noticias`. Já em um caixa de banco (caso **b**), chegam `Joao`, depois `Maria`: `dequeue()` atende `Joao` primeiro.

---

### Questão 6 `[Básico]`
**Resolução:**
A notação **Big O** descreve o limite assintótico superior do crescimento do custo (tempo ou espaço) de um algoritmo quando o tamanho da entrada `n` cresce:

- **`O(1)` — Constante:** o tempo independe de `n`. *Exemplo:* acessar `v[5]` em um vetor ou fazer `push()` em uma pilha encadeada.
- **`O(log n)` — Logarítmica:** o problema é reduzido a uma fração constante (geralmente metade) a cada passo. *Exemplo:* busca binária em um vetor ordenado.
- **`O(n)` — Linear:** o custo cresce proporcionalmente a `n`. *Exemplo:* percorrer uma lista encadeada ou calcular a soma de um vetor.
- **`O(n log n)` — Linearítmica:** típica de algoritmos de divisão e conquista que dividem em `log n` níveis e processam `n` elementos por nível. *Exemplo:* Merge Sort e Heap Sort.
- **`O(n²)` — Quadrática:** comum quando há dois laços aninhados dependentes de `n`. *Exemplo:* Bubble Sort, Selection Sort ou Insertion Sort no pior caso.

**Exemplo didático (comparação para `n = 1.024` operações aproximadas):**
- `O(1)` ≈ `1` passo
- `O(log₂ n)` ≈ `10` passos
- `O(n)` ≈ `1.024` passos
- `O(n log₂ n)` ≈ `10.240` passos
- `O(n²)` ≈ `1.048.576` passos

---

### Questão 7 `[Intermediário]`
**Resolução:**
Da complexidade que cresce mais lentamente para a que cresce mais rapidamente:

`O(1)` < `O(log n)` < `O(n)` < `O(n log n)` < `O(n²)`

**Exemplo didático:**
Testando com `n = 16`:
- `O(1)` → `1`
- `O(log₂ 16)` → `4`
- `O(16)` → `16`
- `O(16 · log₂ 16)` → `16 · 4 = 64`
- `O(16²)` → `256`

A ordem `1 < 4 < 16 < 64 < 256` confirma exatamente a hierarquia assintótica.

---

### Questão 8 `[Intermediário]`
**Resolução:**
1. **Três laços sequenciais:** cada laço custa `O(n)`. Como executam um após o outro, somamos os custos:
   `O(n) + O(n) + O(n) = O(3n) = O(n)`.
2. **Três laços aninhados:** para cada uma das `n` iterações do primeiro laço, o segundo executa `n` vezes, e para cada par `(i, j)`, o terceiro executa `n` vezes. Multiplicamos os custos:
   `n × n × n = n³` → **`O(n³)`**.

**Exemplo didático:**
Para `n = 100`:
```c
// Caso 1: Sequenciais -> 100 + 100 + 100 = 300 execuções -> O(n)
for (int i = 0; i < n; i++) { /* ... */ }
for (int j = 0; j < n; j++) { /* ... */ }
for (int k = 0; k < n; k++) { /* ... */ }

// Caso 2: Aninhados -> 100 * 100 * 100 = 1.000.000 execuções -> O(n^3)
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        for (int k = 0; k < n; k++) { /* ... */ }
```

---

### Questão 9 `[Intermediário]`
**Resolução:**
A complexidade temporal é **`O(n)`**, onde `n` representa o limite superior do laço (`i` varia de `0` até `n - 1`).
- Inicialização `int i = 0`: `1` vez.
- Condição `i < n`: testada `n + 1` vezes (as `n` vezes verdadeiras e a `1` falsa que encerra o laço).
- Corpo `printf("%d ", i);` e incremento `i++`: executam exatamente **`n` vezes** (para `n > 0`).

Logo, o número total de operações é linear em `n` (da forma `a·n + b`), resultando em **`O(n)`**.

**Exemplo didático:**
Se `n = 4`:
- `i = 0`: `0 < 4` (V) → imprime `0`, `i` vira `1`
- `i = 1`: `1 < 4` (V) → imprime `1`, `i` vira `2`
- `i = 2`: `2 < 4` (V) → imprime `2`, `i` vira `3`
- `i = 3`: `3 < 4` (V) → imprime `3`, `i` vira `4`
- `i = 4`: `4 < 4` (F) → sai do laço.
O corpo executou **4 vezes** (`n` vezes) e o teste executou **5 vezes** (`n + 1` vezes).

---

### Questão 10 `[Avançado]`
**Resolução:**
- **Algoritmo 1:** `1` operação constante + `1` percurso de `n` elementos → custo aproximado `T₁(n) = c₁ + n`, portanto **`O(n)`**.
- **Algoritmo 2:** `2` percursos sequenciais de `n` elementos → custo aproximado `T₂(n) = 2n`, portanto também **`O(n)`**.

Ambos pertencem à **mesma classe assintótica `O(n)`**. Na notação Big O, constantes multiplicativas (como o `2` em `2n`) e termos menores (como `c₁`) são desconsiderados porque o objetivo é capturar a **taxa de crescimento** quando `n → ∞`, e não medir segundos exatos de CPU. Na definição formal, `f(n) ∈ O(g(n))` se existem constantes `c > 0` e `n₀` tais que `f(n) <= c · g(n)` para todo `n >= n₀`. Assim, `2n <= 2 · n` já prova que `2n` é `O(n)`. *(Obs.: na prática, se `n` for grande, `2n` pode levar aproximadamente o dobro do tempo de `n`, mas ambos dobram de tempo quando dobramos `n`.)*

**Exemplo didático:**
Se dobrarmos o tamanho do vetor de `n = 1.000` para `n = 2.000`:
- O Algoritmo 1 passa de ~`1.001` passos para ~`2.001` passos (~2x).
- O Algoritmo 2 passa de `2.000` passos para `4.000` passos (2x).
Os dois crescem **linearmente** na mesma proporção ao dobrar `n`, diferenciando-se apenas por um fator constante.

---

# Parte 2 — C, `struct`, ponteiros e gerenciamento de memória

## B. Fundamentos da linguagem C

### Questão 11 `[Básico]`
**Resolução:**
Declara-se a `struct Livro` (usando `typedef` para facilitar o uso do tipo) e em seguida cria-se uma variável preenchendo seus campos (com `snprintf` ou cópia segura para strings e atribuição direta para inteiros).

```c
#include <stdio.h>
#include <string.h>

typedef struct Livro {
    int id;
    char titulo[80];
    char autor[60];
    int ano;
} Livro;
```

**Exemplo didático (criação, atribuição e impressão):**
```c
int main(void) {
    Livro livro;

    livro.id = 101;
    snprintf(livro.titulo, sizeof livro.titulo, "Estruturas de Dados em C");
    snprintf(livro.autor, sizeof livro.autor, "Ana Silva");
    livro.ano = 2024;

    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d\n",
           livro.id, livro.titulo, livro.autor, livro.ano);
    return 0;
}
```

---

### Questão 12 `[Básico]`
**Resolução:**
- `Livro livro;` declara uma **variável do tipo `Livro`**, que reserva memória suficiente para armazenar diretamente todos os campos da estrutura (`id`, `titulo`, `autor`, `ano`).
- `Livro *pLivro;` declara um **ponteiro para `Livro`**, que armazena apenas um **endereço de memória** onde uma `struct Livro` pode estar localizada (ocupando normalmente 4 ou 8 bytes, independentemente do tamanho de `Livro`).

**Exemplo didático:**
```c
Livro livro = {1, "Algoritmos", "Cormen", 2022};
Livro *pLivro = &livro; // pLivro guarda o endereço de 'livro'

printf("Tamanho de livro:  %zu bytes\n", sizeof livro);   // ~148 bytes
printf("Tamanho de pLivro: %zu bytes\n", sizeof pLivro);  // 8 bytes (em 64 bits)
```

---

### Questão 13 `[Intermediário]`
**Resolução:**
- `numero`: variável inteira que armazena diretamente o valor `25`.
- `&numero`: operador "endereço de"; retorna o endereço de memória onde `numero` está armazenado.
- `ponteiro`: variável do tipo `int *` que armazena o endereço de `numero`.
- `*ponteiro`: operador de dereferência; acessa o conteúdo (valor inteiro) armazenado no endereço apontado por `ponteiro`.

Ao executar `*ponteiro = 40;`, o valor no endereço de `numero` é modificado indiretamente, logo **`numero` passa a valer `40`**.

**Exemplo didático:**
Suponha que `numero` esteja no endereço `0x1000`:
```text
Antes de *ponteiro = 40:
  [0x1000] numero = 25          [0x2000] ponteiro = 0x1000

Executa *ponteiro = 40 (vá ao endereço 0x1000 e grave 40):
  [0x1000] numero = 40          [0x2000] ponteiro = 0x1000
```
Imprimir `numero` exibirá `40`.

---

### Questão 14 `[Intermediário]`
**Resolução:**
O campo `proximo` precisa ser `struct No *` (um ponteiro) por dois motivos:
1. **Tamanho finito na compilação:** se um `struct No` contivesse outro `struct No` por valor dentro de si, isso geraria uma definição infinitamente recursiva (`No` dentro de `No` dentro de `No`...), e o compilador não conseguiria calcular `sizeof(No)`. Um ponteiro tem tamanho fixo e conhecido pela arquitetura (ex.: 8 bytes em sistemas 64 bits).
2. **Ligação dinâmica:** nós encadeados são alocados separadamente na memória e ligados pelos seus endereços, além de o último nó precisar apontar para `NULL`.

**Exemplo didático:**
```text
Errado (tamanho infinito):     Correto (aponta para outro nó no heap):
struct No {                    [valor: 10 | proximo: 0x3A0] ---> [valor: 20 | proximo: NULL]
    int valor;
    struct No proximo; // ERRO: tipo incompleto / infinito!
};
```

---

### Questão 15 `[Intermediário]`
**Resolução:**
- O operador **`.`** (ponto) acessa um campo diretamente a partir de uma **variável `struct`**.
- O operador **`->`** (seta) acessa um campo através de um **ponteiro para `struct`**, sendo um atalho para dereferenciar o ponteiro e depois usar o ponto.

Reescrevendo `p->ano = 2026;` com `.`:
```c
(*p).ano = 2026;
```
*(Os parênteses em `(*p)` são obrigatórios porque `.` tem precedência maior que `*`.)*

**Exemplo didático:**
```c
Livro livro;
Livro *p = &livro;

livro.ano = 2020;   // acesso direto pela variável struct
p->ano = 2025;      // acesso via ponteiro usando seta
(*p).ano = 2026;    // equivalente exato a p->ano = 2026

printf("Ano final: %d\n", livro.ano); // Imprime 2026
```

---

### Questão 16 `[Intermediário]`
**Resolução:**
Devemos alocar com `malloc(sizeof *p)`, testar se o retorno é `NULL` antes de usar, atribuir `100` e liberar com `free(p)` ao final.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        return 1;
    }

    *p = 100;
    printf("Valor alocado: %d\n", *p);

    free(p);
    p = NULL; // boa prática para evitar ponteiro pendente
    return 0;
}
```

**Exemplo didático:**
Ao rodar o código acima:
1. `malloc(sizeof *p)` solicita 4 bytes no *heap*.
2. `if (p == NULL)` protege contra falha de memória (evitando *segmentation fault*).
3. `*p = 100` grava `100` no bloco alocado.
4. `free(p)` devolve o bloco ao sistema e `p = NULL` impede acesso acidental posterior.

---

### Questão 17 `[Intermediário]`
**Resolução:**
Há dois problemas no trecho:
1. **Falta de verificação de `malloc`:** se `malloc` retornar `NULL`, `*p = 10;` causará falha de segmentação.
2. ***Use-after-free* (uso após liberação):** `free(p)` libera o bloco de memória, mas na linha seguinte `printf("%d", *p);` ainda tenta ler `*p`.

**O que é *use-after-free*:** é o erro de dereferenciar (ler ou escrever) um ponteiro cuja memória já foi devolvida ao gerenciador por `free()`. Isso gera comportamento indefinido (*undefined behavior*): pode imprimir lixo, valor antigo por coincidência ou travar o programa.

**Código corrigido:**
```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        return 1;
    }

    *p = 10;
    printf("%d\n", *p); // lê ANTES de liberar

    free(p);
    p = NULL;
    return 0;
}
```

**Exemplo didático:**
É como devolver a chave do quarto de hotel na recepção (`free(p)`) e depois tentar entrar no quarto para pegar sua mala (`*p`): o quarto não é mais seu e já pode estar sendo usado por outro hóspede. Sempre use o dado **antes** de chamar `free()`.

---

### Questão 18 `[Intermediário]`
**Resolução:**
- **Vazamento de memória (*memory leak*):** memória é alocada dinamicamente (`malloc`/`calloc`), perde-se toda referência para ela (ou o programa termina o escopo) sem nunca chamar `free()`.
- **Ponteiro pendente (*dangling pointer*):** ponteiro que ainda guarda um endereço de memória que já foi liberada (`free`) ou de variável local cujo escopo já terminou.
- **Acesso inválido à memória:** leitura ou escrita em endereço não permitido ou não inicializado (ex.: dereferenciar `NULL` ou ponteiro não inicializado).
- **Estouro de buffer (*buffer overflow*):** gravar dados além da capacidade alocada de um vetor/array, sobrescrevendo memória adjacente.

**Exemplos didáticos (dois casos práticos):**
```c
// 1. Vazamento de memória (memory leak):
void vaza(void) {
    int *p = malloc(sizeof *p);
    *p = 42;
    return; // p deixa de existir sem free(p)! Os bytes ficam perdidos no heap.
}

// 2. Estouro de buffer (buffer overflow):
void estoura(void) {
    int v[3] = {10, 20, 30};
    v[5] = 99; // índices válidos são apenas 0, 1 e 2! Escreve fora do vetor.
}
```

---

### Questão 19 `[Avançado]`
**Resolução:**
**Não.** Em C, a passagem de parâmetros padrão é **por valor**. Quando chamamos `altera(num)`, a função recebe apenas uma **cópia** do valor de `num` no parâmetro `x`. Alterar `x = 50;` muda somente a variável local da função, deixando `num` intacta no chamador.

Para alterar a variável original, a função deve receber um **ponteiro** (`int *x`) com o endereço da variável e modificar o conteúdo apontado (`*x = 50;`):

```c
void altera(int *x) {
    if (x != NULL) {
        *x = 50;
    }
}
```

**Exemplo didático:**
```c
#include <stdio.h>

void alteraPorValor(int x) { x = 50; }
void alteraPorPonteiro(int *x) { if (x != NULL) *x = 50; }

int main(void) {
    int a = 10;
    alteraPorValor(a);
    printf("Apos alteraPorValor:    %d\n", a); // 10

    alteraPorPonteiro(&a);
    printf("Apos alteraPorPonteiro: %d\n", a); // 50
    return 0;
}
```

---

### Questão 20 `[Avançado]`
**Resolução:**
A função aloca um `int` no *heap*, verifica se `malloc` retornou `NULL`, armazena `valor` e retorna o endereço. Quem chama a função assume a responsabilidade de testar se o retorno é diferente de `NULL` e executar `free()`.

```c
#include <stdio.h>
#include <stdlib.h>

int *criaInteiro(int valor) {
    int *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return NULL;
    }
    *novo = valor;
    return novo;
}
```

**Exemplo didático (chamada segura e liberação):**
```c
int main(void) {
    int *numero = criaInteiro(2026);
    if (numero == NULL) {
        fprintf(stderr, "Falha na alocacao.\n");
        return 1;
    }

    printf("Inteiro criado dinamicamente: %d\n", *numero);

    free(numero);
    numero = NULL;
    return 0;
}
```
Note que retornar o ponteiro de uma variável alocada com `malloc` é seguro porque ela vive no *heap* (não é destruída quando `criaInteiro` termina, ao contrário de uma variável local comum).


---

# Parte 3 — Listas encadeadas

## C. Listas simplesmente, duplamente e circularmente encadeadas

### Questão 21 `[Básico]`
**Resolução:**
Uma **lista encadeada** é uma estrutura linear composta por nós alocados individualmente, em que cada nó armazena um dado e pelo menos um ponteiro indicando o endereço do próximo nó.

Comparação com um vetor:
- **Organização na memória:** o **vetor** ocupa posições contíguas (lado a lado); a **lista** possui nós espalhados em endereços quaisquer do *heap*, ligados por ponteiros.
- **Acesso por posição (`i`):** no **vetor** é direto em `O(1)` (`base + i * tamanho`); na **lista** exige percorrer desde `head`, custando `O(n)`.
- **Inserção no início:** no **vetor** exige deslocar todos os `n` elementos para a direita, custando `O(n)`; na **lista** basta apontar o novo nó para o antigo `head` e atualizar `head`, custando `O(1)`.
- **Alocação dinâmica:** o **vetor** estático tem tamanho fixo (ou exige `realloc`/cópia ao crescer); a **lista** aloca e libera nó a nó sob demanda com `malloc`/`free`, com custo extra de memória para os ponteiros.

**Exemplo didático:**
Imagine 4 vagões de um trem:
- **Vetor:** os vagões são construídos fundidos em uma única peça contínua de 4 lugares. Para engatar um vagão na frente, você teria que empurrar todo mundo uma casa para trás.
- **Lista encadeada:** cada vagão é independente e só tem um engate (`proximo`) apontando para o vagão seguinte. Para colocar um vagão na frente, basta engatá-lo no primeiro atual!

---

### Questão 22 `[Básico]`
**Resolução:**
Em uma lista simplesmente encadeada com os valores `12`, `25`, `38` e `50`, o ponteiro `head` aponta para o primeiro nó (`12`), cada campo `proximo` aponta para o nó seguinte e o último nó (`50`) aponta para `NULL`, indicando o fim da lista.

```text
head
 |
 v
+----+---------+     +----+---------+     +----+---------+     +----+---------+
| 12 | proximo | --> | 25 | proximo | --> | 38 | proximo | --> | 50 | proximo | --> NULL
+----+---------+     +----+---------+     +----+---------+     +----+---------+
```

**Exemplo didático:**
Se o primeiro nó estiver no endereço `0x100`, o segundo em `0x240`, o terceiro em `0x180` e o quarto em `0x420`:
- `head == 0x100`
- Nó `12`: `proximo == 0x240`
- Nó `25`: `proximo == 0x180`
- Nó `38`: `proximo == 0x420`
- Nó `50`: `proximo == NULL`

---

### Questão 23 `[Intermediário]`
**Resolução:**
Lista inicial:
`head -> 10 -> 20 -> 30 -> NULL`

1. **Após inserir `5` no início:** o novo nó (`5`) aponta para o antigo primeiro nó (`10`), e `head` passa a apontar para `5`:
   `head -> 5 -> 10 -> 20 -> 30 -> NULL`
2. **Após inserir `40` no final:** percorre-se até o último nó (`30`), cujo `proximo` (antes `NULL`) passa a apontar para `40`, e `40->proximo` recebe `NULL`:
   `head -> 5 -> 10 -> 20 -> 30 -> 40 -> NULL`

**Exemplo didático (passo a passo dos ponteiros):**
- Inserção de `5` no início (`O(1)`):
  `novo->proximo = head;` (5 aponta para 10)
  `head = novo;` (`head` aponta para 5)
- Inserção de `40` no fim (`O(n)` sem ponteiro `tail`):
  `atual` anda `5 -> 10 -> 20 -> 30` (para quando `atual->proximo == NULL`)
  `atual->proximo = novo;` (30 passa a apontar para 40, que aponta para `NULL`).

---

### Questão 24 `[Intermediário]`
**Resolução:**
- **Papel de `atual`:** é um ponteiro auxiliar (cursor/iterador) que começa apontando para o mesmo nó que `head` e avança de nó em nó (`atual = atual->proximo`) até atingir `NULL`.
- **Por que `head` não é modificado:** `head` é a única referência para o início da lista inteira. Se fizéssemos `head = head->proximo` durante a impressão, ao final do laço `head` valeria `NULL`, perdendo o acesso a todos os nós da lista (causando vazamento de memória).

**Exemplo didático:**
```text
Passo 1: head -> [10] -> [20] -> NULL    (atual aponta para [10]) -> imprime 10
Passo 2: head -> [10] -> [20] -> NULL    (atual aponta para [20]) -> imprime 20
Passo 3: head -> [10] -> [20] -> NULL    (atual == NULL) -> sai do while
```
Ao terminar, `head` continua intacto apontando para `[10]`.

---

### Questão 25 `[Intermediário]`
**Resolução:**
Para uma lista com **5 nós**:
- O **corpo do laço** executa **5 vezes** (uma para cada nó válido).
- A **condição `atual != NULL`** é verificada **6 vezes**:
  - 5 vezes em que resulta verdadeira (nos nós 1, 2, 3, 4 e 5);
  - 1 vez final em que `atual` já vale `NULL` (após avançar do 5º nó), resultando falsa e encerrando o `while`.

**Exemplo didático (rastreamento com nós A, B, C, D, E):**
1. `atual = A` → `atual != NULL` (V, #1) → imprime A → `atual = B`
2. `atual = B` → `atual != NULL` (V, #2) → imprime B → `atual = C`
3. `atual = C` → `atual != NULL` (V, #3) → imprime C → `atual = D`
4. `atual = D` → `atual != NULL` (V, #4) → imprime D → `atual = E`
5. `atual = E` → `atual != NULL` (V, #5) → imprime E → `atual = NULL`
6. `atual = NULL` → `atual != NULL` (F, #6) → encerra.

Total: **5 execuções do corpo** e **6 avaliações da condição**.

---

### Questão 26 `[Intermediário]`
**Resolução:**
Recebemos `No **head` (ponteiro para ponteiro) para conseguir alterar o ponteiro `head` original do chamador, inclusive quando a lista está vazia (`*head == NULL`).

```c
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *proximo;
} No;

int insereInicio(No **head, int valor) {
    if (head == NULL) {
        return 0;
    }

    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0; // falha de alocacao
    }

    novo->valor = valor;
    novo->proximo = *head;
    *head = novo;
    return 1; // sucesso
}
```

**Exemplo didático:**
```c
No *lista = NULL;
insereInicio(&lista, 20); // lista: 20 -> NULL
insereInicio(&lista, 10); // lista: 10 -> 20 -> NULL
```
Como passamos `&lista`, `*head` dentro da função modifica diretamente a variável `lista` do `main()`.

---

### Questão 27 `[Intermediário]`
**Resolução:**
Sem ponteiro para o último nó, tratamos dois casos: lista vazia (`*head == NULL`) e lista não vazia (percorrer até `atual->proximo == NULL`).
- **Complexidade temporal:** **`O(n)`**, pois no caso geral é necessário percorrer todos os `n` nós até encontrar o último. *(Quando a lista está vazia, faz `O(1)`.)*

```c
int insereFinal(No **head, int valor) {
    if (head == NULL) {
        return 0;
    }

    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0;
    }
    novo->valor = valor;
    novo->proximo = NULL;

    if (*head == NULL) {
        *head = novo;
        return 1;
    }

    No *atual = *head;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;
    return 1;
}
```

**Exemplo didático:**
Se `lista` for `10 -> 20 -> NULL` e chamarmos `insereFinal(&lista, 30)`:
1. Aloca `novo` com `valor = 30` e `proximo = NULL`.
2. `*head != NULL`, então `atual` inicia em `10`.
3. `atual->proximo` (20) não é `NULL`, avança para `20`.
4. `atual->proximo` é `NULL`, sai do `while`.
5. `20->proximo` passa a apontar para `30`. Resultado: `10 -> 20 -> 30 -> NULL`.

---

### Questão 28 `[Intermediário]`
**Resolução:**
- **Complexidade temporal:** **`O(n)`**, pois é preciso visitar cada um dos `n` nós exatamente uma vez.
- **Complexidade espacial auxiliar:** **`O(1)`**, pois usamos apenas duas variáveis locais (`contador` e `atual`), independentemente de `n`.

```c
int contaNos(const No *head) {
    int contador = 0;
    const No *atual = head;

    while (atual != NULL) {
        contador++;
        atual = atual->proximo;
    }

    return contador;
}
```

**Exemplo didático:**
Para `head -> 7 -> 14 -> 21 -> NULL`:
- `atual = 7`: `contador = 1`
- `atual = 14`: `contador = 2`
- `atual = 21`: `contador = 3`
- `atual = NULL`: encerra e retorna `3`.
Note que o parâmetro usa `const No *head` porque a função apenas lê a lista, não a modifica.

---

### Questão 29 `[Avançado]`
**Resolução:**
- **Melhor caso:** **`O(1)`** — o valor procurado está logo no **primeiro nó** (`head`) ou a lista está vazia (`head == NULL`).
- **Pior caso:** **`O(n)`** — o valor está no **último nó** ou **não existe** na lista, obrigando a percorrer todos os `n` nós até `NULL`.

```c
No *buscaValor(No *head, int alvo) {
    No *atual = head;
    while (atual != NULL) {
        if (atual->valor == alvo) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}
```

**Exemplo didático:**
Na lista `head -> 10 -> 25 -> 40 -> 55 -> NULL`:
- `buscaValor(head, 10)` encontra na 1ª comparação (**melhor caso**, 1 passo).
- `buscaValor(head, 99)` verifica 10, 25, 40, 55 e chega em `NULL`, retornando `NULL` (**pior caso**, 4 passos).

---

### Questão 30 `[Avançado]`
**Resolução:**
A remoção trata todos os casos solicitados:
1. Ponteiro inválido (`head == NULL`) ou lista vazia (`*head == NULL`) → retorna `0`.
2. Valor no primeiro nó → atualiza `*head` para `atual->proximo` e libera `atual`.
3. Valor no meio ou no último nó → mantém um ponteiro `anterior` para religar `anterior->proximo = atual->proximo` antes de liberar `atual`.
4. Valor inexistente → chega ao fim sem alterar a lista e retorna `0`.

```c
int removeValor(No **head, int alvo) {
    if (head == NULL || *head == NULL) {
        return 0; // ponteiro invalido ou lista vazia
    }

    No *atual = *head;
    No *anterior = NULL;

    while (atual != NULL && atual->valor != alvo) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        return 0; // valor inexistente
    }

    if (anterior == NULL) {
        // valor no primeiro no
        *head = atual->proximo;
    } else {
        // valor no meio ou no ultimo no
        anterior->proximo = atual->proximo;
    }

    free(atual);
    return 1; // removido com sucesso
}
```

**Exemplo didático (rastreamento dos 4 cenários sobre `10 -> 20 -> 30 -> NULL`):**
- Remover `10` (primeiro): `anterior == NULL` → `*head` vai para `20`, `free(10)`. Lista: `20 -> 30 -> NULL`.
- Remover `20` (meio, considerando lista original): `anterior = 10`, `atual = 20` → `10->proximo = 30`, `free(20)`. Lista: `10 -> 30 -> NULL`.
- Remover `30` (último): `anterior = 20`, `atual = 30` → `20->proximo = NULL`, `free(30)`. Lista: `10 -> 20 -> NULL`.
- Remover `99` (inexistente): `atual` chega a `NULL` → retorna `0` sem nada alterar.

---

### Questão 31 `[Intermediário]`
**Resolução:**
- **Lista simplesmente encadeada:** cada nó possui apenas o ponteiro `proximo` (percurso em sentido único: do início ao fim).
- **Lista duplamente encadeada:** cada nó possui `anterior` e `proximo` (percurso bidirecional).

**Vantagens de manter `anterior`:**
- Permite percorrer a lista de trás para frente (`fim -> inicio`).
- Se já temos o ponteiro direto para um nó `x`, conseguimos removê-lo em **`O(1)`** (`x->anterior->proximo = x->proximo; x->proximo->anterior = x->anterior;`) sem precisar buscar o nó anterior desde `head`.

**Custos adicionais:**
- Maior consumo de memória (1 ponteiro extra por nó).
- Inserções e remoções ficam mais complexas e propensas a erros, pois exigem atualizar até 4 ligações (`anterior` e `proximo` dos vizinhos).

**Exemplo didático:**
```text
Simples:  [10 | prox] --> [20 | prox] --> [30 | NULL]
Dupla:    NULL <-- [ant | 10 | prox] <==> [ant | 20 | prox] <==> [ant | 30 | prox] --> NULL
```
Para remover o nó `20` tendo apenas seu endereço: na simples você precisa voltar ao `head` para achar quem aponta para `20`; na dupla você olha diretamente `20->anterior` (`10`) e `20->proximo` (`30`).

---

### Questão 32 `[Avançado]`
**Resolução:**
Em uma lista circular simplesmente encadeada, **não há `NULL` no final**: o último nó fecha o ciclo apontando de volta para o primeiro nó. Por isso, quando mantemos o ponteiro `ultimo`, o primeiro nó é imediatamente acessível em `O(1)` por **`ultimo->proximo`** (e o próprio último nó também está em `O(1)`!).

Para percorrer sem laço infinito:
1. Tratar antes o caso de lista vazia (`if (ultimo == NULL) return;`).
2. Definir `No *inicio = ultimo->proximo;` e `No *atual = inicio;`.
3. Usar um laço `do { ... atual = atual->proximo; } while (atual != inicio);`, que garante visitar o primeiro nó (inclusive quando há apenas 1 nó, em que `ultimo->proximo == ultimo`) e para exatamente ao completar uma volta.

**Exemplo didático:**
```c
void mostraCircular(const No *ultimo) {
    if (ultimo == NULL) {
        printf("Lista vazia.\n");
        return;
    }

    const No *inicio = ultimo->proximo;
    const No *atual = inicio;

    do {
        printf("%d ", atual->valor);
        atual = atual->proximo;
    } while (atual != inicio);
    printf("\n");
}
```
Se a lista tem `[10] -> [20] -> [30]` (com `ultimo` em `30` e `30->proximo == 10`):
- `inicio = 10`, `atual = 10`
- Imprime `10`, avança para `20` (`20 != 10`)
- Imprime `20`, avança para `30` (`30 != 10`)
- Imprime `30`, avança para `10` (`10 == inicio`) → para!

---

# Parte 4 — Pilhas (Stacks)

## D. LIFO, PUSH, POP e TOP/PEEK

### Questão 33 `[Básico]`
**Resolução:**
- **LIFO (*Last-In, First-Out*):** "último a entrar, primeiro a sair". É a regra que define uma pilha: todas as inserções e remoções acontecem na mesma extremidade, chamada **topo**.
- **PUSH:** insere um novo elemento no topo da pilha.
- **POP:** remove (e geralmente retorna) o elemento que está no topo da pilha.
- **TOP / PEEK:** apenas consulta/lê o elemento do topo **sem removê-lo** nem alterar a pilha.

**Exemplo didático:**
Pense em uma **pilha de livros** sobre a mesa:
- `PUSH("C")`: coloca o livro "C" em cima dos demais.
- `TOP()`: apenas lê a capa do livro de cima ("C") sem tirá-lo da pilha.
- `POP()`: retira o livro "C" de cima, revelando o livro que estava logo abaixo dele.

---

### Questão 34 `[Básico]`
**Resolução:**
Estado da pilha (do topo para a base) após cada `PUSH`:

1. `PUSH(A)`:
   `topo -> [A]`
2. `PUSH(B)`:
   `topo -> [B] -> [A]`
3. `PUSH(C)`:
   `topo -> [C] -> [B] -> [A]`
4. `PUSH(D)`:
   `topo -> [D] -> [C] -> [B] -> [A]`

**Ordem de remoção (POP):** **`D`, `C`, `B`, `A`** (exatamente a ordem inversa à de inserção).

**Exemplo didático:**
```text
Inserção:        A -> B -> C -> D
Remoção (LIFO):  D -> C -> B -> A
```
O último caractere a entrar (`D`) ficou no topo, sendo portanto o primeiro a sair.

---

### Questão 35 `[Intermediário]`
**Resolução:**
Rastreando operação por operação:
1. `PUSH(10)` → pilha: `[10]` (topo = 10)
2. `PUSH(20)` → pilha: `[20, 10]` (topo = 20)
3. `POP()` → remove e retorna **`20`** → pilha: `[10]`
4. `PUSH(30)` → pilha: `[30, 10]` (topo = 30)
5. `PUSH(40)` → pilha: `[40, 30, 10]` (topo = 40)
6. `POP()` → remove e retorna **`40`** → pilha: `[30, 10]`
7. `TOP()` → consulta e retorna **`30`** (sem remover) → pilha: `[30, 10]`

Respostas:
- **a) Valores retornados por cada POP:** primeiro POP retorna **`20`**; segundo POP retorna **`40`**.
- **b) Valor retornado por TOP:** **`30`**.
- **c) Conteúdo final (do topo para a base):** **`30 -> 10`** (30 no topo, 10 na base).
- **d) Quantidade final de elementos:** **`2`**.

**Exemplo didático:**
```text
Estado visual passo a passo (topo em cima):
PUSH(10)  PUSH(20)  POP()->20  PUSH(30)  PUSH(40)  POP()->40  TOP()->30
                                 | 40 |
            | 20 |               | 30 |    | 30 |     | 30 |     | 30 |
  | 10 |    | 10 |    | 10 |     | 10 |    | 10 |     | 10 |     | 10 |
```

---

### Questão 36 `[Intermediário]`
**Resolução:**
Em uma pilha encadeada, o ponteiro `topo` aponta diretamente para o primeiro nó da lista:
- Para **inserir (`PUSH`)** no topo: alocamos o nó, fazemos `novo->proximo = topo` e `topo = novo` — apenas 2 atribuições de ponteiro (**`O(1)`**).
- Para **remover (`POP`)** no topo: salvamos `topo`, fazemos `topo = topo->proximo` e liberamos o nó salvo — também constante (**`O(1)`**).

Se a inserção (ou remoção) fosse feita no **final** de uma lista sem ponteiro para o último nó, seria necessário percorrer todos os `n` nós desde o início até achar o fim (ou o penúltimo nó, na remoção), degradando o custo para **`O(n)`**.

**Exemplo didático:**
Com 1.000.000 de elementos na pilha:
- `PUSH`/`POP` no início (`topo`): sempre **~3 instruções** (`O(1)`).
- `PUSH`/`POP` no fim sem ponteiro final: exige atravessar **1.000.000 de nós** a cada operação (`O(n)`).

---

### Questão 37 `[Intermediário]`
**Resolução:**
Uma pilha inicialmente vazia deve ter `topo = NULL` e `qtd = 0`. Podemos fornecer uma função `inicializaPilha(Pilha *p)` (para pilha já alocada) ou `criaPilha(void)` (alocada dinamicamente).

```c
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *proximo;
} No;

typedef struct Pilha {
    No *topo;
    int qtd;
} Pilha;

void inicializaPilha(Pilha *p) {
    if (p == NULL) {
        return;
    }
    p->topo = NULL;
    p->qtd = 0;
}
```

**Exemplo didático:**
```c
int main(void) {
    Pilha p;
    inicializaPilha(&p);
    // Agora e seguro testar p.topo == NULL e p.qtd == 0
    // Sem inicializar, p.topo conteria lixo de memoria!
    return 0;
}
```

---

### Questão 38 `[Intermediário]`
**Resolução:**
A função `push` verifica se `p` é válido antes de tudo, tenta alocar o novo nó e só altera `p->topo` e `p->qtd` após confirmar que `malloc` teve sucesso (evitando corromper a pilha em caso de falta de memória).

```c
int push(Pilha *p, int valor) {
    if (p == NULL) {
        return 0; // ponteiro de pilha invalido
    }

    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0; // falha de alocacao
    }

    novo->valor = valor;
    novo->proximo = p->topo;
    p->topo = novo;
    p->qtd++;
    return 1; // sucesso
}
```

**Exemplo didático:**
Estado antes de `push(&p, 30)`: `p.topo -> [20] -> [10] -> NULL`, `p.qtd = 2`.
1. Aloca `novo` com `valor = 30`.
2. `novo->proximo = p->topo` (`30` aponta para `20`).
3. `p->topo = novo` (`topo` passa a apontar para `30`).
4. `p->qtd++` (`qtd` vira `3`).

---

### Questão 39 `[Intermediário]`
**Resolução:**
```c
int pop(Pilha *p, int *valorRemovido) {
    if (p == NULL || p->topo == NULL) {
        return 0; // pilha invalida ou vazia
    }

    No *removido = p->topo;
    if (valorRemovido != NULL) {
        *valorRemovido = removido->valor;
    }

    p->topo = removido->proximo;
    p->qtd--;
    free(removido);
    return 1; // sucesso
}
```
**Por que guardar o endereço do nó antes de alterar `p->topo`?**
Porque `p->topo` é a única variável que guarda o endereço do nó no topo. Se fizéssemos `p->topo = p->topo->proximo;` antes de salvar `removido`, perderíamos para sempre a referência ao nó antigo e **não conseguiríamos executar `free()`** nele, causando vazamento de memória (*memory leak*).

**Exemplo didático:**
```c
int x;
if (pop(&p, &x)) {
    printf("Removido do topo: %d\n", x);
} else {
    printf("Nao foi possivel remover: pilha vazia.\n");
}
```

---

### Questão 40 `[Avançado]`
**Resolução:**
- **Estratégia (a) — Retornar `No *` sem liberar:**
  - *Quando é conveniente:* quando o nó contém vários campos grandes (ex.: `Livro` ou `Cliente`), ou quando o nó será **transferido** diretamente para outra estrutura (como uma pilha de histórico ou outra lista) sem precisar copiar dados nem realocar memória.
  - *Quem libera a memória:* **o chamador** (quem recebeu o ponteiro retornado) torna-se o dono do bloco e deve chamar `free(no)` após usá-lo.
- **Estratégia (b) — Copiar o valor para parâmetro de saída e liberar dentro do `pop`:**
  - *Quando é conveniente:* quando o dado é pequeno (como `int`) ou quando queremos encapsular totalmente a gestão de memória dentro da pilha, impedindo que o chamador esqueça de dar `free()`.

**Exemplo didático:**
```c
// Estrategia (a): transferencia / dados complexos
No *n = popNo(&pilha);
if (n != NULL) {
    processa(n);
    free(n); // responsabilidade do chamador!
}

// Estrategia (b): apenas o valor inteiro interessa
int v;
if (popValor(&pilha, &v)) {
    printf("%d\n", v); // nao precisa dar free() aqui; popValor ja liberou
}
```

---

### Questão 41 `[Intermediário]`
**Resolução:**
Se a pilha possui **3 elementos** e sofre **4 operações `POP`**:
- As **3 primeiras** remoções são bem-sucedidas (removendo todos os elementos e deixando `topo == NULL`, `qtd == 0`).
- A **4ª remoção** encontra a pilha vazia (*stack underflow*). Ela **não pode** tentar acessar `p->topo->valor` nem `p->topo->proximo` (pois `p->topo` é `NULL`, o que causaria falha de segmentação). Deve verificar `if (p->topo == NULL)` e retornar um código de erro/falha (`0`, `false` ou `NULL`) de forma segura, mantendo `qtd == 0`.

**Exemplo didático:**
Pilha inicial: `topo -> [30] -> [20] -> [10] -> NULL` (`qtd = 3`).
- `POP #1` → sucesso, remove `30` (`qtd = 2`)
- `POP #2` → sucesso, remove `20` (`qtd = 1`)
- `POP #3` → sucesso, remove `10` (`topo = NULL`, `qtd = 0`)
- `POP #4` → falha controlada (`topo == NULL`), retorna `0` e avisa "Pilha vazia!".

---

### Questão 42 `[Avançado]`
**Resolução:**
Para inverter a palavra `DADOS` usando uma pilha, empilhamos cada caractere da esquerda para a direita e depois desempilhamos todos até a pilha esvaziar:
- **Ordem de PUSH:** `D`, `A`, `D`, `O`, `S`
- **Ordem de POP:** `S`, `O`, `D`, `A`, `D`
- **Resultado final:** **`SODAD`**

**Exemplo didático (rastreamento):**
```text
PUSH('D') -> pilha: [D]
PUSH('A') -> pilha: [A, D]
PUSH('D') -> pilha: [D, A, D]
PUSH('O') -> pilha: [O, D, A, D]
PUSH('S') -> pilha: [S, O, D, A, D]  (topo = 'S')

POP() -> 'S' | POP() -> 'O' | POP() -> 'D' | POP() -> 'A' | POP() -> 'D'
String invertida montada: "SODAD"
```

---

### Questão 43 `[Avançado]`
**Resolução:**
**Como a pilha resolve o problema:**
Um delimitador que abre mais recentemente (`(`, `[`, `{`) precisa ser fechado primeiro antes dos anteriores — comportamento exato **LIFO**.
1. Percorremos a string caractere por caractere:
   - Se for abertura (`(`, `[` ou `{`), fazemos `PUSH`.
   - Se for fechamento (`)`, `]` ou `}`): se a pilha estiver vazia, já está desbalanceado; caso contrário, fazemos `POP` e verificamos se forma o par correspondente (`()`, `[]`, `{}`). Se não formar, está desbalanceado.
2. Ao fim da string, a expressão só é balanceada se a **pilha estiver vazia** (sem aberturas sobrando).
- **Complexidade:** tempo **`O(n)`** e espaço auxiliar **`O(n)`** no pior caso (quando todos os `n` caracteres são de abertura, ex.: `"((("`).

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct NoChar {
    char c;
    struct NoChar *prox;
} NoChar;

static int pushChar(NoChar **topo, char c) {
    NoChar *n = malloc(sizeof *n);
    if (n == NULL) return 0;
    n->c = c;
    n->prox = *topo;
    *topo = n;
    return 1;
}

static int popChar(NoChar **topo, char *out) {
    if (*topo == NULL) return 0;
    NoChar *rem = *topo;
    *out = rem->c;
    *topo = rem->prox;
    free(rem);
    return 1;
}

static void limpaPilhaChar(NoChar **topo) {
    char lixo;
    while (popChar(topo, &lixo)) {}
}

static int combina(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

int estaBalanceado(const char *expr) {
    if (expr == NULL) return 0;
    NoChar *topo = NULL;

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            if (!pushChar(&topo, ch)) {
                limpaPilhaChar(&topo);
                return 0;
            }
        } else if (ch == ')' || ch == ']' || ch == '}') {
            char aberto;
            if (!popChar(&topo, &aberto) || !combina(aberto, ch)) {
                limpaPilhaChar(&topo);
                return 0;
            }
        }
    }

    int ok = (topo == NULL);
    limpaPilhaChar(&topo);
    return ok;
}
```

**Exemplo didático (rastreamento dos 4 casos):**
- `{[()]}` → push `{`, `[`, `(` → vê `)` casa com `(` → vê `]` casa com `[` → vê `}` casa com `{` → pilha vazia → **balanceado (1)**.
- `{[(])}` → push `{`, `[`, `(` → vê `]` faz pop `(`, mas `(` não combina com `]` → **não balanceado (0)**.
- `((()))` → 3 pushes `(`, 3 pops casando `)` → pilha vazia → **balanceado (1)**.
- `(()` → push `(`, `(`, pop `(` ao ver `)` → fim da string, mas sobrou `(` na pilha → **não balanceado (0)**.


---

# Parte 5 — Filas (Queues)

## E. FIFO, ENQUEUE, DEQUEUE e fila circular

### Questão 44 `[Básico]`
**Resolução:**
**FIFO (*First-In, First-Out*)** significa "o primeiro a entrar é o primeiro a sair". Em uma fila de atendimento, quem chega antes posiciona-se mais próximo do início e deve ser atendido antes de quem chegou depois, garantindo justiça por ordem de chegada.

**Exemplo didático:**
Em uma padaria:
1. Chega `João` (1º), depois `Maria` (2ª), depois `Pedro` (3º).
2. O balcão atende `João`, em seguida `Maria`, e por último `Pedro`.
Ninguém que chegou por último passa na frente (diferente da pilha LIFO).

---

### Questão 45 `[Básico]`
**Resolução:**
- **ENQUEUE (enfileirar):** operação de **inserção** de um novo elemento; ocorre sempre no **fim** (*rear/tail*) da fila.
- **DEQUEUE (desenfileirar):** operação de **remoção** de um elemento; ocorre sempre no **início** (*front/head*) da fila.

**Exemplo didático:**
```text
DEQUEUE (sai daqui)  <--  [inicio]  [elem 1] -> [elem 2] -> [elem 3]  [fim]  <--  ENQUEUE (entra aqui)
```

---

### Questão 46 `[Intermediário]`
**Resolução:**
Estado da fila após cada operação:

1. `ENQUEUE(Ana)`:
   `inicio -> [Ana] <- fim`
2. `ENQUEUE(Beto)`:
   `inicio -> [Ana] -> [Beto] <- fim`
3. `ENQUEUE(Caio)`:
   `inicio -> [Ana] -> [Beto] -> [Caio] <- fim`
4. `ENQUEUE(Dora)`:
   `inicio -> [Ana] -> [Beto] -> [Caio] -> [Dora] <- fim`
5. `DEQUEUE()` (remove `Ana`):
   `inicio -> [Beto] -> [Caio] -> [Dora] <- fim`
6. `DEQUEUE()` (remove `Beto`):
   `inicio -> [Caio] -> [Dora] <- fim`
7. `ENQUEUE(Eva)`:
   `inicio -> [Caio] -> [Dora] -> [Eva] <- fim`

Ao final: **`inicio`** aponta para **`Caio`** e **`fim`** aponta para **`Eva`**.

**Exemplo didático:**
Se `qtd` for mantida, a contagem evolui assim: `0 -> 1 -> 2 -> 3 -> 4 -> 3 -> 2 -> 3`. Os dois primeiros que chegaram (`Ana` e `Beto`) foram atendidos primeiro, e `Eva` entrou atrás de `Dora`.

---

### Questão 47 `[Intermediário]`
**Resolução:**
Partindo de `inicio -> A -> B -> C -> NULL`, com `fim` em `C` e `qtd = 3`:
1. **Após remover `A`:**
   - `inicio` passa para `B`;
   - `fim` continua apontando para `C`;
   - `qtd` passa para `2`.
2. **Após remover `B`:**
   - `inicio` passa para `C`;
   - `fim` continua apontando para `C` (ambos apontam para o único nó restante);
   - `qtd` passa para `1`.
3. **Após remover `C` (último elemento):**
   - `inicio` torna-se `NULL`;
   - **`fim` também deve ser atualizado para `NULL`** (se esquecermos isso, `fim` vira um ponteiro pendente apontando para memória liberada!);
   - `qtd` passa para `0`.

**Exemplo didático:**
```text
Estado 0: inicio -> [A] -> [B] -> [C] -> NULL     (fim = C, qtd = 3)
Remove A: inicio -> [B] -> [C] -> NULL            (fim = C, qtd = 2)
Remove B: inicio -> [C] -> NULL                   (fim = C, qtd = 1)
Remove C: inicio = NULL, fim = NULL               (qtd = 0)
```

---

### Questão 48 `[Intermediário]`
**Resolução:**
- **Sem ponteiro `fim`:** como `ENQUEUE` insere no final, a função precisa começar em `inicio` e percorrer todos os `n` nós até achar o último (`atual->proximo == NULL`) antes de ligar o novo nó — custo **`O(n)`**.
- **Com ponteiros `inicio` e `fim`:** já temos o endereço exato do último nó em `f->fim`. Basta fazer `f->fim->proximo = novo; f->fim = novo;` — um número constante de operações (**`O(1)`**).

**Exemplo didático:**
Imagine uma fila de 50.000 pessoas:
- Sem placa indicando onde está o último (`fim`): um recém-chegado tem que andar do começo até a 50.000ª pessoa para saber onde entrar (`O(n)`).
- Com um fiscal segurando uma placa no último da fila (`fim`): o recém-chegado vai direto para trás dele em 1 passo (`O(1)`).

---

### Questão 49 `[Intermediário]`
**Resolução:**
```c
typedef struct Cliente {
    char nome[60];
    int ficha;
    char tipoAtendimento[30];
    struct Cliente *proximo;
} Cliente;

typedef struct Fila {
    Cliente *inicio;
    Cliente *fim;
    int qtd;
} Fila;

void inicializaFila(Fila *f) {
    if (f == NULL) return;
    f->inicio = NULL;
    f->fim = NULL;
    f->qtd = 0;
}
```

**Exemplo didático:**
```c
Fila caixa;
inicializaFila(&caixa);
// caixa.inicio == NULL, caixa.fim == NULL, caixa.qtd == 0
```

---

### Questão 50 `[Avançado]`
**Resolução:**
```c
int enfileirar(Fila *f, Cliente *novo) {
    if (f == NULL || novo == NULL) {
        return 0; // ponteiro invalido
    }

    novo->proximo = NULL;

    if (f->inicio == NULL) {
        // fila estava vazia: novo no e inicio e fim
        f->inicio = novo;
    } else {
        // fila nao vazia: antigo ultimo aponta para novo
        f->fim->proximo = novo;
    }

    f->fim = novo;
    f->qtd++;
    return 1;
}
```

**Exemplo didático:**
- **Caso 1 (fila vazia):** `f->inicio == NULL`. Após `enfileirar(&f, c1)`, tanto `f->inicio` quanto `f->fim` apontam para `c1`, `c1->proximo` vale `NULL` e `f->qtd` passa a `1`.
- **Caso 2 (fila não vazia):** `f->fim` apontava para `c1`. Após `enfileirar(&f, c2)`, `c1->proximo` passa a apontar para `c2`, `f->fim` passa a apontar para `c2`, `c2->proximo` vale `NULL` e `f->qtd` passa a `2`.

---

### Questão 51 `[Avançado]`
**Resolução:**
```c
Cliente *desenfileirar(Fila *f) {
    if (f == NULL || f->inicio == NULL) {
        return NULL; // fila invalida ou vazia
    }

    Cliente *removido = f->inicio;
    f->inicio = removido->proximo;
    removido->proximo = NULL; // desconecta o no da fila
    f->qtd--;

    if (f->inicio == NULL) {
        // a remocao deixou a fila vazia
        f->fim = NULL;
    }

    return removido;
}
```

**Exemplo didático:**
Se a fila possui apenas `[Maria]` (`inicio == Maria`, `fim == Maria`, `qtd == 1`):
1. `removido = Maria`.
2. `f->inicio = Maria->proximo` (vira `NULL`).
3. `removido->proximo = NULL`.
4. `f->qtd--` (vira `0`).
5. Como `f->inicio == NULL`, `f->fim` também recebe `NULL`.
6. Retorna `Maria` para o chamador usar e depois dar `free(Maria)`.

---

### Questão 52 `[Intermediário]`
**Resolução:**
- **Remover da fila (`desenfileirar`):** apenas **desconecta** o nó da estrutura encadeada (atualizando `inicio`, `fim` e `qtd`) e devolve seu endereço. O bloco continua válido na memória para ser lido/processado.
- **Liberar a memória (`free`):** devolve o bloco de memória do nó ao gerenciador do sistema. Após `free()`, o ponteiro não pode mais ser acessado.

**Exemplo didático (sequência segura):**
```c
Cliente *atendido = desenfileirar(&fila);
if (atendido != NULL) {
    // 1. Processa os dados enquanto a memoria ainda e valida
    printf("Atendendo ficha #%d: %s\n", atendido->ficha, atendido->nome);

    // 2. Libera somente apos terminar o uso
    free(atendido);
    atendido = NULL;
}
```
Se `desenfileirar` já desse `free` internamente antes de retornar o ponteiro, ou se déssemos `free(atendido)` antes do `printf`, haveria erro grave (*use-after-free*).

---

### Questão 53 `[Avançado]`
**Resolução:**
Em uma fila circular baseada em vetor de capacidade `C = 5` (índices `0, 1, 2, 3, 4`), o avanço circular usa o resto da divisão (`% C`):
```c
fim = (fim + 1) % capacidade;
```
Com `fim = 1` e `capacidade = 5`:
`(1 + 1) % 5 = 2 % 5 = 2`.
Portanto, o próximo elemento deve ser inserido no índice **`2`** (desde que a fila não esteja cheia; com os índices `3, 4, 0, 1` ocupados, há 4 elementos, então se o controle de cheia for feito por contador `qtd < 5`, o índice `2` recebe o 5º elemento; caso a implementação use a convenção de reservar 1 posição vazia para diferenciar cheia de vazia sem contador, a fila de capacidade física 5 comportaria 4 elementos e acusaria cheia).

**Exemplo didático (visualização circular):**
```text
Índices:   [ 0 ]  [ 1 ]  [ 2 ]  [ 3 ]  [ 4 ]
Conteúdo:  [ X ]  [ X ]  [livre] [ X ]  [ X ]
                   fim           inicio
Próximo fim = (1 + 1) % 5 = 2 -> ocupa o índice [2].
Se fim estivesse em 4: (4 + 1) % 5 = 0 -> daria a volta para o início do vetor!
```

---

### Questão 54 `[Avançado]`
**Resolução:**
| Critério | Fila Encadeada | Fila Circular com Vetor |
|---|---|---|
| **Limite de capacidade** | Dinâmico (cresce até o limite de memória RAM) | Fixo na criação (ou exige `realloc` + cópia) |
| **Uso de memória** | Aloca cada nó + ponteiro `proximo` extra por elemento | Contígua; sem ponteiros por nó, mas pode desperdiçar posições ociosas se subutilizada |
| **Custo de ENQUEUE/DEQUEUE** | `O(1)` (com `inicio` e `fim`), com pequena sobrecarga de `malloc`/`free` | `O(1)` puro (apenas aritmética modular e escrita em índice) |
| **Quando está cheia** | Só falha se faltar memória do sistema (`malloc == NULL`) | Recusa inserção (retorna erro) ou exige redimensionamento manual |

**Exemplo didático:**
- Em um **sistema embarcado de áudio** com buffer fixo de 1024 amostras, a **fila circular com vetor** é ideal: zero `malloc`/`free` em tempo real e excelente localidade de cache.
- Em um **servidor de fila de impressão** sem limite conhecido de documentos, a **fila encadeada** evita rejeitar pedidos quando o volume cresce além do esperado.

---

# Parte 6 — Tabelas Hash

## F. Função Hash, colisões e resolução

### Questão 55 `[Básico]`
**Resolução:**
- **Objetivo da tabela Hash:** armazenar e recuperar registros rapidamente (em tempo médio **`O(1)`**) associando diretamente uma chave a uma posição de um vetor interno.
- **Chave (`k`):** identificador único do registro (ex.: matrícula, CPF, código).
- **Função Hash (`h(k)`):** algoritmo determinístico que transforma a chave em um número inteiro dentro dos limites válidos da tabela (`0` a `m - 1`).
- **Índice calculado:** posição do vetor onde o registro será inserido ou buscado.

**Exemplo didático:**
Em vez de procurar a matrícula `2026045` comparando um aluno por vez numa lista, calculamos `h(2026045) = 2026045 % 100 = 45` e vamos direto à gaveta `45` da tabela.

---

### Questão 56 `[Básico]`
**Resolução:**
Aplicando `h(k) = k mod 10`:
- `h(23) = 23 % 10 =` **`3`**
- `h(40) = 40 % 10 =` **`0`**
- `h(57) = 57 % 10 =` **`7`**
- `h(81) = 81 % 10 =` **`1`**
- `h(99) = 99 % 10 =` **`9`**

**Exemplo didático:**
```text
Índice:  [ 0 ]  [ 1 ]  [ 2 ]  [ 3 ]  [ 4 ]  [ 5 ]  [ 6 ]  [ 7 ]  [ 8 ]  [ 9 ]
Chave:   [ 40]  [ 81]  [   ]  [ 23]  [   ]  [   ]  [   ]  [ 57]  [   ]  [ 99]
```
*(Em base 10, `k % 10` equivale exatamente ao último dígito do número.)*

---

### Questão 57 `[Intermediário]`
**Resolução:**
- **Quais chaves colidem?** **Nenhuma.** Os cinco índices calculados (`3`, `0`, `7`, `1` e `9`) são todos distintos, então cada chave ocupa uma posição diferente.
- **O que é uma colisão?** Ocorre quando duas ou mais chaves distintas (`k₁ != k₂`) são mapeadas pela função Hash para o **mesmo índice** (`h(k₁) == h(k₂)`).

**Exemplo didático:**
Se inseríssemos agora a chave **`33`** nessa mesma tabela:
`h(33) = 33 % 10 = 3`.
Como o índice `3` já está ocupado pela chave `23`, temos uma **colisão** entre `23` e `33` (`23 != 33`, mas `h(23) == h(33) == 3`).

---

### Questão 58 `[Intermediário]`
**Resolução:**
Calculando `h(k) = k % 7` (`m = 7`):
- `h(10) = 10 % 7 = 3`
- `h(17) = 17 % 7 = 3`
- `h(24) = 24 % 7 = 3`
- `h(31) = 31 % 7 = 3`
- `h(12) = 12 % 7 = 5`

Com **encadeamento separado**, cada posição da tabela aponta para uma lista encadeada contendo todas as chaves que caíram naquele índice (inserindo no fim para preservar a ordem de chegada, ou no início em `O(1)`):

```text
[0] -> NULL
[1] -> NULL
[2] -> NULL
[3] -> [10] -> [17] -> [24] -> [31] -> NULL
[4] -> NULL
[5] -> [12] -> NULL
[6] -> NULL
```

**Exemplo didático:**
Na busca por `24`, calculamos `24 % 7 = 3`, vamos direto ao índice `[3]` e percorremos apenas a pequena lista `10 -> 17 -> 24` (encontrando na 3ª comparação, sem olhar `[5]` nem as outras posições).

---

### Questão 59 `[Intermediário]`
**Resolução:**
Na **sondagem linear**, se a posição `h(k)` estiver ocupada, testamos `(h(k) + i) % 7` para `i = 0, 1, 2, ...` até encontrar uma posição livre:

1. **Inserir `10`:** `10 % 7 = 3`. Examina: `[3]` (livre) → **posição final: `3`**.
2. **Inserir `17`:** `17 % 7 = 3`. Examina: `[3]` (ocupada por 10), `[4]` (livre) → **posição final: `4`**.
3. **Inserir `24`:** `24 % 7 = 3`. Examina: `[3]` (10), `[4]` (17), `[5]` (livre) → **posição final: `5`**.
4. **Inserir `31`:** `31 % 7 = 3`. Examina: `[3]` (10), `[4]` (17), `[5]` (24), `[6]` (livre) → **posição final: `6`**.

Estado final do vetor:
```text
Índice:  [ 0 ]  [ 1 ]  [ 2 ]  [ 3 ]  [ 4 ]  [ 5 ]  [ 6 ]
Valor:   [   ]  [   ]  [   ]  [ 10]  [ 17]  [ 24]  [ 31]
```

**Exemplo didático:**
Repare que as colisões repetidas no índice `3` formaram um bloco contíguo ocupado (`3..6`). Esse fenômeno é chamado de **agrupamento primário** (*primary clustering*): quanto maior o bloco, maior a chance de novas chaves caírem nele e aumentarem o tempo de sondagem.

---

### Questão 60 `[Intermediário]`
**Resolução:**
Inserção com `h(k) = k % 11` e sondagem linear:
- `22 % 11 = 0` → `0` livre → grava `22` em **`0`**.
- `33 % 11 = 0` → `0` ocupada → `1` livre → grava `33` em **`1`**.
- `44 % 11 = 0` → `0` ocupada → `1` ocupada → `2` livre → grava `44` em **`2`**.
- `55 % 11 = 0` → `0, 1, 2` ocupadas → `3` livre → grava `55` em **`3`**.

Tabela resultante: `[0]=22, [1]=33, [2]=44, [3]=55, [4..10]=VAZIO`.

**Busca pela chave `44`:**
Calcula `h(44) = 44 % 11 = 0`:
1. Consulta índice **`0`**: encontra `22` (`22 != 44`), continua.
2. Consulta índice **`1`**: encontra `33` (`33 != 44`), continua.
3. Consulta índice **`2`**: encontra `44` (`44 == 44`) → **encontrada na posição `2`!**

Posições consultadas: **`0`, `1` e `2`** (3 comparações).

**Exemplo didático:**
E se buscássemos `66` (`66 % 11 = 0`)? Consultaria `0` (22), `1` (33), `2` (44), `3` (55) e só pararia no índice **`4`**, que está `VAZIO`, concluindo que `66` não está na tabela.

---

### Questão 61 `[Avançado]`
**Resolução:**
Na **sondagem quadrática**, em caso de colisão, o salto cresce de forma quadrática em função do número da tentativa `i = 0, 1, 2, ...`, evitando o agrupamento primário típico da sondagem linear:
\[
h_i(k) = (h(k) + c_1 i + c_2 i^2) \bmod m
\]
Sequência de posições tentadas:
- `i = 0`: `h₀(k) = h(k) mod m`
- `i = 1`: `h₁(k) = (h(k) + c₁ + c₂) mod m`
- `i = 2`: `h₂(k) = (h(k) + 2c₁ + 4c₂) mod m`
- `i = 3`: `h₃(k) = (h(k) + 3c₁ + 9c₂) mod m`

**Por que `c₁`, `c₂` e `m` importam:**
Se `c₁`, `c₂` e `m` forem mal escolhidos, a sequência `(c₁·i + c₂·i²) mod m` pode entrar em ciclo visitando **apenas um subconjunto** das posições da tabela, fazendo uma inserção falhar mesmo existindo vagas livres! Por exemplo, com `c₁ = 0, c₂ = 1` e `m` primo, garante-se visitar pelo menos `(m + 1) / 2` posições distintas (ou todas as posições se `m` for potência de 2 com `c₁ = c₂ = 1/2`).

**Exemplo didático:**
Considere `m = 7`, `c₁ = 0`, `c₂ = 1` e `h(k) = 3`:
- `i = 0`: `(3 + 0) % 7 = 3`
- `i = 1`: `(3 + 1) % 7 = 4`
- `i = 2`: `(3 + 4) % 7 = 0`
- `i = 3`: `(3 + 9) % 7 = 5`
- `i = 4`: `(3 + 16) % 7 = 5` (repetiu `5`!)
- `i = 5`: `(3 + 25) % 7 = 0` (repetiu `0`!)
Note que `1, 2, 6` nunca são visitados nessa sequência! Isso mostra na prática por que `c₁, c₂, m` e um fator de carga baixo (`α <= 0,5`) são críticos na sondagem quadrática.

---

### Questão 62 `[Avançado]`
**Resolução:**
A fórmula de sondagem no **hashing duplo** combina a função primária `h₁(k)` com um passo calculado pela segunda função `h₂(k)`:
\[
h_i(k) = (h_1(k) + i \cdot h_2(k)) \bmod 7
\]
Para a chave **`k = 10`**:
- `h₁(10) = 10 % 7 = 3`
- `h₂(10) = 1 + (10 % 5) = 1 + 0 = 1`

Calculando as três primeiras tentativas (`i = 0, 1, 2`):
- **`i = 0`:** `(3 + 0 · 1) % 7 = 3 % 7 =` **`3`**
- **`i = 1`:** `(3 + 1 · 1) % 7 = 4 % 7 =` **`4`**
- **`i = 2`:** `(3 + 2 · 1) % 7 = 5 % 7 =` **`5`**

**Exemplo didático:**
Veja como o hashing duplo diferencia chaves que colidem em `h₁`:
- Para `k = 10`: `h₁(10) = 3`, passo `h₂(10) = 1` → tenta `3, 4, 5, 6...`
- Para `k = 17`: `h₁(17) = 17 % 7 = 3` (colide!), mas `h₂(17) = 1 + (17 % 5) = 3` → tenta `3, 6, 2, 5...`
Chaves diferentes seguem trilhas diferentes, evitando o agrupamento secundário.

---

### Questão 63 `[Intermediário]`
**Resolução:**
O fator de carga (`α`) é a razão entre a quantidade de elementos (`n = 12`) e a capacidade/tamanho da tabela (`m = 20`):
\[
\alpha = \frac{n}{m} = \frac{12}{20} = \mathbf{0{,}6} \text{ (ou } 60\%\text{)}
\]
**O que acontece quando `α` aumenta:**
- Aumenta a probabilidade de colisões.
- No **encadeamento separado**, as listas ligadas ficam mais longas (busca deixa de ser próxima de `O(1)` e tende a `O(n)`).
- No **endereçamento aberto**, as sondagens percorrem mais posições antes de achar vaga ou confirmar ausência (e, se `α = 1`, a tabela fica completamente cheia, impossibilitando novas inserções).

**Exemplo didático:**
Imagine um estacionamento com `20` vagas (`m = 20`):
- Com `2` carros (`α = 0,1`), você quase sempre estaciona na primeira vaga que vê.
- Com `18` carros (`α = 0,9`), precisa rodar por quase todas as fileiras para achar uma vaga livre.

---

### Questão 64 `[Avançado]`
**Resolução:**
***Rehashing*** é o processo de redimensionar uma tabela Hash (geralmente dobrando a capacidade ou escolhendo o próximo número primo maior que `2m`) e recalcular os índices de todas as chaves existentes.

**Quando é necessário:** quando o fator de carga `α = n / m` ultrapassa um limiar definido (por exemplo, `α > 0,7` ou `0,75` em endereçamento aberto, ou `α > 1,0` em encadeamento separado), degradando o desempenho das buscas.

**Etapas para redimensionar uma tabela com encadeamento separado:**
1. Alocar um novo vetor de ponteiros com nova capacidade `m_novo` (ex.: próximo primo ≥ `2 * m`), inicializando todas as posições com `NULL`.
2. Percorrer cada índice `0 .. m_antigo - 1` da tabela antiga.
3. Para cada nó de cada lista encadeada:
   - Salvar `proximo = atual->proximo` antes de mover o nó;
   - Recalcular o novo índice `novo_idx = hash(atual->chave, m_novo)`;
   - Inserir o nó na lista de `nova_tabela[novo_idx]` (reaproveitando o próprio nó ou realocando).
4. Liberar (`free`) o vetor antigo de ponteiros e atualizar a estrutura da tabela para usar `nova_tabela` e `m_novo`.

**Exemplo didático:**
Se `10` estava no índice `10 % 7 = 3` (tabela tamanho 7) e fazemos *rehashing* para tamanho `17`:
`10 % 17 = 10`. Não podemos simplesmente copiar o índice `3` para o `3` da nova tabela, pois uma futura busca faria `10 % 17` e procuraria no índice `10`! Por isso toda chave precisa passar pela função Hash novamente.

---

### Questão 65 `[Avançado]`
**Resolução:**
Em endereçamento aberto, a busca por uma chave `k` começa em `h(k)` e só para quando encontra `k` ou encontra uma posição **`VAZIA`** (nunca ocupada).
Se removermos uma chave intermediária da cadeia de colisão e marcarmos sua vaga simplesmente como `VAZIA`, uma busca por outra chave inserida mais adiante **parará prematuramente** nessa vaga `VAZIA` e afirmará falsamente que a chave não existe!

**Uso de *tombstone* (marca especial de remoção / `REMOVIDA`):**
- Uma posição tem 3 estados possíveis: `VAZIA` (nunca usada), `OCUPADA` ou `REMOVIDA` (*tombstone*).
- **Na busca:** ao encontrar `REMOVIDA`, a busca **não para** — continua sondando adiante até achar a chave ou um `VAZIA` real.
- **Na inserção:** uma posição `REMOVIDA` pode ser **reaproveitada** para gravar uma nova chave (depois de verificar se a chave já não existe mais adiante).

**Exemplo didático:**
Tabela tamanho 7, `h(k) = k % 7`, sondagem linear:
1. Inserimos `10` (índice `3`) e `17` (colide em `3` → vai para `4`).
2. Removemos `10` do índice `3`:
   - **Errado (marcar `VAZIA`):** ao buscar `17`, olha índice `3`, vê `VAZIA` e retorna "não encontrado" — **BUG!**
   - **Correto (marcar `REMOVIDA`):** ao buscar `17`, olha índice `3`, vê `REMOVIDA`, entende que havia algo ali antes, continua para o índice `4` e **encontra `17`**!

---

### Questão 66 `[Avançado]`
**Resolução:**
| Estratégia | Como resolve colisões | Vantagens | Limitações |
|---|---|---|---|
| **Encadeamento separado** | Cada índice aponta para uma lista encadeada de elementos colididos | Simples de remover; suporta `α > 1` sem travar; menos sensível ao fator de carga | Memória extra para ponteiros; pior localidade de cache; requer `malloc`/`free` por nó |
| **Sondagem linear** | Procura sequencialmente `(h(k) + i) mod m` no próprio vetor | Excelente localidade de cache; sem ponteiros extras | Sofre com **agrupamento primário**; remoção exige *tombstone*; falha se `α -> 1` |
| **Sondagem quadrática** | Usa saltos quadráticos `(h(k) + c₁i + c₂i²) mod m` | Reduz o agrupamento primário | Pode gerar **agrupamento secundário**; depende de `c₁, c₂, m` para achar vagas livres |
| **Hashing duplo** | Usa segunda função Hash para definir o tamanho do passo: `(h₁(k) + i·h₂(k)) mod m` | Distribuição muito uniforme; elimina agrupamentos primário e secundário | Custo de calcular duas funções Hash; `h₂(k)` nunca pode dar `0` e deve ser coprimo de `m` |

**Exemplo didático:**
Se duas chaves `A` e `B` colidem no índice `2`:
- **Encadeamento:** ambas ficam penduradas na lista do índice `2`.
- **Linear:** `B` tenta `3`, depois `4`, depois `5`...
- **Quadrática:** `B` tenta `2+1=3`, `2+4=6`, `2+9=11... (mod m)`.
- **Hash duplo:** se `h₂(B) = 4`, `B` tenta `2`, `2+4=6`, `2+8=10... (mod m)`.


---

# Parte 7 — Algoritmos de ordenação

## G. Rastreamento, comparação e implementação

### Questão 67 `[Básico]`
**Resolução:**
- **Ordenar um vetor:** reorganizar seus elementos de modo que obedeçam a uma relação de ordem bem definida entre elementos consecutivos.
- **Ordem crescente:** cada elemento é menor ou igual ao próximo (`v[0] <= v[1] <= ... <= v[n-1]`).
- **Ordem decrescente:** cada elemento é maior ou igual ao próximo (`v[0] >= v[1] >= ... >= v[n-1]`).
- **Chave de ordenação:** é o campo ou atributo de um registro usado como critério de comparação durante a ordenação (ex.: ordenar uma lista de `Livro` pelo campo `ano` ou pelo campo `titulo`).

**Exemplo didático:**
Dado `[14, 3, 9, 3]`:
- Crescente: `[3, 3, 9, 14]`
- Decrescente: `[14, 9, 3, 3]`
Se forem registros `{nome, nota}`, podemos ordenar usando `nota` como chave (ranking) ou `nome` como chave (chamada alfabética).

---

### Questão 68 `[Básico]`
**Resolução:**
- **Melhor caso:** entrada mais favorável possível para o algoritmo (menor número de operações; ex.: vetor já ordenado no Insertion Sort).
- **Caso médio:** desempenho esperado considerando a distribuição típica/aleatória das entradas.
- **Pior caso:** entrada mais desfavorável possível (maior custo que o algoritmo pode atingir para tamanho `n`; ex.: vetor inverso no Insertion Sort).

**Por que apenas o melhor caso não basta?**
Porque o melhor caso costuma ocorrer em entradas raras ou artificiais. Na prática, o algoritmo enfrentará dados variados (caso médio) ou até entradas adversas (pior caso), e conhecer o pior caso dá garantia de tempo máximo.

**Exemplo didático:**
O **Bubble Sort otimizado** tem melhor caso **`O(n)`** quando o vetor já vem ordenado, mas seu caso médio e pior caso são **`O(n²)`**. Olhar só o melhor caso faria parecer que ele é tão rápido quanto um algoritmo linear, o que é falso para dados reais embaralhados.

---

### Questão 69 `[Intermediário]`
**Resolução:**
**Estabilidade** é a propriedade de um algoritmo de ordenação que **preserva a ordem relativa original** entre elementos que possuem **chaves iguais**.

Ordenando `(Ana, 8), (Bruno, 5), (Caio, 8), (Dora, 5)` pela nota em ordem crescente de forma estável:
```text
(Bruno, 5), (Dora, 5), (Ana, 8), (Caio, 8)
```
Observe que `Bruno` veio antes de `Dora` na entrada (ambos nota 5) e continuou antes na saída; `Ana` veio antes de `Caio` (ambos nota 8) e continuou antes na saída.

**Exemplo didático:**
Se a lista de alunos já estava ordenada **alfabeticamente** (`Ana, Bruno, Caio, Dora`) e aplicamos uma ordenação **estável** por `nota`, empatados na mesma nota permanecem em ordem alfabética automaticamente! Um algoritmo instável poderia produzir `(Dora, 5), (Bruno, 5), (Caio, 8), (Ana, 8)`, quebrando o desempate anterior.

---

### Questão 70 `[Intermediário]`
**Resolução:**
Um algoritmo é ***in-place*** quando ordena os elementos diretamente dentro do próprio vetor original usando apenas uma quantidade constante (ou muito pequena) de memória auxiliar, tipicamente **`O(1)`** (sem alocar um vetor cópia de tamanho `n`).

**Um algoritmo `O(1)` de memória extra é necessariamente estável?**
**Não.** Estabilidade e uso de memória auxiliar são propriedades independentes:
- **Selection Sort** e **Heap Sort** são *in-place* (`O(1)` de espaço auxiliar), porém **não são estáveis**, pois realizam trocas a longa distância que podem saltar elementos de mesma chave.
- Por outro lado, **Insertion Sort** e **Bubble Sort** são *in-place* (`O(1)`) e **estáveis**, enquanto **Merge Sort** clássico é **estável** mas usa `O(n)` de espaço extra.

**Exemplo didático (Selection Sort quebrando estabilidade em `O(1)`):**
Entrada: `[(5a), (5b), 2]` (onde `5a` aparece antes de `5b`).
Na 1ª passagem, o Selection Sort encontra o menor (`2`) e **troca diretamente com o índice 0 (`5a`)**:
Resultado: `[2, (5b), (5a)]`.
Ele usou `O(1)` de memória extra, mas inverteu `5a` e `5b`.

---

### Insertion Sort

### Questão 71 `[Intermediário]`
**Resolução:**
Vetor inicial: `[7 | 4, 5, 2, 9]` *(à esquerda de `|` está a parte já ordenada)*.

1. **Passagem 1 (`i = 1`, chave `4`):** `4 < 7` → desloca `7` e insere `4` no início:
   `[4, 7 | 5, 2, 9]` — parte ordenada: **`[4, 7]`**
2. **Passagem 2 (`i = 2`, chave `5`):** `5 < 7` → desloca `7`; `5 > 4` → insere `5`:
   `[4, 5, 7 | 2, 9]` — parte ordenada: **`[4, 5, 7]`**
3. **Passagem 3 (`i = 3`, chave `2`):** `2 < 7, 5, 4` → desloca todos e insere `2` no início:
   `[2, 4, 5, 7 | 9]` — parte ordenada: **`[2, 4, 5, 7]`**
4. **Passagem 4 (`i = 4`, chave `9`):** `9 > 7` → não desloca ninguém:
   `[2, 4, 5, 7, 9]` — parte ordenada: **`[2, 4, 5, 7, 9]`**

**Exemplo didático:**
É exatamente como **organizar cartas na mão**: você pega uma carta nova da mesa (a `chave`) e a desliza para a esquerda até encaixá-la na posição correta entre as cartas que já estavam ordenadas na sua mão.

---

### Questão 72 `[Intermediário]`
**Resolução:**
- **Melhor caso `O(n)` (vetor já ordenado):** para cada `i` de `1` a `n - 1`, a comparação `v[j] > chave` falha logo na **primeira tentativa** (`v[i-1] <= v[i]`). O laço interno `while` não executa nenhum deslocamento, fazendo apenas `n - 1` comparações no total → **`O(n)`**.
- **Pior caso `O(n²)` (vetor em ordem inversa):** cada nova chave `v[i]` é menor que **todos** os `i` elementos anteriores já ordenados, obrigando o laço interno a comparar e deslocar todos eles (`1 + 2 + ... + (n - 1) = n(n - 1)/2` operações) → **`O(n²)`**.

**Exemplo didático:**
Para `n = 5`:
- Já ordenado `[1, 2, 3, 4, 5]`: apenas `4` comparações (`O(n)`).
- Inverso `[5, 4, 3, 2, 1]`: `1 + 2 + 3 + 4 = 10` deslocamentos (`n(n-1)/2` → `O(n²)`).

---

### Questão 73 `[Avançado]`
**Resolução:**
```c
#include <stdio.h>

void insertionSort(int v[], int n) {
    if (v == NULL || n <= 1) {
        return;
    }

    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;

        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}
```

**Exemplo didático (bateria de testes com os 5 cenários):**
```c
static void imprimeVetor(const char *rotulo, const int v[], int n) {
    printf("%s: [", rotulo);
    for (int i = 0; i < n; i++) {
        printf("%d%s", v[i], (i + 1 < n) ? ", " : "");
    }
    printf("]\n");
}

int main(void) {
    int v0[1];                       // simulando n = 0
    int v1[] = {42};                 // 1 elemento
    int vOrd[] = {1, 2, 3, 4, 5};    // ja ordenado
    int vInv[] = {5, 4, 3, 2, 1};    // inversamente ordenado
    int vRep[] = {4, 2, 4, 1, 2};    // valores repetidos

    insertionSort(v0, 0);
    insertionSort(v1, 1);
    insertionSort(vOrd, 5);
    insertionSort(vInv, 5);
    insertionSort(vRep, 5);

    imprimeVetor("Vazio", v0, 0);        // []
    imprimeVetor("1 elem", v1, 1);       // [42]
    imprimeVetor("Ordenado", vOrd, 5);   // [1, 2, 3, 4, 5]
    imprimeVetor("Inverso", vInv, 5);    // [1, 2, 3, 4, 5]
    imprimeVetor("Repetidos", vRep, 5);  // [1, 2, 2, 4, 4]
    return 0;
}
```

---

### Selection Sort

### Questão 74 `[Intermediário]`
**Resolução:**
Vetor inicial: `[29, 10, 14, 37, 13]`

1. **Passagem 1 (`i = 0`, busca em `[29, 10, 14, 37, 13]`):**
   Menor elemento: **`10`** (índice 1). Troca `v[0]` (`29`) com `v[1]` (`10`):
   `[10, 29, 14, 37, 13]`
2. **Passagem 2 (`i = 1`, busca em `[29, 14, 37, 13]`):**
   Menor elemento: **`13`** (índice 4). Troca `v[1]` (`29`) com `v[4]` (`13`):
   `[10, 13, 14, 37, 29]`
3. **Passagem 3 (`i = 2`, busca em `[14, 37, 29]`):**
   Menor elemento: **`14`** (índice 2). Já está na posição 2 (sem troca):
   `[10, 13, 14, 37, 29]`
4. **Passagem 4 (`i = 3`, busca em `[37, 29]`):**
   Menor elemento: **`29`** (índice 4). Troca `v[3]` (`37`) com `v[4]` (`29`):
   `[10, 13, 14, 29, 37]`

**Exemplo didático:**
A cada passo `i`, a fronteira ordenada cresce 1 posição à esquerda:
`[10] -> [10, 13] -> [10, 13, 14] -> [10, 13, 14, 29] -> [10, 13, 14, 29, 37]`.
Foram feitas **3 trocas reais** ao todo para ordenar 5 elementos.

---

### Questão 75 `[Intermediário]`
**Resolução:**
- **Por que faz `O(n²)` comparações mesmo já ordenado:** o algoritmo não possui critério de parada antecipada; para ter certeza de qual é o menor elemento da parte não ordenada, o laço interno precisa varrer obrigatoriamente **todos** os elementos restantes (`(n-1) + (n-2) + ... + 1 = n(n-1)/2` comparações em qualquer entrada).
- **Vantagem no número de trocas:** realiza no máximo **`n - 1` trocas** (apenas **uma troca ao final de cada passagem externa**, quando `idxMenor != i`). Isso o torna vantajoso quando o custo de **escrever/trocar** registros grandes na memória (ou em memória flash) é muito maior que o de comparar chaves.

**Exemplo didático:**
Para `n = 1.000` registros pesados (ex.: `struct` de 4 KB cada):
- Bubble Sort ou Insertion Sort no pior caso podem fazer até `~500.000` movimentações de blocos de 4 KB.
- Selection Sort faz no máximo **`999` trocas** (`O(n)` trocas), reduzindo drasticamente a escrita em memória.

---

### Questão 76 `[Avançado]`
**Resolução:**
```c
#include <stdio.h>

void selectionSort(int v[], int n, long *comparacoes, long *trocas) {
    long cmp = 0, swp = 0;

    for (int i = 0; i < n - 1; i++) {
        int idxMenor = i;
        for (int j = i + 1; j < n; j++) {
            cmp++;
            if (v[j] < v[idxMenor]) {
                idxMenor = j;
            }
        }
        if (idxMenor != i) {
            int tmp = v[i];
            v[i] = v[idxMenor];
            v[idxMenor] = tmp;
            swp++;
        }
    }

    if (comparacoes != NULL) *comparacoes = cmp;
    if (trocas != NULL) *trocas = swp;
}
```

**Exemplo didático (executando sobre `[29, 10, 14, 37, 13]`):**
- `n = 5` → comparações: `4 + 3 + 2 + 1 = 10` (`n(n-1)/2`);
- trocas: `3` (pois na passagem `i = 2`, `idxMenor == 2`, não troca).
Saída esperada: `Vetor: [10, 13, 14, 29, 37] | Comparacoes: 10 | Trocas: 3`.

---

### Bubble Sort

### Questão 77 `[Intermediário]`
**Resolução:**
Vetor inicial: `[5, 1, 4, 2, 8]`

- **Passagem 1 (`i = 0`, compara até índice 3):**
  - `(5, 1)` troca → `[1, 5, 4, 2, 8]`
  - `(5, 4)` troca → `[1, 4, 5, 2, 8]`
  - `(5, 2)` troca → `[1, 4, 2, 5, 8]`
  - `(5, 8)` não troca → **`[1, 4, 2, 5, 8]`** (`houveTroca = 1`)
- **Passagem 2 (`i = 1`, compara até índice 2):**
  - `(1, 4)` não troca → `[1, 4, 2, 5, 8]`
  - `(4, 2)` troca → `[1, 2, 4, 5, 8]`
  - `(4, 5)` não troca → **`[1, 2, 4, 5, 8]`** (`houveTroca = 1`)
- **Passagem 3 (`i = 2`, compara até índice 1):**
  - `(1, 2)` não troca
  - `(2, 4)` não troca
  → **`[1, 2, 4, 5, 8]`** (`houveTroca = 0`)

O algoritmo **encerra na 3ª passagem**, pois nenhuma troca ocorreu durante toda a varredura.

**Exemplo didático:**
Sem a parada antecipada, o Bubble Sort faria ainda a 4ª passagem comparando `(1, 2)` novamente sem necessidade. Com a flag `houveTroca`, na 3ª passagem ele confirma que tudo está em ordem e interrompe imediatamente.

---

### Questão 78 `[Intermediário]`
**Resolução:**
- **Função de `houveTroca`:** atua como um sinalizador (*flag*) booleano reiniciado para `0` no início de cada passagem externa. Se algum par adjacente for trocado, vira `1`. Se ao final da passagem ainda for `0`, nenhum par estava fora de ordem — portanto o vetor inteiro já está ordenado e o laço externo pode ser encerrado.
- **Melhor caso COM essa otimização:** **`O(n)`** (em um vetor já ordenado, executa apenas a 1ª passagem com `n - 1` comparações, vê `houveTroca == 0` e para).
- **Melhor caso SEM essa otimização:** **`O(n²)`** (executa todas as `n - 1` passagens fazendo `n(n - 1)/2` comparações mesmo que o vetor já esteja ordenado desde o início).

**Exemplo didático:**
Para um vetor já ordenado com `n = 1.000` elementos:
- **Com `houveTroca`:** `999` comparações e encerra.
- **Sem `houveTroca`:** `499.500` comparações inúteis!

---

### Questão 79 `[Avançado]`
**Resolução:**
```c
#include <stdio.h>

void bubbleSortOtimizado(int v[], int n, long *comparacoes, long *trocas) {
    long cmp = 0, swp = 0;

    for (int i = 0; i < n - 1; i++) {
        int houveTroca = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            cmp++;
            if (v[j] > v[j + 1]) {
                int tmp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = tmp;
                swp++;
                houveTroca = 1;
            }
        }
        if (!houveTroca) {
            break;
        }
    }

    if (comparacoes != NULL) *comparacoes = cmp;
    if (trocas != NULL) *trocas = swp;
}
```

**Exemplo didático (testando em `[5, 1, 4, 2, 8]`):**
```c
int main(void) {
    int v[] = {5, 1, 4, 2, 8};
    long cmp, swp;
    bubbleSortOtimizado(v, 5, &cmp, &swp);
    // Passagem 1: 4 cmp (3 trocas); Passagem 2: 3 cmp (1 troca); Passagem 3: 2 cmp (0 trocas)
    printf("Comparacoes: %ld | Trocas: %ld\n", cmp, swp); // Comparacoes: 9 | Trocas: 4
    return 0;
}
```

---

### Merge Sort

### Questão 80 `[Intermediário]`
**Resolução:**
**Árvore de divisão** para `[8, 3, 7, 4, 9, 2, 6, 5]`:
```text
                  [8, 3, 7, 4, 9, 2, 6, 5]
                  /                      \
          [8, 3, 7, 4]                [9, 2, 6, 5]
           /        \                  /        \
       [8, 3]      [7, 4]          [9, 2]      [6, 5]
       /    \      /    \          /    \      /    \
     [8]    [3]  [7]    [4]      [9]    [2]  [6]    [5]
```

**Ordem de intercalação (*merge*)** seguindo a recursão (subárvore esquerda antes da direita):
1. `[8]` e `[3]` → **`[3, 8]`**
2. `[7]` e `[4]` → **`[4, 7]`**
3. `[3, 8]` e `[4, 7]` → **`[3, 4, 7, 8]`**
4. `[9]` e `[2]` → **`[2, 9]`**
5. `[6]` e `[5]` → **`[5, 6]`**
6. `[2, 9]` e `[5, 6]` → **`[2, 5, 6, 9]`**
7. `[3, 4, 7, 8]` e `[2, 5, 6, 9]` → **`[2, 3, 4, 5, 6, 7, 8, 9]`**

**Exemplo didático (como funciona a intercalação no passo 3: `[3, 8]` com `[4, 7]`):**
Compara os inícios `3` e `4` → escolhe `3`; compara `8` e `4` → escolhe `4`; compara `8` e `7` → escolhe `7`; sobra `8` → `[3, 4, 7, 8]`. Sempre linear no tamanho somado!

---

### Questão 81 `[Intermediário]`
**Resolução:**
- **Por que resulta em `O(n log n)`:** a cada chamada recursiva o vetor é dividido ao meio, formando uma árvore binária de recursão com altura `log₂ n` níveis. Em cada nível, todas as intercalações somadas visitam cada um dos `n` elementos uma vez (`O(n)` por nível). Pela recorrência `T(n) = 2T(n/2) + O(n)`, temos `log₂ n` níveis × `O(n)` trabalho/nível = **`O(n log n)`** (em melhor, médio e pior caso).
- **Função do vetor auxiliar (`O(n)`):** como as duas metades ordenadas ocupam posições adjacentes no vetor original, intercalar diretamente no mesmo espaço sobrescreveria elementos que ainda não foram comparados. O vetor auxiliar armazena temporariamente a sequência mesclada (ou uma cópia das metades) para depois copiá-la de volta de forma ordenada. No último `merge`, esse auxiliar precisa comportar todos os `n` elementos, resultando em **`O(n)` de memória extra**.

**Exemplo didático:**
Para `n = 8`:
- Nível 0: 1 merge de tamanho `8` = 8 passos
- Nível 1: 2 merges de tamanho `4` = 8 passos
- Nível 2: 4 merges de tamanho `2` = 8 passos
Total = `3 níveis (log₂ 8) × 8 passos = 24 passos` (`O(n log n)`).

---

### Questão 82 `[Avançado]`
**Resolução:**
Calculamos `meio = ini + (fim - ini) / 2` (evitando *overflow* de inteiros) e alocamos um vetor auxiliar para o trecho `[ini .. fim]`.

```c
#include <stdio.h>
#include <stdlib.h>

static void merge(int v[], int ini, int meio, int fim) {
    int n = fim - ini + 1;
    int *aux = malloc((size_t)n * sizeof *aux);
    if (aux == NULL) {
        return;
    }

    int i = ini;      // cursor da metade esquerda [ini .. meio]
    int j = meio + 1; // cursor da metade direita [meio+1 .. fim]
    int k = 0;        // cursor do vetor auxiliar

    while (i <= meio && j <= fim) {
        // usar <= preserva a estabilidade do algoritmo
        if (v[i] <= v[j]) {
            aux[k++] = v[i++];
        } else {
            aux[k++] = v[j++];
        }
    }

    while (i <= meio) aux[k++] = v[i++];
    while (j <= fim)  aux[k++] = v[j++];

    for (k = 0; k < n; k++) {
        v[ini + k] = aux[k];
    }

    free(aux);
}

void mergeSortRec(int v[], int ini, int fim) {
    if (ini >= fim) {
        return;
    }
    int meio = ini + (fim - ini) / 2;
    mergeSortRec(v, ini, meio);
    mergeSortRec(v, meio + 1, fim);
    merge(v, ini, meio, fim);
}

void mergeSort(int v[], int n) {
    if (v == NULL || n <= 1) return;
    mergeSortRec(v, 0, n - 1);
}
```

**Exemplo didático (tamanhos par e ímpar):**
- Tamanho ímpar `n = 5`, `[30, 10, 50, 20, 40]`: `meio = 2`, divide em `[30, 10, 50]` e `[20, 40]`, resultando em `[10, 20, 30, 40, 50]`.
- Tamanho par `n = 4`, `[4, 2, 3, 1]`: `meio = 1`, divide em `[4, 2]` e `[3, 1]`, resultando em `[1, 2, 3, 4]`.

---

### Quick Sort

### Questão 83 `[Intermediário]`
**Resolução:**
- **Papel do pivô:** elemento escolhido como referência para dividir o subvetor atual.
- **Papel da partição:** reorganizar os elementos do subvetor de modo que todos os elementos menores (ou menores ou iguais) que o pivô fiquem à sua esquerda e todos os maiores fiquem à sua direita, posicionando o pivô em seu lugar definitivo (na partição de Lomuto).
- **O que caracteriza uma partição muito desequilibrada:** ocorre quando o pivô escolhido é o menor ou o maior elemento do subvetor, dividindo um problema de tamanho `n` em um lado com `n - 1` elementos e outro lado vazio (`0` elementos), em vez de duas metades proporcionais.

**Exemplo didático:**
Se o subvetor for `[1, 2, 3, 4, 5]` e escolhermos o último elemento (`5`) como pivô:
- Lado esquerdo (menores): `[1, 2, 3, 4]` (4 elementos)
- Pivô: `5`
- Lado direito (maiores): `[]` (0 elementos)
Quase nada foi reduzido para a próxima chamada recursiva!

---

### Questão 84 `[Intermediário]`
**Resolução:**
- **Divisão equilibrada (partes aproximadas de `n/2`):**
  - A árvore de recursão tem altura `O(log n)` e cada nível custa `O(n)` na partição.
  - Recorrência: `T(n) = 2T(n/2) + O(n)` → complexidade **`O(n log n)`** (melhor caso e caso médio).
- **Divisão extrema (`n - 1` e `0` elementos em todo passo):**
  - A cada passo o tamanho diminui apenas `1` elemento, criando `n` níveis de recursão.
  - Recorrência: `T(n) = T(n - 1) + O(n)` → soma `n + (n-1) + ... + 1` → complexidade **`O(n²)`** (pior caso), além de poder consumir `O(n)` de pilha de chamadas recursivas.

**Exemplo didático:**
Para `n = 1.024`:
- Dividindo ao meio: ~`10` níveis × `1.024` ≈ `10.240` operações.
- Dividindo `n - 1` e `0`: `1.024` níveis × média `512` ≈ `524.288` operações (cerca de 50x mais lento!).

---

### Questão 85 `[Avançado]`
**Resolução:**
Abaixo usamos a **partição de Lomuto** com escolha de pivô pela **mediana de três** (entre início, meio e fim, colocando a mediana no final antes de particionar), o que evita facilmente o pior caso em vetores já ordenados ou inversos. *(Obs.: em vetores com todos os valores iguais, Lomuto ainda pode desequilibrar; para muitas repetições, a partição de Hoare ou 3-vias é ainda melhor, mas Lomuto com mediana de três é clara e didática para estudo.)*

```c
#include <stdio.h>

static void trocaInt(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static int escolhePivoMedianaDeTres(int v[], int ini, int fim) {
    int meio = ini + (fim - ini) / 2;
    if (v[ini] > v[meio]) trocaInt(&v[ini], &v[meio]);
    if (v[ini] > v[fim])  trocaInt(&v[ini], &v[fim]);
    if (v[meio] > v[fim]) trocaInt(&v[meio], &v[fim]);
    // Agora v[ini] <= v[meio] <= v[fim]. Move a mediana (meio) para fim:
    trocaInt(&v[meio], &v[fim]);
    return v[fim];
}

static int particionaLomuto(int v[], int ini, int fim) {
    int pivo = escolhePivoMedianaDeTres(v, ini, fim);
    int i = ini - 1;

    for (int j = ini; j < fim; j++) {
        if (v[j] <= pivo) {
            i++;
            trocaInt(&v[i], &v[j]);
        }
    }
    trocaInt(&v[i + 1], &v[fim]);
    return i + 1;
}

static void quickSortRec(int v[], int ini, int fim) {
    if (ini < fim) {
        int p = particionaLomuto(v, ini, fim);
        quickSortRec(v, ini, p - 1);
        quickSortRec(v, p + 1, fim);
    }
}

void quickSort(int v[], int n) {
    if (v == NULL || n <= 1) return;
    quickSortRec(v, 0, n - 1);
}
```

**Exemplo didático (rastreamento da partição de `[8, 3, 7, 4, 5]` com pivô = `5`):**
- `j = 0` (`8 > 5`): não move `i` (`i = -1`)
- `j = 1` (`3 <= 5`): `i = 0`, troca `8` e `3` → `[3, 8, 7, 4, 5]`
- `j = 2` (`7 > 5`): nada
- `j = 3` (`4 <= 5`): `i = 1`, troca `8` e `4` → `[3, 4, 7, 8, 5]`
- Ao fim, troca `v[2]` (`7`) com `v[4]` (`5`) → `[3, 4, 5, 8, 7]`. O pivô `5` ficou na posição definitiva `2`!

---

### Heap Sort

### Questão 86 `[Intermediário]`
**Resolução:**
Um **heap binário** é uma árvore binária **completa** (ou quase completa, preenchida da esquerda para a direita no último nível) que satisfaz a propriedade de ordenação parcial entre pai e filhos:
- **Max-heap:** todo nó pai é **maior ou igual** aos seus filhos (`v[pai] >= v[filho]`). Consequentemente, o **maior** elemento está sempre na **raiz** (`índice 0`).
- **Min-heap:** todo nó pai é **menor ou igual** aos seus filhos (`v[pai] <= v[filho]`). Consequentemente, o **menor** elemento está sempre na **raiz**.

**Exemplo didático:**
```text
Max-Heap:        10              Min-Heap:         1
                /  \                              / \
               5    3                            4   3
              / \                               / \
             4   1                             10  5
```
No Max-Heap acima: `10 >= 5`, `10 >= 3`, `5 >= 4` e `5 >= 1`.

---

### Questão 87 `[Intermediário]`
**Resolução:**
Para um heap armazenado em vetor 0-indexado (raiz no índice `0`), dado um nó no índice `i`:
- **Filho esquerdo:** `2 * i + 1`
- **Filho direito:** `2 * i + 2`
- **Pai (para `i > 0`):** `(i - 1) / 2` *(divisão inteira)*

**Exemplo didático:**
No vetor `[10, 5, 3, 4, 1]`, pegue o nó no índice `i = 1` (valor `5`):
- Filho esquerdo: `2*1 + 1 = 3` → `v[3] = 4`
- Filho direito: `2*1 + 2 = 4` → `v[4] = 1`
- Pai: `(1 - 1) / 2 = 0` → `v[0] = 10`

---

### Questão 88 `[Avançado]`
**Resolução:**
Vetor inicial: `[4, 10, 3, 5, 1]` (`n = 5`).

**1. Construindo o Max-Heap (de baixo para cima, a partir do último nó interno `n/2 - 1 = 1` até `0`):**
- **Nó `i = 1` (valor `10`):** filhos em `3` (`5`) e `4` (`1`). Como `10 >= 5` e `10 >= 1`, já respeita o max-heap. Vetor: `[4, 10, 3, 5, 1]`.
- **Nó `i = 0` (valor `4`):** filhos em `1` (`10`) e `2` (`3`). O maior filho é `10` (índice `1`). Troca `4` com `10` → `[10, 4, 3, 5, 1]`.
  - Agora `4` desceu para o índice `1`, cujos filhos são `3` (`5`) e `4` (`1`). O maior filho é `5` (índice `3`), e `5 > 4`. Troca `4` com `5` → **`[10, 5, 3, 4, 1]`**.
Max-heap pronto!

**2. Primeira extração do Heap Sort:**
O maior elemento está na raiz (`v[0] = 10`). Ele deve ser trocado com o último elemento do heap (`v[4] = 1`), colocando **`10`** na **última posição (`índice 4`)**:
`[1, 5, 3, 4 | 10]` (em seguida reduz-se o tamanho ativo do heap para `4` e executa-se `heapify(v, 4, 0)` para restaurar o max-heap).

**Exemplo didático:**
```text
Inicial:          4           Max-Heap:        10          Após 1ª extração:     1   (e 10 fixado no fim)
                /   \                         /  \                              / \
              10     3   ==>                 5    3    ==>                     5   3
             /  \                           / \                               /
            5    1                         4   1                             4
```

---

### Questão 89 `[Avançado]`
**Resolução:**
```c
#include <stdio.h>

static void troca(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Reorganiza a subarvore enraizada em 'i' para um heap de tamanho 'n'. */
void heapify(int v[], int n, int i) {
    int maior = i;
    int esq = 2 * i + 1;
    int dir = 2 * i + 2;

    if (esq < n && v[esq] > v[maior]) {
        maior = esq;
    }
    if (dir < n && v[dir] > v[maior]) {
        maior = dir;
    }

    if (maior != i) {
        troca(&v[i], &v[maior]);
        heapify(v, n, maior);
    }
}

void heapSort(int v[], int n) {
    if (v == NULL || n <= 1) return;

    // 1. Constroi o max-heap em O(n)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(v, n, i);
    }

    // 2. Extrai o maior elemento um a um em O(n log n)
    for (int i = n - 1; i > 0; i--) {
        troca(&v[0], &v[i]);
        heapify(v, i, 0);
    }
}
```

**Exemplo didático (testes com repetições e tamanhos pequenos):**
```c
int main(void) {
    int a[] = {4, 10, 3, 5, 1};
    int b[] = {5, 2, 5, 1, 2}; // repetidos
    int c[] = {9, 3};          // tamanho 2

    heapSort(a, 5); // [1, 3, 4, 5, 10]
    heapSort(b, 5); // [1, 2, 2, 5, 5]
    heapSort(c, 2); // [3, 9]
    return 0;
}
```

---

### Comparação geral e algoritmos não baseados em comparação

### Questão 90 `[Intermediário]`
**Resolução:**

| Algoritmo | Melhor caso | Caso médio | Pior caso | Espaço extra típico | Estável? |
|---|---|---|---|---|---|
| **Insertion Sort** | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim |
| **Selection Sort** | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | Não |
| **Bubble Sort otimizado** | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim |
| **Merge Sort** | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Sim |
| **Quick Sort** | `O(n log n)` | `O(n log n)` | `O(n²)` | `O(log n)` médio; `O(n)` pior (pilha recursiva) | Não (em geral) |
| **Heap Sort** | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | Não |

**Exemplo didático (leitura rápida da tabela):**
- Quer **estabilidade + `O(n log n)` garantido no pior caso**? → **Merge Sort**.
- Quer **`O(n log n)` garantido no pior caso + `O(1)` de memória extra**? → **Heap Sort**.
- Quer **máxima velocidade média na prática** (sem exigir estabilidade ou pior caso rígido)? → **Quick Sort**.
- Quer **vetor pequeno ou quase ordenado**? → **Insertion Sort**.

---

### Questão 91 `[Intermediário]`
**Resolução:**
**Por que são "não baseados em comparação":**
Algoritmos baseados em comparação (como Quick Sort, Merge Sort e Heap Sort) ordenam apenas perguntando `a < b` e possuem limite teórico mínimo de `Ω(n log n)` no caso geral. Já o **Counting Sort** e o **Radix Sort** nunca comparam diretamente dois elementos entre si (`v[i] < v[j]`):
- **Counting Sort:** conta quantas vezes cada valor inteiro aparece usando um vetor de frequências indexado pelo próprio valor e reconstrói a saída por soma prefixada (`O(n + k)`, onde `k` é o intervalo de valores).
- **Radix Sort:** ordena os elementos dígito por dígito (ou byte por byte), usando normalmente o Counting Sort como sub-rotina estável em cada dígito (`O(d · (n + b))`, onde `d` é o número de dígitos e `b` a base).

**Quando são vantajosos:** quando as chaves são **números inteiros (ou strings de tamanho limitado)** com **intervalo `k` pequeno** (Counting) ou **poucos dígitos `d`** em relação a `log n` (Radix), alcançando complexidade **linear `O(n)`**.

**Exemplo didático:**
Ordenar **1.000.000 de idades de pessoas** (inteiros entre `0` e `120`):
- `k = 121` é minúsculo perto de `n = 1.000.000`.
- Um `Counting Sort` cria um vetor `contagem[121]` e ordena tudo em `~2.000.000` operações simples (`O(n)`), muito mais rápido que `O(n log n)`!

---

### Questão 92 `[Avançado]`
**Resolução:**
1. **Vetor muito pequeno, quase ordenado, com registros e chaves repetidas:**
   - **Escolha:** **Insertion Sort**.
   - **Justificativa:** é **estável** (preserva a ordem relativa das chaves repetidas), tem baixíssima sobrecarga constante (sem recursão nem alocação auxiliar, `O(1)` de espaço) e seu melhor caso é **`O(n)`**, sendo extremamente rápido quando o vetor já está quase ordenado.
2. **Grande volume de dados exigindo estabilidade e pior caso `O(n log n)`:**
   - **Escolha:** **Merge Sort**.
   - **Justificativa:** é o único entre os clássicos `O(n log n)` que combina **estabilidade** com **pior caso garantido `O(n log n)`** (Quick Sort pode cair para `O(n²)` e não é estável na forma padrão; Heap Sort tem pior caso `O(n log n)`, mas **não é estável**).

**Exemplo didático:**
- Cenário 1: reordenar uma lista de `15` tarefas que acabou de sofrer `1` pequena edição → **Insertion Sort** termina quase instantaneamente.
- Cenário 2: ordenar `500.000` transações financeiras por `data` mantendo a ordem original de lançamentos no mesmo dia e sem risco de travar no pior caso → **Merge Sort**.


---

# Parte 8 — Complexidade e análise de código

## H. Identificação de custo temporal e espacial

### Questão 93 `[Intermediário]`
**Resolução:**
Para uma lista simplesmente encadeada com `n` nós e **sem ponteiro para o último nó** (mantendo apenas `head`):
- **a) Acessar o primeiro nó:** **`O(1)`** — `head` já guarda diretamente o endereço do primeiro nó.
- **b) Inserir no início:** **`O(1)`** — cria-se o novo nó, aponta-se `novo->proximo = head` e atualiza-se `head = novo`.
- **c) Buscar um valor:** **`O(n)`** — no pior caso (valor no último nó ou ausente), percorre todos os `n` nós.
- **d) Inserir no final:** **`O(n)`** — sem ponteiro `tail`, é preciso caminhar desde `head` pelos `n` nós até achar o último (`atual->proximo == NULL`).
- **e) Contar todos os nós:** **`O(n)`** — sem um campo `qtd` mantido à parte, é necessário percorrer a lista inteira somando `1` por nó.

**Exemplo didático:**
Se a lista tiver `10.000` elementos:
- `a)` e `b)` fazem **1 passo** (`head`).
- `c)`, `d)` e `e)` podem exigir até **10.000 passos** caminhando pelos ponteiros `proximo`.

---

### Questão 94 `[Intermediário]`
**Resolução:**
Para uma pilha encadeada com ponteiro `topo`:
- **PUSH:** **`O(1)`** — aloca o nó e ajusta dois ponteiros (`novo->proximo = p->topo; p->topo = novo;`), independente do tamanho `n`.
- **POP:** **`O(1)`** — salva `p->topo`, avança `p->topo = p->topo->proximo` e libera o nó salvo.
- **TOP / PEEK:** **`O(1)`** — lê diretamente `p->topo->valor` sem percorrer nada.
- **Exibição completa:** **`O(n)`** — precisa percorrer um cursor `atual` do `topo` até `NULL`, visitando cada um dos `n` nós.

**Exemplo didático:**
Mesmo com `1.000.000` de livros empilhados:
- Colocar um livro em cima (`PUSH`), tirar o de cima (`POP`) ou ler a capa do de cima (`TOP`) leva o **mesmo tempo constante**.
- Ler o título de **todos** os livros da pilha (`exibir`) obriga a olhar cada um dos `1.000.000` livros (`O(n)`).

---

### Questão 95 `[Intermediário]`
**Resolução:**
Para uma fila encadeada com ponteiros `inicio` e `fim`:
- **ENQUEUE:** **`O(1)`** — conecta o novo nó diretamente usando `f->fim->proximo = novo; f->fim = novo;`.
- **DEQUEUE:** **`O(1)`** — remove diretamente por `f->inicio` avançando `f->inicio = f->inicio->proximo`.
- **Consulta ao primeiro elemento:** **`O(1)`** — acessa diretamente `f->inicio`.
- **Percurso completo (exibição/busca):** **`O(n)`** — visita todos os `n` nós de `f->inicio` até `NULL`.

**Exemplo didático:**
```text
f->inicio                                f->fim
    v                                      v
  [A] -> [B] -> [C] -> ... -> [Y] -> [Z] -> NULL
  ^                                   ^
DEQUEUE / Consulta: O(1)         ENQUEUE: O(1)
|------------- Percurso completo: O(n) -------------|
```

---

### Questão 96 `[Intermediário]`
**Resolução:**
- **Custo médio esperado:** **`O(1)`** — com uma função Hash que espalha uniformemente as chaves e um fator de carga `α = n/m` controlado (mantido baixo via *rehashing*), cada posição contém em média uma quantidade constante (pequena) de elementos ou sondagens.
- **Pior caso:** **`O(n)`** — ocorre quando muitas ou todas as `n` chaves colidem para o mesmo índice (por uma função Hash ruim ou entrada maliciosa/adversarial), transformando a busca em uma pesquisa linear sobre uma lista de tamanho `n` (no encadeamento) ou sobre todo o vetor (no endereçamento aberto).

**Por que não dizer que "toda busca Hash é sempre O(1)"?**
Porque `O(1)` é uma garantia de **caso médio** sob premissas (boa função Hash + `α` controlado). No pior caso, a complexidade assintótica é **`O(n)`**.

**Exemplo didático:**
Se usarmos `h(k) = k % 10` em uma tabela de tamanho 10 e inserirmos apenas múltiplos de 10 (`10, 20, 30, 40, 50, ...`):
**Todas** as `n` chaves caem no índice `0`! A busca por `500` percorrerá todos os `n` elementos — exatamente `O(n)`.

---

### Questão 97 `[Avançado]`
**Resolução:**
Das `m` operações totais:
- `r` operações são exibições completas da fila, onde a `i`-ésima exibição custa `O(nᵢ)` (sendo `nᵢ` o tamanho da fila naquele momento).
- As demais `m - r` operações são comuns (`ENQUEUE` e `DEQUEUE`), cada uma custando `O(1)`.

Logo, o custo total pode ser expresso como:
\[
T = O\left((m - r) + \sum_{i=1}^{r} n_i\right) = O\left(m + \sum_{i=1}^{r} n_i\right)
\]
*(Como `r <= m`, `(m - r)` simplifica-se para `m` dentro do Big O, pois as `r` chamadas já têm seu custo dominante na soma `∑ nᵢ` quando `nᵢ >= 1`, ou `O(m)` cobre os casos de fila vazia.)*

**Exemplo didático:**
Suponha `m = 7` operações:
1. `ENQUEUE` (`1`) — tamanho vira `1`
2. `ENQUEUE` (`1`) — tamanho vira `2`
3. `EXIBIR` (`n₁ = 2`)
4. `ENQUEUE` (`1`) — tamanho vira `3`
5. `DEQUEUE` (`1`) — tamanho vira `2`
6. `ENQUEUE` (`1`) — tamanho vira `3`
7. `EXIBIR` (`n₂ = 3`)

Custo total: `5` operações constantes + `(2 + 3)` passos de exibição = `10` unidades (`O(m + n₁ + n₂)`).

---

### Questão 98 `[Avançado]`
**Resolução:**
- **Espaço total ocupado pela estrutura:** toda a memória necessária para armazenar os dados da estrutura em si (além de metadados/ponteiros). Uma lista encadeada com `n` nós ocupa **`O(n)`** de espaço total (cada nó armazena seus dados e o ponteiro `proximo`).
- **Espaço auxiliar de uma operação:** memória **adicional** temporária alocada *pela operação/algoritmo* além dos dados de entrada já existentes (variáveis locais, ponteiros auxiliares, vetores temporários, frames de pilha recursiva).

Uma função iterativa que percorre a lista usando apenas um ponteiro temporário `No *atual = head;` utiliza **`O(1)` de espaço auxiliar**, mesmo que a lista em si ocupe **`O(n)` de espaço total**.

**Exemplo didático:**
```c
// Espaco total da lista passada como entrada: O(n)
// Espaco auxiliar da funcao abaixo: O(1) (apenas 'atual' e 'soma')
long somaLista(const No *head) {
    long soma = 0;
    const No *atual = head; // 1 ponteiro extra, independente de n!
    while (atual != NULL) {
        soma += atual->valor;
        atual = atual->proximo;
    }
    return soma;
}
```
*(Já se a função fosse recursiva, cada chamada empilharia um frame na call stack, usando `O(n)` de espaço auxiliar!)*

---

# Parte 9 — Depuração e interpretação de código

## I. Encontre o erro e proponha uma correção

### Questão 99 `[Avançado]`
**Resolução:**
No código original:
```c
void push(Pilha *p, No *novo) {
    novo->proximo = p->topo;
    p->topo = novo;
    p->qtd++;
}
```
**Três verificações/pré-condições ausentes importantes:**
1. **Validar `p != NULL`:** se `p` for nulo, `p->topo` causa falha de segmentação (*segmentation fault*).
2. **Validar `novo != NULL`:** se `novo` for nulo (por exemplo, resultado direto de uma alocação que falhou), `novo->proximo` também causa *segmentation fault*.
3. **Integridade/propriedade de `novo` (ou retorno de status):** a função retorna `void` sem informar ao chamador se teve sucesso, e assume que `novo` é um nó recém-criado que ainda não pertence a outra lista/pilha (caso contrário, alterar `novo->proximo` corromperia a outra estrutura ou criaria ciclos!).

**Versão mais segura (retornando `1` em sucesso e `0` em erro):**
```c
int push(Pilha *p, No *novo) {
    if (p == NULL || novo == NULL) {
        return 0; // erro: ponteiro invalido
    }

    // Pre-condicao de contrato: 'novo' nao deve estar ligado a outra estrutura
    novo->proximo = p->topo;
    p->topo = novo;
    p->qtd++;
    return 1; // sucesso
}
```

**Exemplo didático:**
```c
No *n = malloc(sizeof *n); // suponha que malloc falhou e retornou NULL
if (!push(&pilha, n)) {
    printf("Push rejeitado com seguranca sem travar o programa!\n");
}
```

---

### Questão 100 `[Avançado]`
**Resolução:**
No código original:
```c
Cliente *desenfileirar(Fila *f) {
    Cliente *removido = f->inicio;
    f->inicio = f->inicio->proximo;
    f->qtd--;
    return removido;
}
```
**Problemas identificados:**
1. **Fila inválida (`f == NULL`):** acessar `f->inicio` causa *segmentation fault*.
2. **Fila vazia (`f->inicio == NULL`):** acessar `f->inicio->proximo` causa *segmentation fault* e `f->qtd--` deixaria `qtd` negativo (`-1`).
3. **Remoção do último elemento:** quando havia só 1 nó, `f->inicio` vira `NULL`, mas **`f->fim` continua apontando para o nó removido**. Se o chamador der `free(removido)`, `f->fim` vira um *dangling pointer*, e o próximo `enfileirar` escreverá em memória liberada!
4. **Nó não desconectado:** `removido->proximo` continua apontando para o interior da fila (o antigo segundo nó), expondo a estrutura interna.

**Função corrigida:**
```c
Cliente *desenfileirar(Fila *f) {
    if (f == NULL || f->inicio == NULL) {
        return NULL;
    }

    Cliente *removido = f->inicio;
    f->inicio = removido->proximo;
    removido->proximo = NULL; // desconecta o no da fila
    f->qtd--;

    if (f->inicio == NULL) {
        f->fim = NULL; // fila ficou vazia: atualiza 'fim' tambem!
    }

    return removido;
}
```

**Exemplo didático:**
Se havia 1 cliente `[Joao]` (`inicio == Joao`, `fim == Joao`, `qtd == 1`):
- `removido = Joao`, `f->inicio` recebe `NULL`, `Joao->proximo = NULL`, `f->qtd` vira `0`.
- O `if (f->inicio == NULL)` zera `f->fim = NULL`.
- Agora a fila está 100% consistente e pronta para receber novos clientes ou ser destruída.

---

### Questão 101 `[Intermediário]`
**Resolução:**
Em C, strings terminam com o caractere nulo `'\0'`. Um array `char nome[20];` comporta no máximo **19 caracteres úteis** + `1` byte para o `'\0'`.
O especificador `%s` em `scanf("%s", nome)` **não conhece o tamanho do array** e lê quantos caracteres o usuário digitar até encontrar um espaço ou Enter. Se o usuário digitar 25 letras, `scanf` escreverá além do índice 19, causando **estouro de buffer (*buffer overflow*)** e corrompendo memória adjacente.

**Alternativa 1 — Limitando com `scanf`:**
```c
char nome[20];
if (scanf("%19s", nome) == 1) {
    // leu no maximo 19 caracteres + '\0' automatico
}
```
*(Lembrando que `%19s` ainda para no primeiro espaço em branco.)*

**Alternativa 2 — Usando `fgets()` (recomendada para nomes completos com espaços):**
```c
#include <stdio.h>
#include <string.h>

char nome[20];
if (fgets(nome, sizeof nome, stdin) != NULL) {
    size_t len = strlen(nome);
    if (len > 0 && nome[len - 1] == '\n') {
        nome[len - 1] = '\0'; // remove o '\n' capturado pelo fgets
    } else {
        // linha maior que o buffer: limpa o restante ate '\n' ou EOF
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}
```

**Exemplo didático:**
Se o usuário digitar `"Mariana Aparecida Silva\n"` em `char nome[20]`:
- `scanf("%s", nome)` tenta gravar até `"Mariana"` (para no espaço). Se digitasse `"Pneumoultramicroscopicos"` (24 letras sem espaço), invadiria 5 bytes além do array!
- `fgets(nome, sizeof nome, stdin)` grava exatamente `"Mariana Aparecida S\0"` (19 chars + `\0`), respeitando rigorosamente os 20 bytes do array.

---

### Questão 102 `[Avançado]`
**Resolução:**
Se fizermos:
```c
free(no);
no = no->proximo; // PERIGO! Use-after-free!
```
Após `free(no)`, o bloco de memória foi devolvido ao gerenciador de memória e **não pertence mais ao programa**. Ler `no->proximo` é um acesso inválido à memória liberada (*use-after-free*), resultando em comportamento indefinido: o gerenciador pode já ter sobrescrito os primeiros bytes desse bloco com metadados internos ou outro dado, levando o loop a seguir lixo ou travar com *segmentation fault*.

**Ordem segura (salvar antes → liberar → avançar):**
```c
void liberaLista(No **head) {
    if (head == NULL) return;

    No *atual = *head;
    while (atual != NULL) {
        No *proximo = atual->proximo; // 1. guarda o endereco seguinte ANTES do free
        free(atual);                  // 2. libera o no atual
        atual = proximo;              // 3. avanca usando a variavel local segura
    }
    *head = NULL;
}
```

**Exemplo didático:**
É como atravessar uma ponte de pedras no rio: você precisa **apoiar/olhar a próxima pedra (`proximo = atual->proximo`) antes de explodir a pedra onde está pisando (`free(atual)`)**, e só então pular para `proximo`.

---

### Questão 103 `[Avançado]`
**Resolução:**
**Recursos não liberados:**
1. Os **5 nós (`No`)** alocados dinamicamente para armazenar os elementos da pilha;
2. A própria **estrutura `Pilha`** (caso ela também tenha sido alocada dinamicamente com `malloc`).
Embora sistemas operacionais modernos recuperem a memória quando o processo encerra, em programas de longa duração (servidores, bibliotecas, sistemas embarcados) isso causa *memory leak* progressivo, além de falhar em detectores como Valgrind e AddressSanitizer.

**Rotina de encerramento correta:**
Desempilhar e liberar cada nó até `topo == NULL`, zerar `qtd = 0` e, se a `Pilha` foi alocada no *heap*, liberar a própria `Pilha` ao final.

```c
void destroiPilha(Pilha **p) {
    if (p == NULL || *p == NULL) {
        return;
    }

    No *atual = (*p)->topo;
    while (atual != NULL) {
        No *prox = atual->proximo;
        free(atual);
        atual = prox;
    }

    (*p)->topo = NULL;
    (*p)->qtd = 0;

    free(*p); // libera a estrutura principal (caso tenha sido alocada com malloc)
    *p = NULL;
}
```

**Exemplo didático:**
```c
Pilha *p = malloc(sizeof *p);
if (p != NULL) {
    p->topo = NULL;
    p->qtd = 0;
    for (int i = 1; i <= 5; i++) push(p, i * 10);
    // ... usa a pilha ...
    destroiPilha(&p); // libera os 5 nos + struct Pilha; p fica NULL!
}
```


---

# Parte 10 — Desafios integradores

## J. Projetos práticos

### Questão 104 `[Intermediário]` — Cadastro com lista encadeada
**Resolução:**
Implementação completa em C11 de um cadastro de livros com lista simplesmente encadeada contendo todas as operações solicitadas:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Livro {
    int id;
    char titulo[80];
    char autor[60];
    int ano;
    struct Livro *proximo;
} Livro;

Livro *criarLivro(int id, const char *titulo, const char *autor, int ano) {
    Livro *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return NULL;
    }
    novo->id = id;
    snprintf(novo->titulo, sizeof novo->titulo, "%s", titulo ? titulo : "");
    snprintf(novo->autor, sizeof novo->autor, "%s", autor ? autor : "");
    novo->ano = ano;
    novo->proximo = NULL;
    return novo;
}

int cadastrarInicio(Livro **head, int id, const char *titulo, const char *autor, int ano) {
    if (head == NULL) return 0;
    Livro *novo = criarLivro(id, titulo, autor, ano);
    if (novo == NULL) return 0;

    novo->proximo = *head;
    *head = novo;
    return 1;
}

int cadastrarFinal(Livro **head, int id, const char *titulo, const char *autor, int ano) {
    if (head == NULL) return 0;
    Livro *novo = criarLivro(id, titulo, autor, ano);
    if (novo == NULL) return 0;

    if (*head == NULL) {
        *head = novo;
        return 1;
    }

    Livro *atual = *head;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;
    return 1;
}

Livro *buscarPorId(Livro *head, int id) {
    Livro *atual = head;
    while (atual != NULL) {
        if (atual->id == id) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

int removerPorId(Livro **head, int id) {
    if (head == NULL || *head == NULL) return 0;

    Livro *atual = *head;
    Livro *anterior = NULL;

    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) return 0; // nao encontrado

    if (anterior == NULL) {
        *head = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    return 1;
}

int contarLivros(const Livro *head) {
    int total = 0;
    for (const Livro *atual = head; atual != NULL; atual = atual->proximo) {
        total++;
    }
    return total;
}

void listarLivros(const Livro *head) {
    if (head == NULL) {
        printf("Cadastro vazio.\n");
        return;
    }
    for (const Livro *atual = head; atual != NULL; atual = atual->proximo) {
        printf("[%d] \"%s\" - %s (%d)\n",
               atual->id, atual->titulo, atual->autor, atual->ano);
    }
}

void liberarLista(Livro **head) {
    if (head == NULL) return;
    Livro *atual = *head;
    while (atual != NULL) {
        Livro *prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    *head = NULL;
}
```

**Tabela de complexidade temporal (lista com `n` livros e apenas ponteiro `head`):**

| Operação | Melhor caso | Pior caso | Observação |
|---|---:|---:|---|
| Cadastrar no início | `O(1)` | `O(1)` | Apenas ajusta `head` |
| Cadastrar no final | `O(1)` (lista vazia) | `O(n)` | Percorre até o último nó |
| Listar todos os livros | `O(n)` | `O(n)` | Visita todos os `n` nós |
| Buscar por ID | `O(1)` (1º nó) | `O(n)` | Pode percorrer toda a lista |
| Remover por ID | `O(1)` (1º nó) | `O(n)` | Precisa localizar o nó e seu anterior |
| Contar os livros | `O(n)` | `O(n)` | Percorre toda a lista (seria `O(1)` com contador extra) |
| Liberar toda a lista | `O(n)` | `O(n)` | Executa `free` em cada um dos `n` nós |

**Exemplo didático (fluxo de teste no `main`):**
```c
int main(void) {
    Livro *acervo = NULL;

    cadastrarInicio(&acervo, 2, "C Completo e Total", "Schildt", 1997);
    cadastrarInicio(&acervo, 1, "Algoritmos", "Cormen", 2012);
    cadastrarFinal(&acervo, 3, "Codigo Limpo", "Martin", 2009);

    printf("Total de livros: %d\n", contarLivros(acervo)); // 3
    listarLivros(acervo);

    Livro *achado = buscarPorId(acervo, 2);
    if (achado != NULL) {
        printf("Encontrado: %s\n", achado->titulo);
    }

    removerPorId(&acervo, 1);  // remove cabeca
    removerPorId(&acervo, 99); // inexistente -> retorna 0
    printf("Apos remocao (%d livros):\n", contarLivros(acervo));
    listarLivros(acervo);

    liberarLista(&acervo);
    return 0;
}
```

---

### Questão 105 `[Intermediário]` — Pilha de livros
**Resolução:**
Implementação com `push`, `pop` (retornando `NoLivro *` ou tratando falha), `peek`, `mostraPilha` e `apagaPilha`:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct LivroNo {
    int id;
    char titulo[80];
    struct LivroNo *proximo;
} LivroNo;

typedef struct PilhaLivros {
    LivroNo *topo;
    int qtd;
} PilhaLivros;

void inicializaPilhaLivros(PilhaLivros *p) {
    if (p == NULL) return;
    p->topo = NULL;
    p->qtd = 0;
}

int pushLivro(PilhaLivros *p, int id, const char *titulo) {
    if (p == NULL) return 0;

    LivroNo *novo = malloc(sizeof *novo);
    if (novo == NULL) return 0;

    novo->id = id;
    snprintf(novo->titulo, sizeof novo->titulo, "%s", titulo ? titulo : "");
    novo->proximo = p->topo;
    p->topo = novo;
    p->qtd++;
    return 1;
}

/* Desconecta e retorna o no do topo; o chamador deve liberar com free(). */
LivroNo *popLivro(PilhaLivros *p) {
    if (p == NULL || p->topo == NULL) {
        return NULL;
    }

    LivroNo *removido = p->topo;
    p->topo = removido->proximo;
    removido->proximo = NULL;
    p->qtd--;
    return removido;
}

const LivroNo *peekLivro(const PilhaLivros *p) {
    if (p == NULL) return NULL;
    return p->topo;
}

void mostraPilha(const PilhaLivros *p) {
    if (p == NULL || p->topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }
    printf("=== Pilha (%d livro(s)) ===\n", p->qtd);
    for (const LivroNo *atual = p->topo; atual != NULL; atual = atual->proximo) {
        printf("  [%d] %s\n", atual->id, atual->titulo);
    }
}

void apagaPilha(PilhaLivros *p) {
    if (p == NULL) return;
    LivroNo *atual = p->topo;
    while (atual != NULL) {
        LivroNo *prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    p->topo = NULL;
    p->qtd = 0;
}
```

**Exemplo didático (executando exatamente a sequência solicitada):**
```c
int main(void) {
    PilhaLivros p;
    inicializaPilhaLivros(&p);

    // 1. Inserir tres livros
    pushLivro(&p, 1, "Estruturas de Dados");
    pushLivro(&p, 2, "Linguagem C");
    pushLivro(&p, 3, "Sistemas Operacionais");

    // 2. Consultar o topo
    const LivroNo *topo = peekLivro(&p);
    if (topo != NULL) {
        printf("Topo atual: [%d] %s\n", topo->id, topo->titulo); // [3] Sistemas Operacionais
    }

    // 3. Remover dois livros (sem perder o endereco e liberando corretamente)
    for (int i = 0; i < 2; i++) {
        LivroNo *rem = popLivro(&p);
        if (rem != NULL) {
            printf("Removido: [%d] %s\n", rem->id, rem->titulo);
            free(rem);
        }
    }

    // 4. Inserir outro e exibir a pilha
    pushLivro(&p, 4, "Redes de Computadores");
    mostraPilha(&p); // Exibe: [4] Redes de Computadores -> [1] Estruturas de Dados

    // 5. Teste de POP em pilha vazia apos apagar tudo
    apagaPilha(&p);
    if (popLivro(&p) == NULL) {
        printf("POP em pilha vazia tratado com seguranca.\n");
    }
    return 0;
}
```

---

### Questão 106 `[Intermediário]` — Fila de atendimento
**Resolução:**
Implementação dinâmica garantindo **`O(1)`** para `enfileirar` e `desenfileirar` via ponteiros `inicio` e `fim`:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Cliente {
    char nome[60];
    int ficha;
    char tipoAtendimento[30];
    struct Cliente *proximo;
} Cliente;

typedef struct Fila {
    Cliente *inicio;
    Cliente *fim;
    int qtd;
} Fila;

void inicializaFila(Fila *f) {
    if (f == NULL) return;
    f->inicio = NULL;
    f->fim = NULL;
    f->qtd = 0;
}

int enfileirarCliente(Fila *f, const char *nome, int ficha, const char *tipo) {
    if (f == NULL) return 0;

    Cliente *novo = malloc(sizeof *novo);
    if (novo == NULL) return 0;

    snprintf(novo->nome, sizeof novo->nome, "%s", nome ? nome : "");
    novo->ficha = ficha;
    snprintf(novo->tipoAtendimento, sizeof novo->tipoAtendimento, "%s", tipo ? tipo : "");
    novo->proximo = NULL;

    if (f->inicio == NULL) {
        f->inicio = novo;
    } else {
        f->fim->proximo = novo;
    }
    f->fim = novo;
    f->qtd++;
    return 1;
}

Cliente *desenfileirarCliente(Fila *f) {
    if (f == NULL || f->inicio == NULL) {
        return NULL;
    }
    Cliente *removido = f->inicio;
    f->inicio = removido->proximo;
    removido->proximo = NULL;
    f->qtd--;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    return removido;
}

const Cliente *proximoAtendimento(const Fila *f) {
    if (f == NULL) return NULL;
    return f->inicio;
}

int quantidadeAguardando(const Fila *f) {
    return (f != NULL) ? f->qtd : 0;
}

void exibirFila(const Fila *f) {
    if (f == NULL || f->inicio == NULL) {
        printf("Fila vazia.\n");
        return;
    }
    printf("=== Fila de Atendimento (%d aguardando) ===\n", f->qtd);
    for (const Cliente *c = f->inicio; c != NULL; c = c->proximo) {
        printf("  Ficha #%d | %-15s | %s\n", c->ficha, c->nome, c->tipoAtendimento);
    }
}

void liberarFila(Fila *f) {
    if (f == NULL) return;
    Cliente *atual = f->inicio;
    while (atual != NULL) {
        Cliente *prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    f->inicio = NULL;
    f->fim = NULL;
    f->qtd = 0;
}
```

**Exemplo didático (simulação de atendimento):**
```c
int main(void) {
    Fila f;
    inicializaFila(&f);

    enfileirarCliente(&f, "Ana", 101, "Caixa");
    enfileirarCliente(&f, "Bruno", 102, "Prioritario");
    enfileirarCliente(&f, "Carla", 103, "Gerencia");

    exibirFila(&f);

    const Cliente *prox = proximoAtendimento(&f);
    if (prox) printf("Proximo da fila: %s (#%d)\n", prox->nome, prox->ficha);

    Cliente *atendido = desenfileirarCliente(&f);
    if (atendido) {
        printf("Atendendo agora: %s (#%d)\n", atendido->nome, atendido->ficha);
        free(atendido);
    }

    printf("Restantes aguardando: %d\n", quantidadeAguardando(&f)); // 2
    liberarFila(&f);
    return 0;
}
```

---

### Questão 107 `[Avançado]` — Tabela Hash de estudantes
**Resolução:**
Implementação completa de tabela Hash com **encadeamento separado**, função Hash modular para matrícula, inserção (atualizando ou evitando duplicata), busca, remoção, exibição das posições, cálculo do fator de carga e liberação total:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Estudante {
    int matricula;
    char nome[60];
    char curso[50];
    struct Estudante *proximo;
} Estudante;

typedef struct TabelaHash {
    Estudante **buckets;
    int capacidade;
    int qtd;
} TabelaHash;

static int hashMatricula(int matricula, int capacidade) {
    int h = matricula % capacidade;
    return (h < 0) ? h + capacidade : h;
}

TabelaHash *criaTabela(int capacidade) {
    if (capacidade <= 0) return NULL;
    TabelaHash *t = malloc(sizeof *t);
    if (t == NULL) return NULL;

    t->buckets = calloc((size_t)capacidade, sizeof *t->buckets);
    if (t->buckets == NULL) {
        free(t);
        return NULL;
    }
    t->capacidade = capacidade;
    t->qtd = 0;
    return t;
}

Estudante *buscaEstudante(const TabelaHash *t, int matricula) {
    if (t == NULL) return NULL;
    int idx = hashMatricula(matricula, t->capacidade);

    for (Estudante *e = t->buckets[idx]; e != NULL; e = e->proximo) {
        if (e->matricula == matricula) {
            return e;
        }
    }
    return NULL;
}

int insereEstudante(TabelaHash *t, int matricula, const char *nome, const char *curso) {
    if (t == NULL) return 0;

    // Se ja existir, atualiza os dados sem duplicar matricula
    Estudante *existente = buscaEstudante(t, matricula);
    if (existente != NULL) {
        snprintf(existente->nome, sizeof existente->nome, "%s", nome ? nome : "");
        snprintf(existente->curso, sizeof existente->curso, "%s", curso ? curso : "");
        return 1;
    }

    Estudante *novo = malloc(sizeof *novo);
    if (novo == NULL) return 0;

    novo->matricula = matricula;
    snprintf(novo->nome, sizeof novo->nome, "%s", nome ? nome : "");
    snprintf(novo->curso, sizeof novo->curso, "%s", curso ? curso : "");

    int idx = hashMatricula(matricula, t->capacidade);
    novo->proximo = t->buckets[idx];
    t->buckets[idx] = novo;
    t->qtd++;
    return 1;
}

int removeEstudante(TabelaHash *t, int matricula) {
    if (t == NULL) return 0;
    int idx = hashMatricula(matricula, t->capacidade);

    Estudante *atual = t->buckets[idx];
    Estudante *anterior = NULL;

    while (atual != NULL && atual->matricula != matricula) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) return 0;

    if (anterior == NULL) {
        t->buckets[idx] = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    free(atual);
    t->qtd--;
    return 1;
}

double fatorCarga(const TabelaHash *t) {
    if (t == NULL || t->capacidade == 0) return 0.0;
    return (double)t->qtd / (double)t->capacidade;
}

void exibeTabela(const TabelaHash *t) {
    if (t == NULL) return;
    printf("=== Tabela Hash (qtd=%d, m=%d, alpha=%.2f) ===\n",
           t->qtd, t->capacidade, fatorCarga(t));
    for (int i = 0; i < t->capacidade; i++) {
        printf("[%d]: ", i);
        if (t->buckets[i] == NULL) {
            printf("NULL\n");
        } else {
            for (const Estudante *e = t->buckets[i]; e != NULL; e = e->proximo) {
                printf("(%d: %s - %s) -> ", e->matricula, e->nome, e->curso);
            }
            printf("NULL\n");
        }
    }
}

void liberaTabela(TabelaHash **t) {
    if (t == NULL || *t == NULL) return;
    for (int i = 0; i < (*t)->capacidade; i++) {
        Estudante *atual = (*t)->buckets[i];
        while (atual != NULL) {
            Estudante *prox = atual->proximo;
            free(atual);
            atual = prox;
        }
    }
    free((*t)->buckets);
    free(*t);
    *t = NULL;
}
```

**Exemplo didático (forçando colisões no índice `3` com `m = 7`):**
```c
int main(void) {
    TabelaHash *th = criaTabela(7);

    // 10, 17, 24 e 31 todos tem resto 3 mod 7 -> colidem propositalmente!
    insereEstudante(th, 10, "Ana", "Computacao");
    insereEstudante(th, 17, "Bruno", "Engenharia");
    insereEstudante(th, 24, "Caio", "Matematica");
    insereEstudante(th, 31, "Dora", "Fisica");
    insereEstudante(th, 12, "Eva", "Sistemas"); // resto 5 mod 7

    exibeTabela(th); // Mostra lista encadeada com 4 estudantes no indice [3]

    Estudante *e = buscaEstudante(th, 24);
    if (e) printf("Encontrado: %s (%s)\n", e->nome, e->curso);

    removeEstudante(th, 17);
    printf("Novo fator de carga apos remocao: %.2f\n", fatorCarga(th)); // 4/7 = 0.57

    liberaTabela(&th);
    return 0;
}
```

---

### Questão 108 `[Avançado]` — Laboratório de ordenação
**Resolução:**
Programa unificado em C que executa os 6 algoritmos sobre cópias idênticas do vetor original, contabilizando **comparações (`cmp`)** e **movimentações/trocas (`mov`)** para os 4 tipos de entrada:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Metricas {
    long comparacoes;
    long movimentacoes;
} Metricas;

static void trocaM(int *a, int *b, Metricas *m) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
    m->movimentacoes += 3; // 3 atribuicoes envolvidas na troca
}

Metricas runInsertion(int v[], int n) {
    Metricas m = {0, 0};
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        m.movimentacoes++;
        int j = i - 1;
        while (j >= 0) {
            m.comparacoes++;
            if (v[j] > chave) {
                v[j + 1] = v[j];
                m.movimentacoes++;
                j--;
            } else {
                break;
            }
        }
        v[j + 1] = chave;
        m.movimentacoes++;
    }
    return m;
}

Metricas runSelection(int v[], int n) {
    Metricas m = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            m.comparacoes++;
            if (v[j] < v[minIdx]) minIdx = j;
        }
        if (minIdx != i) trocaM(&v[i], &v[minIdx], &m);
    }
    return m;
}

Metricas runBubble(int v[], int n) {
    Metricas m = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            m.comparacoes++;
            if (v[j] > v[j + 1]) {
                trocaM(&v[j], &v[j + 1], &m);
                trocou = 1;
            }
        }
        if (!trocou) break;
    }
    return m;
}

static void mergeM(int v[], int ini, int meio, int fim, Metricas *m) {
    int n = fim - ini + 1;
    int *aux = malloc((size_t)n * sizeof *aux);
    if (!aux) return;
    int i = ini, j = meio + 1, k = 0;

    while (i <= meio && j <= fim) {
        m->comparacoes++;
        if (v[i] <= v[j]) aux[k++] = v[i++];
        else              aux[k++] = v[j++];
        m->movimentacoes++;
    }
    while (i <= meio) { aux[k++] = v[i++]; m->movimentacoes++; }
    while (j <= fim)  { aux[k++] = v[j++]; m->movimentacoes++; }
    for (k = 0; k < n; k++) { v[ini + k] = aux[k]; m->movimentacoes++; }
    free(aux);
}

static void mergeSortM(int v[], int ini, int fim, Metricas *m) {
    if (ini >= fim) return;
    int meio = ini + (fim - ini) / 2;
    mergeSortM(v, ini, meio, m);
    mergeSortM(v, meio + 1, fim, m);
    mergeM(v, ini, meio, fim, m);
}

Metricas runMerge(int v[], int n) {
    Metricas m = {0, 0};
    mergeSortM(v, 0, n - 1, &m);
    return m;
}

static int particionaM(int v[], int ini, int fim, Metricas *m) {
    int meio = ini + (fim - ini) / 2;
    trocaM(&v[meio], &v[fim], m);
    int pivo = v[fim];
    int i = ini - 1;
    for (int j = ini; j < fim; j++) {
        m->comparacoes++;
        if (v[j] <= pivo) {
            i++;
            if (i != j) trocaM(&v[i], &v[j], m);
        }
    }
    if (i + 1 != fim) trocaM(&v[i + 1], &v[fim], m);
    return i + 1;
}

static void quickSortM(int v[], int ini, int fim, Metricas *m) {
    if (ini < fim) {
        int p = particionaM(v, ini, fim, m);
        quickSortM(v, ini, p - 1, m);
        quickSortM(v, p + 1, fim, m);
    }
}

Metricas runQuick(int v[], int n) {
    Metricas m = {0, 0};
    quickSortM(v, 0, n - 1, &m);
    return m;
}

static void heapifyM(int v[], int n, int i, Metricas *m) {
    int maior = i, esq = 2 * i + 1, dir = 2 * i + 2;
    if (esq < n) { m->comparacoes++; if (v[esq] > v[maior]) maior = esq; }
    if (dir < n) { m->comparacoes++; if (v[dir] > v[maior]) maior = dir; }
    if (maior != i) {
        trocaM(&v[i], &v[maior], m);
        heapifyM(v, n, maior, m);
    }
}

Metricas runHeap(int v[], int n) {
    Metricas m = {0, 0};
    for (int i = n / 2 - 1; i >= 0; i--) heapifyM(v, n, i, &m);
    for (int i = n - 1; i > 0; i--) {
        trocaM(&v[0], &v[i], &m);
        heapifyM(v, i, 0, &m);
    }
    return m;
}

static void testaEntrada(const char *nome, const int base[], int n) {
    struct { const char *alg; Metricas (*fn)(int *, int); } algs[] = {
        {"Insertion", runInsertion}, {"Selection", runSelection},
        {"Bubble",    runBubble},    {"Merge",     runMerge},
        {"Quick",     runQuick},     {"Heap",      runHeap}
    };
    int *copia = malloc((size_t)n * sizeof *copia);
    if (!copia) return;

    printf("\n--- Entrada: %s (n=%d) ---\n", nome, n);
    for (int a = 0; a < 6; a++) {
        memcpy(copia, base, (size_t)n * sizeof *copia);
        Metricas m = algs[a].fn(copia, n);
        printf("%-10s | cmp=%4ld | mov=%4ld | final: [", algs[a].alg, m.comparacoes, m.movimentacoes);
        for (int i = 0; i < n; i++) printf("%d%s", copia[i], i + 1 < n ? "," : "");
        printf("]\n");
    }
    free(copia);
}

int main(void) {
    int aleat[] = {8, 3, 7, 1, 9, 2, 6, 4};
    int orden[] = {1, 2, 3, 4, 6, 7, 8, 9};
    int inver[] = {9, 8, 7, 6, 4, 3, 2, 1};
    int repet[] = {5, 2, 5, 1, 2, 5, 1, 2};

    testaEntrada("Aleatoria", aleat, 8);
    testaEntrada("Ordenada",  orden, 8);
    testaEntrada("Inversa",   inver, 8);
    testaEntrada("Repetida",  repet, 8);
    return 0;
}
```

**Exemplo didático (comparação e explicação das variações para `n = 8`):**
- **Entrada Ordenada:** `Insertion` (7 cmp) e `Bubble otimizado` (7 cmp, 0 trocas) disparam na frente porque detectam que nada está fora de lugar; já `Selection` continua fazendo `28` comparações (`n(n-1)/2`) cegamente.
- **Entrada Inversa:** `Insertion` (28 cmp) e `Bubble` (28 cmp, 28 trocas = 84 mov) sofrem o pior caso quadrático; `Merge` e `Heap` mantêm comportamento `O(n log n)` muito estável.
- **Entrada com Repetição:** `Merge` não altera comportamento; no `Quick` (Lomuto simples), muitos elementos iguais podem gerar partições menos equilibradas se não usar partição 3-vias.

---

### Questão 109 `[Avançado]` — Sistema integrado de biblioteca
**Resolução:**

#### 1. Arquitetura e decisões de projeto
Em um sistema de biblioteca bem projetado, **um único registro `Livro` no *heap*** deve ser a fonte de verdade, enquanto as estruturas auxiliares armazenam **referências (ponteiros)** ou metadados operacionais, evitando duplicação inconsistente de dados:
- **Lista encadeada (`ListaLivros`) — dona dos registros:** mantém todos os `Livro` cadastrados (`head`, `qtd`). Responsável por criar e liberar a memória de cada `Livro` ao encerrar.
- **Tabela Hash (`HashLivros`) — índice de busca por código:** vetor de buckets com encadeamento separado contendo nós de índice `(int codigo, Livro *ref)` apontando para os livros na lista principal. Garante localização por código em **`O(1)` médio**.
- **Fila (`FilaEmprestimos`) — solicitações FIFO:** guarda pedidos `{codigoLivro, nomeUsuario}` por ordem de chegada (`inicio`, `fim`, `qtd`), garantindo **`O(1)`** no enfileiramento e atendimento.
- **Pilha (`PilhaHistorico`) — histórico LIFO para desfazer (*undo*):** registra ações recentes (`CADASTRO`, `EMPRESTIMO`) para desfazer a última operação em **`O(1)`**.
- **Ordenação (Merge Sort sobre vetor temporário de ponteiros `Livro **`):** ao listar por título ou ano, copiamos os `n` ponteiros da lista para um vetor auxiliar de tamanho `n` e aplicamos **Merge Sort** (**`O(n log n)`** estável no pior caso) sem alterar a ordem física da lista encadeada.

#### 2. Invariantes e complexidades
- **Invariante Lista ↔ Hash:** todo livro existente na lista tem exatamente uma entrada correspondente na tabela Hash (e nenhuma entrada na Hash aponta para livro já removido).
- **Invariante Fila:** se `qtd == 0`, então `inicio == NULL` e `fim == NULL`.
- **Invariante Pilha:** `topo` sempre aponta para a operação reversível mais recente (ou `NULL` se `qtd == 0`).
- **Complexidades:** cadastrar livro (`O(1)` no início da lista + `O(1)` médio na Hash); buscar por código (`O(1)` médio na Hash); solicitar/atender empréstimo (`O(1)` na fila); registrar/desfazer operação (`O(1)` na pilha); listar ordenado por título/ano (`O(n log n)`).

#### 3. Implementação integrada e estratégia de liberação de memória
Ao encerrar o programa, cada estrutura libera **apenas seus próprios nós internos** — e somente a `ListaLivros` dá `free()` nos structs `Livro` propriamente ditos (evitando *double free*):

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Livro {
    int codigo;
    char titulo[80];
    int ano;
    int emprestado;
    struct Livro *proximo;
} Livro;

/* --- Hash (indice por codigo -> aponta para Livro da lista) --- */
typedef struct HashNo {
    int codigo;
    Livro *livro;
    struct HashNo *proximo;
} HashNo;

typedef struct HashLivros {
    HashNo **buckets;
    int cap;
} HashLivros;

/* --- Fila de emprestimos (FIFO) --- */
typedef struct PedidoNo {
    int codigoLivro;
    char usuario[50];
    struct PedidoNo *proximo;
} PedidoNo;

typedef struct FilaPedidos {
    PedidoNo *inicio, *fim;
    int qtd;
} FilaPedidos;

/* --- Pilha de historico para Undo (LIFO) --- */
typedef enum { ACAO_EMPRESTAR = 1 } TipoAcao;

typedef struct AcaoNo {
    TipoAcao tipo;
    int codigoLivro;
    struct AcaoNo *proximo;
} AcaoNo;

typedef struct PilhaAcoes {
    AcaoNo *topo;
} PilhaAcoes;

/* --- Estrutura agregadora da Biblioteca --- */
typedef struct Biblioteca {
    Livro *lista;
    int totalLivros;
    HashLivros hash;
    FilaPedidos fila;
    PilhaAcoes historico;
} Biblioteca;

static int hashCod(int cod, int cap) {
    int h = cod % cap;
    return h < 0 ? h + cap : h;
}

int initBiblioteca(Biblioteca *b, int capHash) {
    if (!b || capHash <= 0) return 0;
    b->lista = NULL;
    b->totalLivros = 0;
    b->hash.cap = capHash;
    b->hash.buckets = calloc((size_t)capHash, sizeof *b->hash.buckets);
    if (!b->hash.buckets) return 0;
    b->fila.inicio = b->fila.fim = NULL;
    b->fila.qtd = 0;
    b->historico.topo = NULL;
    return 1;
}

Livro *buscarCodigo(const Biblioteca *b, int codigo) {
    int idx = hashCod(codigo, b->hash.cap);
    for (HashNo *n = b->hash.buckets[idx]; n != NULL; n = n->proximo) {
        if (n->codigo == codigo) return n->livro;
    }
    return NULL;
}

int cadastrarLivro(Biblioteca *b, int codigo, const char *titulo, int ano) {
    if (!b || buscarCodigo(b, codigo) != NULL) return 0;

    Livro *novo = malloc(sizeof *novo);
    HashNo *hn = malloc(sizeof *hn);
    if (!novo || !hn) {
        free(novo);
        free(hn);
        return 0;
    }

    novo->codigo = codigo;
    snprintf(novo->titulo, sizeof novo->titulo, "%s", titulo);
    novo->ano = ano;
    novo->emprestado = 0;
    novo->proximo = b->lista;
    b->lista = novo;
    b->totalLivros++;

    int idx = hashCod(codigo, b->hash.cap);
    hn->codigo = codigo;
    hn->livro = novo;
    hn->proximo = b->hash.buckets[idx];
    b->hash.buckets[idx] = hn;
    return 1;
}

int solicitarEmprestimo(Biblioteca *b, int codigoLivro, const char *usuario) {
    if (!b) return 0;
    PedidoNo *p = malloc(sizeof *p);
    if (!p) return 0;
    p->codigoLivro = codigoLivro;
    snprintf(p->usuario, sizeof p->usuario, "%s", usuario);
    p->proximo = NULL;

    if (!b->fila.inicio) b->fila.inicio = p;
    else b->fila.fim->proximo = p;
    b->fila.fim = p;
    b->fila.qtd++;
    return 1;
}

int processarProximoEmprestimo(Biblioteca *b) {
    if (!b || !b->fila.inicio) return 0;
    PedidoNo *ped = b->fila.inicio;
    b->fila.inicio = ped->proximo;
    if (!b->fila.inicio) b->fila.fim = NULL;
    b->fila.qtd--;

    Livro *lv = buscarCodigo(b, ped->codigoLivro);
    if (lv && !lv->emprestado) {
        AcaoNo *ac = malloc(sizeof *ac);
        if (ac) {
            lv->emprestado = 1;
            ac->tipo = ACAO_EMPRESTAR;
            ac->codigoLivro = lv->codigo;
            ac->proximo = b->historico.topo;
            b->historico.topo = ac;
            printf("Emprestimo concedido: \"%s\" para %s\n", lv->titulo, ped->usuario);
        }
    } else {
        printf("Solicitacao recusada para codigo %d (%s).\n", ped->codigoLivro, ped->usuario);
    }
    free(ped);
    return 1;
}

int desfazerUltimaOperacao(Biblioteca *b) {
    if (!b || !b->historico.topo) return 0;
    AcaoNo *ac = b->historico.topo;
    b->historico.topo = ac->proximo;

    if (ac->tipo == ACAO_EMPRESTAR) {
        Livro *lv = buscarCodigo(b, ac->codigoLivro);
        if (lv) {
            lv->emprestado = 0;
            printf("Undo: emprestimo de \"%s\" cancelado.\n", lv->titulo);
        }
    }
    free(ac);
    return 1;
}

/* Merge Sort estavel em vetor auxiliar de ponteiros por ano (e titulo) */
static void mergeLivros(Livro **v, int ini, int meio, int fim) {
    int n = fim - ini + 1;
    Livro **aux = malloc((size_t)n * sizeof *aux);
    if (!aux) return;
    int i = ini, j = meio + 1, k = 0;
    while (i <= meio && j <= fim) {
        if (v[i]->ano <= v[j]->ano) aux[k++] = v[i++];
        else                        aux[k++] = v[j++];
    }
    while (i <= meio) aux[k++] = v[i++];
    while (j <= fim)  aux[k++] = v[j++];
    for (k = 0; k < n; k++) v[ini + k] = aux[k];
    free(aux);
}

static void mergeSortLivros(Livro **v, int ini, int fim) {
    if (ini >= fim) return;
    int meio = ini + (fim - ini) / 2;
    mergeSortLivros(v, ini, meio);
    mergeSortLivros(v, meio + 1, fim);
    mergeLivros(v, ini, meio, fim);
}

void listarOrdenadoPorAno(const Biblioteca *b) {
    if (!b || b->totalLivros == 0) {
        printf("Acervo vazio.\n");
        return;
    }
    Livro **vet = malloc((size_t)b->totalLivros * sizeof *vet);
    if (!vet) return;

    int idx = 0;
    for (Livro *l = b->lista; l != NULL; l = l->proximo) vet[idx++] = l;
    mergeSortLivros(vet, 0, b->totalLivros - 1);

    printf("=== Acervo Ordenado por Ano ===\n");
    for (int i = 0; i < b->totalLivros; i++) {
        printf("  [%d] (%d) %s [%s]\n",
               vet[i]->codigo, vet[i]->ano, vet[i]->titulo,
               vet[i]->emprestado ? "Emprestado" : "Disponivel");
    }
    free(vet);
}

/* Estrategia limpa de liberacao: cada estrutura libera seus proprios nos */
void destruirBiblioteca(Biblioteca *b) {
    if (!b) return;

    for (int i = 0; i < b->hash.cap; i++) {
        HashNo *hn = b->hash.buckets[i];
        while (hn) {
            HashNo *prox = hn->proximo;
            free(hn);
            hn = prox;
        }
    }
    free(b->hash.buckets);

    PedidoNo *ped = b->fila.inicio;
    while (ped) {
        PedidoNo *prox = ped->proximo;
        free(ped);
        ped = prox;
    }

    AcaoNo *ac = b->historico.topo;
    while (ac) {
        AcaoNo *prox = ac->proximo;
        free(ac);
        ac = prox;
    }

    Livro *lv = b->lista;
    while (lv) {
        Livro *prox = lv->proximo;
        free(lv);
        lv = prox;
    }
}
```

**Exemplo didático (fluxo completo integrando as 5 estruturas):**
```c
int main(void) {
    Biblioteca bib;
    if (!initBiblioteca(&bib, 11)) return 1;

    cadastrarLivro(&bib, 101, "Algoritmos", 2012);
    cadastrarLivro(&bib, 205, "Linguagem C", 1988);
    cadastrarLivro(&bib, 310, "Estruturas de Dados", 2020);

    // 1. Fila recebe pedidos em ordem de chegada
    solicitarEmprestimo(&bib, 205, "Ana");
    solicitarEmprestimo(&bib, 205, "Bruno"); // mesmo livro!

    // 2. Processa os pedidos (Ana recebe, Bruno e recusado pois ja foi emprestado)
    processarProximoEmprestimo(&bib);
    processarProximoEmprestimo(&bib);

    // 3. Lista ordenada por ano (Merge Sort: 1988, 2012, 2020)
    listarOrdenadoPorAno(&bib);

    // 4. Pilha desfaz o ultimo emprestimo (devolve "Linguagem C" para Disponivel)
    desfazerUltimaOperacao(&bib);
    listarOrdenadoPorAno(&bib);

    // 5. Libera toda a memoria sem vazamentos nem double free
    destruirBiblioteca(&bib);
    return 0;
}
```
