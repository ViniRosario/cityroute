#include <time.h>
#include "ordenacao.h"

/* ------------------------------------------------------------------ */
/* Integrante 3: pedido_comparar, insertion_sort, vetor_ordenado       */
/* Integrante 4: merge_sort (mantido como stub abaixo)                 */
/* ------------------------------------------------------------------ */

static int criterio_valido(CriterioOrdenacao criterio)
{
    return criterio == ORD_POR_COD_RASTREIO || criterio == ORD_POR_VALOR;
}

/*
 * Retorna <0, 0 ou >0. No criterio por valor, o empate e desfeito pelo
 * cod_rastreio, o que torna a ordem final deterministica. As comparacoes
 * evitam subtracao para nao haver overflow de int.
 */
int pedido_comparar(const Pedido *a, const Pedido *b, CriterioOrdenacao criterio)
{
    if (a == NULL || b == NULL) return 0;

    if (criterio == ORD_POR_VALOR) {
        if (a->valor < b->valor) return -1;
        if (a->valor > b->valor) return 1;
    }
    if (a->cod_rastreio < b->cod_rastreio) return -1;
    if (a->cod_rastreio > b->cod_rastreio) return 1;
    return 0;
}

/*
 * Ordena v[0..n-1] in place, em ordem crescente. Estavel.
 * metricas->trocas conta os deslocamentos de elementos (ver ordenacao.h).
 */
Status insertion_sort(Pedido *v, size_t n, CriterioOrdenacao criterio, MetricasOrdenacao *metricas)
{
    MetricasOrdenacao local;
    size_t i, j;
    clock_t inicio;

    if (metricas == NULL) metricas = &local;
    metricas->comparacoes = 0;
    metricas->trocas = 0;
    metricas->tempo_ms = 0.0;

    if (!criterio_valido(criterio)) return STATUS_ERRO_PARAMETRO;
    if (v == NULL && n > 0) return STATUS_ERRO_PARAMETRO;

    inicio = clock();
    for (i = 1; i < n; i++) {
        Pedido chave = v[i];

        j = i;
        while (j > 0) {
            metricas->comparacoes++;
            if (pedido_comparar(&v[j - 1], &chave, criterio) <= 0) break;
            v[j] = v[j - 1];                 /* desloca para a direita */
            metricas->trocas++;
            j--;
        }
        v[j] = chave;
    }
    metricas->tempo_ms = (double)(clock() - inicio) * 1000.0 / (double)CLOCKS_PER_SEC;
    return STATUS_OK;
}

Status merge_sort(Pedido *v, size_t n, CriterioOrdenacao criterio, MetricasOrdenacao *metricas)
{
    (void)v;
    (void)n;
    (void)criterio;
    (void)metricas;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

/* Retorna 1 se v esta em ordem nao decrescente segundo o criterio. */
int vetor_ordenado(const Pedido *v, size_t n, CriterioOrdenacao criterio)
{
    size_t i;

    if (v == NULL) return n == 0;
    for (i = 1; i < n; i++) {
        if (pedido_comparar(&v[i - 1], &v[i], criterio) > 0) return 0;
    }
    return 1;
}
