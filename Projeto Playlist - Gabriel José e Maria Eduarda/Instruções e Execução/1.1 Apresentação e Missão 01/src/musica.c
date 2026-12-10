#include "musica.h"
#include <stdio.h>
#include <stdlib.h>

t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
    if (id < 0 || !titulo || !artista || titulo[0] == '\0' || artista[0] == '\0' || duracao <= 0) {
        return NULL;
    }

    t_musica *musica = (t_musica *)malloc(sizeof(t_musica));
    if (musica == NULL) {
        return NULL;
    }

    musica->id = id;
    snprintf(musica->titulo, sizeof(musica->titulo), "%s", titulo);
    snprintf(musica->artista, sizeof(musica->artista), "%s", artista);
    musica->duracao = duracao;

    return musica;
}

void musica_destruir(void *m) {
    if (m == NULL) {
        return;
    }
    free((t_musica *)m);
}
