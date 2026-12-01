# Simulado 2 — Tabelas Hash em C

> **Revisão separada por tópico** para acompanhar a [Super Revisão](./README.md#6-tabelas-hash) e complementar o [Caderno de Exercícios](./Questoes.md#parte-6--tabelas-hash).
>
> - **Tempo sugerido:** 45 minutos
> - **Pontuação total:** 10,0 pontos (8 questões)
> - **Como usar:** resolva toda a **Parte 1** fazendo as divisões inteiras e desenhando as tabelas no papel antes de consultar a **Parte 2**, que traz o gabarito completo, rastreamento de colisões e comentários didáticos.

---

## Mapa rápido antes de começar

- **Função Hash (método da divisão):** `h(k) = k % m`, em que `k` é a chave e `m` é o tamanho da tabela.
- **Colisão:** ocorre quando `k₁ ≠ k₂`, mas `h(k₁) == h(k₂)`.
- **Tratamento de colisões:**
  - **Encadeamento separado (*separate chaining*):** cada posição guarda uma lista encadeada.
  - **Endereçamento aberto (*open addressing*):** todos os elementos ficam no próprio vetor, usando sondagem linear, quadrática ou hashing duplo.
- **Fator de carga:** $\alpha = \frac{n}{m}$ (`n` elementos armazenados / `m` posições da tabela).

---

# Parte 1 — Questões do Simulado

### Questão 1 — Fundamentos e Propriedades `(1,0 ponto)`

Sobre tabelas Hash e funções de espalhamento, assinale a alternativa **CORRETA**:

- **a)** Se uma função Hash for bem projetada, ela elimina 100% das colisões para qualquer conjunto infinito de chaves em uma tabela de tamanho finito `m`.
- **b)** Uma função Hash usada em estrutura de dados precisa ser determinística: para uma mesma chave `k` e mesmo tamanho `m`, ela deve sempre produzir o mesmo índice.
- **c)** Uma tabela Hash mantém os elementos automaticamente ordenados em ordem crescente das chaves, permitindo percorrer tudo ordenado em `O(n)`.
- **d)** Como a complexidade média da busca é `O(1)`, uma tabela Hash nunca pode degradar para `O(n)` no pior caso.

---

### Questão 2 — Encadeamento Separado (*Separate Chaining*) `(1,5 ponto)`

Considere uma tabela Hash de tamanho `m = 7` que utiliza **encadeamento separado** (inserindo os novos nós **no início** da lista encadeada de cada índice) e a função:

$$h(k) = k \bmod 7$$

Insira, nesta ordem, as chaves: **`15, 22, 8, 19, 26, 10`**.

- **a)** Calcule `h(k)` para cada chave e desenhe o estado final de todas as posições (`0` a `6`) da tabela.
- **b)** Quantas comparações de chave são necessárias para **buscar `15`**? E para **buscar `9`** (chave ausente)?
- **c)** Qual é o fator de carga $\alpha$ da tabela após todas as inserções?

---

### Questão 3 — Sondagem Linear e Agrupamento Primário `(1,5 ponto)`

Considere uma tabela Hash de tamanho `m = 8`, inicialmente vazia, utilizando **endereçamento aberto com sondagem linear**:

$$h(k) = k \bmod 8 \qquad h_i(k) = (h(k) + i) \bmod 8 \quad (i = 0, 1, 2, \dots)$$

Insira, nesta ordem, as chaves: **`18, 26, 10, 34, 19`**.

- **a)** Mostre, passo a passo, todas as posições examinadas para cada chave até encontrar uma vaga.
- **b)** Desenhe o vetor final (índices `0` a `7`).
- **c)** Explique como a inserção da chave **`19`** evidencia o problema conhecido como **agrupamento primário (*primary clustering*)**.

---

### Questão 4 — Sondagem Quadrática e Hashing Duplo `(1,5 ponto)`

- **a)** Uma tabela de tamanho `m = 11` usa **hashing duplo** com:
  $$h_1(k) = k \bmod 11 \qquad h_2(k) = 1 + (k \bmod 9)$$
  $$h_i(k) = \big(h_1(k) + i \cdot h_2(k)\big) \bmod 11$$
  Calcule as **quatro primeiras posições** sondadas (`i = 0, 1, 2, 3`) para a chave `k = 25`.
