# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas (preencher)
- Por que `void *`?
- Quem é dono das cargas?
- Como tratar referências compartilhadas?
- Quando adicionar ponteiro `fim`?

## M02
- **Encapsulamento e Opacidade de Tipos:** `struct lse` e `struct elem` (`t_elem`) permanecem definidos exclusivamente em `src/lse.c`, mantendo `t_lse` como tipo opaco em `include/lse.h`.
- **Invariantes da Lista Vazia:** Toda lista recém-criada por `lse_criar()` mantém `l->inicio == NULL` e `l->tamanho == 0`.
- **Política de Posse de Memória (Ownership):** O TAD `lse` é proprietário apenas de seu descritor (`t_lse`) e de seus nós (`t_elem`). A posse do dado apontado por `void *carga` pertence ao módulo chamador, exceto quando um destrutor explícito é passado a `lse_destruir`.

## M03 — Encadeamento e Encapsulamento
- `t_elem` permanece privado em `src/lse.c` (`void *carga`, `struct elem *prox`), mantendo `t_lse` como tipo opaco para a aplicação.
- `lse_inserir_inicio` aloca um novo nó `t_elem`, aponta `novo->prox` para o antigo `l->inicio`, atualiza `l->inicio = novo` e incrementa `l->tamanho` em $O(1)$.
- `lse_percorrer` itera do início ao fim invocando o callback `t_visitar` sobre `atual->carga` sem expor os nós.

---

## Missão 04 (M04) — Inserção no Fim, Busca e Remoção

### Decisões de Projeto
- **Inserção no fim (`lse_inserir_fim`):** Mantém `struct lse` com `inicio` e `tamanho` (sem ponteiro `fim`), percorrendo até o último nó em O(n).
- **Busca (`lse_buscar`):** Percorre a lista aplicando `t_comparador` sem alterar ponteiros, retornando a primeira carga correspondente.
- **Remoções (`lse_remover_inicio` e `lse_remover`):** Reencadeiam `inicio` ou `anterior->prox`, decrementam `tamanho`, liberam apenas `t_elem` e devolvem `void *carga`.
- **Desacoplamento:** `src/lse.c` permanece independente de `t_musica`.

### Diagramas de Ponteiros nas Remoções (Atividade 1)
1. **Lista vazia (`tamanho = 0`):** `lista->inicio -> NULL` (remoção retorna `NULL` sem alterar ponteiros).
2. **Lista com 1 nó (`tamanho = 1`):** `lista->inicio -> [A] -> NULL` passa para `lista->inicio -> NULL` (`[A]` liberado; `tamanho = 0`).
3. **Lista com 3 nós (`A -> B -> C`, `tamanho = 3`):**
   - **Remover início (`A`):** `lista->inicio` aponta para `[B]` (`[B] -> [C] -> NULL`; `[A]` liberado; `tamanho = 2`).
   - **Remover meio (`B`):** `[A]->prox` aponta para `[C]` (`[A] -> [C] -> NULL`; `[B]` liberado; `tamanho = 2`).
   - **Remover fim (`C`):** `[B]->prox` aponta para `NULL` (`[A] -> [B] -> NULL`; `[C]` liberado; `tamanho = 2`).

---

## Missão 05 (M05) — Inserção Ordenada
- Pseudocódigo: avança anterior e atual enquanto atual != NULL && comparar(atual->carga, carga) <= 0; liga novo->prox = atual e anterior->prox = novo (ou lista->inicio = novo).
- Ponteiros (anterior, atual, novo): Vazia (NULL, NULL -> inicio=novo); Início (NULL, inicio -> novo->prox=inicio); Meio (pred, suc -> pred->prox=novo); Fim (último, NULL -> último->prox=novo).
- Complexidade: Tempo O(1) melhor caso e O(n) pior caso; espaço O(1). Critério <= 0 garante estabilidade; t_comparador desacopla src/lse.c.

---

