# Simulado 3 — Algoritmos de Ordenação em C

> **Revisão separada por tópico** para acompanhar a [Super Revisão](./README.md#7-algoritmos-de-ordenação) e complementar o [Caderno de Exercícios](./Questoes.md#parte-7--algoritmos-de-ordenação).
>
> - **Tempo sugerido:** 50 minutos
> - **Pontuação total:** 10,0 pontos (8 questões)
> - **Como usar:** faça todos os rastreamentos (especialmente Insertion, Merge e Heap Sort) passo a passo na **Parte 1** antes de abrir a **Parte 2** para conferir as respostas e os comentários didáticos.

---

## Mapa rápido antes de começar

| Algoritmo | Melhor caso | Caso médio | Pior caso | Espaço extra típico | Estável? |
|---|---:|---:|---:|---:|---|
| Bubble Sort (com flag) | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim (`>`) |
| Selection Sort | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | Não (clássico) |
| Insertion Sort | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Sim (`>`) |
| Merge Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Sim (`<=`) |
| Quick Sort | `O(n log n)` | `O(n log n)` | `O(n²)` | `O(log n)` médio | Não (clássico) |
| Heap Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | Não |

---

# Parte 1 — Questões do Simulado

### Questão 1 — Complexidade, Memória e Estabilidade `(1,0 ponto)`

Assinale a alternativa **CORRETA** sobre os algoritmos clássicos de ordenação:

- **a)** O Selection Sort possui melhor caso `O(n)` quando o vetor de entrada já está ordenado em ordem crescente.
- **b)** O Heap Sort garante complexidade `O(n log n)` no pior caso utilizando `O(1)` de espaço auxiliar (na versão iterativa *in-place*), porém não é estável na implementação tradicional.
- **c)** O Merge Sort tradicional é *in-place* (`O(1)` de memória extra) e tem pior caso `O(n²)`.
- **d)** Todo algoritmo *in-place* é automaticamente estável, pois não utiliza vetor auxiliar.

---

### Questão 2 — Estabilidade na Prática `(1,0 ponto)`

Considere a lista de tarefas abaixo, representada no formato `(Nome, Prioridade)`, que deve ser ordenada em ordem crescente pelo campo **`Prioridade`**:

```text
[(Lia, 2), (Bruno, 1), (Caio, 2), (Ana, 1), (Duda, 2)]
```

- **a)** Escreva a sequência resultante caso seja usado um algoritmo **estável**.
- **b)** Dê um exemplo de saída válida para um algoritmo **instável** e explique por que trocar `>` por `>=` na comparação do Insertion Sort (ou do Bubble Sort) destrói a estabilidade.

---

### Questão 3 — Rastreamento: Insertion Sort vs Selection Sort `(1,5 ponto)`

Considere o vetor inicial:

```text
v = [12, 5, 9, 3, 8]
```

- **a)** Execute o **Insertion Sort** (ordem crescente) mostrando o vetor ao final de cada iteração do laço externo (`i = 1, 2, 3, 4`) e separando visualmente a parte ordenada da não ordenada.
- **b)** Execute o **Selection Sort** tradicional (ordem crescente) sobre o mesmo vetor inicial, mostrando o menor elemento selecionado e o vetor ao final de cada iteração (`i = 0, 1, 2, 3`). Quantas **trocas efetivas** ocorreram?

---

### Questão 4 — Bubble Sort com Parada Antecipada `(1,0 ponto)`

Execute o **Bubble Sort otimizado** (com variável booleana `houveTroca`) no vetor:

```text
v = [4, 2, 7, 5, 9]
```

- **a)** Mostre o vetor após cada passagem externa completa e o valor de `houveTroca` ao final de cada passagem.
- **b)** Em qual passagem o algoritmo encerra antecipadamente? Qual seria a complexidade no melhor caso (vetor já ordenado) **com** e **sem** essa flag?

---

### Questão 5 — Divisão e Conquista: Merge Sort e Quick Sort `(1,5 ponto)`

- **a)** Desenhe a árvore de **divisão** e a sequência de **intercalação (*merge*)** do **Merge Sort** para o vetor:
  ```text
  [6, 1, 8, 4, 7, 2]
  ```
  *(Considere `meio = ini + (fim - ini) / 2`.)*
- **b)** No **Quick Sort**, descreva uma entrada e escolha de pivô que levem ao pior caso `O(n²)` e explique como a escolha do pivô (ex.: pivô aleatório ou mediana de três) ajuda a evitar esse cenário na prática.

---

### Questão 6 — Heap Sort: Construção de Max-Heap e Extração `(1,5 ponto)`