- **b)** Por que a função secundária `h₂(k)` **nunca** pode retornar `0`?
- **c)** Na **sondagem quadrática**, `h_i(k) = (h(k) + c₁·i + c₂·i²) % m`, por que a escolha de `c₁`, `c₂` e `m` é crítica mesmo havendo posições vazias na tabela?

---

### Questão 5 — Remoção em Endereçamento Aberto (*Tombstone*) `(1,5 ponto)`

Suponha a tabela final obtida na **Questão 3** (sondagem linear, `m = 8`):

```text
Índice:  0     1     2     3     4     5     6     7
Valor:  [ ]   [ ]   [18]  [26]  [10]  [34]  [19]  [ ]
```

Agora, deseja-se **remover a chave `26`** (que está no índice `3`).

- **a)** O que aconteceria se simplesmente marcássemos o índice `3` como `VAZIO` e, em seguida, buscássemos a chave **`19`**? Mostre a sequência de sondagem da busca passo a passo.
- **b)** Explique como o estado especial **`REMOVIDO` (*tombstone*)** resolve o problema na **busca** e qual cuidado deve ser tomado ao **inserir** uma nova chave quando se passa por uma posição marcada como `REMOVIDO`.

---

### Questão 6 — Fator de Carga e *Rehashing* `(1,0 ponto)`

Uma tabela Hash com endereçamento aberto possui `m = 16` posições e armazena atualmente `n = 12` elementos. O sistema define como política disparar *rehashing* sempre que $\alpha > 0{,}70$.

- **a)** Calcule o fator de carga atual $\alpha$ e diga se o *rehashing* deve ser acionado.
- **b)** Descreva em ordem as etapas do *rehashing* supondo que o novo tamanho escolhido seja o primo `m' = 37`.
- **c)** Qual é a complexidade da operação isolada de *rehashing* e por que não basta copiar os elementos para os mesmos índices antigos?

---

### Questão 7 — Verdadeiro ou Falso `(1,0 ponto)`

Classifique cada afirmação em **V** (Verdadeira) ou **F** (Falsa) e justifique brevemente:

1. `(   )` Em encadeamento separado, é impossível ter um fator de carga $\alpha > 1$.
2. `(   )` Em endereçamento aberto sem *rehashing*, quando a tabela fica cheia ($n = m$), não é possível inserir novas chaves.
3. `(   )` A principal diferença entre sondagem linear e hashing duplo é que, no hashing duplo, chaves diferentes que colidem no mesmo `h₁(k)` geralmente seguem saltos `h₂(k)` diferentes.
4. `(   )` Se todas as `n` chaves forem mapeadas para o mesmo índice em uma tabela com encadeamento separado, a busca no pior caso custa `O(n)`.

---

### Questão 8 — Implementação em C: Busca em Encadeamento Separado `(1,0 ponto)`

Considere uma tabela Hash em C11 com encadeamento separado:

```c
typedef struct No {
    int chave;
    int valor;
    struct No *proximo;
} No;

typedef struct TabelaHash {
    No **baldes; /* vetor dinâmico de m ponteiros para No */
    int tamanho; /* m */
} TabelaHash;
```

Implemente a função:

```c
No *hash_buscar(const TabelaHash *t, int chave);
```

A função deve calcular o índice usando método da divisão (tratando também chaves negativas de forma segura, para que o índice fique sempre entre `0` e `t->tamanho - 1`), percorrer a lista do balde correspondente e retornar o ponteiro para o nó encontrado (ou `NULL` caso não exista ou caso `t` seja inválido / `tamanho <= 0`).

---
---

# Parte 2 — Gabarito e Comentários Didáticos

## Resposta da Questão 1 — Alternativa **b)**

**Por que a (b) está correta:**
Se a função Hash não fosse determinística (por exemplo, usasse número aleatório), ao buscar uma chave inserida anteriormente calcularíamos um índice diferente e nunca mais a encontraríamos.

