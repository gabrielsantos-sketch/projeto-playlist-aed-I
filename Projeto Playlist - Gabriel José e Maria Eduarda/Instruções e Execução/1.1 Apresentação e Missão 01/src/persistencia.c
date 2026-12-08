#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINHA_MAX 256
#define TEXTO_MAX 79

static int campo_valido(const char *s, size_t cap) {
    const char *fim = memchr(s, '\0', cap);
    if (fim == NULL) return 0;
    size_t n = (size_t)(fim - s);
    if (n == 0) return 0;
    for (size_t i = 0; i < n; i++)
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    return 1;
}

static int musica_valida(const t_musica *m) {
    return m != NULL && m->duracao >= 0
        && campo_valido(m->titulo, sizeof m->titulo)
        && campo_valido(m->artista, sizeof m->artista);
}

static int g_invalido;
static struct { FILE *f; int erro; } g_esc;

static void cb_validar(void *carga) {
    if (!musica_valida(carga)) g_invalido = 1;
}

static void cb_escrever(void *carga) {
    if (g_esc.erro) return;
    const t_musica *m = carga;
    if (fprintf(g_esc.f, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao) < 0)
        g_esc.erro = 1;
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') return 0;

    g_invalido = 0;
    lse_percorrer(biblioteca, cb_validar);
    if (g_invalido) return 0;

    FILE *f = fopen(caminho, "w");
    if (f == NULL) return 0;

    g_esc.f = f;
    g_esc.erro = 0;
    lse_percorrer(biblioteca, cb_escrever);

    int ok = !g_esc.erro && !ferror(f);
    if (fclose(f) != 0) ok = 0;
    g_esc.f = NULL;
    return ok;
}

typedef enum { LINHA_OK, LINHA_FIM, LINHA_ERRO } t_resultado_linha;

static t_resultado_linha ler_linha(FILE *f, char *buf, size_t cap) {
    size_t n = 0;
    int c, com_lf = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') { com_lf = 1; break; }
        if (c == '\0') return LINHA_ERRO;
        if (n + 1 >= cap) return LINHA_ERRO;
        buf[n++] = (char)c;
    }
    if (c == EOF && ferror(f)) return LINHA_ERRO;
    if (c == EOF && n == 0) return LINHA_FIM;
    if (com_lf && n > 0 && buf[n - 1] == '\r') n--;
    buf[n] = '\0';
    return LINHA_OK;
}

static int separar(char *linha, char *campos[4]) {
    campos[0] = linha;
    for (int i = 1; i < 4; i++) {
        char *p = strchr(campos[i - 1], ';');
        if (p == NULL) return 0;
        *p = '\0';
        campos[i] = p + 1;
    }
    return strchr(campos[3], ';') == NULL;
}

static int parse_int(const char *s, int *out) {
    size_t i = (s[0] == '+' || s[0] == '-') ? 1 : 0;
    if (s[i] < '0' || s[i] > '9') return 0;
    errno = 0;
    char *fim;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

static int texto_valido(const char *s) {
    size_t n = strlen(s);
    return n >= 1 && n <= TEXTO_MAX && strchr(s, '\r') == NULL;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return NULL;
    FILE *f = fopen(caminho, "r");
    if (f == NULL) return NULL;

    t_lse *lista = lse_criar();
    if (lista == NULL) { fclose(f); return NULL; }

    char linha[LINHA_MAX];
    for (;;) {
        t_resultado_linha r = ler_linha(f, linha, sizeof linha);
        if (r == LINHA_FIM) break;
        if (r == LINHA_ERRO) goto erro;

        char *campos[4];
        int id, duracao;
        if (!separar(linha, campos) || !parse_int(campos[0], &id) ||
            !parse_int(campos[3], &duracao) || duracao < 0 ||
            !texto_valido(campos[1]) || !texto_valido(campos[2]))
            goto erro;

        t_musica *m = musica_criar(id, campos[1], campos[2], duracao);
        if (m == NULL) goto erro;
        if (!lse_inserir_fim(lista, m)) { musica_destruir(m); goto erro; }
    }
    if (ferror(f)) goto erro;
    if (fclose(f) != 0) { lse_destruir(lista, musica_destruir); return NULL; }
    return lista;

erro:
    fclose(f);
    lse_destruir(lista, musica_destruir);
    return NULL;
}
