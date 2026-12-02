#include <stdio.h>
#include <stdlib.h>
#include "relatorio.h"

/*
 * RF-11: ordena uma COPIA do historico e imprime o relatorio; a estrutura
 * original do historico nao e alterada. Se metricas != NULL, recebe os
 * contadores e o tempo da ordenacao.
 */
Status relatorio_gerar_ordenado(const Historico *hist, CriterioOrdenacao criterio, AlgoritmoOrdenacao algoritmo, MetricasOrdenacao *metricas)
{
    MetricasOrdenacao local;
    Pedido *copia;
    size_t n, i;
    Status st;

    if (metricas == NULL) metricas = &local;
    if (hist == NULL) return STATUS_ERRO_PARAMETRO;
    if (criterio != ORD_POR_COD_RASTREIO && criterio != ORD_POR_VALOR)
        return STATUS_ERRO_PARAMETRO;
    if (algoritmo != ALG_INSERTION_SORT && algoritmo != ALG_MERGE_SORT)
        return STATUS_ERRO_PARAMETRO;
    if (historico_tamanho(hist) == 0) return STATUS_ERRO_VAZIO;

    copia = historico_copiar(hist, &n);
    if (copia == NULL) return STATUS_ERRO_MEMORIA;

    if (algoritmo == ALG_INSERTION_SORT)
        st = insertion_sort(copia, n, criterio, metricas);
    else
        st = merge_sort(copia, n, criterio, metricas);
    if (st != STATUS_OK) {
        free(copia);
        return st;
    }

    printf("--- Relatorio ordenado por %s (%s) ---\n",
           criterio == ORD_POR_VALOR ? "valor" : "codigo de rastreio",
           algoritmo == ALG_INSERTION_SORT ? "Insertion Sort" : "Merge Sort");
    for (i = 0; i < n; i++) pedido_imprimir(&copia[i]);
    printf("Total: %zu pedido(s) | comparacoes: %lu | trocas: %lu | tempo: %.3f ms\n",
           n, metricas->comparacoes, metricas->trocas, metricas->tempo_ms);

    free(copia);
    return STATUS_OK;
}

Pedido *relatorio_gerar_pedidos_aleatorios(size_t n, unsigned int semente)
{
    (void)n;
    (void)semente;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

Status relatorio_comparar_algoritmos(CriterioOrdenacao criterio, unsigned int semente)
{
    (void)criterio;
    (void)semente;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}
