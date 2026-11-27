# Tabelas Hash (Hashing) — Resumo Completo

> **Material de referência:** *Aula 8 — Tabela Hash*, da disciplina Estrutura de Dados (TADS).  
> **Objetivo:** compreender o funcionamento de uma tabela hash, o cálculo de índices, as colisões, suas formas de tratamento e a complexidade das operações, com exemplos e trechos em C.

---

## Sumário

1. [Introdução: recuperação de informações](#1-introdução-recuperação-de-informações)
2. [O que é uma Tabela Hash?](#2-o-que-é-uma-tabela-hash)
3. [Chave, função hash, código hash e índice](#3-chave-função-hash-código-hash-e-índice)
4. [Como calcular um índice](#4-como-calcular-um-índice)
5. [Hashing perfeito e imperfeito](#5-hashing-perfeito-e-imperfeito)
6. [Colisões](#6-colisões)
7. [Tratamento de colisões](#7-tratamento-de-colisões)
   - [7.1 Encadeamento (Separate Chaining)](#71-encadeamento-separate-chaining)
   - [7.2 Endereçamento aberto](#72-endereçamento-aberto)
   - [7.3 Rehash linear](#73-rehash-linear)
8. [Exemplo completo: palavra CHAVES](#8-exemplo-completo-palavra-chaves)
9. [Hash para nomes](#9-hash-para-nomes)
10. [Busca e recuperação de registros](#10-busca-e-recuperação-de-registros)
11. [Fator de carga](#11-fator-de-carga)
12. [Complexidade algorítmica](#12-complexidade-algorítmica)
13. [Comparação entre os métodos de colisão](#13-comparação-entre-os-métodos-de-colisão)
14. [Exemplos de implementação em C](#14-exemplos-de-implementação-em-c)
15. [Erros e cuidados comuns](#15-erros-e-cuidados-comuns)
16. [Exercícios propostos na aula](#16-exercícios-propostos-na-aula)
17. [Resumo para revisão](#17-resumo-para-revisão)
18. [Glossário](#18-glossário)

---

## 1. Introdução: recuperação de informações

Uma estrutura de dados precisa permitir que as informações sejam armazenadas e recuperadas. A aula apresenta dois métodos de recuperação:

### 1.1 Busca exaustiva ou sequencial

Na busca sequencial, o programa percorre os elementos de uma coleção, comparando cada chave até encontrar o valor procurado ou chegar ao fim.

Exemplo de vetor:

```text
Índice:  0          1       2       3        4        5
       +----------+-------+-------+--------+--------+--------+
       | José Maria| Leila | Artur | Jolinda| Gisela | Alciene|
       +----------+-------+-------+--------+--------+--------+
```

Para encontrar `Alciene`, o algoritmo pode precisar verificar as posições anteriores. No pior caso, examina todos os elementos.

**Características:**

- Os elementos podem ser inseridos na ordem de chegada, sem ordenação prévia.
- A busca compara as chaves uma a uma.
- O custo de busca cresce com a quantidade de elementos.
- Manter um vetor ordenado pode tornar inserções mais trabalhosas, pois pode ser necessário encontrar a posição correta e deslocar elementos.

### 1.2 Tabelas Hash

A tabela hash utiliza uma função para calcular diretamente uma posição provável de armazenamento a partir de uma chave. Em vez de iniciar uma busca cega no começo da coleção, o programa calcula um índice e acessa a posição indicada.

A ideia central da aula é que, em condições favoráveis, a recuperação pode exigir aproximadamente uma leitura/acesso à posição calculada.

---

## 2. O que é uma Tabela Hash?

Uma **Tabela Hash**, também chamada de **tabela de dispersão**, é uma estrutura de dados que associa chaves de pesquisa aos valores ou registros correspondentes.

Seu objetivo principal é permitir operações eficientes de:

- inserção;
- busca e recuperação;
- consulta;
- remoção.

A tabela normalmente é representada por um arranjo (vetor), e uma função matemática transforma a chave em um índice desse arranjo.

### Exemplo conceitual

Imagine que o sistema armazene registros de pessoas usando o CPF como chave:

```text
CPF (chave) ──> Função Hash ──> Índice ──> Registro armazenado
```

A função recebe a chave e devolve um índice. Nesse índice, a tabela mantém o registro associado à chave.

### Domínio e imagem

- **Domínio (D):** conjunto de chaves possíveis, como CPFs ou códigos de produtos.
- **Imagem (IM):** conjunto de índices que a função pode produzir, limitado às posições da tabela.

A função hash realiza o mapeamento do domínio para a imagem.

---

## 3. Chave, função hash, código hash e índice

É importante diferenciar os termos:

| Termo | Significado |
|---|---|
| **Chave** | Informação utilizada para localizar um registro. Ex.: CPF, matrícula, código ou nome. |
| **Função hash** | Regra que transforma a chave em um valor numérico/índice. |
| **Código hash (hash code)** | Resultado produzido pela função hash, conforme a convenção adotada. |
| **Índice** | Posição efetiva do vetor em que o elemento será procurado ou armazenado. |
| **Tabela hash** | Estrutura que armazena e gerencia as informações associadas às chaves. |

A função hash tem influência direta na eficiência da tabela porque determina como os dados serão distribuídos pelas posições disponíveis.

### Propriedades desejáveis de uma função hash

- Ser rápida de calcular.
- Distribuir as chaves de maneira tão uniforme quanto possível.
- Reduzir a frequência de colisões.
- Sempre produzir um índice válido dentro dos limites da tabela.
- Produzir o mesmo resultado para a mesma chave e o mesmo tamanho/configuração da tabela.

O ideal teórico seria que chaves diferentes sempre gerassem posições diferentes. Na prática, isso nem sempre é possível.

---

## 4. Como calcular um índice

Uma função simples apresentada na aula é a operação de módulo (`%`):

\[
h(k) = k \bmod M
\]

Onde:

- `k` é a chave numérica;
- `M` é o tamanho da tabela;
- `%` representa o resto da divisão inteira;
- `h(k)` é o índice calculado.

Se a tabela possui `M = 7`, seus índices válidos são `0, 1, 2, 3, 4, 5 e 6`.

### Exemplo

Considere `k = 72` e `M = 7`:

\[
72 \bmod 7 = 2
\]

Logo, a chave será direcionada inicialmente ao índice `2`.

Em C, o operador `%` realiza o cálculo do resto:

```c
int indice = chave % tamanho;
```

> Neste exemplo, considere chaves inteiras não negativas. Para chaves negativas, é necessário normalizar o resultado para garantir um índice entre `0` e `M - 1`.

### Chaves textuais

Quando a chave é um texto, é possível convertê-la em um número. A aula apresenta o uso dos códigos ASCII dos caracteres e, no exemplo de nomes, a soma dos códigos dos caracteres do primeiro nome.

Uma forma simplificada é:

\[
h(nome) = \left(\sum_{i=0}^{n-1} ASCII(nome_i)\right) \bmod M
\]

O resultado é reduzido ao intervalo de índices da tabela pelo módulo `M`.

---

## 5. Hashing perfeito e imperfeito

### 5.1 Hashing perfeito

No hashing perfeito, cada chave diferente do conjunto considerado gera uma posição diferente na tabela. Em outras palavras, não há colisão para aquele conjunto de chaves.

A aula caracteriza essa situação como uma função ideal, mas observa que:

- depende do conjunto de chaves;
- é difícil de alcançar quando o conjunto de entradas possíveis é amplo;
- é mais viável quando o conteúdo que será armazenado é conhecido previamente.

### 5.2 Hashing imperfeito

No hashing imperfeito, duas ou mais chaves diferentes podem gerar o mesmo código hash/índice.

Isso é chamado de **colisão**.

Exemplo:

```text
h(H) = 2
h(A) = 2
h(V) = 2
```

As três chaves tentam utilizar a mesma posição. A tabela precisa de uma estratégia para armazenar todas elas sem perder informações.

**Importante:** em tabelas hash comuns, a colisão é indesejável porque reduz o desempenho, mas é esperada e precisa ser tratada. Não significa, por si só, que a estrutura esteja incorreta.

> **Nota complementar:** hashing perfeito para um conjunto conhecido de chaves é um conceito diferente de hash criptográfico. Funções criptográficas são projetadas para oferecer propriedades como resistência a colisões; isso não significa que colisões sejam matematicamente impossíveis.

---

## 6. Colisões

Uma **colisão** ocorre quando duas ou mais chaves diferentes produzem o mesmo endereço/índice da tabela hash.

### Por que as colisões acontecem?

A aula destaca três causas principais:

1. O número de chaves possíveis costuma ser muito maior que a quantidade de posições disponíveis na tabela.
2. Não é possível garantir que uma função hash distribua todas as chaves de maneira uniforme.
3. Uma função matemática ineficiente pode concentrar muitos elementos em poucas posições.

### Exemplo simples

Com `M = 7` e `h(k) = k % 7`:

```text
65 % 7 = 2
72 % 7 = 2
86 % 7 = 2
```

Três chaves diferentes produzem o índice `2`. É necessário aplicar tratamento de colisões.

A aula apresenta duas categorias principais:

- **Encadeamento:** os elementos que colidem são armazenados em uma estrutura encadeada associada ao índice.
- **Endereçamento aberto:** o elemento é colocado em outra posição disponível dentro do próprio vetor, seguindo uma regra de deslocamento (rehash).

Outras estruturas, como árvores balanceadas, também podem ser utilizadas em determinadas implementações para organizar elementos que compartilham uma posição.

---

## 7. Tratamento de colisões

Um método de resolução de colisões é essencial, mesmo quando a função hash tem boa distribuição.

### 7.1 Encadeamento (Separate Chaining)

No **encadeamento**, a tabela hash é um vetor de ponteiros. Cada posição aponta para uma lista encadeada que contém os elementos associados àquele índice.

A informação não precisa ficar armazenada diretamente dentro do vetor: os nós ficam em estruturas encadeadas associadas às posições da tabela.

#### Representação

```text
Tabela Hash (vetor de ponteiros)

Índice 0 ──> NULL
Índice 1 ──> NULL
Índice 2 ──> [H] ──> [A] ──> [V] ──> NULL
Índice 3 ──> NULL
Índice 4 ──> [C] ──> NULL
Índice 5 ──> NULL
Índice 6 ──> [E] ──> [S] ──> NULL
```

Todos os elementos que geram o índice `2` ficam na mesma lista encadeada. Os elementos que geram o índice `6` ficam em outra lista.

#### Inserção

1. Calcular o índice com a função hash.
2. Acessar a lista associada ao índice.
3. Inserir o novo nó nessa lista (por exemplo, no início ou no final).

#### Busca

1. Calcular o índice da chave procurada.
2. Acessar a lista daquele índice.
3. Percorrer a lista, comparando as chaves, até encontrar o registro ou chegar ao fim.

#### Vantagens

- A tabela não precisa encontrar uma posição vazia em outro índice do vetor.
- Mais de um elemento pode ser associado ao mesmo índice.
- A estrutura pode armazenar mais elementos do que posições existem no vetor, pois as listas crescem separadamente.

#### Desvantagens

- Cada nó exige memória adicional para os ponteiros e para a alocação dinâmica.
- Se muitas chaves caírem no mesmo índice, a lista fica longa e a busca pode se tornar linear.

### 7.2 Endereçamento aberto

No **endereçamento aberto**, todos os elementos são armazenados diretamente nas posições do próprio vetor da tabela hash.

Quando a posição calculada já está ocupada, o algoritmo procura outra posição disponível seguindo uma estratégia de deslocamento.

A aula destaca o rehash linear como uma dessas estratégias.

#### Representação conceitual

```text
Índice:  0   1   2   3   4   5   6
       +---+---+---+---+---+---+---+
       | S |   | H | A | C | V | E |
       +---+---+---+---+---+---+---+
```

Cada elemento ocupa uma célula do próprio vetor. Não há uma lista separada apontada por cada índice.

### 7.3 Rehash linear

O **rehash linear** é uma técnica de endereçamento aberto. Quando a posição inicial está ocupada, o algoritmo testa a posição seguinte; se ela também estiver ocupada, testa a próxima, e assim por diante, retornando ao início da tabela quando necessário.

A aula apresenta a fórmula:

\[
rh(k) = (k + i) \bmod M
\]

Onde:

- `k` é a chave;
- `M` é a quantidade de posições da tabela;
- `i` é o índice/contador de reaplicação do hash.

De forma equivalente, partindo do índice inicial `h(k)`, as posições examinadas podem ser expressas como:

\[
pos_i = (h(k) + i) \bmod M
\]

O primeiro teste usa `i = 0`. A cada colisão, incrementa-se `i`.

#### Passos do rehash linear

1. Calcular o índice inicial.
2. Verificar se a posição está livre.
3. Se estiver ocupada, avançar uma posição.
4. Se chegar ao fim do vetor, continuar do índice `0` (por causa do módulo).
5. Repetir até encontrar uma posição livre ou verificar todas as posições.

**Atenção:** no endereçamento aberto, a tabela pode ficar sem espaço. Se todas as posições forem examinadas e estiverem ocupadas, a inserção não poderá ser realizada sem redimensionar/reorganizar a tabela.

---

## 8. Exemplo completo: palavra CHAVES

Este é o exemplo central dos slides sobre colisões. A ideia é armazenar os caracteres de `CHAVES` em uma tabela de `M = 7` posições, usando o código ASCII de cada caractere.

### 8.1 Códigos ASCII e cálculo do hash

A função inicial é:

\[
h(k) = k \bmod 7
\]

| Caractere | Código ASCII | Cálculo | Índice inicial |
|---|---:|---:|---:|
| C | 67 | 67 % 7 = 4 | 4 |
| H | 72 | 72 % 7 = 2 | 2 |
| A | 65 | 65 % 7 = 2 | 2 |
| V | 86 | 86 % 7 = 2 | 2 |
| E | 69 | 69 % 7 = 6 | 6 |
| S | 83 | 83 % 7 = 6 | 6 |

Observe que `H`, `A` e `V` geram o índice `2`, enquanto `E` e `S` geram o índice `6`. Portanto, ocorrem colisões.

### 8.2 Resultado usando encadeamento

Considerando a ordem de inserção `C`, `H`, `A`, `V`, `E`, `S`:

```text
Índice 0: NULL
Índice 1: NULL
Índice 2: H ──> A ──> V ──> NULL
Índice 3: NULL
Índice 4: C ──> NULL
Índice 5: NULL
Índice 6: E ──> S ──> NULL
```

Os elementos com o mesmo índice inicial são mantidos na lista associada àquele índice.

### 8.3 Resultado usando rehash linear

Agora, considere a mesma sequência, mas com endereçamento aberto e rehash linear.

- `C`: índice inicial `4`; posição livre, armazena em `4`.
- `H`: índice inicial `2`; posição livre, armazena em `2`.
- `A`: índice inicial `2`; colisão com `H`; tenta `3`, que está livre.
- `V`: índice inicial `2`; colide em `2`, `3` e `4`; encontra `5` livre.
- `E`: índice inicial `6`; posição livre, armazena em `6`.
- `S`: índice inicial `6`; colide com `E`; avança para `0`, que está livre.

Resultado final:

```text
Índice:  0   1   2   3   4   5   6
       +---+---+---+---+---+---+---+
       | S |   | H | A | C | V | E |
       +---+---+---+---+---+---+---+
```

Esse exemplo mostra que os dois métodos resolvem as colisões de formas diferentes:

- No encadeamento, vários elementos ficam na lista do mesmo índice.
- No rehash linear, cada elemento ocupa uma posição diferente do vetor.

---

## 9. Hash para nomes

A aula também propõe criar uma tabela hash para nomes de pessoas. A regra apresentada é somar os códigos ASCII dos caracteres do primeiro nome e aplicar o módulo do tamanho da tabela.

\[
h(nome) = \left(\sum ASCII(caracteres)\right) \bmod M
\]

A lista ilustrativa de nomes inclui:

```text
Joaquim, Pedro, Carlos, Maria, Ana,
Felipe, Tais, Rui, Fernando, Zeca
```

O procedimento geral é:

1. Obter o primeiro nome.
2. Somar os códigos ASCII de seus caracteres.
3. Calcular o resto da divisão pelo tamanho da tabela.
4. Usar o resultado como índice inicial.
5. Se houver colisão, aplicar o rehash/deslocamento definido.
6. Mostrar o vetor depois das inserções.

### Atenção à especificação dos slides

- O slide 28 menciona um vetor de **20 posições**.
- O exemplo detalhado dos slides 29 e 30 utiliza `tabelaHash[15][50]` e informa a função como soma dos códigos ASCII `% 15`, portanto uma tabela de **15 posições**.

São especificações de exemplos diferentes dentro da aula; ao implementar, escolha o tamanho indicado no exercício/professor e use o mesmo valor no módulo.

> A tabela ilustrada no slide 29 apresenta um resultado visual, mas os slides não detalham todos os cálculos intermediários de cada nome. Para reproduzir exatamente a distribuição, é necessário seguir a função implementada e a regra de colisão do exercício.

---

## 10. Busca e recuperação de registros

A busca começa calculando o índice da chave procurada. O procedimento seguinte depende do tratamento de colisões utilizado.

### 10.1 Busca com encadeamento

1. Calcular `h(chave)`.
2. Acessar o ponteiro da lista naquele índice.
3. Comparar a chave procurada com os nós da lista.
4. Se encontrar, retornar o registro/posição correspondente.
5. Se chegar a `NULL`, informar que não foi encontrado.

### 10.2 Busca com endereçamento aberto e rehash linear

1. Calcular o índice inicial.
2. Comparar a chave com o conteúdo daquela posição.
3. Se for igual, encontrou.
4. Se a posição estiver vazia, a chave não está na tabela (na implementação básica sem remoções especiais).
5. Se estiver ocupada por outra chave, testar a próxima posição de acordo com o rehash linear.
6. Continuar até encontrar a chave, encontrar uma posição vazia ou testar todas as posições.

O slide 31 ilustra a busca por deslocamento: a posição inicial pode conter outro registro; a pesquisa avança pelas posições seguintes até encontrar o nome ou concluir que ele não está presente.

### Número de comparações

A quantidade de comparações é o número de posições/nós examinados até encontrar a chave ou concluir que ela não existe. Essa contagem aparece nos exercícios da aula.

---

## 11. Fator de carga

O **fator de carga** mede a relação entre a quantidade de elementos armazenados e o tamanho da tabela.

\[
\alpha = \frac{N}{M}
\]

Onde:

- `N` é o número de elementos armazenados;
- `M` é o número de posições da tabela.

### Exemplos

Se existem 7 elementos em uma tabela de 10 posições:

\[
\alpha = \frac{7}{10} = 0{,}7
\]

Se existem 9 elementos em uma tabela de 10 posições:

\[
\alpha = \frac{9}{10} = 0{,}9
\]

Quanto mais o fator de carga se aproxima de `1`, mais cheia está a tabela. Isso tende a aumentar a quantidade de colisões e o custo das operações, especialmente no endereçamento aberto.

### Observações da aula

- Quando `N` e `M` ficam muito próximos, há perda de desempenho.
- Esse efeito é especialmente importante no endereçamento aberto.
- A aula recomenda que `M` seja um número primo para reduzir colisões em funções que usam módulo.

A escolha de um tamanho primo pode ajudar na distribuição, mas não elimina todas as colisões: a qualidade da função hash e o conjunto de chaves também importam.

### Fator de carga nos dois métodos

- **Endereçamento aberto:** `α` não pode ultrapassar `1`, pois cada posição armazena no máximo um elemento.
- **Encadeamento:** `α` pode ser maior que `1`, pois uma posição pode apontar para uma lista com vários elementos.

---

## 12. Complexidade algorítmica

A aula apresenta a comparação entre `θ(1)` e `θ(N)`.

| Operação | Caso médio/ideal | Pior caso |
|---|---:|---:|
| Busca | θ(1) | θ(N) |
| Inserção | θ(1) | θ(N) |
| Remoção | θ(1) | θ(N) |

### Caso médio ou ideal — θ(1)

Quando a função distribui bem as chaves e o fator de carga está controlado, as operações podem exigir um número pequeno e aproximadamente constante de acessos/comparações.

### Pior caso — θ(N)

Se todas as chaves colidirem e ficarem concentradas no mesmo índice, a busca poderá precisar percorrer todos os elementos daquela lista ou sequência de posições.

Nesse cenário, o comportamento pode se aproximar de uma lista encadeada: o custo cresce proporcionalmente ao número de elementos.

> **Interpretação importante:** `θ(1)` é o comportamento médio/ideal apresentado na aula, não uma garantia para qualquer tabela. A função hash, as colisões, o fator de carga e a estratégia de resolução determinam o desempenho real.

---

## 13. Comparação entre os métodos de colisão

| Critério | Encadeamento | Endereçamento aberto (rehash linear) |
|---|---|---|
| Onde ficam os elementos? | Em listas encadeadas associadas aos índices | No próprio vetor da tabela |
| Estrutura principal | Vetor de ponteiros + listas | Vetor de entradas |
| Colisão | Elementos são adicionados à lista do índice | Procura outra posição disponível |
| Uso de memória | Nós e ponteiros adicionais | Espaço dentro do próprio vetor |
| Fator de carga | Pode ser maior que 1 | Deve permanecer menor ou igual a 1 |
| Busca | Calcula índice e percorre a lista | Calcula índice e percorre a sequência de sondagem |
| Pior caso | O(N), se uma lista concentrar tudo | O(N), se muitas posições precisarem ser examinadas |

### Como escolher?

A escolha depende dos requisitos da aplicação:

- Encadeamento é útil quando se deseja que cada posição mantenha um conjunto de elementos colidentes em uma estrutura separada.
- Endereçamento aberto mantém todos os elementos no vetor e exige atenção maior ao espaço disponível e ao fator de carga.

---

## 14. Exemplos de implementação em C

Os trechos abaixo são exemplos didáticos que aplicam os conceitos apresentados na aula. Eles não representam um programa completo de gerenciamento de registros.

### 14.1 Função hash para chave inteira

```c
#include <stddef.h>

size_t hashInteiro(int chave, size_t tamanho)
{
    /* Exemplo considerando chave não negativa e tamanho > 0. */
    return (size_t)chave % tamanho;
}
```

A função calcula o resto da divisão da chave pelo tamanho da tabela.

### 14.2 Função hash para nome usando soma ASCII

```c
#include <stddef.h>

size_t hashNome(const char *nome, size_t tamanho)
{
    size_t soma = 0;

    for (size_t i = 0; nome[i] != '\0'; i++)
    {
        soma += (unsigned char)nome[i];
    }

    return soma % tamanho;
}
```

A função percorre a string, soma os valores dos bytes e aplica o módulo. Para reproduzir a ideia ASCII da aula, considere nomes sem caracteres acentuados. Em UTF-8, letras acentuadas podem ocupar mais de um byte, portanto a soma dos bytes não equivale necessariamente a um único código ASCII por caractere.

### 14.3 Estrutura de encadeamento

```c
typedef struct No
{
    int chave;
    struct No *proximo;
} No;

#define M 11
No *tabela[M];
```

Cada posição da tabela é um ponteiro para o primeiro nó da lista daquele índice.

Uma inserção simples no início da lista pode seguir esta lógica:

```c
size_t indice = hashInteiro(chave, M);
novo->proximo = tabela[indice];
tabela[indice] = novo;
```

É necessário alocar `novo` antes da inserção e verificar se a alocação foi bem-sucedida.

### 14.4 Inserção com rehash linear

Exemplo de vetor para chaves inteiras, utilizando um campo `ocupado` para distinguir posições vazias:

```c
#include <stdbool.h>
#include <stddef.h>

typedef struct
{
    int chave;
    bool ocupado;
} Entrada;

bool inserirHash(Entrada tabela[], size_t M, int chave)
{
    if (M == 0)
        return false;

    size_t inicial = (size_t)chave % M;

    for (size_t i = 0; i < M; i++)
    {
        size_t posicao = (inicial + i) % M;

        if (!tabela[posicao].ocupado)
        {
            tabela[posicao].chave = chave;
            tabela[posicao].ocupado = true;
            return true;
        }
    }

    /* Nenhuma posição livre foi encontrada. */
    return false;
}
```

A expressão:

```c
(inicial + i) % M
```

representa o rehash linear: cada colisão faz o algoritmo testar a próxima posição, com retorno ao início do vetor quando necessário.

Antes de utilizar a função, todas as posições devem ser inicializadas com `ocupado = false`.

### 14.5 Busca com rehash linear

```c
#include <stddef.h>

int buscarHash(const Entrada tabela[], size_t M, int chave)
{
    if (M == 0)
        return -1;

    size_t inicial = (size_t)chave % M;

    for (size_t i = 0; i < M; i++)
    {
        size_t posicao = (inicial + i) % M;

        if (!tabela[posicao].ocupado)
            return -1;

        if (tabela[posicao].chave == chave)
            return (int)posicao;
    }

    return -1;
}
```

O retorno `-1` representa que a chave não foi encontrada. Este exemplo considera uma tabela sem operação de remoção. Em uma implementação que permita remover elementos em endereçamento aberto, é preciso tratar a remoção com cuidado para não interromper incorretamente uma sequência de busca.

---

## 15. Erros e cuidados comuns

1. **Esquecer o módulo:** sem `% M`, o índice calculado pode ultrapassar o limite do vetor.
2. **Usar o tamanho errado:** se a tabela possui `M` posições, os índices válidos vão de `0` até `M - 1`.
3. **Ignorar colisões:** duas chaves podem gerar o mesmo índice; é necessário encadeamento ou endereçamento aberto.
4. **Não percorrer a sequência correta na busca:** com rehash linear, a busca deve seguir a mesma regra usada na inserção.
5. **Não verificar se a tabela está cheia:** no endereçamento aberto, a inserção falha se todas as posições estiverem ocupadas.
6. **Confundir código hash com registro:** a função calcula a posição; a tabela armazena a chave e o valor/registro associado.
7. **Supor que uma tabela hash mantém os dados ordenados:** a distribuição por hash não preserva ordem alfabética ou numérica. Se for necessário exibir em ordem, será preciso ordenar os dados ou utilizar outra estrutura apropriada.
8. **Achar que escolher um número primo elimina colisões:** essa escolha pode ajudar no espalhamento de funções baseadas em módulo, mas não garante ausência de colisões.

---

## 16. Exercícios propostos na aula

Os exercícios abaixo seguem os enunciados dos slides finais.

### Exercício 1 — Cálculo direto de hash e módulo

Dada uma tabela hash de tamanho `M = 7`, com índices de `0` a `6`, use:

\[
h(k) = k \bmod 7
\]

Calcule o índice inicial para cada chave:

```text
K = {14, 25, 37, 42, 50, 63, 19}
```

### Exercício 2 — Hash com listas simplesmente encadeadas

Considere uma tabela hash de tamanho `M = 5`, com vetor de ponteiros para listas simplesmente encadeadas. Use:

\[
h(k) = k \bmod 5
\]

Desenhe a estrutura final depois de inserir, nesta ordem:

```text
12, 7, 22, 5, 17, 3, 27, 123, 21, 45
```

### Exercício 3 — Endereçamento aberto com rehash linear

Considere uma tabela vazia de tamanho `M = 11`. Utilize:

\[
h(k) = k \bmod 11
\]

E o rehash linear:

\[
rh(i) = (i + 1) \bmod 11
\]

Apresente o estado final do vetor após inserir, em ordem, os caracteres da palavra:

```text
ESTRUTURAS
```

Use os códigos ASCII dos caracteres.

### Exercício 4 — Número de comparações

Com base no resultado do exercício 3, determine quantas comparações de memória são necessárias para encontrar os caracteres `T` e `D` na tabela.

### Exercício 5A — Hash de nomes com endereçamento aberto

Com base na lista de nomes do slide 29:

- Implemente uma tabela hash para 50 nomes de pessoas.
- Utilize tamanho `M = 53`.
- Implemente uma função de busca que receba um nome e retorne sua posição ou informe `Não Encontrado!`.
- Conte o número de testes/comparações realizados durante as buscas.

### Exercício 5B — Hash de nomes com encadeamento

Utilizando a mesma proposta de nomes:

- Implemente uma tabela hash com listas simplesmente encadeadas (LSE).
- Utilize tamanho `M = 11`.
- Implemente uma função de busca que localize o nome ou informe `Não Encontrado!`.
- Conte o número de testes/comparações.
- Compare o resultado com a implementação de endereçamento aberto.

---

## 17. Resumo para revisão

| Conceito | Ideia principal |
|---|---|
| Tabela Hash | Estrutura que associa chaves a registros por meio de índices calculados. |
| Hashing | Técnica de dispersão/cálculo de endereço. |
| Função hash | Transforma uma chave em um índice. |
| Módulo (`%`) | Obtém o resto da divisão e ajuda a limitar o índice ao tamanho da tabela. |
| Colisão | Duas ou mais chaves diferentes geram o mesmo índice. |
| Hashing perfeito | Para o conjunto considerado, chaves distintas geram índices distintos. |
| Hashing imperfeito | Pode haver colisões. |
| Encadeamento | Cada índice aponta para uma lista de elementos colidentes. |
| Endereçamento aberto | Elementos colidentes procuram outra posição dentro do vetor. |
| Rehash linear | Percorre posições seguintes até encontrar uma posição adequada. |
| Fator de carga | `α = N / M`, relação entre elementos e tamanho da tabela. |
| Caso médio/ideal | `θ(1)` para busca, inserção e remoção, conforme a aula. |
| Pior caso | `θ(N)` quando há concentração de colisões. |

### O que você precisa saber explicar

- Por que uma tabela hash pode ser mais rápida que uma busca sequencial.
- Como uma chave é transformada em índice.
- Como calcular `k % M`.
- O que é uma colisão e por que ela acontece.
- A diferença entre encadeamento e endereçamento aberto.
- Como o rehash linear encontra outra posição.
- Como calcular e interpretar o fator de carga.
- Por que uma tabela hash pode apresentar `θ(1)` no caso médio e `θ(N)` no pior caso.

---

## 18. Glossário

| Termo | Definição |
|---|---|
| Hash | Código ou resultado produzido pelo cálculo aplicado à chave. |
| Hashing | Processo de mapear chaves para posições de uma tabela. |
| Hash code | Valor calculado pela função hash. |
| Chave | Identificador utilizado para localizar um registro. |
| Colisão | Ocorrência em que chaves diferentes geram o mesmo índice. |
| Encadeamento | Resolução de colisões usando listas ligadas a cada índice. |
| Endereçamento aberto | Resolução de colisões procurando outra posição no próprio vetor. |
| Rehash | Reaplicação da regra de cálculo para encontrar outra posição. |
| Rehash linear | Deslocamento sequencial de uma posição por vez. |
| Fator de carga | Proporção entre o número de elementos e o tamanho da tabela. |
| ASCII | Codificação usada no exemplo da aula para associar números aos caracteres. |
| LSE | Lista simplesmente encadeada. |
| LDE | Lista duplamente encadeada. |

---

**Fim do resumo — Tabelas Hash (Estrutura de Dados).**
