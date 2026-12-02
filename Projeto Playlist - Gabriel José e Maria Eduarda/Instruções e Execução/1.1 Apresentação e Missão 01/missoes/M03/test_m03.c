/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

static const void *esperados_m03[8];
static int visitas_m03 = 0;
static int liberados_m03 = 0;

static void verificar_ordem(void *carga) {
    assert(visitas_m03 < 8);
    assert(carga == esperados_m03[visitas_m03]);
    visitas_m03++;
}

static void destruir_int(void *carga) {
    free(carga);
    liberados_m03++;
}

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    visitas_m03 = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas_m03 == 0);

    lse_destruir(l, NULL);
}

static void teste_encadeamento_e_percurso(void) {
    int a = 10, b = 20, c = 30;
    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);

    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &c);

    esperados_m03[0] = &c;
    esperados_m03[1] = &b;
    esperados_m03[2] = &a;
    visitas_m03 = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas_m03 == 3);

    /* Protecao contra callback ou lista NULL */
    lse_percorrer(l, NULL);
    lse_percorrer(NULL, verificar_ordem);

    lse_destruir(l, NULL);
}

static void teste_carga_generica(void) {
    typedef struct { int id; char nome[16]; } item_t;
    item_t x = {1, "Faixa 1"}, y = {2, "Faixa 2"};

    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, &x) == 1);
    assert(lse_inserir_inicio(l, NULL) == 1);
    assert(lse_inserir_inicio(l, &y) == 1);

    assert(lse_tamanho(l) == 3);
    esperados_m03[0] = &y;
    esperados_m03[1] = NULL;
    esperados_m03[2] = &x;
    visitas_m03 = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas_m03 == 3);

    lse_destruir(l, NULL);
}

static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);

    int *p1 = malloc(sizeof(int));
    int *p2 = malloc(sizeof(int));
    int *p3 = malloc(sizeof(int));
    assert(p1 && p2 && p3);
    *p1 = 100; *p2 = 200; *p3 = 300;

    assert(lse_inserir_inicio(l, p1) == 1);
    assert(lse_inserir_inicio(l, p2) == 1);
    assert(lse_inserir_inicio(l, p3) == 1);

    liberados_m03 = 0;
    lse_destruir(l, destruir_int);
    assert(liberados_m03 == 3);

    lse_destruir(NULL, destruir_int);
}

int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram.");
    return 0;
}
