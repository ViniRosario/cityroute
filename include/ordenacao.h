#ifndef ORDENACAO_H
#define ORDENACAO_H
#include "tipos.h"
typedef enum { ORD_POR_COD_RASTREIO=1, ORD_POR_VALOR } CriterioOrdenacao;
typedef struct {
    unsigned long comparacoes, trocas; double tempo_ms;
} MetricasOrdenacao;
/* T: O(1): compara até dois campos. */
int pedido_comparar(const Pedido *a, const Pedido *b, CriterioOrdenacao criterio);
/* T: O(n²): até n(n-1)/2 deslocamentos; melhor O(n). */
Status insertion_sort(Pedido *v, size_t n, CriterioOrdenacao criterio,
    MetricasOrdenacao *metricas);
/* T: O(n log n): intercala n itens por nível. */
Status merge_sort(Pedido *v, size_t n, CriterioOrdenacao criterio,
    MetricasOrdenacao *metricas);
/* T: O(n): compara vizinhos. */
int vetor_ordenado(const Pedido *v, size_t n, CriterioOrdenacao criterio);
#endif
