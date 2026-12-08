#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

typedef struct {
    t_lse *biblioteca;
    t_player *player;
} t_app;

static t_app *g_app = NULL;
static int g_erro = 0;

/* ==================== M01 - M05: Biblioteca (musica / lse) ==================== */
static int cmp_id(const void *carga, const void *chave) {
    const t_musica *m = (const t_musica *)carga;
    const t_musica *k = (const t_musica *)chave;
    if (!m || !k) return -1;
    if (m->id < k->id) return -1;
    if (m->id > k->id) return 1;
    return 0;
}

static void cb_imprimir(void *carga) {
    const t_musica *m = (const t_musica *)carga;
    if (!m) return;
    printf("  id=%d | titulo=\"%s\" | artista=\"%s\" | duracao=%ds\n",
           m->id, m->titulo, m->artista, m->duracao);
}

static void cb_enfileirar_tudo(void *carga) {
    if (g_erro || !g_app || !g_app->player) return;
    if (!player_enfileirar(g_app->player, carga)) {
        g_erro = 1;
    }
}

static void app_limpar(t_app *app) {
    if (!app) return;
    if (app->player) {
        player_destruir(app->player);
        app->player = NULL;
    }
    if (app->biblioteca) {
        lse_destruir(app->biblioteca, musica_destruir);
        app->biblioteca = NULL;
    }
}

/* ==================== M10 - M11: Persistencia e sessao ==================== */
static int app_carregar_arquivo(t_app *app, const char *caminho) {
    if (!app || !caminho || caminho[0] == '\0') return 0;

    t_lse *nova_bib = biblioteca_carregar(caminho);
    if (!nova_bib) return 0;

    t_player *novo_player = player_criar();
    if (!novo_player) {
        lse_destruir(nova_bib, musica_destruir);
        return 0;
    }

    app_limpar(app);
    app->biblioteca = nova_bib;
    app->player = novo_player;
    return 1;
}

static void ler_linha_limpa(char *buf, size_t tam) {
    if (!fgets(buf, (int)tam, stdin)) {
        buf[0] = '\0';
        return;
    }
    size_t n = strlen(buf);
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) {
        buf[--n] = '\0';
    }
}

static int ler_inteiro(const char *prompt, int *out) {
    char linha[128];
    printf("%s", prompt);
    ler_linha_limpa(linha, sizeof linha);
    if (linha[0] == '\0') return 0;

    char *fim = NULL;
    long v = strtol(linha, &fim, 10);
    if (fim == linha || *fim != '\0') return 0;
    *out = (int)v;
    return 1;
}

static void cadastrar_musica(t_app *app) {
    int id = 0, duracao = 0;
    char titulo[128], artista[128];

    if (!ler_inteiro("ID: ", &id)) {
        puts("Entrada invalida para ID.");
        return;
    }
    printf("Titulo: ");
    ler_linha_limpa(titulo, sizeof titulo);
    printf("Artista: ");
    ler_linha_limpa(artista, sizeof artista);
    if (!ler_inteiro("Duracao (s): ", &duracao) || duracao < 0) {
        puts("Duracao invalida.");
        return;
    }

    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (!m) {
        puts("Falha ao criar musica (verifique campos).");
        return;
    }
    if (!lse_inserir_fim(app->biblioteca, m)) {
        musica_destruir(m);
        puts("Falha ao inserir na biblioteca.");
        return;
    }
    puts("Musica cadastrada.");
}

static void imprimir_menu(void) {
    puts("\n=== MiniPlayer (M11) ===");
    puts("1 - Cadastrar musica");
    puts("2 - Listar biblioteca");
    puts("3 - Reproduzir musica por ID (primeira ocorrencia)");
    puts("4 - Mostrar musica atual");
    puts("5 - Enfileirar musica por ID");
    puts("6 - Consultar proxima da fila");
    puts("7 - Consumir fila (proximo)");
    puts("8 - Anterior");
    puts("9 - Avancar");
    puts("10 - Enfileirar toda a biblioteca");
    puts("11 - Salvar biblioteca");
    puts("12 - Carregar biblioteca");
    puts("0 - Sair");
}

