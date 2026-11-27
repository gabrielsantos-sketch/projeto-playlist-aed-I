#include "lse.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int total_visitas = 0;
static int ordem_recebida[10];
static int liberacoes_heap = 0;

typedef struct {
    int id;
    char titulo[32];
} t_musica_teste;

static void verificar_ordem(void *carga) {
    int valor = *(int *)carga;
    ordem_recebida[total_visitas] = valor;
    total_visitas++;
}

static void destruir_int(void *carga) {
    free(carga);
    liberacoes_heap++;
}

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    total_visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(total_visitas == 0);

    lse_percorrer(NULL, verificar_ordem);
    lse_percorrer(l, NULL);

    lse_destruir(l, NULL);
}

static void teste_encadeamento_e_percurso(void) {
    t_lse *l = lse_criar();
    int a = 10, b = 20, c = 30;

    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_tamanho(l) == 1);
    assert(*(int *)lse_primeiro(l) == 10);

    total_visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(total_visitas == 1);
    assert(ordem_recebida[0] == 10);

    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);
    assert(lse_tamanho(l) == 3);
    assert(*(int *)lse_primeiro(l) == 30);

    total_visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(total_visitas == 3);
    assert(ordem_recebida[0] == 30);
    assert(ordem_recebida[1] == 20);
    assert(ordem_recebida[2] == 10);

    lse_destruir(l, NULL);
}

static void teste_carga_generica(void) {
    t_lse *l = lse_criar();
    t_musica_teste m1 = {1, "Faixa Um"};
    t_musica_teste m2 = {2, "Faixa Dois"};

    assert(lse_inserir_inicio(l, &m1) == 1);
    assert(lse_inserir_inicio(l, &m2) == 1);
    assert(lse_tamanho(l) == 2);

    t_musica_teste *topo = (t_musica_teste *)lse_primeiro(l);
    assert(topo != NULL);
    assert(topo->id == 2);
    assert(strcmp(topo->titulo, "Faixa Dois") == 0);

    assert(lse_inserir_inicio(l, NULL) == 1);
    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == NULL);

    lse_destruir(l, NULL);
}

static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    int *p1 = (int *)malloc(sizeof(int));
    int *p2 = (int *)malloc(sizeof(int));
    *p1 = 100;
    *p2 = 200;

    assert(lse_inserir_inicio(l, p1) == 1);
    assert(lse_inserir_inicio(l, p2) == 1);

    liberacoes_heap = 0;
    lse_destruir(l, destruir_int);
    assert(liberacoes_heap == 2);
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
