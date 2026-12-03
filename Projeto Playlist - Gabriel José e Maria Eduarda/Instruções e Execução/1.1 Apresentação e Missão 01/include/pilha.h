#ifndef PILHA_H
#define PILHA_H

typedef struct pilha t_pilha;

/* Cria pilha LIFO vazia. Retorna ponteiro valido ou NULL em falha de alocacao. */
t_pilha *pilha_criar(void);
/* Empilha carga no topo (sem copia). Retorna 1 no sucesso ou 0 se pilha==NULL/erro. */
int pilha_empilhar(t_pilha *pilha, void *carga);
/* Remove e retorna carga do topo sem libera-la; NULL se vazia ou pilha==NULL. */
void *pilha_desempilhar(t_pilha *pilha);
/* Consulta carga do topo sem remover; retorna NULL se vazia ou pilha==NULL. */
void *pilha_topo(const t_pilha *pilha);
/* Libera pilha e nos; libera cargas apenas se destruir_carga != NULL. Aceita NULL. */
void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *));

#endif