int main(void) {
    t_app app = { .biblioteca = NULL, .player = NULL };
    app.biblioteca = lse_criar();
    app.player = player_criar();
    if (!app.biblioteca || !app.player) {
        app_limpar(&app);
        puts("Erro de alocacao inicial.");
        return 1;
    }

    int rodando = 1;
    while (rodando) {
        imprimir_menu();
        int op = 0;
        if (!ler_inteiro("Opcao: ", &op)) {
            if (feof(stdin)) break;
            puts("Opcao invalida.");
            continue;
        }

        switch (op) {
            /* --- M01 - M05: Cadastro e consulta na biblioteca --- */
            case 1:
                cadastrar_musica(&app);
                break;
            case 2:
                printf("Biblioteca (%d musicas):\n", lse_tamanho(app.biblioteca));
                lse_percorrer(app.biblioteca, cb_imprimir);
                break;
            /* --- M06 - M07: Reproducao, atual e historico (pilha) --- */
            case 3: {
                int id = 0;
                if (!ler_inteiro("ID para reproduzir: ", &id)) {
                    puts("ID invalido.");
                    break;
                }
                t_musica chave = { .id = id };
                t_musica *m = (t_musica *)lse_buscar(app.biblioteca, &chave, cmp_id);
                if (!m) {
                    puts("Musica nao encontrada na biblioteca.");
                } else if (!player_reproduzir(app.player, m)) {
                    puts("Nao foi possivel reproduzir.");
                } else {
                    printf("Reproduzindo: %s - %s\n", m->titulo, m->artista);
                }
                break;
            }
            case 4: {
                const t_musica *m = player_atual(app.player);
                if (!m) puts("Nenhuma musica atual.");
                else printf("Atual: %d - %s (%s)\n", m->id, m->titulo, m->artista);
                break;
            }
            /* --- M08 - M09: Fila de reproducao e avanco/proximo --- */
            case 5: {
                int id = 0;
                if (!ler_inteiro("ID para enfileirar: ", &id)) {
                    puts("ID invalido.");
                    break;
                }
                t_musica chave = { .id = id };
                t_musica *m = (t_musica *)lse_buscar(app.biblioteca, &chave, cmp_id);
                if (!m) {
                    puts("Musica nao encontrada.");
                } else if (!player_enfileirar(app.player, m)) {
                    puts("Falha ao enfileirar.");
                } else {
                    puts("Enfileirada.");
                }
                break;
            }
            case 6: {
                const t_musica *m = player_proxima(app.player);
                if (!m) puts("Fila vazia.");
                else printf("Proxima da fila: %d - %s\n", m->id, m->titulo);
                break;
            }
            case 7:
                if (!player_proximo(app.player)) {
                    puts("Fila vazia ou falha ao reproduzir.");
                } else {
                    const t_musica *m = player_atual(app.player);
                    if (m) printf("Tocando da fila: %d - %s\n", m->id, m->titulo);
                }
                break;
            case 8:
                if (!player_anterior(app.player)) puts("Sem musica anterior.");
                else {
                    const t_musica *m = player_atual(app.player);
                    if (m) printf("Voltou para: %d - %s\n", m->id, m->titulo);
                }
                break;
            case 9:
                if (!player_avancar(app.player)) puts("Sem musica para avancar.");
                else {
                    const t_musica *m = player_atual(app.player);
                    if (m) printf("Avancou para: %d - %s\n", m->id, m->titulo);
                }
                break;
            case 10:
                g_app = &app;
                g_erro = 0;
                lse_percorrer(app.biblioteca, cb_enfileirar_tudo);
                puts(g_erro ? "Falha ao enfileirar todas." : "Biblioteca enfileirada.");
                break;
            /* --- M10 - M11: Salvar/carregar e manter sessao em falha --- */
            case 11: {
                char arq[256];
                printf("Arquivo para salvar: ");
                ler_linha_limpa(arq, sizeof arq);
                puts(biblioteca_salvar(app.biblioteca, arq) ? "Salvo com sucesso." : "Falha ao salvar.");
                break;
            }
            case 12: {
                char arq[256];
                printf("Arquivo para carregar: ");
                ler_linha_limpa(arq, sizeof arq);
                if (app_carregar_arquivo(&app, arq)) {
                    puts("Biblioteca carregada (novo player vazio).");
                } else {
                    puts("Falha ao carregar; biblioteca e sessao mantidas.");
                }
                break;
            }
            case 0:
                rodando = 0;
                break;
            default:
                puts("Opcao desconhecida.");
                break;
        }
    }

    app_limpar(&app);
    return 0;
}
