# Caderno de Exercícios — Estruturas de Dados e Algoritmos em C

> **Material de prática** sobre fundamentos de algoritmos, análise de complexidade, linguagem C, ponteiros, memória dinâmica, listas encadeadas, pilhas, filas, tabelas Hash e algoritmos de ordenação.
>
> O caderno foi elaborado para acompanhar a **Super Revisão — Estruturas de Dados e Algoritmos em C**. Os exercícios começam com questões conceituais e evoluem para rastreamento manual, análise de código, implementação e pequenos projetos.

---

## Como utilizar este caderno

1. Resolva cada questão antes de consultar o gabarito.
2. Nas questões de rastreamento, escreva o estado da estrutura **após cada operação**, não apenas o resultado final.
3. Nas questões de programação, compile e teste seu código. Não considere a implementação concluída apenas porque ela compila.
4. Ao analisar complexidade, informe o que `n` representa e justifique o resultado.
5. Nas estruturas dinâmicas, teste sempre os casos de estrutura vazia, um único elemento e vários elementos.

### Níveis de dificuldade

- **[Básico]** — definições, propriedades e operações fundamentais.
- **[Intermediário]** — rastreamento, ponteiros, análise de complexidade e implementação.
- **[Avançado]** — casos de borda, comparação de estratégias e integração de conceitos.

### Ambiente recomendado

Utilize C99 ou C11 e compile seus programas com avisos habilitados:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g exercicio.c -o exercicio
./exercicio
```

Para procurar problemas de memória, quando o compilador e o ambiente oferecerem suporte:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g \
    -fsanitize=address,undefined exercicio.c -o exercicio
./exercicio
```

---

# Parte 1 — Fundamentos de estruturas de dados e algoritmos

## A. Conceitos fundamentais

**1. [Básico]** Explique, com suas palavras, o que é uma estrutura de dados. Cite três operações comuns realizadas sobre estruturas de dados.

**2. [Básico]** Diferencie:

- estrutura de dados;
- tipo abstrato de dados (TAD);
- implementação de uma estrutura de dados;
- algoritmo.

Dê um exemplo envolvendo uma pilha.

**3. [Básico]** Classifique cada estrutura como linear ou associativa e explique brevemente sua finalidade:

- vetor;
- lista encadeada;
- pilha;
- fila;
- tabela Hash.

**4. [Básico]** Explique a diferença entre uma estrutura lógica e sua representação física na memória. Uma pilha implementada com vetor deixa de ser uma pilha? Justifique.

**5. [Intermediário]** Escolha a estrutura de dados mais adequada para cada situação e justifique:

 a) Histórico de páginas visitadas, em que a ação mais recente deve ser desfeita primeiro.

 b) Atendimento de clientes por ordem de chegada.

 c) Cadastro de estudantes com busca frequente pelo número de matrícula.

 d) Sequência de elementos em que inserções e remoções no início são frequentes.

 e) Organização de números em ordem crescente.

**6. [Básico]** Defina as notações O(1), O(log n), O(n), O(n log n) e O(n²). Dê um exemplo de operação ou algoritmo para cada uma.

**7. [Intermediário]** Ordene as seguintes complexidades da que cresce mais lentamente para a que cresce mais rapidamente:

`O(n²)`, `O(1)`, `O(n log n)`, `O(log n)`, `O(n)`.

**8. [Intermediário]** Um algoritmo executa três laços sequenciais, cada um percorrendo `n` elementos. Qual é sua complexidade? E se os três laços estiverem aninhados e cada um percorrer `n` elementos?

**9. [Intermediário]** Analise o trecho e determine sua complexidade temporal em função de `n`:

```c
for (int i = 0; i < n; i++) {
    printf("%d ", i);
}
```

Justifique contando quantas vezes o corpo do laço é executado.

**10. [Avançado]** Um algoritmo faz uma operação constante e, em seguida, percorre todos os elementos de um vetor. Outro algoritmo percorre o vetor duas vezes, em laços sequenciais. Compare as complexidades assintóticas e explique por que constantes multiplicativas são desconsideradas na notação Big O.

---

# Parte 2 — C, `struct`, ponteiros e gerenciamento de memória

## B. Fundamentos da linguagem C

**11. [Básico]** Declare uma `struct Livro` com os campos:

- `int id`;
- `char titulo[80]`;
- `char autor[60]`;
- `int ano`.

Depois, crie uma variável dessa estrutura e atribua valores aos campos.

**12. [Básico]** Explique a diferença entre estas declarações:

```c
Livro livro;
Livro *pLivro;
```

Qual delas armazena diretamente uma estrutura? Qual armazena um endereço?

**13. [Intermediário]** Considere:

```c
int numero = 25;
int *ponteiro = &numero;
```

Explique o significado de `numero`, `&numero`, `ponteiro` e `*ponteiro`. O que acontece com `numero` após executar `*ponteiro = 40;`?

**14. [Intermediário]** Considere:

```c
typedef struct No {
    int valor;
    struct No *proximo;
} No;
```

Explique por que o campo `proximo` é declarado como `struct No *` e não como `struct No`.

**15. [Intermediário]** Explique a diferença entre os operadores `.` e `->`. Reescreva a segunda expressão usando a primeira forma, considerando:

```c
Livro livro;
Livro *p = &livro;
p->ano = 2026;
```

**16. [Intermediário]** Escreva um trecho que aloque dinamicamente espaço para um `int`, verifique se `malloc()` teve sucesso, atribua o valor 100 e libere a memória corretamente.

**17. [Intermediário]** Identifique os problemas no trecho:

```c
int *p = malloc(sizeof(int));
*p = 10;
free(p);
printf("%d", *p);
```

Explique o que é *use-after-free* e corrija o código.

**18. [Intermediário]** Diferencie os seguintes problemas:

- vazamento de memória (*memory leak*);
- ponteiro pendente (*dangling pointer*);
- acesso inválido à memória;
- estouro de buffer (*buffer overflow*).

Dê um exemplo simples de pelo menos dois deles.

**19. [Avançado]** Analise a função:

```c
void altera(int x) {
    x = 50;
}
```

