#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

struct lse {
    t_elem *inicio;
    int tamanho;
};

t_lse *lse_criar(void) {
    return (t_lse *)calloc(1, sizeof(t_lse));
}

int lse_tamanho(const t_lse *l) {
    return l ? l->tamanho : 0;
}

void *lse_primeiro(const t_lse *l) {
    return (l && l->inicio) ? l->inicio->carga : NULL;
}

int lse_inserir_inicio(t_lse *l, void *c) {
    if (l == NULL) return 0;

    t_elem *novo = (t_elem *)malloc(sizeof(t_elem));
    if (novo == NULL) return 0;

    novo->carga = c;
    novo->prox = l->inicio;
    l->inicio = novo;
    l->tamanho++;
    return 1;
}

void lse_percorrer(const t_lse *l, t_visitar cb_visitar) {
    if (l == NULL || cb_visitar == NULL) return;

    t_elem *atual = l->inicio;
    while (atual != NULL) {
        cb_visitar(atual->carga);
        atual = atual->prox;
    }
}

void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (l == NULL) return;

    t_elem *atual = l->inicio;
    while (atual != NULL) {
        t_elem *proximo = atual->prox;
        if (destruir != NULL && atual->carga != NULL) {
            destruir(atual->carga);
        }
        free(atual);
        atual = proximo;
    }
    free(l);
}

int lse_inserir_fim(t_lse *l, void *c) { (void)l; (void)c; return 0; }
void *lse_remover_inicio(t_lse *l) { (void)l; return NULL; }
void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) { (void)l; (void)ch; (void)cmp; return NULL; }
void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) { (void)l; (void)ch; (void)cmp; return NULL; }
int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) { (void)l; (void)c; (void)cmp; return 0; }
