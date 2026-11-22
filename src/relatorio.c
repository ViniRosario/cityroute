#include "relatorio.h"

Status relatorio_gerar_ordenado(const Historico *hist, CriterioOrdenacao criterio, AlgoritmoOrdenacao algoritmo, MetricasOrdenacao *metricas)
{
    (void)hist;
    (void)criterio;
    (void)algoritmo;
    (void)metricas;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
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