Ela altera a variável original recebida pelo chamador? Reescreva a função para alterar o valor de uma variável do chamador utilizando ponteiro.

**20. [Avançado]** Implemente uma função `criaInteiro(int valor)` que aloque dinamicamente um inteiro, armazene `valor` e retorne o ponteiro. Trate a falha de alocação e escreva um exemplo de chamada que libere a memória.

---

# Parte 3 — Listas encadeadas

## C. Listas simplesmente, duplamente e circularmente encadeadas

**21. [Básico]** Explique o que é uma lista encadeada e compare-a com um vetor em relação a:

- organização dos elementos na memória;
- acesso por posição;
- inserção no início;
- necessidade de alocação dinâmica.

**22. [Básico]** Desenhe uma lista simplesmente encadeada com os valores `12`, `25`, `38` e `50`. Identifique `head`, cada campo `proximo` e o `NULL` final.

**23. [Intermediário]** Considere a lista:

```text
head -> 10 -> 20 -> 30 -> NULL
```

Mostre o resultado após inserir `5` no início. Em seguida, mostre o resultado após inserir `40` no final.

**24. [Intermediário]** Considere:

```c
No *atual = head;
while (atual != NULL) {
    printf("%d ", atual->valor);
    atual = atual->proximo;
}
```

Explique o papel de `atual` e por que `head` não é modificado durante o percurso.

**25. [Intermediário]** Uma lista possui cinco nós. Quantas vezes o laço de percurso da questão anterior executa seu corpo? Quantas vezes a condição `atual != NULL` é verificada, considerando também a verificação que encerra o laço?

**26. [Intermediário]** Escreva uma função `insereInicio()` que receba o endereço do ponteiro inicial (`No **head`) e um valor inteiro. A função deve alocar um nó, inicializá-lo e inseri-lo no começo da lista.

**27. [Intermediário]** Escreva uma função `insereFinal()` para uma lista simplesmente encadeada que recebe `No **head` e um valor. Faça a versão sem ponteiro para o último nó. Qual é sua complexidade temporal?

**28. [Intermediário]** Escreva uma função que conte quantos nós existem em uma lista simplesmente encadeada. Informe a complexidade temporal e espacial auxiliar.

**29. [Avançado]** Escreva uma função que busque um valor na lista e retorne o endereço do nó encontrado ou `NULL` caso não exista. Explique o melhor e o pior caso.

**30. [Avançado]** Implemente a remoção do primeiro nó que contenha determinado valor. Trate os casos de lista vazia, valor no primeiro nó, valor no meio, valor no último e valor inexistente. Não esqueça de liberar o nó removido.

**31. [Intermediário]** Diferencie lista simplesmente encadeada e lista duplamente encadeada. Quais são as vantagens e os custos adicionais de manter um ponteiro `anterior`?

**32. [Avançado]** Em uma lista circular simplesmente encadeada com ponteiro `ultimo`, explique por que o primeiro nó pode ser acessado por `ultimo->proximo`. Escreva uma condição de parada segura para percorrer a lista sem criar um laço infinito.

---

# Parte 4 — Pilhas (Stacks)

## D. LIFO, PUSH, POP e TOP/PEEK

**33. [Básico]** Defina o princípio LIFO e explique a diferença entre PUSH, POP e TOP/PEEK.

**34. [Básico]** Uma pilha inicialmente vazia recebe, nesta ordem, `A`, `B`, `C` e `D`. Desenhe a pilha após cada PUSH e indique a ordem em que os elementos serão removidos.

**35. [Intermediário]** Considere a sequência de operações:

```text
PUSH(10)
PUSH(20)
POP()
PUSH(30)
PUSH(40)
POP()
TOP()
```

Determine:

 a) o valor retornado por cada POP;

 b) o valor retornado por TOP;

 c) o conteúdo final da pilha, do topo para a base;

 d) a quantidade final de elementos.

**36. [Intermediário]** Em uma pilha encadeada, explique por que a inserção e a remoção devem ocorrer no topo para obter O(1). O que aconteceria com o custo se a inserção fosse feita no final de uma lista sem ponteiro para o último nó?

**37. [Intermediário]** Complete a estrutura abaixo e implemente uma função de inicialização:

```c
typedef struct No {
    int valor;
    struct No *proximo;
} No;

typedef struct Pilha {
    No *topo;
    int qtd;
} Pilha;
```

**38. [Intermediário]** Implemente `push(Pilha *p, int valor)`. A função deve criar o nó, conectá-lo ao topo anterior e atualizar `qtd`. Trate falha de alocação e ponteiro de pilha inválido.

**39. [Intermediário]** Implemente `pop(Pilha *p, int *valorRemovido)`. A função deve retornar um indicador de sucesso ou falha, atualizar o topo e liberar o nó removido. Explique por que é importante guardar o endereço do nó antes de alterar `p->topo`.

**40. [Avançado]** Compare duas estratégias para POP:

 a) retornar o ponteiro do nó removido sem liberar sua memória;

 b) copiar o valor removido para um parâmetro e liberar o nó dentro da função.

Em que situação cada estratégia pode ser conveniente? Quem fica responsável por liberar a memória na estratégia (a)?

**41. [Intermediário]** Uma pilha possui três elementos e sofre quatro operações POP. Quantas remoções são bem-sucedidas? Como as demais devem ser tratadas?

**42. [Avançado]** Utilize uma pilha para inverter a sequência de caracteres `DADOS`. Mostre a ordem de PUSH e POP e o resultado final.

**43. [Avançado]** Desenvolva um verificador de balanceamento de parênteses, colchetes e chaves. Exemplos:

- `{[()]}` — balanceado;
- `{[(])}` — não balanceado;
- `((()))` — balanceado;
- `(()` — não balanceado.

Explique como a pilha ajuda a resolver o problema e qual é a complexidade temporal esperada.

---

# Parte 5 — Filas (Queues)

## E. FIFO, ENQUEUE, DEQUEUE e fila circular

**44. [Básico]** Defina FIFO e explique por que uma fila de atendimento de clientes é um exemplo desse comportamento.

