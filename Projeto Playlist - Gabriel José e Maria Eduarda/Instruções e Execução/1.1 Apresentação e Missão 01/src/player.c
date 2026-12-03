#include "player.h"
#include "pilha.h"
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));
    if (!p) return NULL;
    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    if (!p->historico || !p->avanco) {
        pilha_destruir(p->historico, NULL);
        pilha_destruir(p->avanco, NULL);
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