Dado o vetor (indexado a partir de `0`):

```text
v = [3, 9, 2, 14, 7, 5]   (n = 6)
```

- **a)** Reorganize o vetor para formar um **max-heap** aplicando *heapify* de baixo para cima (`i = n/2 - 1` até `0`). Mostre o vetor após ajustar os índices `i = 2`, `i = 1` e `i = 0`.
- **b)** A partir do max-heap obtido no item anterior, execute a **primeira extração** do Heap Sort (troca da raiz com a última posição e *heapify* na região reduzida de tamanho `5`) e mostre o vetor resultante.

---

### Questão 7 — Depuração de Código em C `(1,5 ponto)`

Um estudante escreveu a função `insertion_sort` abaixo, mas ela apresenta **dois problemas** (um de **corretude** que deixa o vetor errado em certos casos, e outro de **estabilidade**):

```c
void insertion_sort(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int atual = v[i];
        int j = i - 1;

        while (j > 0 && v[j] >= atual) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = atual;
    }
}
```

- **a)** Aponte os **2 erros** no laço `while` e dê um exemplo de vetor pequeno em que o erro de corretude produz uma saída **não ordenada**.
- **b)** Reescreva a função corrigida em C11.

---

### Questão 8 — Escolha de Algoritmo por Cenário e Ordenação Linear `(1,0 ponto)`

Para cada cenário abaixo, indique o algoritmo mais adequado entre **`Insertion Sort`**, **`Merge Sort`**, **`Heap Sort`** e **`Counting Sort`**, justificando em uma frase:

1. Ordenar um vetor de **500.000 inteiros** em um sistema embarcado com pouquíssima memória RAM extra (`O(1)`), exigindo garantia de pior caso `O(n log n)`.
2. Ordenar **100.000 notas de prova** inteiras no intervalo fechado de `0` a `100`.
3. Ordenar uma lista pequena de **25 registros** que já chegam quase ordenados.
4. Ordenar um grande cadastro de clientes por cidade e depois por nome (preservando a ordem anterior em empates), com pior caso garantido `O(n log n)`.

---
---

# Parte 2 — Gabarito e Comentários Didáticos

## Resposta da Questão 1 — Alternativa **b)**

**Por que a (b) está correta:**
O Heap Sort constrói o max-heap no próprio vetor (`O(n)`) e realiza `n - 1` extrações com `heapify` (`O(log n)` cada), totalizando `O(n log n)` em todos os casos, usando apenas `O(1)` de memória extra na versão iterativa. Porém, as trocas de longa distância entre a raiz e o fim do heap quebram a ordem relativa de chaves iguais (instável).

**Comentário didático sobre os erros das demais opções:**
- **a) Incorreta:** o Selection Sort sempre varre toda a parte restante para procurar o mínimo, fazendo $\frac{n(n-1)}{2}$ comparações mesmo quando o vetor já está ordenado — logo, seu melhor caso também é **`O(n²)`**.
- **c) Incorreta:** o Merge Sort clássico usa **`O(n)`** de espaço extra (vetor auxiliar para o `merge`) e tem pior caso **`O(n log n)`**.
- **d) Incorreta:** Selection Sort, Quick Sort clássico e Heap Sort são *in-place* (ou `O(log n)` de pilha no Quick), mas **não são estáveis**.

---

## Resposta da Questão 2 — Estabilidade na Prática

### a) Saída de um algoritmo **estável**

Chaves `1` mantêm a ordem original (`Bruno` antes de `Ana`); chaves `2` mantêm a ordem original (`Lia`, depois `Caio`, depois `Duda`):

```text
[(Bruno, 1), (Ana, 1), (Lia, 2), (Caio, 2), (Duda, 2)]
```

### b) Saída instável e o efeito de `>=`

Um algoritmo **instável** pode produzir, por exemplo:

```text
[(Ana, 1), (Bruno, 1), (Caio, 2), (Duda, 2), (Lia, 2)]
```

Note que `Ana` apareceu antes de `Bruno` (ambos com prioridade `1`) ou `Lia` foi para depois de `Caio` e `Duda`.

**Por que `>=` quebra a estabilidade?**
No Insertion Sort (ou Bubble Sort), o elemento novo vem da direita. Se deslocarmos ou trocarmos quando `v[j] >= atual` (igualdade incluída), empurramos para a direita um registro que já estava antes e tinha a **mesma chave**, invertendo a ordem relativa original. Usar comparação **estrita (`>`)** garante que elementos iguais nunca se ultrapassem.

---

## Resposta da Questão 3 — Insertion Sort vs Selection Sort

Vetor inicial: `[12, 5, 9, 3, 8]`