**45. [Básico]** Diferencie ENQUEUE e DEQUEUE. Em qual extremidade da fila cada operação acontece?

**46. [Intermediário]** Uma fila vazia recebe `Ana`, `Beto`, `Caio` e `Dora`. Depois, são realizados dois DEQUEUE e um ENQUEUE de `Eva`. Desenhe o estado da fila após cada operação e indique início e fim.

**47. [Intermediário]** Considere a fila encadeada:

```text
inicio -> A -> B -> C -> NULL
                         ^
                         fim
```

O que deve acontecer com `inicio`, `fim` e `qtd` após remover A? E após remover B e C, um por vez?

**48. [Intermediário]** Explique por que uma fila encadeada que mantém apenas `inicio`, sem `fim`, pode ter inserção no final em O(n), enquanto uma fila com os dois ponteiros pode realizar ENQUEUE em O(1).

**49. [Intermediário]** Escreva as estruturas `Cliente` e `Fila` para representar uma fila encadeada. A estrutura `Fila` deve conter ponteiros para início e fim e um contador de elementos.

**50. [Avançado]** Implemente `enfileirar(Fila *f, Cliente *novo)`. Trate fila vazia, fila não vazia, ponteiros inválidos e atualização de `fim` e `qtd`.

**51. [Avançado]** Implemente `desenfileirar(Fila *f)` retornando o nó removido sem liberá-lo. Trate a fila vazia e o caso em que a remoção deixa a fila sem elementos.

**52. [Intermediário]** Explique a diferença entre remover um cliente da fila e liberar a memória desse cliente. Dê um exemplo de sequência segura usando `desenfileirar()`, processamento e `free()`.

**53. [Avançado]** Uma fila circular baseada em vetor possui capacidade 5. Considere que `inicio = 3`, `fim = 1` e os elementos ocupados estão nos índices `3`, `4`, `0` e `1`. Explique como o próximo ENQUEUE deve avançar o índice `fim` usando módulo (`%`).

**54. [Avançado]** Compare uma fila encadeada e uma fila circular implementada com vetor em relação a:

- limite de capacidade;
- uso de memória;
- custo de ENQUEUE e DEQUEUE;
- comportamento quando a fila está cheia.

---

# Parte 6 — Tabelas Hash

## F. Função Hash, colisões e resolução

**55. [Básico]** Explique o objetivo de uma tabela Hash e o papel da chave, da função Hash e do índice calculado.

**56. [Básico]** Considere uma tabela com tamanho `m = 10` e a função:

\[
h(k) = k \bmod 10
\]

Calcule os índices para as chaves `23`, `40`, `57`, `81` e `99`.

**57. [Intermediário]** Usando a mesma tabela da questão anterior, identifique quais chaves colidem. Explique o que é uma colisão.

**58. [Intermediário]** Uma tabela Hash de tamanho 7 utiliza `h(k) = k % 7` e encadeamento separado. Insira as chaves `10`, `17`, `24`, `31` e `12`. Desenhe cada posição da tabela e suas listas encadeadas.

**59. [Intermediário]** Considere uma tabela de tamanho 7 inicialmente vazia, utilizando sondagem linear e `h(k) = k % 7`. Insira `10`, `17`, `24` e `31`. Mostre as posições examinadas e a posição final de cada chave.

**60. [Intermediário]** Na sondagem linear, uma tabela de tamanho 11 utiliza `h(k) = k % 11`. Insira as chaves `22`, `33`, `44` e `55`. Depois, procure `44`, mostrando cada posição consultada.

**61. [Avançado]** Explique como funciona a sondagem quadrática. Escreva uma sequência de posições de tentativa a partir de `h(k)` usando a fórmula genérica:

\[
h_i(k) = (h(k) + c_1 i + c_2 i^2) \bmod m
\]

Explique por que os parâmetros e o tamanho da tabela influenciam a cobertura das posições.

**62. [Avançado]** Uma tabela utiliza hashing duplo:

\[
h_1(k) = k \bmod 7
\]
\[
h_2(k) = 1 + (k \bmod 5)
\]

Escreva a fórmula de sondagem e calcule as três primeiras posições tentadas para a chave `10`, considerando `i = 0, 1, 2`.

**63. [Intermediário]** Uma tabela possui 20 posições ocupadas por 12 elementos. Calcule o fator de carga. Explique o que pode acontecer quando esse fator aumenta.

**64. [Avançado]** Explique o que é *rehashing*. Em que situação ele pode ser necessário? Descreva as etapas para redimensionar uma tabela Hash com encadeamento separado.

**65. [Avançado]** Em uma tabela com endereçamento aberto, por que simplesmente marcar uma posição removida como `VAZIA` pode fazer uma busca falhar? Explique o uso de uma marca especial de remoção (*tombstone*).

**66. [Avançado]** Compare encadeamento separado, sondagem linear, sondagem quadrática e hashing duplo quanto ao modo de resolver colisões, vantagens e limitações.

---

# Parte 7 — Algoritmos de ordenação

## G. Rastreamento, comparação e implementação

Utilize a ordem crescente, salvo quando o enunciado indicar outra coisa.

**67. [Básico]** Explique o que significa ordenar um vetor e diferencie ordem crescente de ordem decrescente. O que é uma chave de ordenação?

**68. [Básico]** Diferencie melhor caso, caso médio e pior caso. Por que conhecer apenas o melhor caso de um algoritmo não é suficiente para avaliar seu desempenho?

**69. [Intermediário]** Explique o conceito de estabilidade. Considere os registros:

```text
(Ana, 8), (Bruno, 5), (Caio, 8), (Dora, 5)
```

Ordene pela nota e indique uma sequência estável. Os registros com notas iguais devem preservar sua ordem relativa original.

**70. [Intermediário]** Explique o que significa um algoritmo ser *in-place*. Um algoritmo que utiliza O(1) de memória auxiliar é necessariamente estável? Justifique com exemplos estudados.

### Insertion Sort

**71. [Intermediário]** Execute o Insertion Sort manualmente para:

```text
[7, 4, 5, 2, 9]
```

