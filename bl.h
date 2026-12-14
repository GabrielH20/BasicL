/**
 * @file bl.h
 * @brief Biblioteca de lógica booleana baseada em tabelas-verdade.
 *
 * Cada coluna da tabela-verdade é um vetor de 0s e 1s (struct #table) e as
 * colunas ficam encadeadas em uma lista (struct #list_tables). Convenção:
 * `1` é verdadeiro e `0` é falso.
 */

#ifndef BL_H
#define BL_H

/**
 * @brief Uma coluna da tabela-verdade.
 */
struct table {
	int index;          /**< Identificador da coluna na lista (`-1` para a tabela auxiliar). */
	int *p;             /**< Vetor de 0s e 1s, com uma posição por linha da tabela-verdade. */
	struct table *next; /**< Próxima coluna da lista, ou `NULL` se for a última. */
};

/**
 * @brief Lista encadeada de colunas (tabelas) de uma tabela-verdade.
 *
 * @warning Ao alocar a lista com `malloc`, inicialize `first` com `NULL`
 * antes de usá-la.
 */
struct list_tables {
	unsigned int quantidade; /**< Número de colunas atualmente na lista. */
	struct table *first;     /**< Primeira coluna da lista, ou `NULL` se vazia. */
	struct table *aux;       /**< Tabela auxiliar que recebe o resultado das operações. */
};

/** @name Utilitários
 *  @{ */

/**
 * @brief Calcula 2 elevado a `n`.
 *
 * Usada para obter o número de linhas de uma tabela-verdade com `n` variáveis.
 *
 * @param n Expoente (número de variáveis).
 * @return 2^n. Retorna 1 se `n` for 0 ou negativo.
 */
int potencia(int n);

/**
 * @brief Retorna o número de linhas da tabela-verdade da lista.
 *
 * @param l Lista criada com bl_create_tables().
 * @return 2^(`l->quantidade`).
 */
int bl_numbers_lines(struct list_tables *l);

/** @} */

/** @name Operadores lógicos
 *  Funções com a assinatura `int f(int, int)` podem ser passadas a
 *  bl_relation_tables(). Os valores esperados são 0 ou 1.
 *  @{ */

/**
 * @brief Negação (NÃO).
 *
 * @param x Valor lógico (0 ou 1).
 * @return 1 se `x` for 0; caso contrário, 0.
 */
int negation(int x);

/**
 * @brief Conjunção (E).
 *
 * @param x Primeiro operando.
 * @param y Segundo operando.
 * @return 1 somente se `x` e `y` forem ambos 1; caso contrário, 0.
 */
int bl_conjunction(int x, int y);

/**
 * @brief Disjunção (OU).
 *
 * @param x Primeiro operando.
 * @param y Segundo operando.
 * @return 1 se `x` ou `y` for 1; caso contrário, 0.
 */
int bl_disjunction(int x, int y);

/**
 * @brief Implicação (`x -> y`).
 *
 * @param x Antecedente.
 * @param y Consequente.
 * @return 0 somente quando `x` é 1 e `y` é 0; caso contrário, 1.
 */
int implication(int x, int y);

/**
 * @brief Bicondicional (`x <-> y`).
 *
 * @param x Primeiro operando.
 * @param y Segundo operando.
 * @return 1 se `x` e `y` forem iguais; caso contrário, 0.
 */
int bl_biconditional(int x, int y);

/** @} */

/** @name Gerenciamento da lista de tabelas
 *  @{ */

/**
 * @brief Procura uma coluna pelo índice.
 *
 * @param l     Lista onde procurar.
 * @param index Índice da coluna desejada.
 * @return Ponteiro para a coluna, ou `NULL` se não existir na lista.
 *
 * @note A tabela auxiliar (`aux`) não faz parte da lista e não é encontrada.
 */
struct table *bl_find_table(struct list_tables *l, int index);

/**
 * @brief Insere uma coluna no final da lista.
 *
 * Incrementa `l->quantidade`. Se a lista estiver vazia, `t` passa a ser a
 * primeira coluna.
 *
 * @param l Lista que receberá a coluna.
 * @param t Coluna já alocada, com `t->next` igual a `NULL`.
 */
void insert_tabela(struct list_tables *l, struct table *t);

/**
 * @brief Cria as colunas das variáveis e a tabela auxiliar.
 *
 * Gera `quantidade_tabelas` colunas de 2^n linhas, com índices 0, 1, 2, ...
 * A primeira coluna tem a primeira metade das linhas em 1 e a segunda em 0;
 * cada coluna seguinte alterna em blocos com metade do tamanho da anterior.
 * Também aloca `l->aux` (índice -1) com o mesmo número de linhas.
 *
 * @param l                 Lista com `first` inicializado como `NULL`.
 * @param quantidade_tabelas Número de variáveis (colunas) a gerar.
 */
