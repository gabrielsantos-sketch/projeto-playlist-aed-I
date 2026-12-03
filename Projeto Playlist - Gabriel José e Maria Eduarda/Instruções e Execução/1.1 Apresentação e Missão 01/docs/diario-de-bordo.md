# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis:
- Objetivo:
- O que implementamos:
- Decisão técnica e justificativa:
- Problema encontrado e solução:
- Evidências de testes:
- Próxima ação:

> Duplicar esta seção a cada missão e alternar os papéis na dupla.

## M02
- **Data:** 26/11/2026
- **Atividades realizadas:**
  - Extração segura do pacote incremental da M02 em `missoes/M02/` utilizando `unzip -n`, preservando integralmente o código-fonte e os arquivos da M01.
  - Execução inicial da suíte `TESTE_INCREMENTAL_M02.c` confirmando a falha esperada na asserção `l != NULL` antes da implementação.
  - Implementação das operações fundamentais do TAD LSE em `src/lse.c` (`lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`).
  - Validação da suíte incremental de contrato (`make -f missoes/M02/Makefile.incremental test_m02`).
  - Atualização incremental da documentação técnica (`contratos.md`, `arquitetura.md`, `diario-de-bordo.md` e `relatorio-testes.md`).

## M03 — Registro da Missão
- **Data:** 27/11/2026
- **Implementado:** declaração de `t_visitar` e `lse_percorrer` em `include/lse.h`; implementação de `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir` com callback em `src/lse.c`.
- **Dificuldades e soluções:** ajuste das declarações de interface no cabeçalho e estruturação dos casos de teste em `missoes/M03/test_m03.c` cobrindo cargas `int`, structs semelhantes a `t_musica`, carga `NULL` e destruição no heap.

---

## Missão 04 (M04) — Registro da Dupla
- **Integrantes:** Maria Eduarda Carmin da Penha e Gabriel José
- **Atividades:** Extração do kit M04; desenho dos ponteiros nas remoções (0, 1 e 3 nós); implementação de `lse_inserir_fim`, `lse_remover_inicio`, `lse_buscar` e `lse_remover` em `src/lse.c`; testes em `missoes/M04/test_m04.c` e regressão em `missoes/M03/test_m03.c`; validação de memória com `-fsanitize=address`; atualização dos docs.

---

## Missão 05 (M05) — Registro da Dupla
- Integrantes: Maria Eduarda Carmin da Penha e Gabriel José.
- Atividades: implementação de lse_inserir_ordenado em src/lse.c; testes e regressão (M03-M05) com AddressSanitizer; atualização dos docs.

---

## Missão 06 (M06) — Registro da Dupla
- Integrantes: Maria Eduarda Carmin da Penha e Gabriel José.
- Atividades: implementação de src/pilha.c por composição sobre t_lse; criação do teste teste_intercalacao; validação de regressão (M03-M06) e AddressSanitizer; atualização dos docs.

---

## Missão 07 (M07) — Registro da Dupla
- Integrantes: Maria Eduarda Carmin da Penha e Gabriel José.
- Atividades: criação de include/player.h e src/player.c por composição sobre t_pilha; teste próprio teste_historico_repetido; validação de regressão (M03-M07) e AddressSanitizer; atualização dos docs.

---

## Missão 08 (M08) — Registro da Dupla
- Integrantes: Maria Eduarda Carmin da Penha e Gabriel José.
- Atividades: implementação de src/fila.c por composição; validação pré-otimização; acréscimo de t_elem *fim em src/lse.c; regressão (M03-M08) com AddressSanitizer; atualização dos docs.

### Dificuldades Técnicas Superadas (M04–M08)
- **Sincronização de assinaturas:** Alinhamento do tipo `t_comparador` e de estruturas auxiliares nos testes incrementais sob `-Wall -Wextra -Wpedantic`.
- **Invariantes do ponteiro `fim` (M08):** Garantia de atualização de `l->fim` ao remover o último nó, esvaziar o único nó (`inicio = fim = NULL`) ou inserir ordenadamente no final em empates.
- **Fluxo colaborativo Git:** Uso de `git pull --no-rebase` para integrar commits paralelos da dupla sem perda de histórico.
