#ifndef RELATORIO_H
#define RELATORIO_H
#include "historico.h"
#include "ordenacao.h"
typedef enum { ALG_INSERTION_SORT=1, ALG_MERGE_SORT } AlgoritmoOrdenacao;
/* T: O(k²) com Insertion; O(k log k) com Merge; cópia O(k). */
Status relatorio_gerar_ordenado(const Historico *hist,
    CriterioOrdenacao criterio, AlgoritmoOrdenacao algoritmo, MetricasOrdenacao *metricas);
/* T: O(n): preenche o vetor. */
Pedido *relatorio_gerar_pedidos_aleatorios(size_t n, unsigned int semente);
/* T: O(N²): domina a ordenação quadrática no maior volume. */
Status relatorio_comparar_algoritmos(CriterioOrdenacao criterio,
    unsigned int semente);
#endif
