/**
 * @file main.c
 * @brief Exemplo completo de uso da biblioteca BasicLogic.
 *
 * Verifica a equivalência lógica entre
 * `(A -> B) E (NÃO B OU C)` e `A E NÃO C` com 3 variáveis (8 linhas),
 * guardando cada passo intermediário em uma segunda lista.
 *
 * @example main.c
 * Mostra o fluxo completo: criar as variáveis, aplicar operadores, guardar
 * resultados, imprimir, comparar e liberar a memória.
 */

#include <stdio.h>
#include <stdlib.h>
#include "bl.h"

int main(void){

	struct list_tables * l = malloc(sizeof(struct list_tables));
	struct list_tables * l2 = malloc(sizeof(struct list_tables));
	l->first = NULL;
	l2->first = NULL;
	bl_create_tables(l,3);

	int l_p = bl_numbers_lines(l);

	l2->aux = malloc(sizeof(struct table));
	l2->aux->p = malloc(l_p * sizeof(int));

	// 1. A -> B index:0
	struct table *op1 =
		bl_relation_tables(l, 0, 1, implication, l_p);
	bl_stored_table(op1, l2, l_p);

	// 2. Negacao de B
	struct table *op2 =
		bl_negate_column(l, 1, l_p);
	bl_stored_table(op2, l2, l_p);

	// 3. Copiar C para l2
	struct table *op3 =
		bl_find_table(l, 2);
	bl_stored_table(op3, l2, l_p);

	// 4. Negacao de B OU C index:3
	struct table *op4 =
		bl_relation_tables(l2, 1, 2, bl_disjunction, l_p);
	bl_stored_table(op4, l2, l_p);

	// 5. (A -> B) E (Negacao de B OU C)
	struct table *op5 =
		bl_relation_tables(l2, 0, 3, bl_conjunction, l_p);
	bl_stored_table(op5, l2, l_p);

	// 6. Negacao de C
	struct table *op6 =
		bl_negate_column(l, 2, l_p);
	bl_stored_table(op6, l2, l_p);

	// 7. Copiar A para l2
	struct table *op7 =
		bl_find_table(l, 0);
	bl_stored_table(op7, l2, l_p);

	// 8. A E Negacao de C
	struct table *op8 =
		bl_relation_tables(l2, 6, 5, bl_conjunction, l_p);
	bl_stored_table(op8, l2, l_p);

	// 9. Resultado final
	printf("RESULTADO FINAL:\n");

	struct table *resultado =
		bl_relation_tables(l2, 4, 7, bl_biconditional, l_p);

	bl_stored_table(resultado, l2, l_p);

	bl_print_table_list(l2,l_p);

	bl_compare_tables(l2,l_p);
	bl_compare_tables_choice(l2,0,3,l_p);

	bl_free_table_list(l);
	bl_free_table_list(l2);

	return 0;
}
