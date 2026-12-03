#ifndef RELATORIO_H
#define RELATORIO_H
#include "historico.h"
#include "ordenacao.h"

typedef enum { ALG_INSERTION_SORT=1, ALG_MERGE_SORT } AlgoritmoOrdenacao;

/*
 * Funcao : relatorio_gerar_ordenado
 * Complexidade Temporal : O(k^2) pior caso com Insertion Sort / O(k log k) com Merge Sort
 * Copia o historico (O(k)), ordena a copia sem alterar o original e exibe o relatorio.
 */
Status relatorio_gerar_ordenado(const Historico *hist,
    CriterioOrdenacao criterio, AlgoritmoOrdenacao algoritmo, MetricasOrdenacao *metricas);

/*
 * Funcao : relatorio_gerar_pedidos_aleatorios
 * Complexidade Temporal : O(n) em todos os casos
 * Aloca e preenche um vetor com n pedidos aleatorios para testes de desempenho.
 */
Pedido *relatorio_gerar_pedidos_aleatorios(size_t n, unsigned int semente);

/*
 * Funcao : relatorio_comparar_algoritmos
 * Complexidade Temporal : O(N^2) pior caso
 * Compara Insertion Sort e Merge Sort para volumes crescentes ate o maior volume N.
 */
Status relatorio_comparar_algoritmos(CriterioOrdenacao criterio,
    unsigned int semente);
#endif