Mostre o vetor após cada passagem externa e identifique a parte que já está ordenada.

**72. [Intermediário]** Explique por que o Insertion Sort tem melhor caso O(n) quando o vetor já está ordenado e pior caso O(n²) quando está em ordem inversa.

**73. [Avançado]** Implemente `insertionSort(int v[], int n)` em C. Teste com vetor vazio, vetor de um elemento, vetor ordenado, inversamente ordenado e valores repetidos.

### Selection Sort

**74. [Intermediário]** Execute o Selection Sort para:

```text
[29, 10, 14, 37, 13]
```

Mostre o menor elemento encontrado em cada passagem e o vetor após cada troca.

**75. [Intermediário]** Por que o Selection Sort realiza O(n²) comparações mesmo quando o vetor já está ordenado? Qual é sua vantagem em relação ao número de trocas?

**76. [Avançado]** Implemente `selectionSort(int v[], int n)`. Conte separadamente o número de comparações e o número de trocas em uma execução.

### Bubble Sort

**77. [Intermediário]** Execute uma versão do Bubble Sort com parada antecipada para:

```text
[5, 1, 4, 2, 8]
```

Mostre o vetor após cada passagem e indique em qual passagem o algoritmo pode encerrar.

**78. [Intermediário]** Explique a função de uma variável como `houveTroca` no Bubble Sort. Qual é o melhor caso com essa otimização? E sem ela?

**79. [Avançado]** Implemente Bubble Sort otimizado em C. Faça o programa informar quantas comparações e trocas foram realizadas.

### Merge Sort

**80. [Intermediário]** Mostre a árvore de divisão do Merge Sort para:

```text
[8, 3, 7, 4, 9, 2, 6, 5]
```

Depois, mostre a ordem em que as partes são intercaladas até formar o vetor ordenado.

**81. [Intermediário]** Explique por que a recorrência do Merge Sort resulta em O(n log n). Qual é a função do vetor auxiliar e por que o algoritmo clássico utiliza O(n) de memória extra?

**82. [Avançado]** Implemente Merge Sort em C, separando as funções `mergeSort()` e `merge()`. Evite acessar posições fora dos limites do vetor e teste tamanhos pares e ímpares.

### Quick Sort

**83. [Intermediário]** Explique os papéis do pivô e da partição no Quick Sort. O que caracteriza uma partição muito desequilibrada?

**84. [Intermediário]** Compare os cenários em que o pivô divide o vetor em duas partes aproximadamente iguais e em que ele produz uma parte com `n - 1` elementos e outra vazia. Relacione cada cenário à complexidade.

**85. [Avançado]** Implemente Quick Sort em C utilizando uma estratégia de partição claramente identificada. Comente a escolha do pivô e teste com vetor ordenado, inverso, aleatório e com valores repetidos.

### Heap Sort

**86. [Intermediário]** Explique o que é um heap binário e diferencie max-heap de min-heap. Qual propriedade o max-heap deve respeitar?

**87. [Intermediário]** Para um heap armazenado em vetor com índices começando em zero, escreva as fórmulas do filho esquerdo, filho direito e pai de um nó no índice `i`.

**88. [Avançado]** Considere o vetor:

```text
[4, 10, 3, 5, 1]
```

Explique como ele pode ser reorganizado para formar um max-heap. Depois, indique qual elemento deve ser colocado na última posição durante a primeira extração do Heap Sort.

**89. [Avançado]** Implemente Heap Sort em C, criando funções auxiliares para construir o heap e reorganizar a subárvore (`heapify`). Teste vetores com elementos repetidos e tamanhos pequenos.

### Comparação geral e algoritmos não baseados em comparação

**90. [Intermediário]** Preencha a tabela para os seis algoritmos clássicos:

| Algoritmo | Melhor caso | Caso médio | Pior caso | Espaço extra típico | Estável? |
|---|---|---|---|---|---|
| Insertion Sort | | | | | |
| Selection Sort | | | | | |
| Bubble Sort otimizado | | | | | |
| Merge Sort | | | | | |
| Quick Sort | | | | | |
| Heap Sort | | | | | |

**91. [Intermediário]** Explique por que Counting Sort e Radix Sort são chamados de algoritmos não baseados em comparação. Em quais tipos de entrada eles podem ser vantajosos?

**92. [Avançado]** Você precisa ordenar um vetor muito pequeno, quase ordenado, com registros e chaves repetidas. Qual algoritmo clássico escolheria? E para um grande volume de dados em que estabilidade e pior caso O(n log n) são requisitos? Justifique ambas as escolhas.

---

# Parte 8 — Complexidade e análise de código

## H. Identificação de custo temporal e espacial

**93. [Intermediário]** Considere `n` como a quantidade de nós de uma lista. Determine a complexidade temporal das operações abaixo, considerando uma lista simplesmente encadeada sem ponteiro para o último nó:

 a) acessar o primeiro nó;

 b) inserir no início;

 c) buscar um valor;

 d) inserir no final;

 e) contar todos os nós.

**94. [Intermediário]** Para uma pilha encadeada com ponteiro `topo`, classifique PUSH, POP, TOP e exibição completa quanto à complexidade temporal. Justifique cada resposta.

**95. [Intermediário]** Para uma fila encadeada que mantém `inicio` e `fim`, classifique ENQUEUE, DEQUEUE, consulta ao primeiro elemento e percurso completo.

**96. [Intermediário]** Uma tabela Hash possui boa distribuição de chaves. Compare o custo médio esperado e o pior caso de busca. Por que não se deve afirmar que toda busca Hash é sempre O(1)?

**97. [Avançado]** Um programa executa `m` operações em uma fila. Destas, `r` operações exibem toda a fila, e o tamanho da fila em cada exibição é `n_i`. Escreva uma expressão para o custo total em função das operações constantes e dos percorrimentos.

**98. [Avançado]** Diferencie espaço total ocupado por uma estrutura e espaço auxiliar de uma operação. Use uma lista com `n` nós e uma função que percorre a lista utilizando apenas um ponteiro temporário como exemplo.

---

# Parte 9 — Depuração e interpretação de código

