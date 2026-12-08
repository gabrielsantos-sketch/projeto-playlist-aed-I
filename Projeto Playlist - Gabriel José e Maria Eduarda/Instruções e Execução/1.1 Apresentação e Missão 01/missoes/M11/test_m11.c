#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

#define ARQ_M11 "build/m11_biblioteca.txt"
#define ARQ_INV "build/m11_invalido.txt"

typedef struct {
    int idx;
    const t_musica *esperados[3];
    int ok;
} t_ctx_conf;

static t_ctx_conf g_ctx;

static void cb_conferir_ordem(void *carga) {
    const t_musica *m = (const t_musica *)carga;
    if (!m || g_ctx.idx >= 3 || !g_ctx.esperados[g_ctx.idx]) {
        g_ctx.ok = 0;
        return;
    }
    const t_musica *esp = g_ctx.esperados[g_ctx.idx];
    if (m->id != esp->id ||
        m->duracao != esp->duracao ||
        strcmp(m->titulo, esp->titulo) != 0 ||
        strcmp(m->artista, esp->artista) != 0) {
        g_ctx.ok = 0;
        return;
    }
    g_ctx.idx++;
}

static void escrever_arquivo(const char *caminho, const char *conteudo) {
    FILE *f = fopen(caminho, "wb");
    assert(f != NULL);
    size_t len = strlen(conteudo);
    if (len > 0) {
        assert(fwrite(conteudo, 1, len, f) == len);
    }
    assert(fclose(f) == 0);
}

/* Cenário obrigatório: músicas A, B, C, navegação/fila, salvar, destruir e recarregar */
static void cenario_obrigatorio_abc(void) {
    t_lse *bib = lse_criar();
    assert(bib != NULL);

    t_musica *a = musica_criar(1, "Musica A", "Artista A", 120);
    t_musica *b = musica_criar(2, "Musica B", "Artista B", 150);
    t_musica *c = musica_criar(3, "Musica C", "Artista C", 180);
    assert(a && b && c);
    assert(lse_inserir_fim(bib, a) == 1);
    assert(lse_inserir_fim(bib, b) == 1);
    assert(lse_inserir_fim(bib, c) == 1);

    t_player *p = player_criar();
    assert(p != NULL);

    /* Reproduzir A; enfileirar B, C */
    assert(player_reproduzir(p, a) == 1);
    assert(player_atual(p) == a);
    assert(player_enfileirar(p, b) == 1);
    assert(player_enfileirar(p, c) == 1);
    assert(player_proxima(p) == b);

    /* proximo -> B; anterior -> A; proxima continua C */
    assert(player_proximo(p) == 1 && player_atual(p) == b);
    assert(player_anterior(p) == 1 && player_atual(p) == a);
    assert(player_proxima(p) == c);

    /* avancar -> B; anterior -> A; proximo -> C; avancar falha; fila vazia */
    assert(player_avancar(p) == 1 && player_atual(p) == b);
    assert(player_anterior(p) == 1 && player_atual(p) == a);
    assert(player_proximo(p) == 1 && player_atual(p) == c);
    assert(player_avancar(p) == 0);
    assert(player_proxima(p) == NULL);
    assert(player_proximo(p) == 0);

    /* Salvar biblioteca; destruir player e biblioteca */
    assert(biblioteca_salvar(bib, ARQ_M11) == 1);
    player_destruir(p);
    lse_destruir(bib, musica_destruir);

    /* Carregar novamente; conferir campos e ordem; criar player vazio */
    t_lse *bib_rec = biblioteca_carregar(ARQ_M11);
    assert(bib_rec != NULL);
    assert(lse_tamanho(bib_rec) == 3);

    t_musica esp_a = {1, "Musica A", "Artista A", 120};
    t_musica esp_b = {2, "Musica B", "Artista B", 150};
    t_musica esp_c = {3, "Musica C", "Artista C", 180};
    g_ctx.idx = 0;
    g_ctx.esperados[0] = &esp_a;
    g_ctx.esperados[1] = &esp_b;
    g_ctx.esperados[2] = &esp_c;
    g_ctx.ok = 1;
    lse_percorrer(bib_rec, cb_conferir_ordem);
    assert(g_ctx.ok == 1 && g_ctx.idx == 3);

    t_player *p_vazio = player_criar();
    assert(p_vazio != NULL);
    assert(player_atual(p_vazio) == NULL);
    assert(player_proxima(p_vazio) == NULL);
    assert(player_anterior(p_vazio) == 0);
    assert(player_avancar(p_vazio) == 0);

    player_destruir(p_vazio);
    lse_destruir(bib_rec, musica_destruir);
    assert(remove(ARQ_M11) == 0);
}

/* Teste próprio: falha ao carregar arquivo inválido preserva biblioteca e player atuais */
static void teste_proprio_falha_carregamento_preserva_sessao(void) {
    t_lse *bib = lse_criar();
    assert(bib != NULL);
    t_musica *m1 = musica_criar(10, "Faixa Valida", "Autor X", 200);
    assert(m1 != NULL);
    assert(lse_inserir_fim(bib, m1) == 1);

    t_player *p = player_criar();
    assert(p != NULL);
    assert(player_reproduzir(p, m1) == 1);

    escrever_arquivo(ARQ_INV, "10;Faixa Valida;Autor X;-5\n");

    t_lse *tentativa = biblioteca_carregar(ARQ_INV);
    assert(tentativa == NULL);

    /* Biblioteca e player originais continuam íntegros */
    assert(lse_tamanho(bib) == 1);
    assert(player_atual(p) == m1);

    player_destruir(p);
    lse_destruir(bib, musica_destruir);
    assert(remove(ARQ_INV) == 0);
}

int main(void) {
    cenario_obrigatorio_abc();
    teste_proprio_falha_carregamento_preserva_sessao();
    puts("M11: testes de integracao aprovados.");
    return 0;
}
