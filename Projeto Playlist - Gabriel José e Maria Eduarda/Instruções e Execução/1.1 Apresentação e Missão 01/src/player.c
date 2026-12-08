#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));
    if (!p) return NULL;
    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    p->fila = fila_criar();
    if (!p->historico || !p->avanco || !p->fila) {
        pilha_destruir(p->historico, NULL);
        pilha_destruir(p->avanco, NULL);
        fila_destruir(p->fila, NULL);
        free(p);
        return NULL;
    }
    return p;
}

t_musica *player_atual(const t_player *p) {
    return p ? p->atual : NULL;
}

void player_destruir(t_player *p) {
    if (!p) return;
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);
    free(p);
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (!p || !m) return 0;
    if (p->atual == m) return 1;
    if (p->atual && !pilha_empilhar(p->historico, p->atual)) return 0;
    p->atual = m;
    while (pilha_desempilhar(p->avanco) != NULL) {}
    return 1;
}

int player_anterior(t_player *p) {
    if (!p) return 0;
    t_musica *prev = pilha_topo(p->historico);
    if (!prev) return 0;
    if (p->atual && !pilha_empilhar(p->avanco, p->atual)) return 0;
    pilha_desempilhar(p->historico);
    p->atual = prev;
    return 1;
}

int player_avancar(t_player *p) {
    if (!p) return 0;
    t_musica *prox = pilha_topo(p->avanco);
    if (!prox) return 0;
    if (p->atual && !pilha_empilhar(p->historico, p->atual)) return 0;
    pilha_desempilhar(p->avanco);
    p->atual = prox;
    return 1;
}

/* M09: integracao da fila de reproducao */
int player_enfileirar(t_player *p, t_musica *m) {
    if (!p || !m) return 0;
    return fila_enfileirar(p->fila, m);
}

t_musica *player_proxima(const t_player *p) {
    return p ? (t_musica *)fila_frente(p->fila) : NULL;
}

/* consultar -> reproduzir -> so entao desenfileirar */
int player_proximo(t_player *p) {
    if (!p) return 0;
    t_musica *m = (t_musica *)fila_frente(p->fila);
    if (!m) return 0;
    if (!player_reproduzir(p, m)) return 0;
    fila_desenfileirar(p->fila);
    return 1;
}