## I. Encontre o erro e proponha uma correção

**99. [Avançado]** Analise o código de inserção abaixo:

```c
void push(Pilha *p, No *novo) {
    novo->proximo = p->topo;
    p->topo = novo;
    p->qtd++;
}
```

Identifique pelo menos três pré-condições ou verificações importantes que estão ausentes. Reescreva a função de maneira mais segura.

**100. [Avançado]** Analise a remoção de uma fila:

```c
Cliente *desenfileirar(Fila *f) {
    Cliente *removido = f->inicio;
    f->inicio = f->inicio->proximo;
    f->qtd--;
    return removido;
}
```

Identifique os problemas para fila inválida, fila vazia e remoção do último elemento. Reescreva a função, garantindo que `fim` seja atualizado corretamente e que o nó removido seja desconectado.

**101. [Intermediário]** Explique por que o código abaixo pode causar estouro de buffer:

```c
char nome[20];
scanf("%s", nome);
```

Apresente uma alternativa que limite a leitura a 19 caracteres ou uma alternativa baseada em `fgets()`.

**102. [Avançado]** Uma função remove um nó de uma lista e executa `free(no)` antes de salvar o endereço do próximo nó. Explique por que percorrer a lista dessa maneira é perigoso. Mostre uma ordem segura para guardar o próximo ponteiro, liberar o atual e avançar.

**103. [Avançado]** Um programa cria uma pilha, insere cinco nós e encerra sem liberar os nós nem a estrutura principal. Identifique os recursos não liberados e descreva uma rotina de encerramento correta.

---

# Parte 10 — Desafios integradores

Os desafios abaixo combinam vários assuntos. Procure separar o programa em funções pequenas, documentar os parâmetros e retornos e testar todos os casos de borda.

## J. Projetos práticos

**104. [Intermediário] — Cadastro com lista encadeada**

Implemente um cadastro de livros com lista simplesmente encadeada. Cada livro deve conter ID, título, autor e ano.

O programa deve permitir:

- cadastrar no início ou no final;
- listar todos os livros;
- buscar por ID;
- remover por ID;
- contar os livros;
- liberar toda a lista ao encerrar.

Entregue também uma tabela com a complexidade temporal de cada operação.

**105. [Intermediário] — Pilha de livros**

Implemente uma pilha dinâmica de livros com `push`, `pop`, `peek`, `mostraPilha` e `apagaPilha`.

Regras:

- o último livro inserido deve ser o primeiro removido;
- POP em pilha vazia deve ser tratado;
- o programa não pode perder o endereço de um nó removido;
- toda memória alocada deve ser liberada.

Teste a sequência: inserir três livros, consultar o topo, remover dois livros, inserir outro e exibir a pilha.

**106. [Intermediário] — Fila de atendimento**

Implemente uma fila dinâmica de clientes. Cada cliente deve ter nome, número de ficha e tipo de atendimento.

O programa deve permitir:

- cadastrar um cliente no final;
- atender o primeiro cliente;
- consultar o próximo atendimento;
- exibir a fila inteira;
- informar a quantidade de clientes aguardando;
- liberar todos os nós ao encerrar.

Garanta O(1) para ENQUEUE e DEQUEUE utilizando ponteiros `inicio` e `fim`.

**107. [Avançado] — Tabela Hash de estudantes**

Implemente uma tabela Hash com encadeamento separado para armazenar estudantes. Cada registro deve conter matrícula, nome e curso.

Implemente:

- função Hash para a matrícula;
- inserção;
- busca;
- remoção;
- exibição das posições e suas listas;
- cálculo do fator de carga;
- liberação completa da tabela.

Teste propositalmente várias matrículas que gerem o mesmo índice.

**108. [Avançado] — Laboratório de ordenação**

Implemente Insertion Sort, Selection Sort, Bubble Sort, Merge Sort, Quick Sort e Heap Sort em um único programa.

Para cada algoritmo:

- utilize uma cópia do mesmo vetor original;
- conte comparações e movimentações/trocas;
- mostre o vetor final;
- teste entrada aleatória, ordenada, inversa e com repetição;
- compare os resultados e explique por que a contagem de operações varia conforme a entrada.

**109. [Avançado] — Sistema integrado de biblioteca**

Crie uma aplicação de terminal que utilize, de maneira coerente:

- lista encadeada para armazenar registros de livros;
- tabela Hash para localizar livros por código;
- fila para controlar solicitações de empréstimo;
- pilha para registrar operações que podem ser desfeitas;
- algoritmo de ordenação para exibir livros por título ou ano.

Documente as decisões de projeto, as invariantes de cada estrutura, as complexidades e a estratégia de liberação de memória.

---

# Gabarito e critérios de correção

> **Recomendação:** tente resolver todas as questões antes de consultar esta seção. O gabarito apresenta respostas esperadas para questões conceituais e de rastreamento. Nas questões de implementação, apresenta critérios de correção — existem diversas soluções válidas em C.

## Respostas — Parte 1: fundamentos

**1.** Estrutura de dados é uma forma de organizar informações na memória para facilitar operações. Exemplos: inserir, remover, buscar, consultar e percorrer.

**2.** Estrutura de dados organiza os dados; TAD especifica comportamento e operações; implementação define a representação concreta; algoritmo descreve os passos para resolver um problema. Uma pilha, por exemplo, define PUSH/POP/TOP e pode ser implementada com vetor ou lista encadeada.

**3.** Vetor, lista, pilha e fila são estruturas lineares. Tabela Hash é associativa, pois relaciona chaves a posições/valores.

**4.** A estrutura lógica define as relações e regras; a representação física define onde e como os dados são armazenados. Uma pilha continua sendo pilha se respeitar LIFO, mesmo implementada com vetor.

**5.** a) Pilha; b) Fila; c) Tabela Hash; d) Lista encadeada; e) Algoritmo de ordenação aplicado a vetor ou lista.

**6.** O(1): constante; O(log n): logarítmica; O(n): linear; O(n log n): linearítmica; O(n²): quadrática.

**7.** O(1), O(log n), O(n), O(n log n), O(n²).

