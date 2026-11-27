# Guia Completo — Algoritmos de Ordenação em C

> Material de estudo sobre **Insertion Sort, Selection Sort, Bubble Sort, Merge Sort, Quick Sort e Heap Sort**, com exemplos, diagramas, análise de complexidade e implementação em C99/C11.

---

## Sumário

1. [O que é ordenação?](#1-o-que-é-ordenação)
2. [Conceitos fundamentais](#2-conceitos-fundamentais)
3. [Insertion Sort](#3-insertion-sort)
4. [Selection Sort](#4-selection-sort)
5. [Bubble Sort](#5-bubble-sort)
6. [Merge Sort](#6-merge-sort)
7. [Quick Sort](#7-quick-sort)
8. [Heap Sort](#8-heap-sort)
9. [Comparativo geral](#9-comparativo-geral)
10. [Casos de borda e cuidados de implementação](#10-casos-de-borda-e-cuidados-de-implementação)
11. [Programa completo em C99/C11](#11-programa-completo-em-c99c11)
12. [Como compilar e executar](#12-como-compilar-e-executar)
13. [Como escolher um algoritmo](#13-como-escolher-um-algoritmo)
14. [Resumo para revisão](#14-resumo-para-revisão)
15. [Exercícios para praticar](#15-exercícios-para-praticar)

---

# 1. O que é ordenação?

**Ordenação** é o processo de reorganizar elementos de uma coleção de acordo com um critério. O critério mais comum é colocar números em ordem crescente ou decrescente, mas também podemos ordenar nomes em ordem alfabética, produtos por preço, alunos por nota ou registros por data.

Exemplo de ordenação crescente:

```text
Antes:  [8, 3, 5, 1, 9, 2]
Depois: [1, 2, 3, 5, 8, 9]
```

Exemplo de ordenação decrescente:

```text
Antes:  [8, 3, 5, 1, 9, 2]
Depois: [9, 8, 5, 3, 2, 1]
```

A ordenação é importante porque pode facilitar buscas, relatórios, comparações, remoção de duplicatas e apresentação de dados.

Neste guia, os exemplos ordenam **registros pela chave inteira `chave`**. Cada registro também tem um nome identificador. Essa escolha permite demonstrar uma propriedade importante: a estabilidade.

---

# 2. Conceitos fundamentais

## 2.1. Comparação e troca

A maior parte dos algoritmos clássicos deste guia é baseada em comparações. O algoritmo verifica se um elemento deve vir antes ou depois de outro.

Para ordem crescente, a condição básica é:

```c
if (a > b) {
    /* a está depois de b; pode ser necessário trocar */
}
```

Uma troca entre dois registros pode ser feita com uma variável temporária:

```c
Registro temp = vetor[i];
vetor[i] = vetor[j];
vetor[j] = temp;
```

## 2.2. Notação Big O

A notação **Big O** descreve como o custo de um algoritmo cresce conforme aumenta a quantidade de elementos `n`.

| Complexidade | Nome | Interpretação simplificada |
|---|---|---|
| `O(1)` | Constante | O custo não cresce com `n`. |
| `O(log n)` | Logarítmica | O problema diminui por um fator a cada etapa. |
| `O(n)` | Linear | O trabalho cresce proporcionalmente a `n`. |
| `O(n log n)` | Linearítmica | Cresce um pouco mais que linearmente. |
| `O(n²)` | Quadrática | O trabalho tende a crescer proporcionalmente ao quadrado de `n`. |

Exemplo intuitivo para `n = 1.000`:

- `O(n)`: da ordem de mil operações;
- `O(n log n)`: da ordem de dez mil operações;
- `O(n²)`: da ordem de um milhão de operações.

Esses valores são apenas uma comparação de crescimento, não uma contagem exata de instruções.

## 2.3. Melhor, médio e pior caso

- **Melhor caso:** situação em que o algoritmo realiza menos trabalho para uma entrada de tamanho `n`.
- **Caso médio:** custo esperado para entradas consideradas representativas de um modelo de distribuição.
- **Pior caso:** situação em que o algoritmo realiza mais trabalho para uma entrada de tamanho `n`.

A mesma implementação pode apresentar custos diferentes dependendo da disposição inicial dos elementos.

## 2.4. Memória extra e algoritmo in-place

A **memória extra** é a memória adicional utilizada pelo algoritmo durante a ordenação, sem contar o próprio vetor de entrada.

Um algoritmo é normalmente chamado de **in-place** quando reorganiza os dados na própria estrutura e utiliza apenas uma quantidade constante de memória auxiliar, ou uma quantidade muito pequena em relação à entrada.

- Bubble, Selection e Insertion usam `O(1)` de memória extra.
- Heap Sort pode ser implementado com `O(1)` de memória extra.
- Merge Sort tradicional usa `O(n)` de memória auxiliar para a intercalação.
- Quick Sort usa memória para as chamadas recursivas; essa quantidade depende da estratégia de recursão.

## 2.5. Estabilidade

Um algoritmo de ordenação é **estável** quando preserva a ordem relativa dos registros que possuem chaves iguais.

Considere:

```text
Entrada:  (5, Ana), (2, Bia), (5, Caio)
```

Uma ordenação estável por chave deve produzir:

```text
Saída:    (2, Bia), (5, Ana), (5, Caio)
```

Ana apareceu antes de Caio entre os registros de chave `5`, então essa ordem deve ser mantida.

A estabilidade importa quando os elementos têm mais de um campo. Por exemplo, ao ordenar alunos por turma depois de já terem sido ordenados por nota, uma ordenação estável pode preservar a ordem anterior entre notas iguais.

## 2.6. Ordenação por comparação e sem comparação

Os seis algoritmos principais deste guia são, em sua maioria, **baseados em comparação**: decidem a ordem comparando elementos.

Existem também algoritmos que exploram características das chaves sem depender apenas de comparações:

- **Counting Sort:** conta ocorrências de chaves inteiras em um intervalo limitado.
- **Radix Sort:** processa os dígitos ou posições das chaves em etapas.

Esses algoritmos podem atingir tempo linear em cenários adequados, mas dependem de restrições sobre o tipo e o intervalo dos dados.

---

# 3. Insertion Sort

## 3.1. Ideia e funcionamento

O **Insertion Sort** (ordenação por inserção) constrói uma região ordenada gradualmente. Em cada etapa, pega o próximo elemento da região não ordenada e o insere na posição correta entre os elementos anteriores.

Uma analogia comum é organizar cartas na mão: pega-se uma carta nova e deslocam-se as cartas maiores para abrir espaço na posição correta.

A ideia é:

1. Considerar o primeiro elemento como uma região ordenada.
2. Selecionar o elemento seguinte, chamado de elemento atual.
3. Deslocar para a direita os elementos anteriores que sejam maiores que o atual.
4. Inserir o atual no espaço aberto.
5. Repetir até processar o último elemento.

## 3.2. Diagrama de evolução

Ordenar em ordem crescente:

```text
Entrada: [7, 4, 5, 2]

Inicial: [7 | 4, 5, 2]
          região ordenada | região a processar

Inserir 4:
[4, 7 | 5, 2]

Inserir 5:
[4, 5, 7 | 2]

Inserir 2:
[2, 4, 5, 7 |]

Resultado: [2, 4, 5, 7]
```

O símbolo `|` separa a parte já ordenada da parte ainda não processada.

## 3.3. Pseudocódigo

```text
para i de 1 até n - 1:
    atual = vetor[i]
    j = i - 1

    enquanto j >= 0 e vetor[j] > atual:
        vetor[j + 1] = vetor[j]
        j = j - 1

    vetor[j + 1] = atual
```

## 3.4. Código C da função

```c
void insertionSort(Registro vetor[], int n)
{
    for (int i = 1; i < n; i++) {
        Registro atual = vetor[i];
        int j = i - 1;

        /* Desloca para a direita os registros com chave maior. */
        while (j >= 0 && vetor[j].chave > atual.chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        /* Insere o registro na posição correta. */
        vetor[j + 1] = atual;
    }
}
```

Observe que a condição utiliza `>` e não `>=`. Assim, registros com chaves iguais não ultrapassam uns aos outros, preservando a estabilidade.

## 3.5. Complexidade

| Caso | Tempo | Justificativa |
|---|---:|---|
| Melhor | `O(n)` | O vetor já está ordenado; o laço interno quase não desloca elementos. |
| Médio | `O(n²)` | Em média, cada elemento pode precisar atravessar parte da região ordenada. |
| Pior | `O(n²)` | Com o vetor em ordem inversa, cada novo elemento precisa ser deslocado por quase toda a região anterior. |
| Memória extra | `O(1)` | Utiliza somente variáveis auxiliares e o registro `atual`. |

No pior caso, o número de deslocamentos cresce aproximadamente como `1 + 2 + ... + (n - 1)`, que é proporcional a `n²`.

## 3.6. Estabilidade

**É estável**, desde que o deslocamento seja feito somente quando a chave anterior for estritamente maior (`>`). Elementos de mesma chave mantêm a ordem original.

## 3.7. Casos de borda

- Vetor vazio ou com um elemento: já está ordenado; nenhum deslocamento é necessário.
- Vetor já ordenado: é o melhor cenário, com tempo `O(n)`.
- Vetor em ordem inversa: é o pior cenário, com tempo `O(n²)`.
- Chaves repetidas: a condição `>` preserva a ordem entre iguais.
- Valores negativos: funcionam normalmente, pois são comparados como inteiros.

## 3.8. Quando utilizar

É uma boa escolha para vetores pequenos, dados quase ordenados e situações em que simplicidade e baixo consumo de memória são importantes. Também é frequentemente utilizado como parte de algoritmos híbridos para ordenar pequenas partições.

---

# 4. Selection Sort

## 4.1. Ideia e funcionamento

O **Selection Sort** (ordenação por seleção) divide mentalmente o vetor em duas regiões:

- Região ordenada, no início do vetor.
- Região não ordenada, no restante.

Em cada passagem, procura o menor elemento da região não ordenada e troca esse elemento com o primeiro elemento dessa região.

Passos:

1. Considerar a primeira posição como a posição que deve receber o menor elemento.
2. Percorrer o restante do vetor procurando o menor valor.
3. Trocar o menor encontrado com o elemento da posição atual.
4. Avançar a fronteira da região ordenada.
5. Repetir até o penúltimo elemento.

## 4.2. Diagrama de evolução

Exemplo:

```text
Entrada: [64, 25, 12, 22, 11]

Passagem 1: menor = 11; troca com 64
[11 | 25, 12, 22, 64]

Passagem 2: menor = 12; troca com 25
[11, 12 | 25, 22, 64]

Passagem 3: menor = 22; troca com 25
[11, 12, 22 | 25, 64]

Passagem 4: menor = 25; já está na posição
[11, 12, 22, 25 | 64]

Resultado: [11, 12, 22, 25, 64]
```

A região à esquerda da barra já está ordenada e não precisa mais ser examinada.

## 4.3. Pseudocódigo

```text
para i de 0 até n - 2:
    indiceMenor = i

    para j de i + 1 até n - 1:
        se vetor[j] < vetor[indiceMenor]:
            indiceMenor = j

    trocar vetor[i] com vetor[indiceMenor]
```

## 4.4. Código C da função

```c
void selectionSort(Registro vetor[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int indiceMenor = i;

        /* Procura o menor registro na região ainda não ordenada. */
        for (int j = i + 1; j < n; j++) {
            if (vetor[j].chave < vetor[indiceMenor].chave) {
                indiceMenor = j;
            }
        }

        /* Coloca o menor elemento na posição i. */
        if (indiceMenor != i) {
            Registro temp = vetor[i];
            vetor[i] = vetor[indiceMenor];
            vetor[indiceMenor] = temp;
        }
    }
}
```

## 4.5. Complexidade

| Caso | Tempo | Justificativa |
|---|---:|---|
| Melhor | `O(n²)` | Mesmo que o vetor já esteja ordenado, a busca pelo menor continua percorrendo toda a região restante. |
| Médio | `O(n²)` | O número de comparações não depende significativamente da ordem inicial. |
| Pior | `O(n²)` | Também examina todas as regiões restantes. |
| Memória extra | `O(1)` | Utiliza índices e uma variável temporária para troca. |

O total de comparações é aproximadamente `(n - 1) + (n - 2) + ... + 1`, portanto é quadrático. Uma vantagem é que realiza no máximo `n - 1` trocas.

## 4.6. Estabilidade

**A implementação tradicional não é estável.** Uma troca distante pode fazer dois registros de mesma chave inverterem a ordem relativa.

Exemplo:

```text
Entrada: [2A, 2B, 1C]

O menor é 1C. A troca com o primeiro elemento gera:
[1C, 2B, 2A]

Os registros 2A e 2B inverteram sua ordem.
```

É possível criar uma variante estável deslocando elementos em vez de fazer a troca direta, mas essa não é a implementação tradicional apresentada aqui.

## 4.7. Casos de borda

- Vetor vazio ou unitário: nenhum trabalho relevante é realizado.
- Vetor já ordenado: ainda executa `O(n²)` comparações.
- Vetor invertido: continua executando `O(n²)` comparações.
- Chaves repetidas: a ordenação por chave funciona, mas a ordem relativa dos iguais não é garantida.

## 4.8. Quando utilizar

Pode ser útil em coleções pequenas e quando o custo de escrita/troca é mais relevante do que o custo de comparação. Em geral, Insertion Sort costuma ser uma opção melhor para pequenos vetores que já estejam parcialmente ordenados.

---

# 5. Bubble Sort

## 5.1. Ideia e funcionamento

O **Bubble Sort** (ordenação por bolha) percorre repetidamente o vetor comparando pares adjacentes.

Se dois elementos vizinhos estiverem fora de ordem, eles são trocados. Em uma ordenação crescente, os maiores elementos tendem a se deslocar para o final a cada passagem.

Passos:

1. Comparar o primeiro elemento com o segundo.
2. Trocar os dois se estiverem em ordem incorreta.
3. Avançar uma posição e repetir a comparação.
4. Ao final da passagem, o maior elemento da região examinada fica no final.
5. Repetir, reduzindo a região que ainda precisa ser processada.

## 5.2. Diagrama de evolução

```text
Entrada: [5, 1, 4, 2, 8]

Passagem 1:
5 e 1 -> troca: [1, 5, 4, 2, 8]
5 e 4 -> troca: [1, 4, 5, 2, 8]
5 e 2 -> troca: [1, 4, 2, 5, 8]
5 e 8 -> mantém: [1, 4, 2, 5, 8]

Passagem 2:
1 e 4 -> mantém
4 e 2 -> troca: [1, 2, 4, 5, 8]
4 e 5 -> mantém

Passagem 3:
Não ocorre nenhuma troca.

Resultado: [1, 2, 4, 5, 8]
```

A implementação apresentada utiliza uma variável `houveTroca`. Se uma passagem inteira terminar sem trocas, significa que o vetor já está ordenado e o algoritmo pode parar antecipadamente.

## 5.3. Pseudocódigo

```text
para fim de n - 1 até 1:
    houveTroca = falso

    para j de 0 até fim - 1:
        se vetor[j] > vetor[j + 1]:
            trocar vetor[j] com vetor[j + 1]
            houveTroca = verdadeiro

    se houveTroca for falso:
        encerrar
```

## 5.4. Código C da função

```c
void bubbleSort(Registro vetor[], int n)
{
    for (int fim = n - 1; fim > 0; fim--) {
        int houveTroca = 0;

        for (int j = 0; j < fim; j++) {
            if (vetor[j].chave > vetor[j + 1].chave) {
                Registro temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
                houveTroca = 1;
            }
        }

        /* Se não houve troca, o vetor já está ordenado. */
        if (!houveTroca) {
            break;
        }
    }
}
```

## 5.5. Complexidade

| Caso | Tempo | Justificativa |
|---|---:|---|
| Melhor | `O(n)` | Com a otimização `houveTroca`, uma única passagem confirma que o vetor já está ordenado. |
| Médio | `O(n²)` | Em geral, são necessárias várias passagens com comparações adjacentes. |
| Pior | `O(n²)` | Em ordem inversa, muitos elementos precisam atravessar várias posições. |
| Memória extra | `O(1)` | Utiliza apenas uma variável temporária e uma flag. |

**Atenção:** a complexidade de melhor caso `O(n)` depende da otimização de parada antecipada. Sem ela, a implementação tradicional continua fazendo todas as passagens e tem melhor caso `O(n²)`.

## 5.6. Estabilidade

**É estável** quando troca apenas se a chave da esquerda for estritamente maior que a da direita (`>`). Elementos iguais não são trocados entre si.

## 5.7. Casos de borda

- Vetor vazio ou unitário: nenhum laço de comparação é executado.
- Vetor já ordenado: uma passagem detecta que não houve trocas; tempo `O(n)`.
- Vetor invertido: pior caso `O(n²)`.
- Chaves repetidas: preserva a ordem relativa se a comparação usar `>` e não `>=`.

## 5.8. Quando utilizar

É útil principalmente para fins didáticos, pois torna visível o efeito das comparações adjacentes. Para aplicações reais, normalmente existem opções mais eficientes.

---

# 6. Merge Sort

## 6.1. Ideia e funcionamento

O **Merge Sort** utiliza a estratégia **divisão e conquista**:

1. **Dividir:** separa o vetor em duas metades.
2. **Conquistar:** ordena recursivamente cada metade.
3. **Combinar:** intercala as duas metades já ordenadas em um único trecho ordenado.

A divisão continua até que cada parte contenha um único elemento. Um trecho com apenas um elemento já está ordenado.

## 6.2. Diagrama de divisão

Exemplo com `[38, 27, 43, 3]`:

```text
                    [38, 27, 43, 3]
                    /             \
              [38, 27]           [43, 3]
              /     \            /    \
           [38]     [27]       [43]   [3]
```

## 6.3. Diagrama de intercalação

```text
           [38] + [27]  -> [27, 38]
           [43] + [3]   -> [3, 43]

       [27, 38] + [3, 43]

Comparações:
27 com 3  -> escolhe 3
27 com 43 -> escolhe 27
38 com 43 -> escolhe 38
restante 43

Resultado: [3, 27, 38, 43]
```

A intercalação percorre as duas metades ordenadas e escreve os elementos em um vetor auxiliar na ordem correta.

## 6.4. Pseudocódigo

```text
mergeSort(vetor):
    se o trecho tiver menos de 2 elementos:
        retornar

    dividir o trecho em metade esquerda e direita
    mergeSort(metade esquerda)
    mergeSort(metade direita)
    intercalar as duas metades ordenadas
```

## 6.5. Código C da função e da intercalação

A implementação completa apresentada mais adiante utiliza um único vetor auxiliar alocado para a ordenação inteira. Isso evita alocar e liberar memória em cada chamada recursiva.

```c
static void merge(Registro vetor[], Registro auxiliar[],
                  int inicio, int meio, int fim)
{
    int i = inicio;
    int j = meio + 1;
    int k = inicio;

    while (i <= meio && j <= fim) {
        /* <= escolhe o elemento da esquerda em caso de empate. */
        if (vetor[i].chave <= vetor[j].chave) {
            auxiliar[k++] = vetor[i++];
        } else {
            auxiliar[k++] = vetor[j++];
        }
    }

    while (i <= meio) {
        auxiliar[k++] = vetor[i++];
    }

    while (j <= fim) {
        auxiliar[k++] = vetor[j++];
    }

    for (int pos = inicio; pos <= fim; pos++) {
        vetor[pos] = auxiliar[pos];
    }
}

static void mergeSortRec(Registro vetor[], Registro auxiliar[],
                         int inicio, int fim)
{
    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;

    mergeSortRec(vetor, auxiliar, inicio, meio);
    mergeSortRec(vetor, auxiliar, meio + 1, fim);
    merge(vetor, auxiliar, inicio, meio, fim);
}
```

A função pública `mergeSort()` cria o vetor auxiliar, chama a recursão e libera a memória. O código completo está na seção 11.

## 6.6. Complexidade

| Caso | Tempo | Justificativa |
|---|---:|---|
| Melhor | `O(n log n)` | A divisão e a intercalação seguem ocorrendo mesmo quando os dados já estão ordenados. |
| Médio | `O(n log n)` | Existem aproximadamente `log n` níveis de divisão e cada nível processa `n` elementos. |
| Pior | `O(n log n)` | A divisão é equilibrada pela posição, não pela ordem dos valores. |
| Memória extra | `O(n)` | O vetor auxiliar armazena os elementos durante a intercalação. A recursão também usa `O(log n)` de pilha. |

A relação de recorrência é:

\[
T(n) = 2T(n/2) + O(n)
\]

Ela resulta em:

\[
T(n) = O(n \log n)
\]

## 6.7. Estabilidade

**É estável** quando, durante a intercalação, escolhe o elemento da metade esquerda em caso de chaves iguais. No código, isso é garantido pela comparação `<=`.

Se a comparação fosse apenas `<`, o elemento da metade direita poderia ser escolhido primeiro em caso de empate, comprometendo a estabilidade.

## 6.8. Casos de borda

- Vetor vazio ou unitário: a recursão termina imediatamente.
- Vetor já ordenado ou invertido: o tempo continua `O(n log n)`.
- Chaves repetidas: a estabilidade é preservada pela escolha da metade esquerda nos empates.
- Falha de alocação do vetor auxiliar: a função deve detectar `malloc()` retornando `NULL` e não iniciar a ordenação.

## 6.9. Quando utilizar

É indicado quando se deseja desempenho previsível `O(n log n)` e estabilidade. É especialmente adequado quando a ordem relativa de registros com chaves iguais importa. Sua principal desvantagem, nesta implementação com vetor, é o consumo de memória auxiliar `O(n)`.

---

# 7. Quick Sort

## 7.1. Ideia e funcionamento

O **Quick Sort** também utiliza divisão e conquista, mas sua divisão acontece por meio de um **pivô**.

O processo é:

1. Escolher um elemento como pivô.
2. Particionar o trecho: valores menores ou iguais ao pivô ficam à esquerda; valores maiores ficam à direita.
3. O pivô termina em sua posição definitiva.
4. Ordenar recursivamente as partições esquerda e direita.

O pivô pode ser escolhido de diferentes formas: primeiro elemento, último elemento, elemento central, mediana de três ou seleção aleatória.

A implementação deste guia usa o último elemento como pivô (particionamento de Lomuto), para manter o exemplo direto.

## 7.2. Diagrama de particionamento

Exemplo ilustrativo com o pivô `4`:

```text
Entrada: [7, 2, 5, 1, 4]
                         ^
                       pivô

Após particionar:
[2, 1]  4  [7, 5]
 menores   maiores

Depois de ordenar as partições:
[1, 2]  4  [5, 7]

Resultado: [1, 2, 4, 5, 7]
```

A ordem interna das partições não precisa estar correta imediatamente após a primeira partição; cada uma será ordenada nas próximas chamadas.

## 7.3. Pseudocódigo

```text
quickSort(inicio, fim):
    enquanto inicio < fim:
        pivo = particionar(inicio, fim)
        ordenar recursivamente uma das partições
        continuar iterativamente na outra partição
```

A implementação deste guia recursa sempre na **menor partição** e continua em laço na maior. Essa estratégia limita a profundidade da pilha de chamadas a `O(log n)`, mesmo quando a divisão fica muito desequilibrada. Ela não elimina o pior caso de tempo `O(n²)`.

## 7.4. Código C da partição e da ordenação

```c
static int partition(Registro vetor[], int inicio, int fim)
{
    Registro pivo = vetor[fim];
    int i = inicio;

    for (int j = inicio; j < fim; j++) {
        if (vetor[j].chave <= pivo.chave) {
            Registro temp = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = temp;
            i++;
        }
    }

    /* Coloca o pivô entre os elementos menores e maiores. */
    Registro temp = vetor[i];
    vetor[i] = vetor[fim];
    vetor[fim] = temp;

    return i;
}

static void quickSortRec(Registro vetor[], int inicio, int fim)
{
    while (inicio < fim) {
        int posPivo = partition(vetor, inicio, fim);

        int tamanhoEsquerda = posPivo - inicio;
        int tamanhoDireita = fim - posPivo;

        /* Recursa na menor parte e processa a maior usando o laço. */
        if (tamanhoEsquerda < tamanhoDireita) {
            quickSortRec(vetor, inicio, posPivo - 1);
            inicio = posPivo + 1;
        } else {
            quickSortRec(vetor, posPivo + 1, fim);
            fim = posPivo - 1;
        }
    }
}
```

A função pública `quickSort()` verifica o tamanho e chama `quickSortRec()` com os limites do vetor.

## 7.5. Complexidade

| Caso | Tempo | Justificativa |
|---|---:|---|
| Melhor | `O(n log n)` | O pivô divide o trecho em partes de tamanhos próximos. |
| Médio | `O(n log n)` | Com pivôs razoavelmente equilibrados, há cerca de `log n` níveis e `O(n)` trabalho por nível. |
| Pior | `O(n²)` | O pivô pode gerar repetidamente uma partição vazia e outra com `n - 1` elementos. |
| Memória extra | `O(log n)` nesta implementação | A recursão é feita na menor partição; a profundidade fica limitada a `O(log n)`. A partição em si usa `O(1)`. |

**Importante:** implementações tradicionais que fazem chamadas recursivas nas duas partições podem usar `O(n)` de pilha no pior caso. A estratégia de recursar apenas na menor partição reduz o espaço de recursão, mas não melhora o tempo de pior caso.

## 7.6. Estabilidade

**Não é estável.** As trocas feitas durante o particionamento podem alterar a ordem relativa de registros que possuem a mesma chave.

## 7.7. Casos de borda

- Vetor vazio ou unitário: nenhuma partição é necessária.
- Vetor já ordenado: com pivô sendo sempre o último elemento, as partições ficam muito desequilibradas; tempo `O(n²)`.
- Vetor em ordem inversa: também pode produzir divisões muito desequilibradas.
- Muitas chaves iguais: o particionamento usando `<=` pode gerar partições desbalanceadas e tempo `O(n²)`.
- Vetores grandes: uma escolha melhor de pivô ou uma partição em três vias pode melhorar o desempenho prático.

## 7.8. Quando utilizar

É frequentemente muito rápido na prática, especialmente com boa escolha de pivô e uma implementação cuidadosamente otimizada. É uma boa opção para ordenação geral em memória quando estabilidade não é necessária. Para dados com muitos valores iguais, uma partição em três vias pode ser vantajosa.

---

# 8. Heap Sort

## 8.1. Ideia e funcionamento

O **Heap Sort** utiliza uma estrutura chamada **heap binário**. Para ordenar em ordem crescente, geralmente é construído um **max-heap**, no qual cada pai possui chave maior ou igual às chaves de seus filhos.

Em um vetor, para um índice `i` (considerando índices iniciados em zero):

- Filho esquerdo: `2 * i + 1`.
- Filho direito: `2 * i + 2`.
- Pai: `(i - 1) / 2`, para `i > 0`.

O processo é:

1. Transformar o vetor em um max-heap.
2. O maior elemento estará na raiz, posição `0`.
3. Trocar a raiz com o último elemento da região do heap.
4. Reduzir o tamanho considerado do heap.
5. Restaurar a propriedade de max-heap (sift-down).
6. Repetir até restar um único elemento.

## 8.2. Diagrama do max-heap

Exemplo de heap:

```text
             10
           /    \
          5      3
         / \
        4   1
```

Representação no vetor:

```text
Índice:  0   1   2   3   4
Vetor:  [10, 5,  3,  4,  1]
```

Cada pai é maior ou igual aos seus filhos. O vetor não está necessariamente totalmente ordenado; apenas respeita a propriedade do heap.

## 8.3. Diagrama de ordenação

Exemplo com `[4, 10, 3, 5, 1]`:

```text
Vetor inicial: [4, 10, 3, 5, 1]

Construção do max-heap:
               10
             /    \
            5      3
           / \
          4   1

Vetor do heap: [10, 5, 3, 4, 1]

Troca raiz com último elemento:
[1, 5, 3, 4 | 10]

Restaura heap e repete:
[5, 4, 3, 1 | 10]
[1, 4, 3 | 5, 10]
[4, 1, 3 | 5, 10]
[3, 1 | 4, 5, 10]
[1 | 3, 4, 5, 10]

Resultado: [1, 3, 4, 5, 10]
```

A barra separa a região que ainda pertence ao heap da região que já está ordenada.

## 8.4. Pseudocódigo

```text
construir max-heap

para fim de n - 1 até 1:
    trocar vetor[0] com vetor[fim]
    reduzir o tamanho do heap
    restaurar max-heap a partir da raiz
```

## 8.5. Código C da função de ajuste e da ordenação

```c
static void siftDown(Registro vetor[], int tamanhoHeap, int raiz)
{
    while (raiz < tamanhoHeap / 2) {
        int maior = raiz;
        int filhoEsquerdo = 2 * raiz + 1;
        int filhoDireito = 2 * raiz + 2;

        if (filhoEsquerdo < tamanhoHeap &&
            vetor[filhoEsquerdo].chave > vetor[maior].chave) {
            maior = filhoEsquerdo;
        }

        if (filhoDireito < tamanhoHeap &&
            vetor[filhoDireito].chave > vetor[maior].chave) {
            maior = filhoDireito;
        }

        if (maior == raiz) {
            break;
        }

        Registro temp = vetor[raiz];
        vetor[raiz] = vetor[maior];
        vetor[maior] = temp;

        raiz = maior;
    }
}

void heapSort(Registro vetor[], int n)
{
    if (n < 2) {
        return;
    }

    /* Constrói o max-heap. */
    for (int i = n / 2 - 1; i >= 0; i--) {
        siftDown(vetor, n, i);
    }

    /* Coloca o maior elemento na posição final a cada iteração. */
    for (int fim = n - 1; fim > 0; fim--) {
        Registro temp = vetor[0];
        vetor[0] = vetor[fim];
        vetor[fim] = temp;

        siftDown(vetor, fim, 0);
    }
}
```

O `siftDown()` foi implementado iterativamente. Assim, não utiliza recursão e mantém memória auxiliar constante.

## 8.6. Complexidade

| Etapa/caso | Tempo | Justificativa |
|---|---:|---|
| Construção do heap | `O(n)` | O custo de ajustar nós é menor para a maioria dos nós próximos às folhas; a soma total é linear. |
| Cada remoção da raiz | `O(log n)` | A raiz pode descer pela altura do heap. |
| Ordenação completa | `O(n log n)` | São feitas `n - 1` extrações, cada uma com ajuste `O(log n)`. |
| Melhor, médio e pior caso | `O(n log n)` | A estrutura e o número de extrações mantêm a mesma ordem de crescimento. |
| Memória extra | `O(1)` | A versão apresentada utiliza ajuste iterativo e troca elementos no próprio vetor. |

A construção do heap é `O(n)`, não `O(n log n)`. Mesmo assim, a fase de extrações domina a complexidade total, resultando em `O(n log n)`.

## 8.7. Estabilidade

**Não é estável.** As trocas entre a raiz e o último elemento, assim como os ajustes do heap, podem alterar a ordem relativa de registros com chaves iguais.

## 8.8. Casos de borda

- Vetor vazio ou unitário: retorna sem alterações.
- Valores repetidos: são organizados pela chave, mas a ordem relativa dos iguais não é garantida.
- Valores negativos: funcionam normalmente.
- Vetor já ordenado ou invertido: o tempo continua `O(n log n)`.

## 8.9. Quando utilizar

É uma boa opção quando se deseja garantir `O(n log n)` no pior caso e utilizar `O(1)` de memória auxiliar. É útil quando estabilidade não é necessária e o limite de memória é importante. Na prática, Quick Sort pode ser mais rápido em muitas situações, mas Heap Sort oferece garantia de pior caso.

---

# 9. Comparativo geral

## 9.1. Tabela de complexidades

| Algoritmo | Melhor caso | Caso médio | Pior caso | Memória extra | Estável? |
|---|---:|---:|---:|---:|---|
| **Insertion Sort** | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim |
| **Selection Sort** | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | Não (tradicional) |
| **Bubble Sort** otimizado | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim |
| **Merge Sort** | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Sim |
| **Quick Sort** desta implementação | `O(n log n)` | `O(n log n)` | `O(n²)` | `O(log n)` de pilha | Não |
| **Heap Sort** | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | Não |

**Notas sobre a tabela:**

- A memória extra do Quick Sort considera a implementação deste guia, que recursa na menor partição e processa a maior com um laço. Implementações recursivas tradicionais podem usar `O(n)` de pilha no pior caso.
- O Bubble Sort tem melhor caso `O(n)` porque foi implementado com parada antecipada. Sem essa otimização, seu melhor caso é `O(n²)`.
- A memória do Merge Sort inclui o vetor auxiliar de `n` registros; a pilha recursiva usa ainda `O(log n)`, mas `O(n)` domina o total.
- As complexidades desconsideram fatores constantes e o custo de entrada/saída.

## 9.2. Comparação por características

| Algoritmo | Principal vantagem | Principal desvantagem |
|---|---|---|
| Insertion Sort | Excelente em vetores pequenos ou quase ordenados. | Pode ser lento em grandes vetores desordenados. |
| Selection Sort | Poucas trocas e implementação simples. | Faz `O(n²)` comparações mesmo quando já está ordenado. |
| Bubble Sort | Muito didático e pode detectar vetor já ordenado. | Muitas comparações e trocas em entradas grandes. |
| Merge Sort | Tempo garantido `O(n log n)` e estabilidade. | Usa memória auxiliar `O(n)`. |
| Quick Sort | Bom desempenho médio e ordenação no próprio vetor. | Pior caso `O(n²)` e não é estável. |
| Heap Sort | Pior caso `O(n log n)` e memória extra `O(1)`. | Não é estável e pode ter constantes práticas maiores que Quick Sort. |

---

# 10. Casos de borda e cuidados de implementação

Uma implementação de ordenação deve ser testada com diferentes formatos de entrada, não apenas com um vetor aleatório.

## 10.1. Vetor vazio

```c
Registro vetor[] = {};
int n = 0;
```

Em C padrão, inicializadores vazios não são portáveis em todas as versões/compiladores. Uma forma prática é declarar um ponteiro `NULL` e chamar a função com `n = 0`, desde que a função não tente acessar o vetor nesse caso. Outra possibilidade é declarar um array com um elemento e informar tamanho zero.

As implementações deste guia retornam ou não entram nos laços quando `n < 2`.

## 10.2. Vetor com um elemento

```text
[42]
```

Já está ordenado. Nenhum algoritmo precisa fazer comparações relevantes.

## 10.3. Vetor já ordenado

```text
[1, 2, 3, 4, 5, 6]
```

- Insertion Sort: `O(n)`.
- Bubble Sort otimizado: `O(n)`.
- Selection Sort: continua `O(n²)`.
- Merge Sort: continua `O(n log n)`.
- Quick Sort com pivô no último elemento: pode chegar a `O(n²)`.
- Heap Sort: continua `O(n log n)`.

## 10.4. Vetor em ordem inversa

```text
[6, 5, 4, 3, 2, 1]
```

É um pior caso típico para Insertion Sort e Bubble Sort. Também pode ser um pior caso para Quick Sort quando a escolha do pivô produz partições desequilibradas.

## 10.5. Valores repetidos

```text
[4, 2, 4, 1, 2, 4]
```

Verifique se o algoritmo preserva a ordem original de registros com a mesma chave quando isso for requisito do sistema.

## 10.6. Valores negativos e zero

```text
[-8, 0, 12, -3, 5]
```

Os seis algoritmos apresentados comparam chaves inteiras e funcionam com valores negativos, zero e positivos.

## 10.7. Ponteiros e tamanho do vetor

As funções recebem o vetor e seu tamanho `n`. É responsabilidade do chamador fornecer um tamanho correto e um vetor válido quando `n > 0`.

C não carrega automaticamente o tamanho de um array ao passá-lo para uma função. Por isso, o tamanho é fornecido como parâmetro.

## 10.8. Cuidado com estabilidade

Ao ordenar registros, compare apenas a chave usada para ordenação. Não acrescente um critério secundário acidental, como nome ou ID, se a intenção for preservar a ordem original entre chaves iguais.

---

# 11. Programa completo em C99/C11

O programa abaixo reúne os seis algoritmos em um único arquivo. Todos ordenam um vetor de `Registro` pela chave `chave`, permitindo observar a estabilidade com registros de chaves repetidas.

O `main()` cria uma cópia dos mesmos dados para cada algoritmo, executa a ordenação e mostra o resultado.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Cada registro tem uma chave de ordenação e um rótulo identificador. */
typedef struct {
    int chave;
    char nome[20];
} Registro;

/* Exibe os registros no formato (chave, nome). */
void mostrarVetor(const Registro vetor[], int n)
{
    printf("[");

    for (int i = 0; i < n; i++) {
        printf("(%d, %s)", vetor[i].chave, vetor[i].nome);

        if (i < n - 1) {
            printf(", ");
        }
    }

    printf("]\n");
}

/* -------------------- BUBBLE SORT -------------------- */
void bubbleSort(Registro vetor[], int n)
{
    for (int fim = n - 1; fim > 0; fim--) {
        int houveTroca = 0;

        for (int j = 0; j < fim; j++) {
            if (vetor[j].chave > vetor[j + 1].chave) {
                Registro temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
                houveTroca = 1;
            }
        }

        if (!houveTroca) {
            break;
        }
    }
}

/* -------------------- SELECTION SORT -------------------- */
void selectionSort(Registro vetor[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int indiceMenor = i;

        for (int j = i + 1; j < n; j++) {
            if (vetor[j].chave < vetor[indiceMenor].chave) {
                indiceMenor = j;
            }
        }

        if (indiceMenor != i) {
            Registro temp = vetor[i];
            vetor[i] = vetor[indiceMenor];
            vetor[indiceMenor] = temp;
        }
    }
}

/* -------------------- INSERTION SORT -------------------- */
void insertionSort(Registro vetor[], int n)
{
    for (int i = 1; i < n; i++) {
        Registro atual = vetor[i];
        int j = i - 1;

        while (j >= 0 && vetor[j].chave > atual.chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        vetor[j + 1] = atual;
    }
}

/* -------------------- MERGE SORT -------------------- */
static void merge(Registro vetor[], Registro auxiliar[],
                  int inicio, int meio, int fim)
{
    int i = inicio;
    int j = meio + 1;
    int k = inicio;

    while (i <= meio && j <= fim) {
        /* Em empate, escolhe a metade esquerda: preserva estabilidade. */
        if (vetor[i].chave <= vetor[j].chave) {
            auxiliar[k++] = vetor[i++];
        } else {
            auxiliar[k++] = vetor[j++];
        }
    }

    while (i <= meio) {
        auxiliar[k++] = vetor[i++];
    }

    while (j <= fim) {
        auxiliar[k++] = vetor[j++];
    }

    for (int pos = inicio; pos <= fim; pos++) {
        vetor[pos] = auxiliar[pos];
    }
}

static void mergeSortRec(Registro vetor[], Registro auxiliar[],
                         int inicio, int fim)
{
    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;

    mergeSortRec(vetor, auxiliar, inicio, meio);
    mergeSortRec(vetor, auxiliar, meio + 1, fim);
    merge(vetor, auxiliar, inicio, meio, fim);
}

void mergeSort(Registro vetor[], int n)
{
    if (n < 2) {
        return;
    }

    Registro *auxiliar = malloc((size_t)n * sizeof *auxiliar);

    if (auxiliar == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar memoria para Merge Sort.\n");
        return;
    }

    mergeSortRec(vetor, auxiliar, 0, n - 1);
    free(auxiliar);
}

/* -------------------- QUICK SORT -------------------- */
static int partition(Registro vetor[], int inicio, int fim)
{
    Registro pivo = vetor[fim];
    int i = inicio;

    for (int j = inicio; j < fim; j++) {
        if (vetor[j].chave <= pivo.chave) {
            Registro temp = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = temp;
            i++;
        }
    }

    Registro temp = vetor[i];
    vetor[i] = vetor[fim];
    vetor[fim] = temp;

    return i;
}

/* Recursa na menor particao para limitar a pilha a O(log n). */
static void quickSortRec(Registro vetor[], int inicio, int fim)
{
    while (inicio < fim) {
        int posPivo = partition(vetor, inicio, fim);
        int tamanhoEsquerda = posPivo - inicio;
        int tamanhoDireita = fim - posPivo;

        if (tamanhoEsquerda < tamanhoDireita) {
            quickSortRec(vetor, inicio, posPivo - 1);
            inicio = posPivo + 1;
        } else {
            quickSortRec(vetor, posPivo + 1, fim);
            fim = posPivo - 1;
        }
    }
}

void quickSort(Registro vetor[], int n)
{
    if (n > 1) {
        quickSortRec(vetor, 0, n - 1);
    }
}

/* -------------------- HEAP SORT -------------------- */
static void siftDown(Registro vetor[], int tamanhoHeap, int raiz)
{
    while (raiz < tamanhoHeap / 2) {
        int maior = raiz;
        int filhoEsquerdo = 2 * raiz + 1;
        int filhoDireito = 2 * raiz + 2;

        if (filhoEsquerdo < tamanhoHeap &&
            vetor[filhoEsquerdo].chave > vetor[maior].chave) {
            maior = filhoEsquerdo;
        }

        if (filhoDireito < tamanhoHeap &&
            vetor[filhoDireito].chave > vetor[maior].chave) {
            maior = filhoDireito;
        }

        if (maior == raiz) {
            break;
        }

        Registro temp = vetor[raiz];
        vetor[raiz] = vetor[maior];
        vetor[maior] = temp;

        raiz = maior;
    }
}

void heapSort(Registro vetor[], int n)
{
    if (n < 2) {
        return;
    }

    /* Constrói o max-heap. */
    for (int i = n / 2 - 1; i >= 0; i--) {
        siftDown(vetor, n, i);
    }

    /* Extrai o maior elemento e reduz o heap. */
    for (int fim = n - 1; fim > 0; fim--) {
        Registro temp = vetor[0];
        vetor[0] = vetor[fim];
        vetor[fim] = temp;

        siftDown(vetor, fim, 0);
    }
}

/* -------------------- FUNCAO MAIN -------------------- */
int main(void)
{
    const Registro original[] = {
        {4, "Ana"},
        {2, "Bruno"},
        {4, "Caio"},
        {1, "Diana"},
        {2, "Edu"}
    };

    const int n = (int)(sizeof original / sizeof original[0]);

    Registro dados[sizeof original / sizeof original[0]];

    printf("Vetor original:\n");
    mostrarVetor(original, n);

    memcpy(dados, original, sizeof original);
    bubbleSort(dados, n);
    printf("\nBubble Sort:\n");
    mostrarVetor(dados, n);

    memcpy(dados, original, sizeof original);
    selectionSort(dados, n);
    printf("\nSelection Sort:\n");
    mostrarVetor(dados, n);

    memcpy(dados, original, sizeof original);
    insertionSort(dados, n);
    printf("\nInsertion Sort:\n");
    mostrarVetor(dados, n);

    memcpy(dados, original, sizeof original);
    mergeSort(dados, n);
    printf("\nMerge Sort:\n");
    mostrarVetor(dados, n);

    memcpy(dados, original, sizeof original);
    quickSort(dados, n);
    printf("\nQuick Sort:\n");
    mostrarVetor(dados, n);

    memcpy(dados, original, sizeof original);
    heapSort(dados, n);
    printf("\nHeap Sort:\n");
    mostrarVetor(dados, n);

    return 0;
}
```

## 11.1. Por que o programa utiliza `Registro`?

Se o vetor armazenasse apenas inteiros, seria difícil visualizar a estabilidade: dois valores `4` seriam indistinguíveis.

Por isso, cada elemento tem:

```c
typedef struct {
    int chave;
    char nome[20];
} Registro;
```

A ordenação compara somente `chave`, enquanto `nome` identifica o registro. Assim, é possível verificar se os algoritmos estáveis preservam a ordem de `Ana` e `Caio` (ambos com chave `4`) e de `Bruno` e `Edu` (ambos com chave `2`).

## 11.2. Resultado esperado

Os algoritmos devem colocar as chaves em ordem crescente. Para os algoritmos estáveis — Bubble, Insertion e Merge — a ordem dos registros de mesma chave deve permanecer:

```text
(1, Diana), (2, Bruno), (2, Edu), (4, Ana), (4, Caio)
```

Selection, Quick e Heap também ordenam pelas chaves, mas não oferecem garantia de manter a ordem original dos registros empatados. Uma execução específica pode, por acaso, preservar algum empate; isso não os torna estáveis.

---

# 12. Como compilar e executar

Salve o código completo em um arquivo chamado `ordenacao.c`.

Compile com GCC em modo C11:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 ordenacao.c -o ordenacao
```

Ou em C99:

```bash
gcc -std=c99 -Wall -Wextra -Wpedantic -O2 ordenacao.c -o ordenacao
```

Execute:

```bash
./ordenacao
```

As opções `-Wall -Wextra -Wpedantic` habilitam avisos úteis do compilador. Durante o desenvolvimento, é recomendável corrigir os avisos em vez de simplesmente ignorá-los.

---

# 13. Como escolher um algoritmo

A escolha depende principalmente de quatro fatores:

1. Quantidade de elementos.
2. Estado inicial dos dados (ordenados, quase ordenados ou aleatórios).
3. Memória disponível.
4. Necessidade de estabilidade e garantia de pior caso.

## 13.1. Por tamanho da entrada

| Cenário | Opção sugerida | Motivo |
|---|---|---|
| Vetor muito pequeno | Insertion Sort | Pouca sobrecarga e implementação simples. |
| Vetor pequeno e quase ordenado | Insertion Sort | Aproveita a ordem já existente e pode operar em `O(n)`. |
| Vetor grande, estabilidade necessária | Merge Sort | Estável e `O(n log n)` em todos os casos. |
| Vetor grande, estabilidade dispensável | Quick Sort bem implementado | Excelente desempenho médio na prática. |
| Vetor grande e pior caso garantido | Heap Sort | `O(n log n)` no pior caso. |

Não existe um limite universal de elementos que determine quando um algoritmo se torna melhor. O ponto de mudança depende do hardware, dos dados, da implementação e do custo de comparação.

## 13.2. Por memória disponível

| Restrição | Opção sugerida | Observação |
|---|---|---|
| Memória auxiliar muito limitada | Heap Sort | Usa `O(1)` de memória extra nesta implementação. |
| Memória limitada e vetor pequeno | Insertion Sort | Usa `O(1)` e é simples. |
| Memória disponível para vetor auxiliar | Merge Sort | Usa `O(n)`, mas oferece estabilidade e tempo previsível. |
| Memória para pilha de recursão | Quick Sort | Esta implementação limita a pilha a `O(log n)`. |

## 13.3. Por estabilidade

| Necessidade | Algoritmos |
|---|---|
| Estabilidade garantida | Insertion Sort, Bubble Sort otimizado e Merge Sort. |
| Estabilidade não garantida nas versões tradicionais | Selection Sort, Quick Sort e Heap Sort. |

Se a ordem original entre registros de mesma chave for importante, escolha uma implementação estável ou adapte cuidadosamente o algoritmo.

## 13.4. Por previsibilidade do pior caso

- Se precisa de pior caso `O(n log n)` e estabilidade: **Merge Sort**.
- Se precisa de pior caso `O(n log n)` e memória extra constante: **Heap Sort**.
- Se busca desempenho médio elevado e aceita pior caso `O(n²)`: **Quick Sort** com boa estratégia de pivô.
- Se os dados são pequenos ou quase ordenados: **Insertion Sort** pode ser a escolha mais simples e eficiente.

## 13.5. Resumo em forma de decisão

```text
A entrada é pequena ou quase ordenada?
    SIM -> considere Insertion Sort.
    NÃO -> continue.

A estabilidade é obrigatória?
    SIM -> Merge Sort (especialmente para entradas grandes).
    NÃO -> continue.

A memória extra precisa ser O(1)?
    SIM -> Heap Sort.
    NÃO -> Quick Sort pode oferecer ótimo desempenho médio.
```

Bubble Sort e Selection Sort são importantes para compreender os fundamentos, mas normalmente não são as primeiras escolhas para grandes volumes de dados.

---

# 14. Resumo para revisão

| Algoritmo | Ideia central | Melhor caso | Pior caso | Memória extra | Estável? |
|---|---|---:|---:|---:|---|
| Insertion Sort | Insere cada item na posição correta da região ordenada. | `O(n)` | `O(n²)` | `O(1)` | Sim |
| Selection Sort | Seleciona o menor item restante e o coloca na posição atual. | `O(n²)` | `O(n²)` | `O(1)` | Não |
| Bubble Sort | Compara e troca elementos adjacentes. | `O(n)`* | `O(n²)` | `O(1)` | Sim |
| Merge Sort | Divide, ordena as metades e intercala. | `O(n log n)` | `O(n log n)` | `O(n)` | Sim |
| Quick Sort | Particiona ao redor de um pivô. | `O(n log n)` | `O(n²)` | `O(log n)`** | Não |
| Heap Sort | Usa max-heap para colocar repetidamente o maior no final. | `O(n log n)` | `O(n log n)` | `O(1)` | Não |

`*` Com parada antecipada quando uma passagem não realiza trocas.

`**` Na implementação deste guia, que recursa na menor partição. O tempo de pior caso continua `O(n²)`.

## Palavras-chave para memorizar

- **Insertion:** inserir no lugar certo; excelente para pequenos/quase ordenados.
- **Selection:** selecionar o menor; poucas trocas, muitas comparações.
- **Bubble:** comparar vizinhos; os maiores migram para o final.
- **Merge:** dividir e intercalar; estável e previsível.
- **Quick:** pivô e partição; rápido em média, mas pode degradar.
- **Heap:** árvore binária implícita no vetor; `O(n log n)` e `O(1)` extra.

---

# 15. Exercícios para praticar

## Exercício 1 — Identificação

Associe cada descrição ao algoritmo correspondente:

1. Ordena inserindo cada elemento em uma região que já está ordenada.
2. Escolhe um pivô e divide os elementos em partições.
3. Constrói um max-heap e move o maior elemento para o final.
4. Procura o menor elemento da região não ordenada.
5. Divide o vetor recursivamente e depois intercala as partes.
6. Compara pares adjacentes e realiza trocas.

## Exercício 2 — Acompanhe o Insertion Sort

Mostre o estado do vetor após cada inserção:

```text
[9, 4, 7, 1, 3]
```

Indique em cada etapa qual parte já está ordenada.

## Exercício 3 — Acompanhe o Selection Sort

Mostre o vetor após cada passagem:

```text
[29, 10, 14, 37, 13]
```

Quantas passagens são necessárias? Quantas comparações são feitas?

## Exercício 4 — Acompanhe o Bubble Sort

Execute o Bubble Sort otimizado sobre:

```text
[5, 3, 4, 1]
```

Quantas passagens são realizadas? Em que momento o algoritmo poderia encerrar antecipadamente?

## Exercício 5 — Merge Sort

Desenhe a árvore de divisão e as etapas de intercalação para:

```text
[12, 7, 9, 3, 15, 4]
```

## Exercício 6 — Quick Sort

Considere a estratégia de Lomuto com o último elemento como pivô. Faça a primeira partição de:

```text
[8, 3, 7, 1, 9, 2]
```

Indique o pivô e o estado do vetor após a partição.

## Exercício 7 — Heap Sort

Construa um max-heap a partir de:

```text
[4, 10, 3, 5, 1]
```

Depois, mostre a primeira troca da raiz com o último elemento.

## Exercício 8 — Análise de complexidade

Explique por que:

1. Selection Sort continua sendo `O(n²)` mesmo com o vetor ordenado.
2. Insertion Sort apresenta melhor caso `O(n)`.
3. Merge Sort mantém `O(n log n)` no melhor e no pior caso.
4. Quick Sort pode atingir `O(n²)`.
5. Heap Sort consegue `O(n log n)` no pior caso.

## Exercício 9 — Estabilidade

Considere os registros:

```text
(3, Ana), (1, Bia), (3, Caio), (2, Duda), (1, Eva)
```

Após ordenar pela chave, quais algoritmos apresentados garantem que `Bia` permaneça antes de `Eva` e `Ana` antes de `Caio`?

## Exercício 10 — Implementação

Adapte o programa para:

1. Ler `n` registros do usuário.
2. Permitir escolher o algoritmo pelo menu.
3. Exibir o vetor antes e depois da ordenação.
4. Medir o tempo de execução usando `clock()` da biblioteca `time.h`.
5. Comparar os resultados usando diferentes tamanhos e distribuições de entrada.

---

**Conclusão:** não existe um único algoritmo de ordenação ideal para todos os cenários. Insertion Sort é muito útil para entradas pequenas ou quase ordenadas; Merge Sort é uma escolha forte quando estabilidade e previsibilidade são importantes; Quick Sort costuma ter excelente desempenho médio; Heap Sort oferece limite de pior caso `O(n log n)` com memória auxiliar constante. Bubble Sort e Selection Sort, apesar de menos eficientes em grandes entradas, são fundamentais para compreender os princípios de comparação, troca e organização de dados.
