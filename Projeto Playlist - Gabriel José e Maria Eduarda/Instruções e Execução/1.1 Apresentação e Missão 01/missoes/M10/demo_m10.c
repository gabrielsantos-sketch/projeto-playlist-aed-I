#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"

#define ARQ "build/biblioteca.txt"

static t_player *g_player;
static int g_erro;
static void cb_enfileirar(void *carga) { if (!player_enfileirar(g_player, carga)) g_erro = 1; }
static void cb_imprimir(void *carga) {
    const t_musica *m = carga;
    printf("  %d | %s | %s | %ds\n", m->id, m->titulo, m->artista, m->duracao);
}

static int sessao(const t_lse *biblioteca) {
    t_player *p = player_criar();
    if (!p) return 0;
    g_player = p;
    g_erro = 0;
    lse_percorrer(biblioteca, cb_enfileirar);
    int ok = !g_erro;
    while (ok && player_proxima(p) != NULL) {
        ok = player_proximo(p);
        if (ok) {
            const t_musica *m = player_atual(p);
            printf("  tocando: %s - %s\n", m->titulo, m->artista);
        }
    }
    player_destruir(p);
    return ok;
}

static int modo_salvar(void) {
    static const struct { int id; const char *titulo, *artista; int duracao; } dados[] = {
        {1, "Aquarela", "Toquinho", 240},
        {2, "Asa Branca", "Luiz Gonzaga", 180},
        {3, "Chega de Saudade", "Joao Gilberto", 125},
    };
    t_lse *b = lse_criar();
    if (!b) return 1;
    for (size_t i = 0; i < sizeof dados / sizeof dados[0]; i++) {
        t_musica *m = musica_criar(dados[i].id, dados[i].titulo, dados[i].artista, dados[i].duracao);
        if (!m || !lse_inserir_fim(b, m)) {
            musica_destruir(m);
            lse_destruir(b, musica_destruir);
            return 1;
        }
    }
    puts("Biblioteca criada:");
    lse_percorrer(b, cb_imprimir);
    puts("Sessao:");
    int ok = sessao(b);
    if (ok) ok = biblioteca_salvar(b, ARQ);
    lse_destruir(b, musica_destruir);
    puts(ok ? "Salva em " ARQ : "ERRO ao salvar");
    return ok ? 0 : 1;
}

static int modo_carregar(void) {
    t_lse *b = biblioteca_carregar(ARQ);
    if (!b) { puts("ERRO: nao foi possivel carregar " ARQ); return 1; }
    printf("Biblioteca carregada (%d musicas):\n", lse_tamanho(b));
    lse_percorrer(b, cb_imprimir);
    puts("Sessao:");
    int ok = sessao(b);
    lse_destruir(b, musica_destruir);
    return ok ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "salvar") == 0) return modo_salvar();
    if (argc == 2 && strcmp(argv[1], "carregar") == 0) return modo_carregar();
    puts("uso: demo_m10 salvar | demo_m10 carregar");
    return 1;
}