**8.** Três laços sequenciais: O(n) + O(n) + O(n) = O(n). Três laços aninhados: O(n³).

**9.** O(n), pois o corpo executa `n` vezes.

**10.** Ambos são O(n). O primeiro faz aproximadamente `n` operações mais uma constante; o segundo, aproximadamente `2n`. A notação assintótica descreve a ordem de crescimento, não a contagem exata.

## Respostas — Parte 2: C e memória

**11.** A estrutura deve possuir os quatro campos solicitados. Uma declaração válida começa com `typedef struct Livro { ... } Livro;`.

**12.** `livro` armazena a estrutura diretamente; `pLivro` armazena um endereço de `Livro`.

**13.** `numero` é o inteiro; `&numero` é seu endereço; `ponteiro` guarda esse endereço; `*ponteiro` acessa o valor apontado. Após a atribuição, `numero` vale 40.

**14.** O nó guarda o endereço de outro nó. Um campo do próprio tipo por valor teria tamanho recursivo impossível de determinar; um ponteiro tem tamanho conhecido.

**15.** `p->ano` equivale a `(*p).ano`.

**16.** Deve usar `malloc(sizeof *p)`, verificar `p != NULL`, atribuir `*p = 100` e finalizar com `free(p)`.

**17.** O programa acessa `*p` depois de liberar a memória: *use-after-free*. A leitura deve ocorrer antes de `free(p)`; depois de liberar, não se deve dereferenciar o ponteiro.

**18.** Vazamento: memória alocada e não liberada; ponteiro pendente: ponteiro que aponta para memória já liberada; acesso inválido: leitura/escrita em região não permitida; estouro: escrita além do limite do buffer.

**19.** Não. `x` é uma cópia. Para alterar o original, receba `int *x` e faça `*x = 50`.

**20.** Deve retornar `NULL` se `malloc()` falhar. O chamador deve verificar o retorno e executar `free()` ao terminar.

## Respostas — Parte 3: listas

**21.** Vetores armazenam elementos em posições contíguas e permitem acesso indexado O(1); listas encadeadas ligam nós por ponteiros, têm acesso por posição O(n), mas podem inserir no início em O(1).

**22.** `head -> 12 -> 25 -> 38 -> 50 -> NULL`.

**23.** Após inserir 5: `head -> 5 -> 10 -> 20 -> 30 -> NULL`. Depois, ao inserir 40 no final: `head -> 5 -> 10 -> 20 -> 30 -> 40 -> NULL`.

**24.** `atual` percorre os nós. `head` é preservado como referência ao primeiro nó.

**25.** Cinco execuções do corpo e seis avaliações da condição, contando a última avaliação que encontra `NULL`.

**26–30.** Verifique alocação, inicialização do novo nó, atualização correta do ponteiro inicial e liberação do nó removido. Na remoção, trate separadamente a cabeça da lista.

**31.** Lista dupla mantém `anterior` e `proximo`, facilitando retorno e remoção com referência ao nó, mas utiliza memória adicional e exige atualizar mais ponteiros.

**32.** Em lista circular, o último aponta para o primeiro. Percorra com uma condição que reconheça o retorno ao nó inicial, por exemplo, usando um ponteiro inicial salvo e um `do-while`, tratando antes a lista vazia.

## Respostas — Parte 4: pilhas

**33.** LIFO: último que entra, primeiro que sai. PUSH insere; POP remove; TOP/PEEK consulta sem remover.

**34.** Topo final: D, depois C, B e A. A ordem de remoção é D, C, B, A.

**35.** POP retorna 20; o segundo POP retorna 40; TOP retorna 30. A pilha final é `30 -> 10` (topo para base), com 2 elementos.

**36.** No topo, basta atualizar ponteiros. Inserir no fim sem ponteiro final exige percorrer os nós, custando O(n).

**37–39.** Inicialize `topo = NULL` e `qtd = 0`. PUSH deve alocar antes de modificar a pilha. POP deve verificar pilha vazia, guardar o nó removido, avançar o topo, decrementar a quantidade e liberar o nó ou transferir sua responsabilidade conforme a assinatura escolhida.

**40.** (a) é útil quando o chamador precisa processar ou transferir o nó; o chamador deve liberar a memória. (b) simplifica a propriedade da memória quando apenas o valor interessa; a função libera o nó.

**41.** Três POPs bem-sucedidos; o quarto encontra a pilha vazia e deve ser tratado sem acessar `NULL`.

**42.** PUSH: D, A, D, O, S. POP: S, O, D, A, D. Resultado: `SODAD`.

**43.** Ao encontrar abertura, faz PUSH. Ao encontrar fechamento, verifica se o topo corresponde e faz POP. Ao final, a pilha deve estar vazia. Tempo O(n), espaço O(n) no pior caso.

## Respostas — Parte 5: filas

**44.** FIFO: primeiro a entrar, primeiro a sair. O cliente que chegou antes deve ser atendido primeiro.

**45.** ENQUEUE insere no fim; DEQUEUE remove do início.

**46.** Depois das quatro inserções: `Ana -> Beto -> Caio -> Dora`. Após duas remoções: `Caio -> Dora`. Após inserir Eva: `Caio -> Dora -> Eva`; início em Caio e fim em Eva.

**47.** Depois de remover A: início passa para B; fim continua C; quantidade diminui. Após remover B: início C. Após remover C: início e fim devem ser `NULL`, quantidade zero.

**48.** Sem `fim`, é necessário percorrer até o último nó; com `inicio` e `fim`, a conexão é direta.

**49–51.** A fila deve manter `inicio`, `fim` e `qtd`. Ao inserir em fila vazia, ambos os ponteiros apontam para o novo nó. Ao remover o último, ambos devem voltar a `NULL`.

**52.** Remover desconecta o nó da estrutura; liberar devolve sua memória ao gerenciador. Uma sequência válida: `cl = desenfileirar(f);`, processar `cl`, depois `free(cl)`.

**53.** Próximo índice do fim: `(fim + 1) % 5 = (1 + 1) % 5 = 2`.

