#ifndef ORDENACAO_H
#define ORDENACAO_H
#include "tipos.h"

typedef enum { ORD_POR_COD_RASTREIO=1, ORD_POR_VALOR } CriterioOrdenacao;

typedef struct {
    unsigned long comparacoes, trocas; double tempo_ms;
} MetricasOrdenacao;

/*
 * Funcao : pedido_comparar
 * Complexidade Temporal : O(1) em todos os casos
 * Compara dois pedidos segundo o criterio informado (codigo ou valor).
 */
int pedido_comparar(const Pedido *a, const Pedido *b, CriterioOrdenacao criterio);

/*
 * Funcao : insertion_sort
 * Complexidade Temporal : O(n) melhor caso / O(n^2) medio e pior caso
 * Ordena o vetor de pedidos via Insertion Sort e registra metricas opcionais.
 */
Status insertion_sort(Pedido *v, size_t n, CriterioOrdenacao criterio,
    MetricasOrdenacao *metricas);

/*
 * Funcao : merge_sort
 * Complexidade Temporal : O(n log n) em todos os casos
 * Ordena o vetor de pedidos via Merge Sort e registra metricas opcionais.
 */
Status merge_sort(Pedido *v, size_t n, CriterioOrdenacao criterio,
    MetricasOrdenacao *metricas);

/*
 * Funcao : vetor_ordenado
 * Complexidade Temporal : O(n) pior caso
 * Verifica se o vetor esta ordenado de acordo com o criterio informado.
 */
int vetor_ordenado(const Pedido *v, size_t n, CriterioOrdenacao criterio);
#endif
