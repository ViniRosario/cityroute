#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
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

    if (metricas == NULL)
        metricas = &local;
    if (hist == NULL)
        return STATUS_ERRO_PARAMETRO;
    if (criterio != ORD_POR_COD_RASTREIO && criterio != ORD_POR_VALOR)
        return STATUS_ERRO_PARAMETRO;
    if (algoritmo != ALG_INSERTION_SORT && algoritmo != ALG_MERGE_SORT)
        return STATUS_ERRO_PARAMETRO;
    if (historico_tamanho(hist) == 0)
        return STATUS_ERRO_VAZIO;

    copia = historico_copiar(hist, &n);
    if (copia == NULL)
        return STATUS_ERRO_MEMORIA;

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
    if (n == 0 || n > INT_MAX || n > SIZE_MAX / sizeof(Pedido))
        return NULL;
    Pedido *base = malloc(n * sizeof *base);
    if (base == NULL)
        return NULL;

    srand(semente);
    for (size_t i = 0; i < n; i++) {
        base[i].cod_rastreio = (int)i + 1;
        base[i].ordem_chegada = (unsigned long)i;
        base[i].prioridade = 1 + rand() % 3;
        base[i].peso = (1 + rand() % 5000) / 100.0f;
        base[i].valor = (rand() % 30000) / 100.0f;
        base[i].id_destino = 1 + rand() % 100;
    }
    /* Embaralhar tambem os codigos evita favorecer o Insertion Sort. */
    for (size_t i = n; i > 1; i--) {
        size_t j = (size_t)((rand() / (RAND_MAX + 1.0)) * i);
        Pedido tmp = base[i - 1];
        base[i - 1] = base[j];
        base[j] = tmp;
    }
    return base;
}

Status relatorio_comparar_algoritmos(CriterioOrdenacao criterio, unsigned int semente)
{
    const size_t volumes[] = {100, 1000, 10000};
    if (criterio != ORD_POR_VALOR && criterio != ORD_POR_COD_RASTREIO)
        return STATUS_ERRO_PARAMETRO;

    puts("N       Algoritmo      Tempo (ms)   Comparacoes   Trocas (escritas)");
    for (size_t i = 0; i < sizeof volumes / sizeof volumes[0]; i++) {
        size_t n = volumes[i];
        Pedido *a = relatorio_gerar_pedidos_aleatorios(n, semente);
        if (a == NULL)
            return STATUS_ERRO_MEMORIA;
        Pedido *b = malloc(n * sizeof *b);
        if (b == NULL) {
            free(a);
            return STATUS_ERRO_MEMORIA;
        }
        memcpy(b, a, n * sizeof *b);
        MetricasOrdenacao ins, merge;
        Status st = insertion_sort(a, n, criterio, &ins);
        if (st == STATUS_OK)
            st = merge_sort(b, n, criterio, &merge);
        free(a);
        free(b);
        if (st != STATUS_OK)
            return st;
        printf("%-7lu %-13s %10.3f %13lu %17lu\n", (unsigned long)n,
               "Insertion", ins.tempo_ms, ins.comparacoes, ins.trocas);
        printf("%-7lu %-13s %10.3f %13lu %17lu\n", (unsigned long)n,
               "Merge", merge.tempo_ms, merge.comparacoes, merge.trocas);
    }
    return STATUS_OK;
}