**54.** Fila encadeada cresce dinamicamente até limites de memória e exige um nó por elemento. Fila circular usa capacidade fixa e reutiliza posições; quando cheia, precisa rejeitar ou tratar a inserção.

## Respostas — Parte 6: Hash

**55.** A chave identifica o registro; a função Hash calcula um índice; a tabela usa esse índice para localizar ou armazenar o dado.

**56.** `23 % 10 = 3`; `40 % 10 = 0`; `57 % 10 = 7`; `81 % 10 = 1`; `99 % 10 = 9`.

**57.** Não há colisões entre essas cinco chaves no tamanho 10; todas produzem índices distintos.

**58.** `10`, `17`, `24` e `31` produzem índice 3. Com encadeamento, ficam na lista da posição 3. `12` produz índice 5.

**59.** As quatro primeiras chaves têm índice inicial 3. Com sondagem linear, ocupam 3, 4, 5 e 6, nessa ordem.

**60.** As chaves 22, 33, 44 e 55 começam no índice 0. Com sondagem linear, ocupam 0, 1, 2 e 3. A busca por 44 examina 0, 1 e 2.

**61.** A posição depende de `h(k)`, `i`, `c1`, `c2` e `m`. A escolha inadequada dos parâmetros pode fazer sondagens visitarem apenas parte das posições.

**62.** Para 10: `h1(10) = 3` e `h2(10) = 1`. As três posições são `(3 + 0*1) % 7 = 3`, `(3 + 1*1) % 7 = 4` e `(3 + 2*1) % 7 = 5`.

**63.** Fator de carga: `α = 12/20 = 0,6`. Com maior fator de carga, colisões e sondagens tendem a aumentar.

**64.** Rehashing cria tabela maior e reinsere cada chave usando a nova capacidade/função de índice; não basta copiar os índices antigos.

**65.** Busca com endereçamento aberto precisa continuar através de posições removidas, pois uma chave procurada pode ter sido inserida mais adiante na sequência de sondagem. *Tombstone* diferencia removido de nunca ocupado.

**66.** Encadeamento armazena colisões em estruturas associadas a cada posição; sondagem linear procura a próxima posição; quadrática usa saltos quadráticos; Hash duplo usa uma segunda função para determinar o passo.

## Respostas — Parte 7: ordenação

**67.** Ordenar é reorganizar elementos segundo uma relação. Chave é o atributo utilizado para comparar registros.

**68.** Melhor caso é a entrada mais favorável; médio representa o comportamento esperado sobre entradas; pior caso é a entrada mais desfavorável.

**69.** Uma saída estável é `(Bruno, 5), (Dora, 5), (Ana, 8), (Caio, 8)`.

**70.** *In-place* significa utilizar pouca memória extra, usualmente O(1). Isso não garante estabilidade: Selection Sort e Heap Sort são exemplos in-place e não estáveis.

**71.** Insertion Sort: `[4,7,5,2,9]` → `[4,5,7,2,9]` → `[2,4,5,7,9]` → `[2,4,5,7,9]`.

**72.** Ordenado: cada elemento exige poucas comparações e não precisa deslocar anteriores, O(n). Inverso: cada elemento pode deslocar todos os anteriores, O(n²).

**73.** Deve manter o prefixo ordenado e deslocar elementos maiores que a chave para a direita. Testar também `n <= 1`.

**74.** Selection Sort: menor 10 → `[10,29,14,37,13]`; menor restante 13 → `[10,13,14,37,29]`; menor restante 14 não troca; menor restante 29 → `[10,13,14,29,37]`.

**75.** Continua procurando o menor elemento em toda a parte não ordenada. A vantagem é realizar no máximo aproximadamente `n - 1` trocas.

**76.** Em cada passagem, guardar o índice do menor elemento e realizar uma troca ao final da busca. Comparações devem ser contabilizadas dentro do laço interno.

**77.** Bubble Sort: primeira passagem `[1,4,2,5,8]`; segunda `[1,2,4,5,8]`; terceira sem troca. A parada antecipada ocorre na terceira passagem.

**78.** `houveTroca` detecta se uma passagem alterou o vetor. Com otimização, melhor caso O(n); sem ela, O(n²) comparações.

**79.** Deve comparar pares adjacentes, contar comparações e incrementar trocas apenas quando os elementos forem invertidos. Encerrar se nenhuma troca ocorrer.

**80.** O vetor é dividido recursivamente em partes unitárias e então intercalado. Resultado final: `[2,3,4,5,6,7,8,9]`.

**81.** Existem aproximadamente `log₂ n` níveis de divisão e o trabalho de intercalação por nível é O(n), totalizando O(n log n). O vetor auxiliar guarda os elementos durante a intercalação.

**82.** `mergeSort()` divide e chama recursivamente; `merge()` intercala duas partes ordenadas. Índices e limites devem ser tratados cuidadosamente.

**83.** Pivô é a referência da partição. Partição organiza valores em relação a ele. É desequilibrada quando uma parte fica muito maior que a outra.

**84.** Partições equilibradas geram O(n log n); partições de tamanhos `n - 1` e 0 podem levar a O(n²).

**85.** A implementação deve documentar a estratégia de partição e não acessar fora do vetor. Um pivô aleatório ou mediana de três pode reduzir a chance de partições ruins, mas não elimina toda possibilidade de pior caso em qualquer implementação.

**86.** Max-heap mantém cada pai maior ou igual aos filhos; min-heap mantém cada pai menor ou igual aos filhos.

**87.** Filho esquerdo: `2*i + 1`; filho direito: `2*i + 2`; pai: `(i - 1) / 2` para `i > 0` usando divisão inteira.

**88.** O max-heap deve colocar o maior valor na raiz. Para o conjunto dado, o maior é 10; ele é extraído e colocado na última posição ativa, antes de reorganizar o heap restante.

**89.** `heapify()` compara pai e filhos, troca com o maior e continua no ramo alterado. A construção inicial do heap pode ser O(n); a ordenação completa é O(n log n).

**90.**

