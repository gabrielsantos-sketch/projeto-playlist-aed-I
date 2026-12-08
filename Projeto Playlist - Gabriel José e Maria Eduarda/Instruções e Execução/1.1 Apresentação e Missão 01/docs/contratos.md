# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

## M02
- `t_lse *lse_criar(void)`: aloca dinamicamente o descritor `t_lse` com `inicio = NULL` e `tamanho = 0`. Retorna o ponteiro válido ou `NULL` em caso de falha de alocação.
- `int lse_tamanho(const t_lse *l)`: consulta a quantidade atual de elementos armazenados na lista em $O(1)$. Retorna `0` para lista recém-criada (ou ponteiro `NULL`).
- `void *lse_primeiro(const t_lse *l)`: retorna o ponteiro genérico (`void *`) para a carga do primeiro nó (`l->inicio->carga`), ou `NULL` quando a lista está vazia (`l == NULL` ou `l->inicio == NULL`), sem expor a estrutura interna `t_elem`.
- `void lse_destruir(t_lse *l, void (*destruir)(void *))`: libera os nós internos (`t_elem`) e o descritor `t_lse`. Se o callback `destruir` for `NULL`, preserva intactas as cargas alocadas por terceiros; se não for `NULL`, invoca `destruir(carga)` antes de liberar cada nó.

## M03 — Contratos e Decisões de Memória
- `lse_percorrer(lista, cb_visitar)`: visita cada carga do início ao fim; se `lista == NULL` ou `cb_visitar == NULL`, não executa nenhuma ação.
- **Carga `NULL`:** permitida em `lse_inserir_inicio` (um nó com carga `NULL` continua sendo contado em `tamanho` e visitado no percurso).
- **Responsabilidade de memória:** a lista aloca e libera apenas os nós (`t_elem`). Em `lse_destruir(lista, destruir)`, cada nó é liberado com `free`; a carga só é liberada se o callback `destruir != NULL` for fornecido pelo chamador.

---

## Missão 04 (M04) — Contratos e Posse de Memória
- `lse_inserir_fim(lista, carga)`: insere no fim e incrementa `tamanho`; retorna `1` ou `0` se `lista == NULL`/erro.
- `lse_buscar(lista, chave, comparar)`: retorna a 1ª `carga` com `comparar(carga, chave) == 0` ou `NULL` (sem alterar a lista).
- `lse_remover_inicio(lista)`: remove o 1º nó, libera apenas `t_elem` e devolve `carga` (ou `NULL`).
- `lse_remover(lista, chave, comparar)`: remove o 1º nó correspondente, reencadeia, libera `t_elem` e devolve `carga`.
- **Posse de memória:** A lista libera apenas `t_elem`; liberar `carga` cabe ao chamador.
- **Ambiguidade do `NULL`:** Como `carga == NULL` é aceita (M03) e `NULL` também sinaliza ausência/erro na M04, uma API futura pode adotar `int lse_buscar_seguro(..., void **saida)` separando status e valor.

---

## Missão 05 (M05) — Contrato
- lse_inserir_ordenado(lista, carga, comparar): exige lista e comparar != NULL e lista ordenada; insere empates após iguais (<= 0); retorna 1 ou 0 sem alterar a lista; aloca só t_elem.

---

## Missão 06 (M06) — Contratos e Propriedade
- Delegação: criar->lse_criar (libera t_pilha se lse_criar falhar), empilhar->lse_inserir_inicio, desempilhar->lse_remover_inicio, topo->lse_primeiro, destruir->lse_destruir + free(pilha).
- Propriedade: pilha não copia cargas; destruir com callback NULL preserva referências emprestadas (músicas da biblioteca), enquanto callback não nulo libera cargas exclusivas.

---

