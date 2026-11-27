# Super Revisão — Estruturas de Dados e Algoritmos em C

> Material de revisão abrangente sobre **listas, pilhas, filas, tabelas Hash, algoritmos de ordenação, análise de complexidade, ponteiros e gerenciamento de memória em C**. Os exemplos priorizam implementações com `struct`, ponteiros e alocação dinâmica.

---

## Como utilizar este material

Esta revisão foi organizada para três formas de estudo:

1. **Revisão conceitual:** leia as definições, propriedades e comparações.
2. **Treino de execução:** acompanhe os diagramas e simule as alterações nos ponteiros e nos arrays.
3. **Preparação para avaliação:** resolva os exercícios sem consultar o gabarito e depois confira suas respostas.

O foco é compreender não apenas *o que* cada estrutura faz, mas também **como ela é representada na memória, quais operações realiza e quanto custa executá-las**.

## Sumário

1. [Fundamentos de estruturas de dados](#1-fundamentos-de-estruturas-de-dados)
2. [Fundamentos de C: structs, ponteiros e memória](#2-fundamentos-de-c-structs-ponteiros-e-memória)
3. [Listas encadeadas](#3-listas-encadeadas)
4. [Pilhas (Stacks)](#4-pilhas-stacks)
5. [Filas (Queues)](#5-filas-queues)
6. [Tabelas Hash](#6-tabelas-hash)
7. [Algoritmos de ordenação](#7-algoritmos-de-ordenação)
8. [Comparação geral das estruturas](#8-comparação-geral-das-estruturas)
9. [Tabela consolidada de complexidades](#9-tabela-consolidada-de-complexidades)
10. [Padrões de implementação em C](#10-padrões-de-implementação-em-c)
11. [Erros frequentes e cuidados](#11-erros-frequentes-e-cuidados)
12. [Como analisar um algoritmo em uma prova](#12-como-analisar-um-algoritmo-em-uma-prova)
13. [Exercícios de revisão](#13-exercícios-de-revisão)
14. [Gabarito comentado](#14-gabarito-comentado)
15. [Checklist final de estudos](#15-checklist-final-de-estudos)
16. [Resumo de última hora](#16-resumo-de-última-hora)

---

# 1. Fundamentos de estruturas de dados

## 1.1. O que é uma estrutura de dados?

Uma **estrutura de dados** é uma forma organizada de armazenar e relacionar informações na memória, permitindo realizar operações como inserção, remoção, consulta, atualização e percurso.

A escolha da estrutura influencia diretamente a eficiência do programa. Uma estrutura pode tornar determinada operação muito rápida e outra relativamente lenta.

Exemplos:

- Uma **pilha** é adequada quando o último elemento inserido deve ser o primeiro removido.
- Uma **fila** é adequada quando os elementos devem ser atendidos na ordem de chegada.
- Uma **lista encadeada** facilita inserções e remoções em posições conhecidas, sem exigir deslocamento de todos os elementos.
- Uma **tabela Hash** permite localizar elementos rapidamente em média, quando a função de dispersão distribui bem as chaves.
- Um **algoritmo de ordenação** reorganiza dados de acordo com uma chave ou critério.

## 1.2. Tipos de estruturas estudadas

### Estruturas lineares

Os elementos são organizados em uma sequência lógica.

- Lista encadeada.
- Pilha.
- Fila.
- Vetor/array.

### Estruturas associativas

Organizam valores a partir de chaves, permitindo localizar um dado pela chave utilizada.

- Tabela Hash.

### Observação

Pilhas e filas podem ser implementadas sobre arrays ou listas encadeadas. Elas são definidas principalmente pelo **comportamento das operações**, não pela forma física de armazenamento.

## 1.3. Estrutura lógica versus representação na memória

É importante distinguir a regra de funcionamento da maneira como os dados são armazenados.

| Conceito | O que define? | Exemplo |
|---|---|---|
| Tipo abstrato de dados (TAD) | Operações permitidas e comportamento esperado | Pilha: PUSH, POP e TOP |
| Implementação | Como a estrutura é representada | Pilha por vetor ou por lista encadeada |
| Algoritmo | Passos para realizar uma tarefa | Insertion Sort, busca, inserção |

Uma pilha continua sendo uma pilha independentemente de ser implementada com vetor ou com nós encadeados, desde que respeite a regra LIFO.

---

# 2. Fundamentos de C: structs, ponteiros e memória

Os exemplos de listas, pilhas e filas utilizam bastante ponteiros e alocação dinâmica. Dominar estes conceitos é essencial para compreender as implementações.

## 2.1. `struct`

Uma `struct` agrupa campos que representam uma entidade.

```c
typedef struct Livro {
    int id;
    char titulo[50];
    int ano;
} Livro;
```

Agora é possível declarar:

```c
Livro livro;
```

O `typedef` permite utilizar `Livro` diretamente, sem escrever `struct Livro` em toda declaração.

## 2.2. Ponteiros

Um ponteiro armazena o endereço de memória de outro objeto.

```c
int valor = 10;
int *p = &valor;
```

- `&valor`: obtém o endereço da variável.
- `p`: armazena esse endereço.
- `*p`: acessa o conteúdo localizado nesse endereço.

Representação:

```text
valor = 10
   ^
   | endereço de valor
   |
   p
```

## 2.3. Operador `->`

Quando um ponteiro aponta para uma estrutura, `->` acessa um dos seus campos.

```c
Livro *lv = &livro;
lv->id = 5;
```

A expressão:

```c
lv->id
```

equivale a:

```c
(*lv).id
```

## 2.4. Lista encadeada e ponteiro para o próprio tipo

Um nó pode apontar para outro nó do mesmo tipo:

```c
typedef struct No {
    int dado;
    struct No *proximo;
} No;
```

O campo `proximo` armazena o endereço do próximo nó. O último nó geralmente possui `proximo = NULL`.

## 2.5. Alocação dinâmica: `malloc()` e `free()`

`malloc()` solicita memória durante a execução do programa.

```c
No *novo = malloc(sizeof(No));

if (novo == NULL) {
    /* A alocação falhou. */
    return;
}
```

`free()` libera um bloco que foi alocado dinamicamente:

```c
free(novo);
novo = NULL;
```

Regras importantes:

1. Verifique se `malloc()` retornou `NULL` antes de acessar o bloco.
2. Libere cada bloco alocado quando ele não for mais necessário.
3. Não utilize um ponteiro depois de liberar o bloco apontado por ele.
4. Não libere duas vezes o mesmo bloco.
5. Não execute `free()` em endereços que não foram obtidos por uma função de alocação compatível.

## 2.6. `NULL` e estrutura vazia

`NULL` indica que um ponteiro não aponta para um objeto válido.

Exemplos comuns:

```c
No *inicio = NULL;  /* Lista vazia. */
Livro *topo = NULL; /* Pilha vazia. */
```

Em uma fila encadeada vazia, normalmente `inicio == NULL` e `fim == NULL`.

## 2.7. Responsabilidade por liberar memória

Remover um nó de uma estrutura e liberar sua memória são ações diferentes.

```c
No *removido = removerInicio(&lista);
```

A função pode apenas desconectar e retornar o nó. Quem chamou a função pode precisar fazer:

```c
free(removido);
```

Esse padrão apareceu na pilha de livros e na fila de clientes: `POP`/`DEQUEUE` removem o elemento da estrutura; o chamador decide quando liberar a memória.

---

# 3. Listas encadeadas

## 3.1. Definição

Uma **lista encadeada** é uma coleção linear de nós. Cada nó armazena dados e um ou mais ponteiros que estabelecem a ligação com outros nós.

Diferentemente de um vetor tradicional, os nós não precisam ocupar posições consecutivas na memória.

## 3.2. Lista simplesmente encadeada

Cada nó possui os dados e um ponteiro para o próximo nó.

```c
typedef struct No {
    int dado;
    struct No *proximo;
} No;

No *inicio = NULL;
```

Representação:

```text
inicio
  |
  v
+---------+     +---------+     +---------+
|  dado 10| --> |  dado 20| --> |  dado 30| --> NULL
+---------+     +---------+     +---------+
```

Características:

- Percurso normalmente feito do início para o fim.
- Cada nó conhece o próximo, mas não o anterior.
- O último nó aponta para `NULL`.
- Inserções e remoções no início são O(1).
- Para encontrar uma posição pelo índice, é necessário percorrer a lista: O(n).

## 3.3. Lista duplamente encadeada

Cada nó possui ponteiros para o próximo e para o anterior.

```c
typedef struct No {
    int dado;
    struct No *anterior;
    struct No *proximo;
} No;
```

Representação:

```text
NULL <-- [10] <--> [20] <--> [30] --> NULL
```

Vantagens:

- Percurso nos dois sentidos.
- Remoção de um nó conhecido pode ser feita em O(1), desde que os ponteiros e os limites estejam corretamente atualizados.

Desvantagem:

- Cada nó utiliza memória adicional para armazenar o ponteiro `anterior`.
- Inserções e remoções exigem atualizar mais ligações.

## 3.4. Lista circular

Na lista circular, o último nó aponta novamente para o primeiro, em vez de apontar para `NULL`.

```text
        +------------------------------+
        |                              |
        v                              |
      [10] --> [20] --> [30] ---------+
```

Pode ser simplesmente ou duplamente encadeada. É útil em situações de repetição cíclica, escalonamento e rodízio de elementos.

**Cuidado:** como não há necessariamente um `NULL` para sinalizar o final, o percurso precisa de uma condição de parada adequada para não entrar em loop infinito.

## 3.5. Operações fundamentais

### Inserção no início

A ideia é fazer o novo nó apontar para o antigo primeiro nó e depois atualizar o início.

```c
novo->proximo = inicio;
inicio = novo;
```

Antes:

```text
inicio --> [20] --> [30] --> NULL
```

Depois de inserir 10:

```text
inicio --> [10] --> [20] --> [30] --> NULL
```

Complexidade: **O(1)**.

### Inserção no final

Sem ponteiro para o último nó, é necessário percorrer a lista até encontrar o último: O(n).

Com um ponteiro `fim` mantido e atualizado, inserir no final pode ser O(1).

### Busca

A busca sequencial compara o valor procurado com cada nó até encontrá-lo ou chegar ao final.

- Melhor caso: O(1), quando o primeiro nó contém o valor.
- Pior caso: O(n), quando o valor está no final ou não existe.

### Remoção no início

```c
No *removido = inicio;

if (inicio != NULL) {
    inicio = inicio->proximo;
    removido->proximo = NULL;
}
```

A operação de desconexão é O(1). Se for necessário liberar a memória, faça `free(removido)` depois de não precisar mais dos dados.

## 3.6. Complexidade típica de listas

| Operação | Lista simplesmente encadeada | Observação |
|---|---:|---|
| Acessar o primeiro nó | O(1) | Ponteiro `inicio` |
| Acessar o elemento na posição `i` | O(n) | Percorre os nós até `i` |
| Buscar por valor | O(n) | Busca sequencial |
| Inserir no início | O(1) | Atualiza poucos ponteiros |
| Remover do início | O(1) | Atualiza `inicio` |
| Inserir no final | O(n) ou O(1) | O(1) se mantiver ponteiro `fim` |
| Remover no final | O(n) | Em lista simplesmente encadeada, é preciso localizar o penúltimo nó |

## 3.7. Quando utilizar?

Listas encadeadas são interessantes quando:

- O tamanho varia durante a execução.
- São frequentes inserções e remoções em posições conhecidas.
- Não é necessário acesso aleatório rápido por índice.
- A alocação dinâmica é adequada ao problema.

Não são automaticamente melhores que vetores. Um vetor geralmente oferece acesso por índice em O(1), maior localidade de memória e menor custo por elemento em termos de ponteiros.

---

# 4. Pilhas (Stacks)

## 4.1. Definição: LIFO

Uma **pilha** é uma estrutura linear que segue a regra **LIFO — Last In, First Out**: o último elemento inserido é o primeiro a sair.

Analogia: uma pilha de livros. O livro colocado por último no topo é o primeiro que pode ser retirado sem mover os demais.

```text
          TOPO
           |
           v
       +---------+
       | Livro C |  <- último inserido
       +---------+
       | Livro B |
       +---------+
       | Livro A |
       +---------+
           |
          NULL
```

## 4.2. Operações fundamentais

| Operação | Significado |
|---|---|
| `PUSH` | Insere um elemento no topo |
| `POP` | Remove e normalmente retorna o elemento do topo |
| `TOP` / `PEEK` | Consulta o topo sem remover |
| `isEmpty` | Verifica se a pilha está vazia |
| `isFull` | Verifica se a pilha está cheia, quando a implementação possui limite |

## 4.3. PUSH em pilha encadeada

Considere o nó:

```c
typedef struct Livro {
    int id;
    struct Livro *proximo;
} Livro;

typedef struct Pilha {
    Livro *topo;
    int qtd;
} Pilha;
```

A lógica do PUSH é:

```c
novo->proximo = p->topo;
p->topo = novo;
p->qtd++;
```

Exemplo: inserir C em uma pilha A → B → NULL.

```text
Antes:
topo --> [A] --> [B] --> NULL

novo --> [C]

1) novo->proximo = p->topo
   [C] --> [A] --> [B] --> NULL

2) p->topo = novo
   topo --> [C] --> [A] --> [B] --> NULL
```

O novo nó passa a ser o primeiro da lista, representando o topo.

## 4.4. POP em pilha encadeada

Lógica essencial:

```c
Livro *pop(Pilha *p)
{
    if (p == NULL || p->topo == NULL)
        return NULL;

    Livro *removido = p->topo;
    p->topo = removido->proximo;
    removido->proximo = NULL;
    p->qtd--;

    return removido;
}
```

O POP:

1. Verifica se a pilha existe e não está vazia.
2. Guarda o antigo topo.
3. Move o topo para o próximo nó.
4. Desconecta o nó removido.
5. Decrementa o contador.
6. Retorna o nó removido.

**Atenção:** esse exemplo não executa `free()`. O chamador deve exibir, utilizar ou liberar o nó retornado.

## 4.5. TOP / PEEK

Para consultar o topo sem removê-lo:

```c
if (p != NULL && p->topo != NULL) {
    /* Consultar p->topo->id, por exemplo. */
}
```

A consulta acessa diretamente o ponteiro `topo`.

## 4.6. Pilha vazia e pilha cheia

Em uma pilha encadeada, a condição de vazia normalmente é:

```c
p->topo == NULL
```

Uma pilha encadeada não possui um limite lógico fixo de elementos, embora possa ficar sem memória disponível. Já uma pilha implementada com vetor de capacidade `CAP` pode considerar-se cheia quando `topo == CAP - 1`, dependendo da convenção usada.

## 4.7. Pilha implementada com vetor versus lista

| Característica | Vetor | Lista encadeada |
|---|---|---|
| PUSH | O(1) amortizado ou O(1) se houver espaço | O(1) |
| POP | O(1) | O(1) |
| TOP | O(1) | O(1) |
| Capacidade | Normalmente limitada ou redimensionável | Limitada pela memória disponível |
| Memória por elemento | Dados armazenados no vetor | Dados + ponteiro(s) + custo de alocação |
| Alocação | Pode ser feita em bloco | Normalmente nó por nó |

## 4.8. Aplicações

- Histórico de desfazer/refazer.
- Pilha de chamadas de funções (call stack).
- Avaliação de expressões matemáticas.
- Verificação de parênteses balanceados.
- Navegação de histórico em alguns modelos de aplicação.
- Busca em profundidade (DFS), em versões iterativas.

## 4.9. Complexidade da pilha encadeada

| Operação | Complexidade temporal |
|---|---:|
| Criar pilha vazia | O(1) |
| PUSH | O(1) |
| POP | O(1) |
| TOP / PEEK | O(1) |
| Consultar quantidade (`qtd`) | O(1) |
| Exibir todos os elementos | O(n) |
| Liberar todos os nós | O(n) |

---

# 5. Filas (Queues)

## 5.1. Definição: FIFO

Uma **fila** é uma estrutura linear que segue a regra **FIFO — First In, First Out**: o primeiro elemento inserido é o primeiro a sair.

Analogia: uma fila de atendimento. Quem chega primeiro, respeitadas as regras do sistema, é atendido primeiro.

```text
SAÍDA / FRONT                              ENTRADA / REAR
      |                                          |
      v                                          v
   [João]  -->  [Maria]  -->  [Pedro]  -->  NULL
   primeiro                              último a chegar
```

## 5.2. Operações fundamentais

| Operação | Significado |
|---|---|
| `ENQUEUE` / Enfileirar | Insere no final da fila |
| `DEQUEUE` / Desenfileirar | Remove do início da fila |
| `FRONT` / `PEEK` | Consulta o primeiro elemento sem remover |
| `isEmpty` | Verifica se a fila está vazia |
| `isFull` | Verifica se está cheia, quando existe capacidade fixa |

## 5.3. Fila encadeada

Uma implementação comum mantém ponteiros para o início e o fim:

```c
typedef struct Cliente {
    int ficha;
    struct Cliente *proximo;
} Cliente;

typedef struct Fila {
    Cliente *inicio;
    Cliente *fim;
    int qtd;
} Fila;
```

- `inicio`: aponta para o próximo elemento a ser atendido.
- `fim`: aponta para o último elemento inserido.
- `qtd`: armazena a quantidade de elementos.

Fila vazia:

```text
inicio = NULL
fim    = NULL
qtd    = 0
```

## 5.4. ENQUEUE — inserção no final

Lógica típica:

```c
void enfileirar(Fila *f, Cliente *novo)
{
    if (f == NULL || novo == NULL)
        return;

    novo->proximo = NULL;

    if (f->inicio == NULL) {
        f->inicio = novo;
    } else {
        f->fim->proximo = novo;
    }

    f->fim = novo;
    f->qtd++;
}
```

Explicação:

1. Verifica os ponteiros.
2. Define o próximo do novo nó como `NULL`, pois ele será o último.
3. Se a fila estiver vazia, o novo nó será também o início.
4. Caso contrário, o antigo último nó aponta para o novo.
5. Atualiza `fim`.
6. Incrementa a quantidade.

Exemplo:

```text
Antes:
inicio --> [João] --> [Maria] --> NULL
                            ^
                            fim

Inserir Pedro:

inicio --> [João] --> [Maria] --> [Pedro] --> NULL
                                       ^
                                       fim
```

## 5.5. DEQUEUE — remoção do início

Lógica típica:

```c
Cliente *desenfileirar(Fila *f)
{
    if (f == NULL || f->inicio == NULL)
        return NULL;

    Cliente *removido = f->inicio;
    f->inicio = removido->proximo;
    removido->proximo = NULL;
    f->qtd--;

    if (f->inicio == NULL)
        f->fim = NULL;

    return removido;
}
```

Explicação:

1. Verifica se a fila existe e não está vazia.
2. Guarda o primeiro nó.
3. Move `inicio` para o próximo nó.
4. Desconecta o removido.
5. Decrementa `qtd`.
6. Se a fila ficou vazia, atualiza `fim` para `NULL` também.
7. Retorna o nó removido.

**Caso de borda essencial:** quando havia somente um elemento, removê-lo deve deixar `inicio == NULL` e `fim == NULL`.

## 5.6. Fila circular com vetor

Em uma fila implementada por vetor, uma abordagem circular reutiliza posições liberadas no início. Os índices avançam com módulo da capacidade:

```c
inicio = (inicio + 1) % CAP;
fim = (fim + 1) % CAP;
```

Isso evita deslocar todos os elementos a cada remoção. A representação precisa manter uma convenção clara para distinguir fila vazia de fila cheia, por exemplo usando um contador `qtd`.

## 5.7. Exemplo: fila do caixa

Considere a chegada de João, Maria e Pedro.

```text
ENQUEUE João:
inicio --> [João] --> NULL
                    ^
                    fim

ENQUEUE Maria:
inicio --> [João] --> [Maria] --> NULL
                              ^
                              fim

ENQUEUE Pedro:
inicio --> [João] --> [Maria] --> [Pedro] --> NULL
                                         ^
                                         fim

DEQUEUE:
removido = João
inicio --> [Maria] --> [Pedro] --> NULL
                       ^
                       fim
```

João é atendido primeiro, pois chegou primeiro.

## 5.8. Complexidade da fila encadeada com `inicio` e `fim`

| Operação | Complexidade temporal |
|---|---:|
| ENQUEUE | O(1) |
| DEQUEUE | O(1) |
| FRONT | O(1) |
| Consultar quantidade (`qtd`) | O(1) |
| Mostrar toda a fila | O(n) |
| Liberar todos os elementos | O(n) |

Sem ponteiro `fim`, a inserção no final de uma lista simplesmente encadeada exigiria percorrer a lista, custando O(n).

---

# 6. Tabelas Hash

## 6.1. Definição

Uma **tabela Hash** (ou tabela de dispersão) é uma estrutura que associa uma **chave** a uma posição de uma tabela por meio de uma **função Hash**.

O objetivo é permitir operações de inserção, busca e remoção com custo médio próximo de O(1), quando a função e o tratamento de colisões distribuem bem as chaves.

Exemplos de chaves:

- Matrícula de estudante.
- CPF ou identificador de usuário (em sistemas reais, considerando requisitos de privacidade e segurança).
- Código de produto.
- Nome de usuário.

## 6.2. Tabela e função Hash

A função Hash transforma uma chave em um índice válido da tabela.

Uma função didática para chaves inteiras é o método da divisão:

\[
h(k) = k \bmod m
\]

- `k`: chave.
- `m`: tamanho da tabela.
- `h(k)`: posição calculada.

Exemplo com `m = 10`:

| Chave `k` | Cálculo | Índice |
|---:|---:|---:|
| 23 | 23 % 10 | 3 |
| 45 | 45 % 10 | 5 |
| 13 | 13 % 10 | 3 |
| 27 | 27 % 10 | 7 |

A chave 23 e a chave 13 são mapeadas para o mesmo índice. Isso é uma **colisão**.

## 6.3. Colisão

Uma colisão acontece quando duas ou mais chaves diferentes produzem o mesmo índice.

Colisões são inevitáveis quando o universo de chaves possíveis é maior que a quantidade de posições disponíveis. Por isso, uma tabela Hash precisa de uma estratégia de tratamento de colisões.

## 6.4. Encadeamento separado (separate chaining)

Cada posição da tabela guarda o início de uma lista de elementos que foram mapeados para aquele índice.

```text
Índice 0: NULL
Índice 1: NULL
Índice 2: NULL
Índice 3: [23] --> [13] --> NULL
Índice 4: NULL
Índice 5: [45] --> NULL
Índice 6: NULL
Índice 7: [27] --> NULL
...
```

Vantagens:

- Colisões são armazenadas na lista associada ao índice.
- A tabela pode armazenar mais elementos que posições, embora o desempenho possa se degradar.
- Remover um elemento não exige deslocar os demais da mesma posição.

Desvantagens:

- Há custo de memória para ponteiros e nós.
- Se muitas chaves caírem no mesmo índice, a lista pode ficar longa.

Operações: calcular o índice, percorrer a lista daquele índice e inserir, localizar ou remover o nó.

## 6.5. Endereçamento aberto

No **endereçamento aberto**, todos os elementos ficam dentro do próprio array da tabela. Quando uma posição está ocupada, o algoritmo procura outra posição seguindo uma sequência de sondagem (*probing*).

### Sondagem linear

\[
h_i(k) = (h(k) + i) \bmod m
\]

A cada colisão, tenta a posição seguinte.

Exemplo: se o índice calculado é 3 e está ocupado, tenta 4, depois 5, depois 6 etc., respeitando o módulo `m`.

**Problema:** pode produzir agrupamentos primários (*primary clustering*), formando blocos de posições ocupadas.

### Sondagem quadrática

\[
h_i(k) = (h(k) + c_1 i + c_2 i^2) \bmod m
\]

Os deslocamentos crescem de forma quadrática, reduzindo parte do agrupamento da sondagem linear. A escolha dos parâmetros e do tamanho da tabela influencia se todas as posições poderão ser visitadas.

### Hashing duplo

\[
h_i(k) = (h_1(k) + i \cdot h_2(k)) \bmod m
\]

Uma segunda função Hash determina o passo da sondagem. Ela deve produzir um passo diferente de zero e compatível com o tamanho da tabela para permitir visitar posições suficientes.

## 6.6. Fator de carga

O fator de carga mede a ocupação da tabela:

\[
\alpha = \frac{n}{m}
\]

- `n`: quantidade de elementos armazenados.
- `m`: quantidade de posições da tabela.

Exemplo: 7 elementos em uma tabela de 10 posições:

\[
\alpha = \frac{7}{10} = 0{,}7
\]

O fator de carga ajuda a avaliar quando a tabela está ficando muito ocupada. Em endereçamento aberto, a ocupação alta tende a aumentar bastante o número de sondagens.

## 6.7. Rehashing (redimensionamento)

Quando a tabela cresce e o fator de carga ultrapassa um limite definido pela implementação, pode ser necessário:

1. Criar uma tabela maior.
2. Recalcular o índice de cada chave para o novo tamanho.
3. Inserir novamente todos os elementos.
4. Liberar a tabela antiga.

Esse processo é chamado de **rehashing**. Ele custa O(n) naquela operação de redimensionamento, mas pode manter o custo amortizado das inserções próximo de O(1), dependendo da estratégia de crescimento.

## 6.8. Exclusão em endereçamento aberto

Não basta simplesmente marcar uma posição como vazia após remover um elemento. Isso poderia interromper uma sequência de sondagem e fazer uma busca deixar de encontrar uma chave que está mais adiante.

Uma solução é utilizar um estado especial chamado **removido** (*tombstone*): a posição não contém mais um elemento, mas também não é considerada totalmente vazia para fins de busca.

## 6.9. Complexidade das tabelas Hash

| Operação | Caso médio esperado | Pior caso |
|---|---:|---:|
| Busca | O(1) | O(n) |
| Inserção | O(1) amortizado/esperado, conforme implementação | O(n) |
| Remoção | O(1) esperado, conforme implementação | O(n) |

O pior caso ocorre quando muitas chaves colidem ou quando a distribuição é muito ruim. Em encadeamento separado, por exemplo, todos os elementos podem acabar na mesma lista.

## 6.10. Características de uma boa função Hash

Uma boa função Hash deve:

- Ser determinística: a mesma chave deve produzir o mesmo hash nas mesmas condições.
- Distribuir bem as chaves entre as posições.
- Ser eficiente de calcular.
- Considerar as características reais das chaves.
- Evitar padrões que concentrem muitos elementos em poucos índices.

**Importante:** uma função Hash usada para indexação de estruturas de dados não deve ser confundida automaticamente com uma função criptográfica. São finalidades diferentes.

---

# 7. Algoritmos de ordenação

## 7.1. O que é ordenação?

Ordenar é reorganizar elementos segundo um critério: números em ordem crescente, nomes em ordem alfabética, produtos por preço ou registros por data.

Exemplo:

```text
Antes:  [8, 3, 5, 1, 9, 2]
Depois: [1, 2, 3, 5, 8, 9]
```

Considere `n` como a quantidade de elementos.

## 7.2. Conceitos essenciais

### Melhor, médio e pior caso

- **Melhor caso:** entrada para a qual a implementação realiza menos trabalho.
- **Caso médio:** custo esperado segundo um modelo de entradas.
- **Pior caso:** entrada que provoca o maior custo.

### Estabilidade

Um algoritmo é **estável** quando preserva a ordem relativa dos registros que têm chaves iguais.

Entrada:

```text
(5, Ana), (2, Bia), (5, Caio)
```

Uma ordenação estável pela primeira chave deve manter Ana antes de Caio:

```text
(2, Bia), (5, Ana), (5, Caio)
```

### Memória extra e in-place

A memória extra é o espaço adicional utilizado durante a ordenação, além do array de entrada. Algoritmos in-place normalmente modificam o próprio array e usam O(1) ou pouca memória auxiliar, embora uma implementação recursiva possa utilizar pilha de chamadas.

## 7.3. Insertion Sort

### Ideia

Constrói uma parte ordenada da esquerda para a direita. Cada novo elemento é inserido na posição correta, deslocando os elementos maiores.

Analogia: organizar cartas na mão.

### Exemplo

```text
Entrada: [7, 4, 5, 2]

Inicial: [7 | 4, 5, 2]
Inserir 4: [4, 7 | 5, 2]
Inserir 5: [4, 5, 7 | 2]
Inserir 2: [2, 4, 5, 7 |]

Resultado: [2, 4, 5, 7]
```

### Pseudocódigo

```text
para i = 1 até n - 1:
    atual = vetor[i]
    j = i - 1

    enquanto j >= 0 e vetor[j] > atual:
        vetor[j + 1] = vetor[j]
        j = j - 1

    vetor[j + 1] = atual
```

### Complexidade

| Caso | Tempo |
|---|---:|
| Melhor | O(n) — array já ordenado; uma comparação por posição |
| Médio | O(n²) |
| Pior | O(n²) — ordem inversa exige muitos deslocamentos |
| Espaço extra | O(1) |

**Estabilidade:** estável quando desloca apenas valores estritamente maiores (`>`), sem ultrapassar registros de chave igual.

**Quando usar:** arrays pequenos ou quase ordenados; também é útil como parte de algoritmos híbridos.

## 7.4. Selection Sort

### Ideia

Divide mentalmente o array em uma parte ordenada e outra não ordenada. A cada passagem, procura o menor elemento da parte não ordenada e o troca para a primeira posição disponível.

### Exemplo

```text
Entrada: [6, 3, 8, 2]

Menor de [6,3,8,2] é 2: [2, 3, 8, 6]
Menor de [3,8,6] é 3: [2, 3, 8, 6]
Menor de [8,6] é 6: [2, 3, 6, 8]
Resultado: [2, 3, 6, 8]
```

### Complexidade

| Caso | Tempo |
|---|---:|
| Melhor | O(n²) |
| Médio | O(n²) |
| Pior | O(n²) |
| Espaço extra | O(1) |

O algoritmo procura o menor elemento em toda a região restante, mesmo que os dados já estejam ordenados. Por isso, o número de comparações permanece quadrático. Em geral, realiza poucas trocas: O(n).

**Estabilidade:** a implementação tradicional com troca direta não é estável em geral.

**Quando usar:** contextos didáticos ou situações em que reduzir o número de escritas/trocas é mais importante que reduzir comparações.

## 7.5. Bubble Sort

### Ideia

Compara elementos adjacentes e troca os que estão fora de ordem. Em cada passagem, um dos maiores elementos restantes tende a chegar ao final.

### Exemplo

```text
Entrada: [5, 1, 4, 2]

Comparar 5 e 1 -> [1, 5, 4, 2]
Comparar 5 e 4 -> [1, 4, 5, 2]
Comparar 5 e 2 -> [1, 4, 2, 5]
Nova passagem:
Comparar 1 e 4 -> [1, 4, 2, 5]
Comparar 4 e 2 -> [1, 2, 4, 5]
Resultado: [1, 2, 4, 5]
```

### Complexidade

| Caso | Tempo |
|---|---:|
| Melhor | O(n), se a implementação usar uma flag para detectar que nenhuma troca ocorreu |
| Médio | O(n²) |
| Pior | O(n²) |
| Espaço extra | O(1) |

**Estabilidade:** estável se trocar apenas quando o elemento anterior é estritamente maior (`>`). Trocar elementos iguais pode alterar a ordem relativa.

**Quando usar:** principalmente para ensino. Não é indicado para grandes volumes de dados.

## 7.6. Merge Sort

### Ideia

Utiliza **divisão e conquista**:

1. Divide o array em duas metades.
2. Ordena recursivamente cada metade.
3. Intercala (*merge*) as metades ordenadas.
4. Continua até obter um único array ordenado.

### Exemplo

```text
                 [8, 3, 6, 2]
                  /       \
              [8, 3]     [6, 2]
              /   \      /   \
            [8]   [3]  [6]   [2]
              \   /      \   /
              [3, 8]     [2, 6]
                  \       /
                [2, 3, 6, 8]
```

### Complexidade

| Caso | Tempo |
|---|---:|
| Melhor | O(n log n) |
| Médio | O(n log n) |
| Pior | O(n log n) |
| Espaço extra | O(n) na implementação tradicional com array auxiliar |

O array é dividido em aproximadamente `log n` níveis, e o trabalho de intercalação em cada nível é O(n). Portanto, o tempo total é O(n log n).

**Estabilidade:** estável se, durante a intercalação, escolher o elemento da metade esquerda quando as chaves forem iguais.

**Quando usar:** quando estabilidade e desempenho previsível são importantes e existe memória auxiliar disponível.

## 7.7. Quick Sort

### Ideia

Também utiliza divisão e conquista. Escolhe um elemento chamado **pivô**, reorganiza os elementos em torno dele e ordena recursivamente as partições.

### Exemplo conceitual

Pivô = 5:

```text
Entrada: [7, 2, 5, 1, 8, 3]

Menores que 5 | pivô | Maiores que 5
[2, 1, 3]     |  5   | [7, 8]

Ordenar partições:
[1, 2, 3]     |  5   | [7, 8]

Resultado: [1, 2, 3, 5, 7, 8]
```

O particionamento exato depende da estratégia e da implementação escolhidas.

### Complexidade

| Caso | Tempo |
|---|---:|
| Melhor | O(n log n), quando as partições ficam equilibradas |
| Médio | O(n log n), sob hipóteses usuais de distribuição/seleção de pivô |
| Pior | O(n²), quando as partições ficam muito desequilibradas repetidamente |
| Espaço extra | O(log n) esperado para a pilha de recursão em implementações com partições razoavelmente equilibradas; O(n) no pior caso para uma implementação recursiva ingênua |

**Estabilidade:** a implementação clássica com particionamento e trocas não é estável.

**Quando usar:** costuma ter ótimo desempenho prático em arrays, desde que a escolha do pivô e a estratégia de recursão sejam bem implementadas.

## 7.8. Heap Sort

### Ideia

Utiliza um **heap binário**, normalmente um max-heap para ordenação crescente.

No max-heap, cada pai tem valor maior ou igual aos filhos. Assim, o maior elemento fica na raiz.

Para um array indexado a partir de zero:

- Filho esquerdo de `i`: `2*i + 1`.
- Filho direito de `i`: `2*i + 2`.
- Pai de `i` (para `i > 0`): `(i - 1) / 2`.

### Exemplo

```text
Array: [4, 10, 3, 5, 1]

Após construir max-heap (representação possível):
          10
         /  \
        5    3
       / \
      4   1

A raiz contém o maior valor.
Troca a raiz com o último elemento da região ativa,
reduz o heap e restaura a propriedade de max-heap.
Repete até ordenar todo o array.
```

### Complexidade

| Etapa/caso | Custo |
|---|---:|
| Construção do heap | O(n) |
| Cada remoção da raiz e restauração | O(log n) |
| Ordenação completa | O(n log n) |
| Espaço extra | O(1) na implementação iterativa in-place |

**Estabilidade:** não estável na implementação tradicional.

**Quando usar:** quando se deseja garantia de O(n log n) no pior caso e uso constante de memória extra.

## 7.9. Counting Sort e Radix Sort

São algoritmos relevantes, embora não sejam baseados somente em comparações.

### Counting Sort

Conta quantas vezes cada chave aparece em um intervalo conhecido. Pode ser muito eficiente quando as chaves são inteiros e o intervalo de valores não é muito grande.

Tempo típico: O(n + k), em que `k` é o tamanho do intervalo de chaves. A memória auxiliar também pode ser O(n + k), dependendo da implementação.

### Radix Sort

Ordena chaves processando seus dígitos ou posições, normalmente utilizando uma ordenação estável em cada etapa.

Tempo típico: O(d(n + k)), em que `d` é a quantidade de dígitos/posições e `k` representa o tamanho do domínio processado por etapa.

Esses algoritmos são eficientes em cenários específicos, mas não substituem universalmente os algoritmos de comparação.

## 7.10. Comparativo geral dos algoritmos

| Algoritmo | Melhor caso | Caso médio | Pior caso | Espaço extra típico | Estável? |
|---|---:|---:|---:|---:|---|
| Bubble Sort otimizado | O(n) | O(n²) | O(n²) | O(1) | Sim, com troca estrita |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) | Não, na versão tradicional |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Sim |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Sim, com merge correto |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) esperado; O(n) pior caso recursivo | Não, na versão tradicional |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) | Não |

## 7.11. Como escolher um algoritmo de ordenação?

| Cenário | Opção normalmente adequada | Motivo |
|---|---|---|
| Poucos elementos | Insertion Sort | Simples e eficiente em arrays pequenos |
| Dados quase ordenados | Insertion Sort | Pode se aproximar de O(n) |
| Necessidade de estabilidade e pior caso previsível | Merge Sort | Estável e O(n log n) em todos os casos |
| Bom desempenho prático em arrays | Quick Sort bem implementado | Bom desempenho médio e boa localidade de memória |
| O(n log n) garantido e pouco espaço extra | Heap Sort | Pior caso O(n log n), espaço extra O(1) |
| Intervalo pequeno de chaves inteiras | Counting Sort | Pode ser O(n + k) |
| Chaves com dígitos/posições processáveis | Radix Sort | Pode ser linear em relação a `n`, para `d` e `k` controlados |

---

# 8. Comparação geral das estruturas

| Estrutura | Regra ou organização | Inserção principal | Remoção principal | Consulta principal |
|---|---|---|---|---|
| Lista encadeada | Sequência de nós | Início/fim/posição | Início/fim/posição | Percurso/busca |
| Pilha | LIFO | Topo (`PUSH`) | Topo (`POP`) | Topo (`TOP`) |
| Fila | FIFO | Final (`ENQUEUE`) | Início (`DEQUEUE`) | Primeiro (`FRONT`) |
| Tabela Hash | Chave → índice | Posição calculada | Chave/posição calculada | Busca pela chave |

## 8.1. Pilha versus fila

| Critério | Pilha | Fila |
|---|---|---|
| Regra | LIFO | FIFO |
| Inserção | Topo | Final |
| Remoção | Topo | Início |
| Ponteiro(s) em lista encadeada | `topo` | `inicio` e `fim` |
| Analogia | Pilha de livros | Fila de atendimento |
| Inserção e remoção principais | O(1) e O(1) | O(1) e O(1), com início e fim |

## 8.2. Vetor versus lista encadeada

| Critério | Vetor/array | Lista encadeada |
|---|---|---|
| Acesso por índice | O(1) | O(n) |
| Busca não ordenada | O(n) | O(n) |
| Inserção no início | O(n), devido a deslocamentos | O(1), se atualizar o início |
| Inserção no final | O(1) amortizado em vetor dinâmico | O(1) se houver ponteiro para o fim; caso contrário O(n) |
| Memória | Contígua | Nós alocados separadamente |
| Overhead por elemento | Baixo | Ponteiro(s) adicionais |

---

# 9. Tabela consolidada de complexidades

As tabelas abaixo são um guia de consulta. As complexidades pressupõem implementações convencionais e as condições indicadas.

## 9.1. Listas, pilhas e filas

| Estrutura/operação | Complexidade temporal | Condição/observação |
|---|---:|---|
| Lista: acessar primeiro nó | O(1) | Ponteiro `inicio` |
| Lista: acessar por índice | O(n) | Percurso sequencial |
| Lista: buscar valor | O(n) | Busca linear |
| Lista: inserir no início | O(1) | Ponteiro `inicio` |
| Lista: inserir no fim | O(1) ou O(n) | O(1) se houver ponteiro `fim` |
| Pilha: PUSH | O(1) | Inserção no topo |
| Pilha: POP | O(1) | Remoção no topo |
| Pilha: TOP | O(1) | Acesso direto ao topo |
| Pilha: mostrar tudo | O(n) | Percorre todos os nós |
| Pilha: limpar tudo | O(n) | Remove/libera todos os nós |
| Fila: ENQUEUE | O(1) | Ponteiros `inicio` e `fim` |
| Fila: DEQUEUE | O(1) | Remove no início |
| Fila: FRONT | O(1) | Acesso ao início |
| Fila: mostrar tudo | O(n) | Percorre todos os elementos |
| Fila: limpar tudo | O(n) | Remove/libera todos os elementos |

## 9.2. Tabelas Hash

| Operação | Médio esperado | Pior caso |
|---|---:|---:|
| Inserção | O(1) | O(n) |
| Busca | O(1) | O(n) |
| Remoção | O(1) | O(n) |

O resultado depende da função Hash, do fator de carga e da técnica de resolução de colisões.

## 9.3. Algoritmos de ordenação

| Algoritmo | Melhor | Médio | Pior | Espaço extra típico |
|---|---:|---:|---:|---:|
| Bubble Sort otimizado | O(n) | O(n²) | O(n²) | O(1) |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) esperado; O(n) no pior caso recursivo |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) |

## 9.4. Como reconhecer a complexidade em código

| Padrão de código | Complexidade comum | Exemplo |
|---|---:|---|
| Quantidade fixa de instruções | O(1) | Atualizar `topo` |
| Um laço que percorre `n` elementos | O(n) | Mostrar uma lista |
| Dois laços aninhados até `n` | O(n²) | Bubble Sort tradicional |
| A cada etapa, reduz o problema pela metade | O(log n) | Busca binária |
| `O(n)` trabalho por nível e `O(log n)` níveis | O(n log n) | Merge Sort |

**Cuidado:** dois laços não significam automaticamente O(n²). É necessário analisar quantas vezes cada laço executa e se os limites dependem de `n`.

---

# 10. Padrões de implementação em C

## 10.1. Verificar ponteiros antes de utilizar

Incorreto:

```c
Pilha *p = malloc(sizeof(Pilha));
p->topo = NULL; /* Pode falhar se malloc retornar NULL. */
```

Mais seguro:

```c
Pilha *p = malloc(sizeof(Pilha));

if (p == NULL) {
    return NULL;
}

p->topo = NULL;
p->qtd = 0;
```

## 10.2. Inicializar ponteiros

Todo ponteiro de ligação deve receber um valor válido antes de ser utilizado.

```c
novo->proximo = NULL;
```

Isso evita que o programa tente seguir um endereço indefinido.

## 10.3. Atualizar todos os ponteiros envolvidos

Em estruturas encadeadas, uma operação pode exigir alterações em mais de um ponteiro.

Na fila, ao remover o único elemento, é necessário atualizar ambos:

```c
if (f->inicio == NULL) {
    f->fim = NULL;
}
```

Na pilha, ao remover o último elemento, o novo `topo` torna-se `NULL` naturalmente porque o antigo topo tinha `proximo == NULL`.

## 10.4. Separar responsabilidades

Uma boa organização modular pode separar:

- Criação de estruturas/nós.
- Inserção.
- Remoção.
- Consulta.
- Exibição.
- Liberação de memória.
- Interface/menu.

Isso facilita testes e reduz a mistura entre regras da estrutura e entrada/saída do usuário.

## 10.5. Cuidado com strings

Se um array possui 20 posições, ele pode armazenar no máximo 19 caracteres de texto mais o `\0` final.

```c
char titulo[20];
```

`strcpy()` não verifica o tamanho do destino. Use uma estratégia que limite a cópia, valide a entrada e garanta a terminação da string. Para leitura, `fgets()` costuma ser mais adequado que `%s` quando o texto pode conter espaços.

## 10.6. Não confundir remoção e liberação

| Ação | Efeito |
|---|---|
| Desconectar nó | O nó deixa de pertencer à estrutura |
| Retornar nó | O chamador recebe o endereço do elemento removido |
| `free(no)` | A memória alocada para o nó é liberada |

Se o nó for desconectado e seu endereço for perdido sem executar `free()`, ocorre um vazamento de memória (*memory leak*).

---

# 11. Erros frequentes e cuidados

## 11.1. Confundir LIFO e FIFO

- LIFO = Last In, First Out = pilha.
- FIFO = First In, First Out = fila.

## 11.2. Inserir no lado errado

- Pilha: insere e remove no topo.
- Fila: insere no final e remove no início.

## 11.3. Não tratar estrutura vazia

Antes de remover ou consultar o topo/início, verifique se a estrutura possui elementos.

```c
if (p == NULL || p->topo == NULL) {
    return NULL;
}
```

## 11.4. Esquecer o caso de um único elemento

Na fila encadeada, remover o único nó exige deixar `inicio` e `fim` iguais a `NULL`.

## 11.5. Perder o endereço do nó removido

Guarde o ponteiro do nó antes de atualizar o início/topo:

```c
No *removido = inicio;
inicio = inicio->proximo;
```

Se atualizar o ponteiro sem guardar o endereço, pode perder acesso ao nó que precisa ser liberado.

## 11.6. Usar `free()` e depois acessar o nó

Depois de `free(no)`, não acesse `no->campo`. O bloco já não pertence ao programa.

## 11.7. Não limpar todos os elementos

Liberar apenas a estrutura principal não libera automaticamente os nós alocados individualmente. Primeiro percorra e libere todos os nós; depois libere a estrutura que contém os ponteiros.

## 11.8. Confundir complexidade média e pior caso de Hash

Uma tabela Hash não garante O(1) em qualquer circunstância. O(1) é o comportamento médio/esperado sob boas condições; o pior caso pode ser O(n).

## 11.9. Confundir estabilidade com complexidade

Estabilidade não informa se um algoritmo é rápido ou lento. Ela informa se registros com chaves iguais mantêm sua ordem relativa.

## 11.10. Generalizar o melhor caso do Bubble Sort

Bubble Sort só tem melhor caso O(n) quando possui uma verificação (flag) que identifica uma passagem sem trocas e interrompe a execução antecipadamente. Sem essa otimização, a implementação pode continuar executando os laços e ter O(n²) mesmo com entrada ordenada.

---

# 12. Como analisar um algoritmo em uma prova

Siga este roteiro:

1. **Identifique a entrada:** qual variável representa a quantidade de elementos? Normalmente `n`.
2. **Conte os laços:** observe quantas vezes cada um executa.
3. **Examine os limites:** os laços são independentes, aninhados ou diminuem o problema?
4. **Observe as operações internas:** acesso a campo, atualização de ponteiro, comparação e atribuição são normalmente O(1) para tipos de tamanho fixo.
5. **Considere chamadas de funções:** substitua cada chamada pelo custo conhecido da função.
6. **Some custos sequenciais:** O(n) + O(1) resulta em O(n).
7. **Multiplique custos de laços aninhados:** dois laços de `n` iterações normalmente resultam em O(n²).
8. **Considere os casos:** melhor, médio e pior podem ser diferentes.
9. **Analise a memória:** conte estruturas auxiliares, arrays temporários, nós e chamadas recursivas.
10. **Simplifique:** desconsidere constantes e termos de ordem menor.

Exemplo:

```c
for (int i = 0; i < n; i++) {
    printf("%d", vetor[i]);
}
```

O laço executa `n` vezes: O(n).

```c
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        printf("%d", vetor[j]);
    }
}
```

O laço externo executa `n` vezes e, para cada execução, o interno executa `n` vezes: O(n²).

---

# 13. Exercícios de revisão

Tente resolver antes de consultar o gabarito.

## Parte A — Conceitos

**1.** O que é uma estrutura de dados? Cite três exemplos estudados.

**2.** Explique a diferença entre uma lista simplesmente encadeada e uma lista duplamente encadeada.

**3.** O que significa LIFO? Qual estrutura utiliza essa regra?

**4.** O que significa FIFO? Qual estrutura utiliza essa regra?

**5.** Explique a diferença entre `PUSH`, `POP` e `PEEK`.

**6.** Em uma fila encadeada, qual é a responsabilidade dos ponteiros `inicio` e `fim`?

**7.** O que é uma colisão em uma tabela Hash?

**8.** Qual é o objetivo do fator de carga?

**9.** O que significa dizer que um algoritmo de ordenação é estável?

**10.** Qual é a diferença entre complexidade temporal e espacial?

## Parte B — Rastreamento de estruturas

**11. Pilha:** uma pilha inicialmente vazia recebe `PUSH(10)`, `PUSH(20)`, `PUSH(30)` e depois `POP()`. Qual é o topo e quais elementos permanecem?

**12. Fila:** uma fila inicialmente vazia recebe `ENQUEUE(A)`, `ENQUEUE(B)`, `ENQUEUE(C)` e depois `DEQUEUE()`. Quem foi removido? Como ficam `inicio` e `fim`?

**13. Lista:** uma lista vazia recebe inserções no início nesta ordem: 10, 20 e 30. Qual é a sequência final?

**14. Hash:** use `h(k) = k % 10`. Quais índices são calculados para as chaves 23, 45, 13 e 27? Existe colisão?

**15. Fila:** uma fila contém somente um elemento. O que deve acontecer com `inicio` e `fim` após o DEQUEUE?

## Parte C — Complexidade

**16.** Qual é a complexidade de inserir no topo de uma pilha encadeada?

**17.** Qual é a complexidade de mostrar todos os elementos de uma lista com `n` nós?

**18.** Por que ENQUEUE pode ser O(1) em uma fila encadeada com ponteiro `fim`?

**19.** Qual é a complexidade média esperada de busca em uma tabela Hash bem dimensionada? E o pior caso?

**20.** Qual é a complexidade de dois laços aninhados, cada um executando `n` vezes?

**21.** Qual algoritmo de ordenação possui O(n log n) no pior caso e utiliza O(1) de memória extra em sua implementação tradicional iterativa?

**22.** Qual algoritmo de ordenação é estável, possui O(n log n) em todos os casos e normalmente utiliza O(n) de memória auxiliar?

**23.** Qual é o pior caso do Quick Sort tradicional?

## Parte D — Algoritmos de ordenação

**24.** Execute uma passagem do Bubble Sort crescente sobre `[5, 2, 4, 1]`. Qual será o array ao fim da primeira passagem completa?

**25.** No Insertion Sort, qual parte do array está ordenada durante o processamento?

**26.** Por que Selection Sort continua fazendo O(n²) comparações mesmo se o array já estiver ordenado?

**27.** Descreva as três etapas centrais do Merge Sort.

**28.** Qual é a função do pivô no Quick Sort?

**29.** O que é um max-heap e por que ele ajuda no Heap Sort crescente?

**30.** Em que cenário Counting Sort pode ser mais interessante que um algoritmo de comparação?

## Parte E — C e gerenciamento de memória

**31.** Qual a diferença entre `p` e `*p` quando `p` é um ponteiro válido?

**32.** O que significa `no->proximo`?

**33.** Por que é importante verificar se `malloc()` retornou `NULL`?

**34.** Qual é a diferença entre remover um nó de uma fila e liberar sua memória?

**35.** O que pode acontecer se uma função utilizar `strcpy()` para copiar uma string maior que o array de destino?

---

# 14. Gabarito comentado

**1.** É uma forma de organizar dados para permitir operações eficientes. Exemplos: lista, pilha, fila e tabela Hash.

**2.** A lista simplesmente encadeada tem um ponteiro para o próximo nó. A duplamente encadeada possui ponteiros para o próximo e o anterior.

**3.** Last In, First Out: o último que entra é o primeiro que sai. É a regra da pilha.

**4.** First In, First Out: o primeiro que entra é o primeiro que sai. É a regra da fila.

**5.** PUSH insere no topo; POP remove e retorna o topo; PEEK consulta o topo sem removê-lo.

**6.** `inicio` aponta para o próximo elemento a sair; `fim` aponta para o último elemento inserido.

**7.** Acontece quando chaves diferentes produzem o mesmo índice na tabela.

**8.** Mede a ocupação da tabela: `α = n/m`. Ajuda a avaliar o desempenho e a necessidade de redimensionamento.

**9.** Registros com chaves iguais mantêm sua ordem relativa original.

**10.** Complexidade temporal mede o crescimento do tempo de execução; espacial mede o crescimento da memória utilizada.

**11.** Antes do POP: topo 30 → 20 → 10. O POP remove 30. Permanecem 20 e 10; o topo é 20.

**12.** A é removido. A fila fica B → C. `inicio` aponta para B e `fim` para C.

**13.** Como as inserções acontecem no início, a sequência final é 30 → 20 → 10.

**14.** 23 % 10 = 3; 45 % 10 = 5; 13 % 10 = 3; 27 % 10 = 7. Há colisão no índice 3, entre 23 e 13.

**15.** Ambos devem ficar `NULL`, pois a fila passa a estar vazia.

**16.** O(1), pois o novo nó é conectado diretamente antes do antigo topo.

**17.** O(n), pois todos os nós precisam ser visitados.

**18.** O ponteiro `fim` permite acessar diretamente o último nó, sem percorrer os anteriores.

**19.** O(1) esperado/médio sob boas condições de distribuição; O(n) no pior caso.

**20.** O(n²), pois são aproximadamente `n × n` iterações.

**21.** Heap Sort.

**22.** Merge Sort.

**23.** O(n²), quando as partições ficam repetidamente muito desequilibradas.

**24.** `[2, 4, 1, 5]`. Na primeira passagem, o maior elemento, 5, chega ao final.

**25.** A região à esquerda do índice atual está ordenada. O elemento atual é inserido na posição correta dessa região.

**26.** Porque ele continua procurando o menor elemento na região não ordenada, realizando uma quantidade quadrática de comparações.

**27.** Dividir o array; ordenar recursivamente as metades; intercalar as metades ordenadas.

**28.** É o elemento de referência para particionar os dados entre valores menores e maiores (ou conforme a regra de partição escolhida).

**29.** É uma árvore binária em que cada pai é maior ou igual a seus filhos. O maior elemento fica na raiz e pode ser colocado no final do array a cada etapa.

**30.** Quando as chaves são inteiros em um intervalo pequeno ou controlado. O custo pode ser O(n + k), em que `k` é o intervalo.

**31.** `p` é o endereço armazenado no ponteiro; `*p` acessa o conteúdo no endereço apontado.

**32.** Acessa o campo `proximo` da estrutura para a qual `no` aponta.

**33.** Porque a alocação pode falhar. Dereferenciar `NULL` causa comportamento indefinido.

**34.** Remover desconecta o nó da estrutura; liberar (`free`) devolve o bloco alocado ao gerenciador de memória. São ações distintas.

**35.** Pode ocorrer estouro de buffer, sobrescrita de memória e comportamento indefinido.

---

# 15. Checklist final de estudos

Marque cada item quando conseguir explicá-lo sem consultar o material.

## Fundamentos

- [ ] Sei explicar o que é uma estrutura de dados.
- [ ] Diferencio um TAD de sua implementação.
- [ ] Sei interpretar O(1), O(log n), O(n), O(n log n) e O(n²).
- [ ] Diferencio complexidade temporal de espacial.

## C e ponteiros

- [ ] Sei declarar e utilizar uma `struct`.
- [ ] Entendo a diferença entre endereço (`&`), ponteiro e dereferência (`*`).
- [ ] Sei utilizar `->` para acessar campos por ponteiro.
- [ ] Sei alocar memória com `malloc()` e liberá-la com `free()`.
- [ ] Sei identificar e tratar `NULL`.
- [ ] Sei explicar vazamento de memória e uso após liberação.

## Listas

- [ ] Sei desenhar uma lista simplesmente encadeada.
- [ ] Diferencio listas simples, duplas e circulares.
- [ ] Sei explicar inserção e remoção no início.
- [ ] Sei explicar por que busca e acesso por índice custam O(n).

## Pilhas

- [ ] Sei explicar LIFO.
- [ ] Sei explicar e executar PUSH, POP e PEEK.
- [ ] Sei atualizar corretamente o ponteiro `topo`.
- [ ] Sei diferenciar remover o nó e liberar sua memória.

## Filas

- [ ] Sei explicar FIFO.
- [ ] Sei explicar ENQUEUE, DEQUEUE e FRONT.
- [ ] Sei a função de `inicio` e `fim`.
- [ ] Sei tratar a remoção do único elemento.
- [ ] Entendo por que `fim` permite ENQUEUE em O(1).

## Tabelas Hash

- [ ] Sei calcular `h(k) = k % m`.
- [ ] Sei explicar colisão.
- [ ] Diferencio encadeamento separado e endereçamento aberto.
- [ ] Conheço sondagem linear, quadrática e Hashing duplo.
- [ ] Sei calcular o fator de carga.
- [ ] Sei explicar o custo médio O(1) e o pior caso O(n).

## Ordenação

- [ ] Sei explicar Insertion, Selection e Bubble Sort.
- [ ] Sei explicar divisão e conquista no Merge e Quick Sort.
- [ ] Sei explicar max-heap e Heap Sort.
- [ ] Sei comparar melhor, médio e pior caso.
- [ ] Sei identificar algoritmos estáveis.
- [ ] Sei escolher um algoritmo conforme tamanho, memória e estabilidade.

---

# 16. Resumo de última hora

| Tema | Palavra-chave | Regra/ideia | Operação ou característica central |
|---|---|---|---|
| Lista encadeada | Nós | Cada nó aponta para o próximo | Percorrer, inserir e remover |
| Pilha | LIFO | Último que entra, primeiro que sai | PUSH / POP / TOP |
| Fila | FIFO | Primeiro que entra, primeiro que sai | ENQUEUE / DEQUEUE / FRONT |
| Tabela Hash | Chave → índice | Função Hash calcula a posição | Colisões e fator de carga |
| Insertion Sort | Inserção | Insere cada item na parte ordenada | Bom para poucos/quase ordenados |
| Selection Sort | Seleção do mínimo | Coloca o menor restante na posição | O(n²) comparações |
| Bubble Sort | Adjacentes | Troca vizinhos fora de ordem | O(n²), melhor O(n) se otimizado |
| Merge Sort | Divisão e conquista | Divide e intercala | Estável, O(n log n), O(n) extra |
| Quick Sort | Pivô | Particiona e ordena recursivamente | Médio O(n log n), pior O(n²) |
| Heap Sort | Heap | Extrai repetidamente a raiz | O(n log n), O(1) extra |

## Fórmulas e relações para memorizar

### Fator de carga da tabela Hash

\[
\alpha = \frac{n}{m}
\]

### Hash pelo método da divisão

\[
h(k) = k \bmod m
\]

### Filhos em heap com índice começando em zero

\[
filho\_esquerdo(i) = 2i + 1
\]

\[
filho\_direito(i) = 2i + 2
\]

### Complexidades que merecem atenção

- PUSH e POP em pilha encadeada: **O(1)**.
- ENQUEUE e DEQUEUE em fila encadeada com `inicio` e `fim`: **O(1)**.
- Percorrer uma lista, pilha ou fila inteira: **O(n)**.
- Busca Hash: **O(1) esperado**, **O(n) no pior caso**.
- Insertion Sort: **O(n)** no melhor caso, **O(n²)** no pior.
- Merge Sort: **O(n log n)** em todos os casos.
- Quick Sort: **O(n log n)** médio, **O(n²)** no pior.
- Heap Sort: **O(n log n)** em todos os casos.

## Ideia central para a avaliação

Não memorize apenas os nomes das estruturas e dos algoritmos. Para cada questão, procure responder:

1. **Como os dados estão organizados?**
2. **Qual ponteiro, índice ou elemento é alterado?**
3. **Qual é a ordem de entrada e saída?**
4. **O que acontece nos casos vazios, cheios ou com apenas um elemento?**
5. **Quantos elementos são visitados ou movimentados?**
6. **Qual é o custo de tempo e de memória?**

Se você consegue desenhar a estrutura antes e depois de cada operação e justificar a complexidade, domina a parte mais importante destes conteúdos.