**Comentário didático sobre os erros das demais opções:**
- **a) Incorreta:** pelo Princípio da Casa dos Pombos, se há mais chaves possíveis do que `m` posições na tabela, **colisões são matematicamente inevitáveis**.
- **c) Incorreta:** tabelas Hash espalham as chaves para acesso direto em `O(1)` esperado; elas **não mantêm ordem** entre as chaves.
- **d) Incorreta:** no pior caso (todas as chaves colidindo no mesmo índice ou formando um único bloco em endereçamento aberto), a busca degrada para **`O(n)`**.

---

## Resposta da Questão 2 — Encadeamento Separado (`m = 7`)

### a) Cálculo de `h(k) = k % 7` e desenho da tabela

| Ordem | Chave `k` | Cálculo `k % 7` | Índice | Observação |
|---:|---:|---|---:|---|
| 1ª | `15` | `15 = 2×7 + 1` | `1` | Lista do índice 1: `[15]` |
| 2ª | `22` | `22 = 3×7 + 1` | `1` | Colisão! Inserção no início: `[22] -> [15]` |
| 3ª | `8`  | `8 = 1×7 + 1`  | `1` | Colisão! Inserção no início: `[8] -> [22] -> [15]` |
| 4ª | `19` | `19 = 2×7 + 5` | `5` | Lista do índice 5: `[19]` |
| 5ª | `26` | `26 = 3×7 + 5` | `5` | Colisão! Inserção no início: `[26] -> [19]` |
| 6ª | `10` | `10 = 1×7 + 3` | `3` | Lista do índice 3: `[10]` |

**Estado final da tabela (inserindo no início de cada lista):**

```text
Índice 0: NULL
Índice 1: [8] -> [22] -> [15] -> NULL
Índice 2: NULL
Índice 3: [10] -> NULL
Índice 4: NULL
Índice 5: [26] -> [19] -> NULL
Índice 6: NULL
```

### b) Comparações nas buscas

- **Buscar `15`:** `h(15) = 15 % 7 = 1`. Percorre o balde `1`: compara com `8` (1ª), compara com `22` (2ª), compara com `15` (3ª, encontrou!). Total: **`3` comparações**.
- **Buscar `9`:** `h(9) = 9 % 7 = 2`. Vai ao balde `2`, que está `NULL`. Total: **`0` comparações de chave** (apenas verifica que a lista está vazia e retorna não encontrado).

### c) Fator de carga

$$\alpha = \frac{n}{m} = \frac{6}{7} \approx 0{,}857$$

> **Dica de prova:** preste muita atenção se o enunciado diz **"inserção no início"** ou **"inserção no final"** da lista do balde! Isso inverte a ordem dos nós dentro de `[8] -> [22] -> [15]` e muda o número de comparações na busca de `15` (seria `1` comparação se inserisse no fim).

---

## Resposta da Questão 3 — Sondagem Linear (`m = 8`)

### a) Rastreamento passo a passo

1. **Chave `18`:** `h(18) = 18 % 8 = 2`.
   - `i = 0`: índice `2` está livre → insere `18` na posição **`2`**.
2. **Chave `26`:** `h(26) = 26 % 8 = 2`.
   - `i = 0`: índice `2` ocupado (`18`) → colisão!
   - `i = 1`: `(2 + 1) % 8 = 3` está livre → insere `26` na posição **`3`**.
3. **Chave `10`:** `h(10) = 10 % 8 = 2`.
   - `i = 0`: índice `2` ocupado (`18`)
   - `i = 1`: índice `3` ocupado (`26`)
   - `i = 2`: `(2 + 2) % 8 = 4` está livre → insere `10` na posição **`4`**.
4. **Chave `34`:** `h(34) = 34 % 8 = 2`.
   - `i = 0`: índice `2` ocupado (`18`)
   - `i = 1`: índice `3` ocupado (`26`)
   - `i = 2`: índice `4` ocupado (`10`)
   - `i = 3`: `(2 + 3) % 8 = 5` está livre → insere `34` na posição **`5`**.