| Algoritmo | Melhor | Médio | Pior | Espaço extra típico | Estável? |
|---|---:|---:|---:|---:|---|
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Sim |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) | Não |
| Bubble Sort otimizado | O(n) | O(n²) | O(n²) | O(1) | Sim |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Sim |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) médio; O(n) pior na recursão comum | Não, em geral |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) | Não |

**91.** Counting Sort conta ocorrências em um intervalo de chaves; Radix Sort processa dígitos ou partes da chave em etapas. Podem ter tempo linear quando o intervalo ou número de dígitos é limitado em relação a `n`.

**92.** Insertion Sort costuma ser adequado para vetores pequenos/quase ordenados e é estável. Merge Sort é uma escolha clássica para estabilidade e pior caso O(n log n), aceitando O(n) de memória extra.

## Respostas — Parte 8: complexidade

**93.** a) O(1); b) O(1); c) O(n); d) O(n); e) O(n).

**94.** PUSH O(1), POP O(1), TOP O(1), exibição O(n).

**95.** ENQUEUE O(1), DEQUEUE O(1), consulta ao início O(1), percurso O(n).

**96.** Busca média esperada O(1) sob boas condições de distribuição e fator de carga controlado. Pior caso O(n), por exemplo, quando muitas chaves colidem.

**97.** O custo pode ser expresso como O(m + Σ nᵢ), considerando custo constante por operação comum e o percurso de cada exibição.

**98.** A lista ocupa O(n) de memória total para seus nós. Uma função iterativa de percurso que usa apenas um ponteiro extra utiliza O(1) de espaço auxiliar.

## Respostas — Parte 9: depuração

**99.** Faltam verificações para `p == NULL`, `novo == NULL` e, conforme o contrato da função, para garantir que `novo` não pertence a outra estrutura. Também é importante definir `novo->proximo` e a política de propriedade do nó. A função deve validar antes de dereferenciar.

**100.** Faltam verificações para fila nula e vazia. Ao remover o último nó, `fim` precisa voltar para `NULL`. O nó removido deve ter `proximo = NULL`. A versão corrigida guarda `removido`, avança `inicio`, atualiza `fim` se `inicio == NULL`, decrementa `qtd` e retorna o nó.

**101.** `%s` não conhece a capacidade do array e pode gravar mais caracteres do que cabem. Uma alternativa limitada é `scanf("%19s", nome)`; `fgets(nome, sizeof nome, stdin)` é mais adequada para textos com espaços, desde que a quebra de linha e possíveis sobras sejam tratadas.

**102.** Após `free(no)`, acessar `no->proximo` é acesso a memória liberada. Antes de liberar, salve `No *proximo = no->proximo;`, depois libere `no` e avance `no = proximo`.

**103.** Devem ser liberados os cinco nós e a estrutura principal da pilha. Uma rotina pode repetir POP e liberar cada nó, depois executar `free(pilha)`.

## Critérios de avaliação dos desafios integradores

Para os exercícios 104 a 109, avalie cada projeto pelos seguintes critérios:

| Critério | O que verificar |
|---|---|
| Correção funcional | Todas as operações solicitadas funcionam? |
| Casos de borda | Estrutura vazia, um elemento, elemento inexistente e falha de alocação foram tratados? |
| Ponteiros | Os ponteiros são atualizados sem perder nós nem criar ligações inválidas? |
| Memória | Cada bloco alocado é liberado exatamente uma vez? |
| Modularização | Cada função possui uma responsabilidade clara? |
| Complexidade | As operações atendem às metas esperadas? |
| Testes | Há testes com dados normais, repetidos, extremos e entradas inválidas? |
| Clareza | Nomes, comentários e documentação tornam o código compreensível? |

---

# Checklist de preparação para a avaliação

Marque cada item depois de conseguir explicá-lo sem consultar a revisão.

## Fundamentos e complexidade

- [ ] Explico o que é uma estrutura de dados e um TAD.
- [ ] Diferencio O(1), O(log n), O(n), O(n log n) e O(n²).
- [ ] Analiso laços simples, aninhados e sequenciais.

## C e memória

- [ ] Sei utilizar `struct`, `typedef`, ponteiros, `&`, `*`, `.` e `->`.
- [ ] Sei alocar e liberar memória com `malloc()` e `free()`.
- [ ] Reconheço vazamentos, ponteiros pendentes e acessos inválidos.

## Listas

- [ ] Sei desenhar uma lista e percorrer seus nós.
- [ ] Sei inserir e remover no início e no final.
- [ ] Diferencio listas simples, duplas e circulares.

## Pilhas

- [ ] Explico LIFO.
- [ ] Sei rastrear PUSH, POP e TOP.
- [ ] Trato corretamente a pilha vazia.

## Filas

- [ ] Explico FIFO.
- [ ] Sei rastrear ENQUEUE e DEQUEUE.
- [ ] Atualizo `inicio` e `fim` ao remover o último nó.
- [ ] Diferencio remover um nó e liberar sua memória.

## Tabelas Hash

- [ ] Calculo índices por uma função Hash.
- [ ] Identifico colisões.
- [ ] Sei simular encadeamento separado e sondagem.
- [ ] Calculo fator de carga e explico rehashing.

## Ordenação

- [ ] Consigo rastrear os seis algoritmos clássicos.
- [ ] Sei comparar melhor, médio e pior caso.
- [ ] Sei explicar estabilidade e uso de memória extra.
- [ ] Sei escolher um algoritmo de acordo com os requisitos.

---

# Sugestão de plano de resolução

| Sessão | Conteúdo | Exercícios sugeridos |
|---|---|---|
| 1 | Fundamentos, Big O, C e memória | 1–20 |
| 2 | Listas encadeadas | 21–32 |
| 3 | Pilhas e filas | 33–54 |
| 4 | Tabelas Hash | 55–66 |
| 5 | Ordenação | 67–92 |
| 6 | Complexidade e depuração | 93–103 |
| 7 | Projetos integradores | 104–109 |

**Recomendação final:** priorize a resolução manual dos exercícios de rastreamento antes de programar. Quando conseguir prever corretamente como os ponteiros, índices e elementos mudam após cada operação, passe para a implementação em C e valide com testes automatizados ou casos de teste escritos por você.
