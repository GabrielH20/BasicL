# BasicLogic

Biblioteca em C para montar **tabelas-verdade** e verificar equivalências lógicas. Cada coluna da tabela é um vetor de 0s e 1s, e as colunas ficam encadeadas em uma lista. A biblioteca gera as colunas das variáveis, aplica operadores lógicos entre elas, guarda resultados intermediários e compara colunas linha a linha.

> 📖 **Documentação completa (Doxygen):** <https://gabrielh20.github.io/BasicLogic/>
>
> Este README é um resumo da documentação gerada pelo Doxygen a partir dos comentários de [`bl.h`](bl.h).

Convenção: `1` é verdadeiro e `0` é falso.

## Estrutura do repositório

| Caminho         | Descrição                                                          |
|-----------------|--------------------------------------------------------------------|
| `bl.h`          | Header da biblioteca: structs e protótipos documentados com Doxygen |
| `bl.c`          | Implementação da biblioteca                                        |
| `main.c`        | Exemplo completo de uso                                            |
| `Doxyfile`      | Configuração do Doxygen                                            |
| `mainpage.dox`  | Página inicial da documentação                                     |
| `docs/`         | Documentação HTML gerada (`docs/index.html`)                       |

## Compilação e execução

```
gcc -c bl.c -o bl.o
gcc main.c bl.o -o programa
```

Execute com `./programa` (Linux/macOS) ou `programa.exe` (Windows).

Para usar a biblioteca em outro projeto, inclua `#include "bl.h"` e linke com o `bl.o`.

## Documentação

A documentação é gerada pelo Doxygen a partir dos comentários do código e fica versionada na pasta `docs/`.

**Ver online:** com o GitHub Pages ativo, a documentação fica em <https://gabrielh20.github.io/BasicLogic/>.

**Ver localmente:** baixe o repositório e abra o arquivo `docs/index.html` no navegador.

**Regenerar** (depois de alterar os comentários do código), com o [Doxygen](https://www.doxygen.nl/download.html) instalado:

```
doxygen Doxyfile
```

O HTML é gravado em `docs/`.

### Estruturas

| Estrutura            | Descrição                                                                 |
|----------------------|---------------------------------------------------------------------------|
| `struct table`       | Uma coluna da tabela-verdade: `index`, vetor de valores `p` e `next`      |
| `struct list_tables` | Lista de colunas: `quantidade`, `first` e a tabela auxiliar `aux`         |

### Funções

| Grupo | Função | Descrição |
|-------|--------|-----------|
| Utilitários | `potencia(n)` | Calcula 2 elevado a `n` |
| | `bl_numbers_lines(l)` | Número de linhas da tabela-verdade (2^`l->quantidade`) |
| Operadores lógicos | `negation(x)` | Negação (NOT) |
| | `bl_conjunction(x, y)` | Conjunção (E) |
| | `bl_disjunction(x, y)` | Disjunção (OU) |
| | `implication(x, y)` | Implicação (x → y) |
| | `bl_biconditional(x, y)` | Bicondicional (x ↔ y) |
| Gerenciamento da lista | `bl_create_tables(l, n)` | Cria as colunas de todas as combinações para `n` variáveis e a tabela auxiliar |
| | `bl_find_table(l, index)` | Procura uma coluna pelo índice (`NULL` se não existir) |
| | `insert_tabela(l, t)` | Insere uma coluna no final da lista |
| | `bl_free_table_list(l)` | Libera a tabela auxiliar e todas as colunas |
| Operações sobre tabelas | `bl_relation_tables(l, c1, c2, f, linhas)` | Aplica o operador `f` entre duas colunas; resultado em `l->aux` |
| | `bl_negate_column(l, c, linhas)` | Nega uma coluna; resultado em `l->aux` |
| | `bl_stored_table(t, l, tamanho)` | Copia uma tabela para o final de uma lista |
| Impressão e comparação | `bl_print_table(t, tamanho)` | Imprime um vetor, um valor por linha |
| | `bl_print_table_list(l, linhas)` | Imprime todas as colunas lado a lado |
| | `bl_compare_tables(l, tamanho)` | Compara todas as colunas, linha a linha |
| | `bl_compare_tables_choice(l, c1, c2, linhas)` | Compara duas colunas escolhidas |

Parâmetros, valores de retorno e avisos de cada função estão na [documentação completa](https://gabrielh20.github.io/BasicLogic/bl_8h.html).

## Como as colunas são geradas

Para 2 variáveis, `bl_create_tables(l, 2)` produz:

| linha | índice 0 | índice 1 |
|-------|----------|----------|
| 0     | 1        | 1        |
| 1     | 1        | 0        |
| 2     | 0        | 1        |
| 3     | 0        | 0        |

## Fluxo de uso

1. Crie as colunas das variáveis com `bl_create_tables()`.
2. Obtenha o número de linhas com `bl_numbers_lines()`.
3. Aplique operadores com `bl_relation_tables()` ou `bl_negate_column()`. O resultado fica na tabela auxiliar.
4. Guarde cada resultado intermediário em uma segunda lista com `bl_stored_table()`.
5. Imprima ou compare com `bl_print_table_list()`, `bl_compare_tables()` e `bl_compare_tables_choice()`.
6. Libere a memória com `bl_free_table_list()`.

## Exemplo

```c
#include <stdlib.h>
#include "bl.h"

int main(void){
	struct list_tables *l  = malloc(sizeof(struct list_tables));
	struct list_tables *l2 = malloc(sizeof(struct list_tables));
	l->first  = NULL;
	l2->first = NULL;

	bl_create_tables(l, 3);              // variáveis A, B, C (índices 0, 1, 2)
	int linhas = bl_numbers_lines(l);    // 8 linhas

	l2->aux = malloc(sizeof(struct table));
	l2->aux->p = malloc(linhas * sizeof(int));

	struct table *r = bl_relation_tables(l, 0, 1, implication, linhas); // A -> B
	bl_stored_table(r, l2, linhas);                                     // guarda em l2

	bl_print_table_list(l2, linhas);

	bl_free_table_list(l);
	bl_free_table_list(l2);
	free(l);
	free(l2);
	return 0;
}
```

O programa completo, que verifica `((A → B) E (¬B OU C)) ↔ (A E ¬C)`, está em [`main.c`](main.c).

## Cuidados

- Inicialize `first` com `NULL` em toda lista alocada com `malloc`.
- O resultado de `bl_relation_tables()` e `bl_negate_column()` fica em `aux` e é sobrescrito pela operação seguinte. Use `bl_stored_table()` para guardá-lo.
- Os índices passados às funções precisam existir na lista. Um índice inexistente causa acesso a ponteiro nulo.
- `bl_free_table_list()` não libera a struct `list_tables` em si: chame `free(l)` depois.

## Autor

[GabrielH20](https://github.com/GabrielH20)
