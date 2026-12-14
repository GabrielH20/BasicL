/**
 * @file bl.c
 * @brief Implementação da biblioteca de lógica booleana (veja bl.h).
 */

#include <stdio.h>
#include <stdlib.h>
#include "bl.h"

int potencia(int n){
	int quantidade_linhas = 1;
	for (int i = 1; i<=n;i++){
		quantidade_linhas *= 2;
	}
	return quantidade_linhas;
}

int bl_numbers_lines(struct list_tables * l){
	return potencia(l->quantidade);
}

void bl_print_table(int *t, int tamanho){
	for (int i=0;i<tamanho;i++){
		printf("%d\n",t[i]);
	}
	printf("---------\n");
}

int negation(int x){
	if (x==0){
		return 1;
	} else {
		return 0;
	}
}

int bl_conjunction(int x, int y){
	if (x==1 && y==1){
		return 1;
	} else {
		return 0;
	}
}

int bl_disjunction(int x, int y){
	if (x==1 || y==1){
		return 1;
	} else {
		return 0;
	}
}

int implication(int x, int y){
	if (x==1 && y==0){
		return 0;
	} else {
		return 1;
	}
}

int bl_biconditional(int x, int y){
	if (x==y){
		return 1;
	} else{
		return 0;
	}
}

struct table * bl_find_table(struct list_tables * l , int index){
	struct table * p = l->first;
	for (unsigned int i=0;i<l->quantidade;i++){
		if (p->index==index){
			return p;
		}
		p = p->next;
	}
	return NULL;
}

void bl_print_table_list(struct list_tables * l,int numero_linhas){
	int quantidade = l->quantidade;

	for (int i=0;i!=numero_linhas;i++){
		struct table * t = l->first;
		for (int j=0;j!=quantidade;j++){
			printf("%d ",t->p[i]);
			t = t->next;
		}
		printf("\n");
	}
}

void insert_tabela(struct list_tables * l, struct table * t){
	struct table *p = l->first;
	if (l->first==NULL){
		l->first = t;
		l->quantidade = 1;
		return ;
	} else {
		while (p!=NULL){
			if (p->next==NULL){
				p->next = t;
				l->quantidade += 1;
				return ;
			} else {
				p = p->next;
			}
		}
	}
}

void bl_create_tables(struct list_tables * l, int quantidade_tabelas){
	int size_table = potencia(quantidade_tabelas);
	l->aux = malloc(sizeof(struct table));
	l->aux->p = malloc(size_table * sizeof(int));
	l->aux->index = -1;
	int loop = 1;
	for (int i = 0; i<quantidade_tabelas;i++){
		struct table * t = malloc(sizeof(struct table));
		t->p = malloc(size_table * sizeof(int));
		t->next = NULL;
		int insert = size_table/(potencia(loop));
		int contador = 0;
		int elemento = 1;
		t->index = i;

		for (int j = 0;j<size_table;j++){
			t->p[j] = elemento;
			contador++;

			if (contador==insert){
				if (elemento == 0){
					elemento = 1;
					contador = 0;
				} else {
					elemento = 0;
					contador = 0;
				}
			}
		}
		loop++;

		insert_tabela(l,t);
	}
}

struct table * bl_relation_tables(struct list_tables *l, int c1, int c2,int (*f)(int,int), int quantidade_linhas){
	struct table * q = l->aux;
	struct table * t1;
	struct table * t2;
	if (c1==-1){
		t1 = l->aux;
	} else {
		t1 = bl_find_table(l,c1);
	}

	if (c2==-1){
		t2 = l->aux;
	} else {
		t2 = bl_find_table(l,c2);
	}

	for (int i=0;i<quantidade_linhas;i++){
		q->p[i] = f(t1->p[i],t2->p[i]);
	}
	bl_print_table(q->p,quantidade_linhas);
	return q;
}

void bl_compare_tables(struct list_tables * l, int tamanho){

	printf("TAMANHO: %d QUANTIDADE: %d\n",tamanho,l->quantidade);

	for (int i = 0;i<tamanho;i++){
		struct table * t = l->first;
		int condicao = 0;
		int guardar_estado = 0;
		int quebra = 1;
		for (unsigned int j=0;j<l->quantidade;j++){
			if (j==0){
				guardar_estado = t->p[i];
			}
			printf("%d " , t->p[i]);
			if (t->p[i]==guardar_estado){
				condicao=1;
			}  else {
				quebra = 0;
				condicao=0;
			}
			if (t->next!=NULL)
				t = t->next;
		}
		if (condicao==1 && quebra ==1){
			printf(" IGUAL\n");
		} else {
			printf("DIFERENTE\n");
		}
	}
}

void bl_compare_tables_choice(struct list_tables *l2, int c1, int c2, int numbers_lines){
	struct table *t1 = bl_find_table(l2, c1);
	struct table *t2 = bl_find_table(l2, c2);

	for (int i = 0; i < numbers_lines; i++) {
		int condicao = 1;
		int quebra = 0;

		printf("%d %d ", t1->p[i], t2->p[i]);

		if (t1->p[i] != t2->p[i]) {
			condicao = 0;
			quebra = 1;
		}

		if (condicao == 1 && quebra == 0) {
			printf("IGUAL\n");
		} else {
			printf("DIFERENTE\n");
		}
	}
}

void bl_stored_table(struct table * t, struct list_tables * l,int tamanho){
	struct table * p = malloc(sizeof(struct table));
	p->p = malloc(tamanho * sizeof(int));
	p->next = NULL;
	p->index = l->quantidade;
	for (int i = 0; i<tamanho;i++){
		p->p[i] = t->p[i];
	}

	insert_tabela(l,p);
}

struct table * bl_negate_column(struct list_tables * l, int c, int numero_linhas){
	struct table * t = l->aux;
	struct table * c1 = bl_find_table(l,c);
	for (int i = 0;i<numero_linhas;i++){
		t->p[i] = negation(c1->p[i]);
	}
	return t;
}

void bl_free_table_list(struct list_tables * l){
	struct table * t1 = l->first;
	struct table * t2;
	if (l->aux!=NULL){
		free(l->aux->p);
		free(l->aux);
	}
	while (t1!=NULL){
		free(t1->p);
		t2 = t1->next;
		free(t1);
		t1 = t2;
	}
	printf("MEMÓRIA LIBERADA\n");
}
