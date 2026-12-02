#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}

static const void *esperados[8];
static int visitas;

static void verificar(void *carga) {
    assert(visitas < 8);
    assert(carga == esperados[visitas]);
    visitas++;
}

static void conferir(t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n);
}

static void teste_vazia_inicio_meio_fim(void) {
    int n5 = 5, n10 = 10, n20 = 20, n25 = 25, n30 = 30, n40 = 40;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &n20, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &n10, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &n30, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &n25, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &n5, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &n40, comparar_int) == 1);
    esperados[0]=&n5; esperados[1]=&n10; esperados[2]=&n20;
    esperados[3]=&n25; esperados[4]=&n30; esperados[5]=&n40;
    conferir(l, 6);
    lse_destruir(l, NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    esperados[0]=&c; esperados[1]=&a; esperados[2]=&b; esperados[3]=&d;
    conferir(l, 4);
    lse_destruir(l, NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int a = 10, b = 20, c = 30;
    assert(lse_inserir_ordenado(NULL, &a, comparar_int) == 0);
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &a, NULL) == 0);
    conferir(l, 0);
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_remover(l, &b, comparar_int) == &b);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    esperados[0]=&a; esperados[1]=&b; esperados[2]=&c;
    conferir(l, 3);
    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
