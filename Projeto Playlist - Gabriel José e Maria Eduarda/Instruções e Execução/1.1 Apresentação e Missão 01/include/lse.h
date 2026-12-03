#ifndef LSE_H
#define LSE_H

/* Representacao opaca: t_elem e campos de t_lse ficam privados em lse.c. */
typedef struct lse t_lse;
typedef int (*t_comparador)(const void *carga, const void *chave);
typedef void (*t_visitar)(void *carga);

/* Cria lista vazia. Retorna ponteiro valido ou NULL em falha de alocacao. */
t_lse *lse_criar(void);
/* Retorna quantidade de elementos na lista, ou 0 se lista == NULL. */
int lse_tamanho(const t_lse *lista);
/* Retorna carga do primeiro no sem remover, ou NULL se vazia/lista == NULL. */
void *lse_primeiro(const t_lse *lista);
/* Insere carga no inicio (sem copia). Retorna 1 no sucesso ou 0 em erro. */
int lse_inserir_inicio(t_lse *lista, void *carga);
/* Insere carga no fim em O(1) (sem copia). Retorna 1 no sucesso ou 0 em erro. */
int lse_inserir_fim(t_lse *lista, void *carga);
/* Remove e retorna carga do inicio sem libera-la; NULL se vazia/lista == NULL. */
void *lse_remover_inicio(t_lse *lista);
/* Busca 1a carga com comparar(carga, chave)==0; retorna carga ou NULL. */
void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar);
/* Remove 1o no com comparar(carga, chave)==0 e devolve carga sem libera-la. */
void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar);
/* Insere carga mantendo ordem (empates apos iguais). Retorna 1 ou 0 em erro. */
int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar);
/* Libera todos os nos e a lista; libera cargas apenas se destruir_carga!=NULL. */
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));
/* Percorre lista do inicio ao fim aplicando cb_visitar em cada carga. */
void lse_percorrer(const t_lse *lista, t_visitar cb_visitar);

#endif
