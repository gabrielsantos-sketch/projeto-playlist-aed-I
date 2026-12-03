#ifndef FILA_H
#define FILA_H

typedef struct fila t_fila;

/* Cria fila FIFO vazia. Retorna ponteiro valido ou NULL em falha de alocacao. */
t_fila *fila_criar(void);
/* Insere carga no fim da fila (sem copia). Retorna 1 ou 0 se fila==NULL/erro. */
int fila_enfileirar(t_fila *fila, void *carga);
/* Remove e retorna carga da frente sem libera-la; NULL se vazia ou fila==NULL. */
void *fila_desenfileirar(t_fila *fila);
/* Consulta carga da frente sem remover; retorna NULL se vazia ou fila==NULL. */
void *fila_frente(const t_fila *fila);
/* Libera fila e nos; libera cargas apenas se destruir_carga != NULL. Aceita NULL. */
void fila_destruir(t_fila *fila, void (*destruir_carga)(void *));

#endif