5. **Chave `19`:** `h(19) = 19 % 8 = 3`.
   - `i = 0`: índice `3` ocupado (`26`)
   - `i = 1`: índice `4` ocupado (`10`)
   - `i = 2`: índice `5` ocupado (`34`)
   - `i = 3`: `(3 + 3) % 8 = 6` está livre → insere `19` na posição **`6`**.

### b) Vetor final

```text
Índice:  0     1     2     3     4     5     6     7
Valor:  [ ]   [ ]   [18]  [26]  [10]  [34]  [19]  [ ]
```

### c) Evidência do Agrupamento Primário (*Primary Clustering*)

Mesmo a chave `19` tendo um hash inicial diferente (`h(19) = 3`) das chaves anteriores (`h = 2`), ela precisou de **4 sondagens** porque caiu no meio do bloco contínuo `[2..5]` formado pelas colisões em `2`. Na sondagem linear, blocos ocupados adjacentes tendem a se fundir e crescer, aumentando o tempo de busca até para chaves com hashes originais distintos.

---

## Resposta da Questão 4 — Sondagem Quadrática e Hashing Duplo

### a) Hashing Duplo para `k = 25` (`m = 11`)

Primeiro calculamos as duas funções base:
- $h_1(25) = 25 \bmod 11 = 3$ (pois $25 = 2 \times 11 + 3$)
- $h_2(25) = 1 + (25 \bmod 9) = 1 + 7 = 8$ (pois $25 = 2 \times 9 + 7$)

Agora aplicamos $h_i(25) = (3 + i \cdot 8) \bmod 11$:
- `i = 0`: $(3 + 0 \cdot 8) \bmod 11 = 3 \bmod 11 =$ **`3`**
- `i = 1`: $(3 + 1 \cdot 8) \bmod 11 = 11 \bmod 11 =$ **`0`**
- `i = 2`: $(3 + 2 \cdot 8) \bmod 11 = 19 \bmod 11 =$ **`8`**
- `i = 3`: $(3 + 3 \cdot 8) \bmod 11 = 27 \bmod 11 =$ **`5`**

Sequência sondada: **`3 → 0 → 8 → 5`**.

### b) Por que `h₂(k)` nunca pode retornar `0`?

Se $h_2(k) = 0$, então $h_i(k) = (h_1(k) + i \cdot 0) \bmod m = h_1(k)$ para todo $i$. Em caso de colisão, a sondagem ficaria presa testando infinitamente o **mesmo índice inicial**, sem nunca visitar outra posição! (Por isso é comum somar `1`, como em `1 + (k % 9)`.)

### c) Por que `c₁`, `c₂` e `m` importam na sondagem quadrática?

Porque deslocamentos quadráticos só dão saltos específicos módulo `m`. Se `c₁`, `c₂` e `m` forem mal escolhidos, a sequência $h_i(k)$ pode entrar em ciclo visitando apenas um subconjunto das posições da tabela, fazendo uma inserção falhar mesmo quando ainda existem vários espaços livres.

---

## Resposta da Questão 5 — Remoção e *Tombstone*

### a) O erro de marcar como `VAZIO`

Se o índice `3` (que continha `26`) for marcado como `VAZIO`:

```text
Índice:  0     1     2     3      4     5     6     7
Valor:  [ ]   [ ]   [18] [VAZIO] [10]  [34]  [19]  [ ]
```

Ao buscar `19`:
1. Calcula `h(19) = 19 % 8 = 3`.
2. Consulta o índice `3` e vê `VAZIO`.
3. A regra da sondagem linear diz: *"se encontrar uma posição nunca ocupada (`VAZIO`), a chave não está na tabela, pode parar!"*.
4. A busca **para no índice `3` e retorna "não encontrado"**, gerando um **falso negativo** mesmo com `19` armazenado no índice `6`!

### b) Como o `REMOVIDO` (*tombstone*) resolve e cuidado na inserção

