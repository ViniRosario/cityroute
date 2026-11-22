#include "historico.h"

Historico *historico_criar(void)
{
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

void historico_destruir(Historico *hist)
{
    (void)hist;
    /* TODO (Etapa 2): implementar. */
}

size_t historico_tamanho(const Historico *hist)
{
    (void)hist;
    /* TODO (Etapa 2): implementar. */
    return 0;
}

Status historico_registrar(Historico *hist, const Pedido *pedido)
{
    (void)hist;
    (void)pedido;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

void historico_listar(const Historico *hist)
{
    (void)hist;
    /* TODO (Etapa 2): implementar. */
}

const Pedido *historico_buscar(const Historico *hist, int cod_rastreio)
{
    (void)hist;
    (void)cod_rastreio;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

Pedido *historico_copiar(const Historico *hist, size_t *qtd_saida)
{
    (void)hist;
    (void)qtd_saida;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}
