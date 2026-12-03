#include <time.h>
#include <stdint.h>
#include <stdlib.h>
#include "ordenacao.h"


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
    if (a == NULL || b == NULL)
        return 0;

    if (criterio == ORD_POR_VALOR) {
        if (a->valor < b->valor)
            return -1;
        if (a->valor > b->valor)
            return 1;
    }
    if (a->cod_rastreio < b->cod_rastreio)
        return -1;
    if (a->cod_rastreio > b->cod_rastreio)
        return 1;
    return 0;
}

/*
 * Ordena v[0..n-1] in place, em ordem crescente. Estavel.
 * metricas->trocas conta todas as escritas de pedidos em vetores.
 */
Status insertion_sort(Pedido *v, size_t n, CriterioOrdenacao criterio, MetricasOrdenacao *metricas)
{
    MetricasOrdenacao local;
    size_t i, j;
    clock_t inicio;

    if (metricas == NULL)
        metricas = &local;
    metricas->comparacoes = 0;
    metricas->trocas = 0;
    metricas->tempo_ms = 0.0;

    if (!criterio_valido(criterio))
        return STATUS_ERRO_PARAMETRO;
    if (v == NULL && n > 0)
        return STATUS_ERRO_PARAMETRO;

    inicio = clock();
    for (i = 1; i < n; i++) {
        Pedido chave = v[i];

        j = i;
        while (j > 0) {
            metricas->comparacoes++;
            if (pedido_comparar(&v[j - 1], &chave, criterio) <= 0)
                break;
            v[j] = v[j - 1];                 /* desloca para a direita */
            metricas->trocas++;
            j--;
        }
        v[j] = chave;
        metricas->trocas++;
    }
    metricas->tempo_ms = (double)(clock() - inicio) * 1000.0 / (double)CLOCKS_PER_SEC;
    return STATUS_OK;
}

/* Intervalo [inicio, fim): cada metade ja esta ordenada ao intercalar. */
static void ordenar_metades(Pedido *v, Pedido *aux, size_t inicio, size_t fim,
                            CriterioOrdenacao criterio, MetricasOrdenacao *m)
{
    if (fim - inicio < 2)
        return;
    size_t meio = inicio + (fim - inicio) / 2;
    ordenar_metades(v, aux, inicio, meio, criterio, m);
    ordenar_metades(v, aux, meio, fim, criterio, m);

    size_t esq = inicio, dir = meio, k = inicio;
    while (esq < meio && dir < fim) {
        m->comparacoes++;
        if (pedido_comparar(&v[esq], &v[dir], criterio) <= 0)
            aux[k++] = v[esq++];
        else
            aux[k++] = v[dir++];
    }
    while (esq < meio) aux[k++] = v[esq++];
    while (dir < fim) aux[k++] = v[dir++];
    for (k = inicio; k < fim; k++) v[k] = aux[k];
    /* Cada pedido foi escrito uma vez em aux e outra em v. */
    m->trocas += 2UL * (fim - inicio);
}

Status merge_sort(Pedido *v, size_t n, CriterioOrdenacao criterio, MetricasOrdenacao *metricas)
{
    MetricasOrdenacao local = {0};
    if (metricas == NULL)
        metricas = &local;
    *metricas = (MetricasOrdenacao){0};
    if (!criterio_valido(criterio) || (n > 0 && v == NULL))
        return STATUS_ERRO_PARAMETRO;
    if (n < 2)
        return STATUS_OK;
    if (n > SIZE_MAX / sizeof *v)
        return STATUS_ERRO_MEMORIA;

    clock_t inicio = clock();
    Pedido *aux = malloc(n * sizeof *aux);
    if (aux == NULL)
        return STATUS_ERRO_MEMORIA;
    ordenar_metades(v, aux, 0, n, criterio, metricas);
    free(aux);
    metricas->tempo_ms = (double)(clock() - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return STATUS_OK;
}

/* Retorna 1 se v esta em ordem nao decrescente segundo o criterio. */
int vetor_ordenado(const Pedido *v, size_t n, CriterioOrdenacao criterio)
{
    size_t i;

    if (v == NULL)
        return n == 0;
    for (i = 1; i < n; i++) {
        if (pedido_comparar(&v[i - 1], &v[i], criterio) > 0)
            return 0;
    }
    return 1;
}
