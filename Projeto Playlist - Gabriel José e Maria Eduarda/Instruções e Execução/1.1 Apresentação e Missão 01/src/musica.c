/*#include "musica.h"
* #include <stddef.h>
* M01: substituir stubs por alocacao, copia segura de strings e free. *
* t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
*    (void)id; (void)titulo; (void)artista; (void)duracao;
*    return NULL; TODO M01 
* 
* void musica_destruir(void *carga) { (void)carga; TODO M01 }
*/

#include "musica.h"
#include <stdlib.h>
#include <string.h>

t_musica *musica_criar(int id, const char *titulo,
                       const char *artista, int duracao) {

    if (titulo == NULL || artista == NULL) {
        return NULL;
    }

    if (strlen(titulo) >= sizeof(((t_musica *)0)->titulo) ||
        strlen(artista) >= sizeof(((t_musica *)0)->artista)) {
        return NULL;
    }

    t_musica *musica = malloc(sizeof(t_musica));

    if (musica == NULL) {
        return NULL;
    }

    musica->id = id;
    strcpy(musica->titulo, titulo);
    strcpy(musica->artista, artista);
    musica->duracao = duracao;

    return musica;
}

void musica_destruir(void *carga) {
    free(carga);
}