## Missão 06 (M06) — TAD Pilha por Composição
- Composição: struct pilha { t_lse *lista; } encapsula t_lse via API pública (lse.h), sem acessar t_elem nem duplicar encadeamento.
- Estado (Atividade 1): empilhar A, B, C -> topo [C->B->A]; topo() lê C sem remover; desempilhar() retira C -> [B->A]; empilhar D -> [D->B->A]. Saída restante: D, depois B, depois A.
- Complexidade: empilhar, desempilhar e topo em O(1) (operam na cabeça da LSE; remover no fim de LSE sem ponteiro de cauda custaria O(n)); destruir em O(n).

---

## Missão 07 (M07) — Histórico e Navegação por Composição
- Estrutura: struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; } usa apenas pilha.h, sem acessar t_lse ou t_elem.
- Complexidade: anterior e avancar custam O(1) (operações fixas de topo/empilhar/desempilhar); reproduzir custa O(1) com avanco vazio ou O(k) para esvaziar k itens do avanco.
- Reflexões: a mesma t_musica pode aparecer várias vezes no histórico (referência compartilhada); para evitar ponteiros pendentes ao excluir músicas na biblioteca, deve-se removê-las antes do controlador.

---

## Missão 08 (M08) — TAD Fila e Otimização da LSE
- Simulação FIFO (Atividade 1): fila [A, B, C] (frente A, fim C) -> desenfileirar() retira A [B, C] -> desenfileirar() retira B [C] -> enfileirar(D) resulta em [C, D].
- Otimização: acréscimo de t_elem *fim privado em struct lse. Inspeção de lse_inserir_fim confirma ausência de laços (liga l->fim->prox = novo e atualiza l->fim = novo diretamente).
- Complexidade: enfileirar passa de O(n) para O(1); desenfileirar/frente O(1); inserir_ordenado/remover pior caso O(n); destruir O(n); espaço extra O(1).
---
## Missão 09 (M09) — Integração da Fila de Reprodução
- Estrutura: struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; t_fila *fila; }, usando só pilha.h e fila.h.
- Papéis: a biblioteca (lista) possui as músicas; pilhas e fila guardam só referências.
- Próximo ≠ avançar: player_proximo consome a frente da fila; player_avancar e player_anterior navegam pelas pilhas sem consumir a fila.
- Falha de alocação: player_proximo consulta a frente, reproduz e só então desenfileira. Se player_reproduzir falhar, retorna antes de alterar a atual, o avanço e a fila. player_criar libera o que já alocou se algum recurso faltar.
- Complexidade: enfileirar e consultar O(1) (ponteiro fim da M08); anterior e avançar O(1); próximo O(k+1), com k entradas do avanço a limpar; destruir O(h+a+q).

---
## Missão 10 (M10) — Persistência da Biblioteca
- Novo módulo persistencia (persistencia.h e persistencia.c), dependente de lse.h e musica.h. A LSE continua genérica; só a persistência conhece t_musica, e não acessa t_elem.
- Formato textual: uma música por linha, id;titulo;artista;duracao, na ordem da lista, com duplicatas preservadas. Título e artista têm 1 a 79 bytes, sem ;, CR, LF ou NUL. Aceita LF, CRLF e última linha sem quebra. Arquivo de zero bytes é biblioteca vazia. Sem cabeçalho e sem escape.
- Por que não gravar ponteiros: o arquivo conserva dados, não endereços; um endereço não vale em outra execução.
- Contexto do callback: lse_percorrer só entrega a carga, então o arquivo e o indicador de erro ficam em variáveis privadas de persistencia.c, reinicializadas a cada chamada. Solução sequencial, não reentrante e não thread-safe.
- Propriedade: biblioteca_carregar devolve uma lista nova, dona das músicas. Na troca de biblioteca, carrega-se a nova antes de descartar a antiga; se falhar, nada muda. O player é destruído antes da biblioteca.
- Complexidade: salvar e carregar O(n) (inserção no fim O(1), graças à M08); memória auxiliar O(1) além da lista; destruir lista parcial O(n).
- Limite do formato: títulos com ;, CR ou LF não podem ser salvos (biblioteca_salvar retorna 0).