void bl_create_tables(struct list_tables *l, int quantidade_tabelas);

/**
 * @brief Libera as colunas da lista e a tabela auxiliar.
 *
 * Imprime `MEMÓRIA LIBERADA` ao terminar.
 *
 * @param l Lista a liberar.
 * @warning A própria struct #list_tables não é liberada; chame `free(l)`
 * depois, se ela foi alocada com `malloc`.
 */
void bl_free_table_list(struct list_tables *l);

/** @} */

/** @name Operações sobre tabelas
 *  @{ */

/**
 * @brief Aplica um operador binário a duas colunas, linha a linha.
 *
 * O resultado é gravado em `l->aux` (e impresso na tela por
 * bl_print_table()), sobrescrevendo o resultado anterior. Use
 * bl_stored_table() para guardá-lo.
 *
 * @param l                Lista que contém as colunas.
 * @param c1               Índice da primeira coluna (`-1` usa `l->aux`).
 * @param c2               Índice da segunda coluna (`-1` usa `l->aux`).
 * @param f                Operador lógico, por exemplo bl_conjunction().
 * @param quantidade_linhas Número de linhas da tabela-verdade.
 * @return Ponteiro para `l->aux` com o resultado.
 *
 * @warning Se algum índice não existir na lista, ocorre acesso a ponteiro nulo.
 */
struct table *bl_relation_tables(struct list_tables *l, int c1, int c2,
                                 int (*f)(int, int), int quantidade_linhas);

/**
 * @brief Nega uma coluna, linha a linha.
 *
 * O resultado é gravado em `l->aux`, sobrescrevendo o resultado anterior.
 *
 * @param l            Lista que contém a coluna.
 * @param c            Índice da coluna a negar.
 * @param numero_linhas Número de linhas da tabela-verdade.
 * @return Ponteiro para `l->aux` com o resultado.
 *
 * @warning Se o índice não existir na lista, ocorre acesso a ponteiro nulo.
 */
struct table *bl_negate_column(struct list_tables *l, int c, int numero_linhas);

/**
 * @brief Copia uma tabela para o final de uma lista.
 *
 * Aloca uma nova coluna com o conteúdo de `t` e a insere em `l`. O índice da
 * nova coluna é o valor de `l->quantidade` antes da inserção.
 *
 * @param t       Tabela a copiar (por exemplo, o resultado em `aux`).
 * @param l       Lista de destino.
 * @param tamanho Número de linhas a copiar.
 */
void bl_stored_table(struct table *t, struct list_tables *l, int tamanho);

/** @} */

/** @name Impressão e comparação
 *  @{ */

/**
 * @brief Imprime uma coluna, um valor por linha, seguida de um separador.
 *
 * @param t       Vetor de 0s e 1s.
 * @param tamanho Número de elementos a imprimir.
 */
void bl_print_table(int *t, int tamanho);

/**
 * @brief Imprime todas as colunas da lista lado a lado.
 *
 * Cada linha da saída corresponde a uma linha da tabela-verdade.
 *
 * @param l            Lista a imprimir.
 * @param numero_linhas Número de linhas da tabela-verdade.
 */
void bl_print_table_list(struct list_tables *l, int numero_linhas);

/**
 * @brief Compara todas as colunas da lista em cada linha.
 *
 * Imprime os valores da linha e `IGUAL` se todas as colunas tiverem o mesmo
 * valor naquela linha, ou `DIFERENTE` caso contrário. Imprime antes uma
 * linha com o tamanho e a quantidade de colunas.
 *
 * @param l       Lista a comparar.
 * @param tamanho Número de linhas da tabela-verdade.
 */
void bl_compare_tables(struct list_tables *l, int tamanho);

/**
 * @brief Compara duas colunas escolhidas, linha a linha.
 *
 * Imprime os dois valores da linha e `IGUAL` ou `DIFERENTE`. Útil para
 * verificar equivalência lógica entre duas expressões.
 *
 * @param l2           Lista que contém as colunas.
 * @param c1           Índice da primeira coluna.
 * @param c2           Índice da segunda coluna.
 * @param numbers_lines Número de linhas da tabela-verdade.
 *
 * @warning Se algum índice não existir na lista, ocorre acesso a ponteiro nulo.
 */
void bl_compare_tables_choice(struct list_tables *l2, int c1, int c2,
                              int numbers_lines);

/** @} */

#endif /* BL_H */
