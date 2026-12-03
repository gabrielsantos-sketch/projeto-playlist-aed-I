#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

struct lse {
    t_elem *inicio;
    t_elem *fim;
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
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) return 0;
    novo->carga = c;
    novo->prox = l->inicio;
    l->inicio = novo;
    if (l->fim == NULL) l->fim = novo;
    l->tamanho++;
    return 1;
}

int lse_inserir_fim(t_lse *l, void *c) {
    if (l == NULL) return 0;
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) return 0;
    novo->carga = c;
    novo->prox = NULL;
    if (l->fim == NULL) {
        l->inicio = novo;
        l->fim = novo;
    } else {
        l->fim->prox = novo;
        l->fim = novo;
    }
    l->tamanho++;
    return 1;
}

void *lse_remover_inicio(t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    t_elem *removido = l->inicio;
    void *carga = removido->carga;
    l->inicio = removido->prox;
    if (l->inicio == NULL) l->fim = NULL;
    free(removido);
    l->tamanho--;
    return carga;
}

void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) return NULL;
    for (t_elem *atual = l->inicio; atual != NULL; atual = atual->prox) {
        if (cmp(atual->carga, ch) == 0) return atual->carga;
    }
    return NULL;
}

void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL || l->inicio == NULL) return NULL;
    t_elem *anterior = NULL, *atual = l->inicio;
    while (atual != NULL) {
        if (cmp(atual->carga, ch) == 0) {
            void *carga = atual->carga;
            if (anterior == NULL) l->inicio = atual->prox;
            else anterior->prox = atual->prox;
            if (atual == l->fim) l->fim = anterior;
            free(atual);
            l->tamanho--;
            return carga;
        }
        anterior = atual;
        atual = atual->prox;
    }
    return NULL;
}

int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) {
    if (l == NULL || cmp == NULL) return 0;
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) return 0;
    novo->carga = c;
    t_elem *anterior = NULL, *atual = l->inicio;
    while (atual != NULL && cmp(atual->carga, c) <= 0) {
        anterior = atual;
        atual = atual->prox;
    }
    novo->prox = atual;
    if (anterior == NULL) l->inicio = novo;
    else anterior->prox = novo;
    if (atual == NULL) l->fim = novo;
    l->tamanho++;
    return 1;
}

void lse_percorrer(const t_lse *l, t_visitar cb_visitar) {
    if (l == NULL || cb_visitar == NULL) return;
    for (t_elem *atual = l->inicio; atual != NULL; atual = atual->prox) {
        cb_visitar(atual->carga);
    }
}

void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (l == NULL) return;
    t_elem *atual = l->inicio;
    while (atual != NULL) {
        t_elem *proximo = atual->prox;
        if (destruir != NULL && atual->carga != NULL) destruir(atual->carga);
        free(atual);
        atual = proximo;
    }
    free(l);
}
