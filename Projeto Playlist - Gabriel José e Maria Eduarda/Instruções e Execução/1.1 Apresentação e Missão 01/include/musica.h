#ifndef MUSICA_H
#define MUSICA_H

typedef struct {
    int id;
    char titulo[100];
    char artista[100];
    int duracao;
} t_musica;

t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);
void musica_destruir(void *m);

#endif
