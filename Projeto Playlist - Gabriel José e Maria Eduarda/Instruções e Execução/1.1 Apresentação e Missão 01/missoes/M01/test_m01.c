#include "musica.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    t_musica *m = musica_criar(1, "Tempo Perdido", "Legiao Urbana", 302);
    assert(m != NULL);
    assert(m->id == 1);
    assert(strcmp(m->titulo, "Tempo Perdido") == 0);
    assert(strcmp(m->artista, "Legiao Urbana") == 0);
    assert(m->duracao == 302);

    assert(musica_criar(-1, "Titulo", "Artista", 120) == NULL);
    assert(musica_criar(2, NULL, "Artista", 120) == NULL);
    assert(musica_criar(2, "Titulo", NULL, 120) == NULL);
    assert(musica_criar(2, "", "Artista", 120) == NULL);
    assert(musica_criar(2, "Titulo", "", 120) == NULL);
    assert(musica_criar(2, "Titulo", "Artista", 0) == NULL);
    assert(musica_criar(2, "Titulo", "Artista", -10) == NULL);

    musica_destruir(m);
    musica_destruir(NULL);

    puts("M01: testes unitarios aprovados.");
    return 0;
}