- **Na busca:** ao encontrar `REMOVIDO`, o algoritmo sabe que ali houve um elemento antes e que a cadeia de colisões pode continuar adiante — portanto, **não para** e continua sondando (`i + 1`). Só para ao achar a chave, encontrar `VAZIO` ou percorrer todas as `m` posições.
- **Na inserção (armadilha clássica!):** uma nova chave pode reutilizar uma posição `REMOVIDO`, **mas não deve inserir cegamente no primeiro `REMOVIDO` sem antes checar se a chave já existe mais adiante** na cadeia de sondagem (para evitar chaves duplicadas na tabela). A estratégia segura é guardar o índice do *primeiro* `REMOVIDO` visto, continuar sondando até `VAZIO` (ou achar a chave para atualizar) e, se não existir, inserir na posição `REMOVIDO` guardada.

---

## Resposta da Questão 6 — Fator de Carga e *Rehashing*

### a) Fator de carga atual

$$\alpha = \frac{n}{m} = \frac{12}{16} = 0{,}75$$

Como $0{,}75 > 0{,}70$, **sim**, o *rehashing* deve ser acionado.

### b) Etapas do *rehashing* para `m' = 37`

1. Alocar um novo vetor de tabela com `37` posições (inicializadas como vazias/`NULL`).
2. Percorrer cada elemento válido armazenado na tabela antiga (`m = 16`).
3. Para cada chave `k`, **recalcular** o novo índice usando `h'(k) = k % 37` e inserir o elemento na nova tabela (tratando eventuais colisões no novo tamanho).
4. Liberar a memória da tabela antiga e atualizar os metadados (`tamanho = 37`, ponteiro da tabela).

### c) Complexidade e motivo de recalcular

- **Complexidade isolada:** **`O(n + m)`** (ou simplesmente **`O(n)`** quando `m` é proporcional a `n`), pois é preciso visitar a tabela antiga e reinserir os `n` elementos.
- **Por que recalcular `h'(k)`?** Porque o índice depende de `m` (`k % m`). Se um elemento fosse copiado para o mesmo índice antigo (por exemplo, `18 % 16 = 2`), uma busca futura na tabela de tamanho `37` procuraria em `18 % 37 = 18` e não o encontraria no índice `2`.

---

## Resposta da Questão 7 — Verdadeiro ou Falso

1. **`F` (Falsa):** No encadeamento separado, cada balde é uma lista dinâmica sem limite fixo de nós; portanto, é perfeitamente possível armazenar `n > m` elementos, resultando em $\alpha > 1$ (apenas aumenta o tamanho médio das listas).
2. **`V` (Verdadeira):** No endereçamento aberto, todos os elementos ficam dentro do próprio array de tamanho `m`. Quando `n == m`, todas as posições estão ocupadas e não há onde alocar novas chaves sem fazer *rehashing*.
3. **`V` (Verdadeira):** Na sondagem linear, duas chaves com o mesmo `h(k)` seguem exatamente a mesma trilha `h(k)+1, h(k)+2...` (*agrupamento primário*). No hashing duplo, cada chave tem seu próprio passo `h₂(k)`, reduzindo colisões secundárias.
4. **`V` (Verdadeira):** Se todas as `n` chaves caírem no mesmo balde, a lista desse índice terá tamanho `n`, e uma busca linear nessa lista custará `O(n)`.

---

## Resposta da Questão 8 — `hash_buscar` em C11

```c
static int calcular_indice(int chave, int tamanho) {
    int r = chave % tamanho;
    /* Em C, o operador % pode retornar resto negativo se chave < 0.
       Somar tamanho garante índice válido no intervalo [0, tamanho - 1]. */
    return (r < 0) ? r + tamanho : r;
}

No *hash_buscar(const TabelaHash *t, int chave) {
    if (t == NULL || t->baldes == NULL || t->tamanho <= 0) {
        return NULL;
    }

    int idx = calcular_indice(chave, t->tamanho);
    No *atual = t->baldes[idx];

    while (atual != NULL) {
        if (atual->chave == chave) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}
```

> **Detalhe de C que vale pontos na prova:** em C11, `-5 % 7` resulta em **`-5`**, e acessar `t->baldes[-5]` causaria acesso fora dos limites do vetor! Tratar `r < 0` (ou converter para `unsigned` antes de aplicar `%`) evita esse bug clássico.
