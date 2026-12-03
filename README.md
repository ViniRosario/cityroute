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
├── main.c          # cria o sistema, chama o menu e libera a memória
└── README.md
```

| Módulo | Estrutura / papel | Requisitos |
|---|---|---|
| `menu` | Leitura das entradas e seleção das opções do terminal | RF-01 a RF-13 |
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

Abra o terminal na pasta que contém `main.c`. Com o GCC instalado, compile o programa no Windows ou no Linux com o mesmo comando.

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude main.c src/bst.c src/heap.c src/historico.c src/menu.c src/ordenacao.c src/relatorio.c src/sistema.c src/tipos.c -o cityroute.exe
```

Para abrir o menu, execute `.\cityroute.exe` no PowerShell ou `./cityroute.exe` no Linux.

### Testes

Compile os dois programas de teste na mesma pasta.

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude tests/test_bst.c src/bst.c src/tipos.c -o test_bst.exe
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude tests/test_historico_ordenacao.c src/historico.c src/ordenacao.c src/relatorio.c src/tipos.c -o test_hist_ord.exe
```

No PowerShell, execute `.\test_bst.exe` e `.\test_hist_ord.exe`. No Linux, use `./test_bst.exe` e `./test_hist_ord.exe`.

## Status

- **Etapa 1** — Modelagem e interfaces documentadas.
- **Etapa 2** — Módulos implementados e integrados ao menu. A opção 12 compara Insertion Sort e Merge Sort para 100, 1.000 e 10.000 pedidos. A opção 13 gera pontos e pedidos em um sistema vazio.
- **Etapa 3** — Há testes de BST e de histórico/ordenação em `tests/`. A validação geral, a análise de desempenho e o relatório final seguem pendentes.
