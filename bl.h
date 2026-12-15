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

// Estruturas Tabelas
struct table {
	int index;          
	int *p;             
	struct table *next; 
};


struct list_tables {
	unsigned int quantidade; 
	struct table *first;     
	struct table *aux;       
};

//Funções Utilitárias
int potencia(int n);
int bl_numbers_lines(struct list_tables *l);

//Operadores Lógicos para as Tabelas Verdades
//Todos recebem a mesma entrada tirando negação, mas em geral
//Entra 0 e 1 e sai 0 ou 1
int negation(int x);
int bl_conjunction(int x, int y);
int bl_disjunction(int x, int y);
int implication(int x, int y);
int bl_biconditional(int x, int y);

//Criação de tabel
void bl_create_tables(struct list_tables *l, int quantidade_tabelas);

//Armazenamento e operações com tabelas
struct table *bl_find_table(struct list_tables *l, int index);
void insert_tabela(struct list_tables *l, struct table *t);
void bl_stored_table(struct table *t, struct list_tables *l, int tamanho);
struct table *bl_negate_column(struct list_tables *l, int c, int numero_linhas);
struct table *bl_relation_tables(struct list_tables *l, int c1, int c2,
                                 int (*f)(int, int), int quantidade_linhas);

//Liberação de Memória
void bl_free_table_list(struct list_tables *l);

//Exibição e Comparação das tabelas
void bl_print_table(int *t, int tamanho);
void bl_print_table_list(struct list_tables *l, int numero_linhas);
void bl_compare_tables(struct list_tables *l, int tamanho);
void bl_compare_tables_choice(struct list_tables *l2, int c1, int c2,
                              int numbers_lines);


#endif 
