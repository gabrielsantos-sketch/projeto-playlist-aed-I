# Diário de Bordo — Projeto MiniPlayer (ICC002)
- **Dupla:** Maria Eduarda Carmin da Penha e Gabriel José

## Missão 01 (M01) — Setup e Arquitetura Inicial
- **Maria Eduarda:** Configuração do repositório remoto no GitHub, validação das flags de compilação (`-std=c11 -Wall -Wextra -Wpedantic`) e análise dos cabeçalhos base (`musica.h`, `lse.h`).
- **Gabriel José:** Clonagem local do projeto, organização das pastas (`include/`, `src/`, `docs/`, `missoes/`) e criação dos arquivos iniciais de documentação.

## Missão 02 (M02) — Criação e Consultas da LSE
- **Maria Eduarda:** Implementação de `lse_criar` e `lse_tamanho` em `src/lse.c` com representação opaca (`struct lse`) e alocação zerada (`calloc`).
- **Gabriel José:** Implementação de `lse_primeiro` e `lse_destruir` (lista vazia), execução de `test_m02` e registro dos contratos iniciais.

## Missão 03 (M03) — Inserção no Início, Percurso e Callback
- **Maria Eduarda:** Implementação de `lse_inserir_inicio` e `lse_percorrer` com encadeamento de nós (`t_elem`) e callback `t_visitar`.
- **Gabriel José:** Extensão de `lse_destruir` com callback opcional para cargas, escrita dos testes em `missoes/M03/test_m03.c` e checagem de memória.

## Missão 04 (M04) — Inserção no Fim, Busca e Remoções
- **Maria Eduarda:** Implementação de `lse_inserir_fim` e `lse_buscar` via `t_comparador` e desenho dos diagramas de ponteiros (0, 1 e 3 nós) em `docs/arquitetura.md`.
- **Gabriel José:** Implementação de `lse_remover_inicio` e `lse_remover` (cabeça, meio e cauda), testes em `missoes/M04/test_m04.c` e regressão (`M03`–`M04`).

## Missão 05 (M05) — Inserção Ordenada Estável
- **Maria Eduarda:** Implementação de `lse_inserir_ordenado` em `src/lse.c` com regra de estabilidade (`<= 0`) e análise de complexidade em `docs/arquitetura.md`.
- **Gabriel José:** Escrita dos testes em `missoes/M05/test_m05.c` (vazia, início, meio, fim e duplicados com `musica_t`) e validação com AddressSanitizer.

## Missão 06 (M06) — TAD Pilha por Composição
- **Maria Eduarda:** Implementação de `src/pilha.c` por composição sobre `t_lse` (`criar`, `empilhar`, `desempilhar`, `topo`, `destruir`) com tratamento de falha parcial.
- **Gabriel José:** Criação do teste de intercalação (`teste_intercalacao`) em `missoes/M06/test_m06.c`, regressão (`M03`–`M06`) e atualização dos contratos.

## Missão 07 (M07) — Histórico e Navegação do Player
- **Maria Eduarda:** Criação de `include/player.h` e implementação das operações atômicas `player_criar`, `player_reproduzir` e `player_destruir` em `src/player.c`.
- **Gabriel José:** Implementação de `player_anterior`, `player_avancar` e `player_atual`, escrita de `teste_historico_repetido` em `missoes/M07/test_m07.c` e validação de memória.

## Missão 08 (M08) — TAD Fila FIFO e Otimização O(1) da LSE
- **Maria Eduarda:** Implementação de `src/fila.c` por composição sobre `t_lse` (`criar`, `enfileirar`, `desenfileirar`, `frente`, `destruir`) e testes pré-otimização (`test_m08`).
- **Gabriel José:** Otimização de `src/lse.c` com ponteiro privado `t_elem *fim` ($O(1)$ no fim), revisão dos invariantes em todas as mutações e regressão (`M03`–`M08`).

### Dificuldades Técnicas Superadas em Conjunto
- Alinhamento de assinaturas (`t_comparador`) e estruturas auxiliares nos testes incrementais sob `-Wall -Wextra -Wpedantic`.
- Manutenção dos invariantes de `t_elem *fim` ao esvaziar a lista, remover o último nó ou inserir ordenadamente no final em empates.
- Sincronização paralela do repositório remoto com `git pull --no-rebase` sem perda de histórico.

---
## Missão 09 (M09) — Registro da Dupla
- Integrantes e papéis: Gabriel José e Maria Eduarda.
- Atividades: t_fila *fila no struct player; criação e destruição completas; player_enfileirar, player_proxima e player_proximo; compilação e testes com módulos anteriores.
- Decisão técnica: ordem consultar -> reproduzir -> desenfileirar, para preservar a fila se a reprodução falhar.
- Problema encontrado e solução: ajuste de sintaxe na verificação de alocação no player_criar e compilação direta via gcc no terminal Ubuntu.

---
## Missão 10 (M10) — Registro da Dupla
- Integrantes e papéis: Gabriel José e Maria Eduarda.
- Atividades: criação de include/persistencia.h e src/persistencia.c; salvar com validação prévia; carregar com leitura por caracteres e limpeza em erro; demonstração em duas execuções (demo_m10 salvar e demo_m10 carregar).
- Decisão técnica: validar todos os registros antes de abrir com "w", para um registro inválido não truncar um arquivo bom.
- Problema encontrado e solução: correção de operadores lógicos || na validação/parsing em persistencia.c e compilação sem avisos com -std=c11 -Wall -Wextra -Wpedantic.