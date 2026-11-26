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