### a) Rastreamento do Insertion Sort

| Iteração | Elemento inserido (`atual`) | Vetor após a iteração (`ordenado \| restante`) |
|---:|---|---|
| Inicial | — | `[12 \| 5, 9, 3, 8]` |
| `i = 1` | `5` | `[5, 12 \| 9, 3, 8]` |
| `i = 2` | `9` | `[5, 9, 12 \| 3, 8]` |
| `i = 3` | `3` | `[3, 5, 9, 12 \| 8]` |
| `i = 4` | `8` | `[3, 5, 8, 9, 12 \|]` |

### b) Rastreamento do Selection Sort

| Iteração | Região analisada | Menor encontrado | Ação | Vetor após a iteração |
|---:|---|---|---|---|
| `i = 0` | `[12, 5, 9, 3, 8]` | `3` (índice `3`) | Troca `v[0]` e `v[3]` (1ª troca) | `[3, 5, 9, 12, 8]` |
| `i = 1` | `[5, 9, 12, 8]` | `5` (índice `1`) | Já está na posição `1` (sem troca) | `[3, 5, 9, 12, 8]` |
| `i = 2` | `[9, 12, 8]` | `8` (índice `4`) | Troca `v[2]` e `v[4]` (2ª troca) | `[3, 5, 8, 12, 9]` |
| `i = 3` | `[12, 9]` | `9` (índice `4`) | Troca `v[3]` e `v[4]` (3ª troca) | `[3, 5, 8, 9, 12]` |

Total de **trocas efetivas**: **`3` trocas** (apenas entre índices diferentes).

> **Comentário didático:** observe a grande vantagem do Selection Sort quando trocas/escritas são caras: ele faz no máximo `n - 1` trocas, enquanto o Insertion Sort faz vários deslocamentos em vetores invertidos. Por outro lado, o Selection Sort **não** aproveita trechos já ordenados.

---

## Resposta da Questão 4 — Bubble Sort Otimizado

Vetor inicial: `[4, 2, 7, 5, 9]`

### a) Passagens completas

- **Passagem 1** (compara pares `j = 0..3`):
  - `(4, 2)` → troca → `[2, 4, 7, 5, 9]`
  - `(4, 7)` → mantém
  - `(7, 5)` → troca → `[2, 4, 5, 7, 9]`
  - `(7, 9)` → mantém
  - **Fim da Passagem 1:** `[2, 4, 5, 7, 9]` | `houveTroca = 1`
- **Passagem 2** (compara pares `j = 0..2`):
  - `(2, 4)` → mantém; `(4, 5)` → mantém; `(5, 7)` → mantém.
  - **Fim da Passagem 2:** `[2, 4, 5, 7, 9]` | `houveTroca = 0`

### b) Parada antecipada e melhor caso

- O algoritmo encerra antecipadamente ao final da **2ª passagem**, pois `houveTroca == 0` prova que nenhum par adjacente está fora de ordem.
- **Melhor caso (vetor já ordenado):**
  - **Com flag `houveTroca`:** **`O(n)`** (faz apenas 1 passagem com `n - 1` comparações e para).
  - **Sem a flag:** **`O(n²)`** (executa todas as `n - 1` passagens mesmo sem realizar nenhuma troca).

---

## Resposta da Questão 5 — Merge Sort e Quick Sort

### a) Árvore do Merge Sort para `[6, 1, 8, 4, 7, 2]`

```text
Divisão (top-down, meio = ini + (fim - ini) / 2):
                 [6, 1, 8, 4, 7, 2]
                  /              \
           [6, 1, 8]            [4, 7, 2]
            /     \              /     \
         [6, 1]   [8]         [4, 7]   [2]
         /   \                /   \
       [6]   [1]            [4]   [7]

Intercalação (bottom-up):
  1) merge([6], [1])         -> [1, 6]
  2) merge([1, 6], [8])      -> [1, 6, 8]
  3) merge([4], [7])         -> [4, 7]
  4) merge([4, 7], [2])      -> [2, 4, 7]
  5) merge([1, 6, 8], [2, 4, 7]) -> [1, 2, 4, 6, 7, 8]
```

### b) Pior caso do Quick Sort e escolha de pivô

- **Cenário do pior caso `O(n²)`:** ocorre quando o pivô escolhido é sistematicamente o menor ou o maior elemento do subvetor — por exemplo, **vetor já ordenado (ou inversamente ordenado)** quando a implementação escolhe sempre o **primeiro** ou o **último** elemento como pivô. Cada partição gera um lado com `0` elementos e outro com `n - 1`, levando a `n` níveis de recursão com custo linear por nível (`n + (n-1) + ... + 1 = O(n²)`).
- **Como evitar na prática:** usar **pivô aleatório** ou **mediana de três** (mediana entre início, meio e fim) torna extremamente improvável gerar partições degeneradas repetidamente, mantendo o caso esperado em `O(n log n)`.

