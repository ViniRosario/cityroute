# CityRoute C

Sistema de Logística Urbana e Gerenciamento de Pedidos — projeto de **Estrutura de Dados**
(UESC, 2026.2, Profa. Luenne Nailam). Linguagem C pura (C99).

**Equipe:** Arthur Amaral Correia de Almeida, Davi Araujo Faria Alves,
José Vinícius Jesus do Rosário, Matheus Santiago Dutra.

## Estrutura

```
cityroute/
├── include/        # arquivos .h (Etapa 1: protótipos + complexidades)
├── src/            # implementações .c (Etapa 2)
├── tests/          # testes (Etapa 3)
├── docs/           # relatório da Etapa 1
├── main.c          # menu interativo
├── Makefile
└── README.md
```

| Módulo | Estrutura / papel | Requisitos |
|---|---|---|
| `tipos` | PontoEntrega, Pedido, enums, validações, impressão | — |
| `bst` | Árvore binária de busca recursiva (pontos de entrega) | RF-01 a RF-03.1 |
| `heap` | Heap mínimo (fila de pedidos pendentes) | RF-04 a RF-07 |
| `historico` | Vetor dinâmico (pedidos despachados) | RF-08 a RF-10 |
| `ordenacao` | Insertion Sort O(n²) e Merge Sort O(n log n) | RF-11, RF-12 |
| `relatorio` | Relatório ordenado e comparação de algoritmos | RF-11, RF-12 |
| `sistema` | Integra BST + heap + histórico; carga inicial | RF-04, RF-06, RF-13 |

Regra de dependência (RNF-02): `bst`, `heap` e `historico` **não** incluem uns aos outros;
só `sistema` os integra.

## Compilar e executar

```
make            # compila com -std=c99 -Wall -Wextra -Wpedantic
make run
make debug      # com AddressSanitizer/UBSan (use ao desenvolver)
make valgrind   # teste de vazamentos
make clean
```

## Status

- [x] Etapa 1 — modelagem e TADs (headers e relatório)
- [ ] Etapa 2 — implementação e integração (funções em `src/*.c` estão como stubs `TODO`)
- [ ] Etapa 3 — testes, relatório final e defesa oral (07/12)
