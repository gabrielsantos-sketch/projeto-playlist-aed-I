#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

typedef struct player t_player;

/* Cria controlador sem musica atual e pilhas vazias; NULL em falha de memoria. */
t_player *player_criar(void);
/* Reproduz m (emprestada), empilha atual no historico e limpa avanco. 1 ou 0. */
int player_reproduzir(t_player *p, t_musica *m);
/* Volta para musica do historico e move atual para avanco. Retorna 1 ou 0. */
int player_anterior(t_player *p);
/* Avanca para musica do avanco e move atual para historico. Retorna 1 ou 0. */
int player_avancar(t_player *p);
/* Retorna musica em reproducao ou NULL se nenhuma/p==NULL. Nao transfere posse. */
t_musica *player_atual(const t_player *p);
/* Libera o controlador e suas pilhas sem liberar as musicas referenciadas. */
void player_destruir(t_player *p);

#endif