## Missão 07 (M07) — Contratos e Segurança de Falhas
- Atomicidade: anterior, avancar e reproduzir consultam pilha_topo e empilham no destino antes de desempilhar da origem; em falha de malloc, o estado anterior permanece intacto.
- Propriedade: as músicas pertencem à biblioteca; player_destruir chama pilha_destruir(..., NULL) e libera apenas as pilhas e o controlador.

---

## Missão 08 (M08) — Contratos e Invariantes
- Fila (fila.h): delega criar->lse_criar, enfileirar->lse_inserir_fim, desenfileirar->lse_remover_inicio, frente->lse_primeiro, destruir->lse_destruir + free.
- Invariantes LSE: vazia (inicio==NULL, fim==NULL, tamanho==0); não vazia (fim->prox==NULL, fim alcançável); 1 nó (inicio==fim). Atualizados em todas as inserções e remoções.

### Detalhamento Complementar (M05–M08)
- **`lse_inserir_ordenado(lista, carga, cmp)`:** Pré: `lista != NULL`, `cmp != NULL`, lista ordenada. Pós: insere após iguais (`<= 0`), atualiza `fim` se inserir no final, `tamanho++`, retorna `1` (ou `0` em erro sem alterar lista). Não copia `carga`.
- **`pilha_criar / empilhar / desempilhar / topo / destruir`:** Pré: `pilha != NULL` (exceto criar/destruir). Pós: delega à cabeça da LSE em $O(1)$; `desempilhar` devolve `carga` sem `free`; `destruir` aceita `NULL` e libera `carga` apenas se callback != `NULL`.
- **`player_criar / reproduzir / anterior / avancar / atual / destruir`:** Pré: `p != NULL` e `m != NULL` em `reproduzir`. Pós: operações atômicas (empilha destino antes de desempilhar origem); `destruir` nunca libera `t_musica`.
- **`fila_criar / enfileirar / desenfileirar / frente / destruir`:** Delega à LSE (`inserir_fim` $O(1)$, `remover_inicio` $O(1)$, `primeiro` $O(1)$); `desenfileirar` devolve `carga` sem liberá-la.

---
## Missão 09 (M09) — Contratos
- player_enfileirar(p, m): 1 em sucesso; 0 se p ou m forem NULL ou faltar memória. Não muda a atual nem as pilhas; duplicatas permitidas.
- player_proxima(p): frente da fila sem retirar; NULL se vazia ou p NULL.
- player_proximo(p): reproduz a frente e retira exatamente uma entrada; 0, sem alterar nada, se a fila estiver vazia ou p for NULL. Se a frente já for a atual, consome a entrada sem mexer em histórico e avanço.
- Propriedade: player_destruir libera pilhas, fila e controlador, nunca as músicas. Fila e pilhas não armazenam NULL.

---
## Missão 10 (M10) — Contratos
- int biblioteca_salvar(const t_lse *biblioteca, const char *caminho): exige argumentos não NULL, caminho não vazio e cargas t_musica válidas (sem NULL, textos de 1 a 79 bytes sem ;, CR, LF, duração >= 0). Valida todos os registros ANTES de abrir o arquivo; se algum for inválido, retorna 0 sem tocar no arquivo existente. Retorna 1 se todas as escritas e o fclose tiverem sucesso. Não modifica a lista nem as músicas. Um erro de E/S durante a escrita pode deixar arquivo parcial.
- t_lse *biblioteca_carregar(const char *caminho): retorna uma nova lista, dona das músicas (liberar com lse_destruir(l, musica_destruir)). Arquivo de zero bytes retorna lista vazia. Retorna NULL para argumento inválido, arquivo inexistente, linha vazia, número de campos diferente de 4, número inválido ou fora do int, duração negativa, texto vazio ou com mais de 79 bytes, linha com mais de 255 bytes, NUL embutido, erro de leitura ou de fechamento, ou falta de memória. Em qualquer erro, fecha o arquivo e destrói a lista parcial. Não trunca campos.
- Propriedade: a lista carregada possui as músicas; o player apenas as referencia.