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
