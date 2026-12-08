# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos | ponteiro não nulo e campos corretos | preencher | pendente |

## Casos-limite
- Estrutura vazia:
- Estrutura com um elemento:
- Chave inexistente:
- Falha de alocação (discutir estratégia de simulação):

## Memória
Registrar comandos de compilação, ferramentas utilizadas e problemas corrigidos.

## M02
- **Comando executado:** `make -f missoes/M02/Makefile.incremental test_m02`
- **Resultado ANTES da implementação:**
  - Falha conforme esperado no stub inicial:
  - `m02_incremental: missoes/M02/TESTE_INCREMENTAL_M02.c:8: teste_lista_vazia: Assertion 'l != NULL && "lse_criar deve retornar uma lista valida"' failed.`
- **Resultado DEPOIS da implementação:**
  - Sucesso completo: `M02: teste de contrato passou.` (compilado com `-std=c11 -Wall -Wextra -Wpedantic -g` sem warnings).

## M03 — Resultados dos Testes
- **Comando:** `make -f missoes/M03/Makefile.incremental test_m03`
- **Compilação:** `gcc -std=c11 -Wall -Wextra -Wpedantic` sem erros ou warnings.
- **Cenários validados:** lista vazia, inserção de 1 e 3 elementos (ordem LIFO), independência de tipo (`int` e `t_musica_teste`), carga `NULL`, destruição sem liberar cargas automáticas e destruição com callback no heap.
- **Resultado:** `M03: todos os testes passaram.`

---

## Missão 04 (M04) — Relatório de Testes
- **Execução:** `test_m04` e `test_m03` aprovados (`-Wall -Wextra -Wpedantic`), sem vazamentos no AddressSanitizer (`-fsanitize=address`).
- **Cobertura:** Inserção no fim (vazia/não vazia), busca (início, meio, fim, inexistente sem alterar lista), remoção (início, meio, fim, único nó, duplicadas, inexistente), reinserção, registro `musica_t` e argumentos `NULL`.

---

## Missão 05 (M05) — Relatório de Testes
- Execução: test_m05, test_m04 e test_m03 aprovados (-Wall -Wextra -Wpedantic) e -fsanitize=address sem vazamentos.
- Cobertura: vazia, início, meio, fim, estabilidade (musica_t), argumentos NULL e reinserção.

---

## Missão 06 (M06) — Relatório de Testes
- Execução: test_m06, test_m05, test_m04 e test_m03 aprovados (-Wall -Wextra -Wpedantic) e -fsanitize=address sem vazamentos.
- Cobertura: LIFO, topo não destrutivo, instâncias independentes, propriedade de cargas (callback NULL e free), argumentos NULL e intercalação (A, B, C -> topo/pop C -> push D -> D, B, A).

---

## Missão 07 (M07) — Relatório de Testes
- Execução: test_m07 e regressão (M03-M06) aprovados (-Wall -Wextra -Wpedantic) e -fsanitize=address sem vazamentos.
- Cobertura: navegação linear e ramificada, repetição da mesma referência, múltiplos ocorrências no histórico, instâncias independentes e entradas NULL.

---

## Missão 08 (M08) — Relatório de Testes
- Execução: test_m08 aprovado antes e depois da otimização; regressão (M03-M07) aprovada (-Wall -Wextra -Wpedantic); -fsanitize=address sem vazamentos.
- Cobertura: FIFO, instâncias independentes, propriedade de cargas (callback e free), entradas NULL e operações mistas na LSE validando inicio, fim e tamanho.

### Detalhamento de Casos, Entradas e Resultados (M05–M08)
- **M05 (`test_m05`):** Entradas `{20,10,30,25,5,40}` e duplicados `id=10` ("primeira","segunda","terceira") -> Esperado: ordem `{5,10,20,25,30,40}` e preservação da chegada nos empates -> Obtido: `M05: todos os testes passaram.`
- **M06 (`test_m06`):** Entradas `empilhar(A,B,C)`, `topo()`, `desempilhar()`, `empilhar(D)` -> Esperado: saída `D, B, A` e `liberadas == 2` no callback -> Obtido: `M06: todos os testes passaram.`
- **M07 (`test_m07`):** Entradas `reproduzir(A,B,C)`, `anterior()` 2x, `avancar()`, `reproduzir(D)` -> Esperado: `atual == D`, `avanco` esvaziado e `t_musica` intactas -> Obtido: `M07: todos os testes passaram.`
- **M08 (`test_m08`):** Entradas `enfileirar(A,B)`, `desenfileirar()`, `enfileirar(C)` e operações mistas na LSE -> Esperado: ordem FIFO `A, B, C` e `tamanho == 0` ao esvaziar -> Obtido: `M08: testes aprovados`.

---
## Missão 09 (M09) — Relatório de Testes
- Comando: gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_fila.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/teste_m09 && ./build/teste_m09
- Resultado: compilação sem avisos e test_fila: OK.
- Cobertura: integração de t_fila *fila no player, enfileiramento, consulta e consumo pela fila sem alterar histórico/avanço quando não aplicável.
- Falhas de alocação: não simuladas pelos testes; garantida pela ordem consultar -> reproduzir -> desenfileirar e limpeza no player_criar.

---
## Missão 10 (M10) — Relatório de Testes
- Comando: gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M10/demo_m10.c src/persistencia.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/demo_m10 && ./build/demo_m10 salvar && ./build/demo_m10 carregar
- Resultado: compilação limpa e demonstração aprovada (3 músicas salvas em build/biblioteca.txt e recarregadas/reproduzidas na mesma ordem).
- Cobertura: salvamento em arquivo texto, carregamento da biblioteca em nova lista LSE, destruição do player antes da biblioteca e execução da sessão após carregar.
- Demonstração: demo_m10 salvar e depois demo_m10 carregar, em execuções separadas, mostram a mesma biblioteca.
- Falhas de alocação e escrita tardia: não testadas (o enunciado diz que os testes não as injetam).
- Memória: verificação manual do fluxo de criação e destruição sem vazamentos na demonstração.