---

## Resposta da Questão 6 — Heap Sort (`v = [3, 9, 2, 14, 7, 5]`)

Lembrete das fórmulas para índice começando em `0`:
- Filho esquerdo de `i`: `2*i + 1`
- Filho direito de `i`: `2*i + 2`

### a) Construção do max-heap (`i = 2, 1, 0`)

Estado inicial: `[3, 9, 2, 14, 7, 5]`

```text
          3 (0)
        /       \
     9 (1)      2 (2)
    /    \     /
 14 (3) 7 (4) 5 (5)
```

1. **`i = 2` (`v[2] = 2`):** filho esquerdo `v[5] = 5` (não há filho direito). Como `5 > 2`, troca `v[2]` com `v[5]`:
   - Vetor após `i = 2`: **`[3, 9, 5, 14, 7, 2]`**
2. **`i = 1` (`v[1] = 9`):** filhos `v[3] = 14` e `v[4] = 7`. Maior filho é `14` (índice `3`). Troca `v[1]` com `v[3]`:
   - Vetor após `i = 1`: **`[3, 14, 5, 9, 7, 2]`**
3. **`i = 0` (`v[0] = 3`):**
   - Filhos `v[1] = 14` e `v[2] = 5`. Maior filho é `14` (índice `1`). Troca `v[0]` com `v[1]` → `[14, 3, 5, 9, 7, 2]`.
   - O `3` desceu para o índice `1` e precisa continuar descendo (*heapify*): filhos `v[3] = 9` e `v[4] = 7`. Maior filho é `9` (índice `3`). Troca `v[1]` com `v[3]` → **`[14, 9, 5, 3, 7, 2]`**.

Conferência do max-heap final: `14 ≥ 9, 5`; `9 ≥ 3, 7`; `5 ≥ 2`. Tudo válido!

### b) Primeira extração do Heap Sort

1. Troca a raiz `v[0] = 14` com a última posição `v[5] = 2`:
   `[2, 9, 5, 3, 7 | 14]` (`14` já está fixo e ordenado no fim).
2. Executa `heapify` na raiz (`i = 0`) considerando tamanho ativo `n = 5`:
   - `v[0] = 2` tem filhos `v[1] = 9` e `v[2] = 5` → troca com `9`: `[9, 2, 5, 3, 7 | 14]`.
   - `v[1] = 2` tem filhos `v[3] = 3` e `v[4] = 7` → troca com `7`: **`[9, 7, 5, 3, 2 | 14]`**.

---

## Resposta da Questão 7 — Depuração do `insertion_sort`

### a) Os 2 erros na condição do `while`

1. **Erro de corretude (`j > 0`):** ao exigir `j > 0`, o algoritmo **nunca compara nem desloca o elemento `v[0]`**!
   - *Contraexemplo:* `v = [10, 2]`. Para `i = 1`, `atual = 2` e `j = 0`. A condição `j > 0` é falsa imediatamente, então `v[1] = 2` permanece no lugar e o vetor termina como **`[10, 2]`** (errado!).
   - A condição correta é **`j >= 0`**.
2. **Erro de estabilidade (`v[j] >= atual`):** usar `>=` desloca elementos com chave igual à direita, invertendo a ordem relativa de empates.
   - A comparação correta para manter estabilidade é **`v[j] > atual`**.

### b) Código corrigido em C11

```c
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
```

---

## Resposta da Questão 8 — Escolha de Algoritmo por Cenário

1. **`Heap Sort`:** garante pior caso `O(n log n)` usando `O(1)` de memória extra (diferente do Merge Sort que usa `O(n)` e do Quick Sort que pode atingir `O(n²)`).
2. **`Counting Sort`:** como as chaves são inteiros em um intervalo pequeno e fixo (`k = 101` valores de `0` a `100`), o Counting Sort ordena em tempo linear `O(n + k)`, superando o limite inferior `Ω(n log n)` dos algoritmos baseados em comparação.
3. **`Insertion Sort`:** para vetores pequenos (`n = 25`) e quase ordenados, possui constante mínima, `O(1)` de memória extra e desempenho próximo de `O(n)`.
4. **`Merge Sort`:** garante pior caso `O(n log n)` e é **estável**, requisito essencial quando se ordena por uma segunda chave (cidade) esperando manter a ordenação anterior (nome) nos empates.
