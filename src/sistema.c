#include "sistema.h"

Sistema *sistema_criar(void)
{
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

void sistema_destruir(Sistema *sis)
{
    (void)sis;
    /* TODO (Etapa 2): implementar. */
}

Status sistema_cadastrar_ponto(Sistema *sis, int id_ponto, const char *nome_local, double latitude, double longitude)
{
    (void)sis;
    (void)id_ponto;
    (void)nome_local;
    (void)latitude;
    (void)longitude;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

const PontoEntrega *sistema_buscar_ponto(const Sistema *sis, int id_ponto)
{
    (void)sis;
    (void)id_ponto;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

void sistema_listar_pontos(const Sistema *sis)
{
    (void)sis;
    /* TODO (Etapa 2): implementar. */
}

Status sistema_remover_ponto(Sistema *sis, int id_ponto)
{
    (void)sis;
    (void)id_ponto;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status sistema_inserir_pedido(Sistema *sis, int prioridade, float peso, int id_destino, float valor, int *cod_saida)
{
    (void)sis;
    (void)prioridade;
    (void)peso;
    (void)id_destino;
    (void)valor;
    (void)cod_saida;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status sistema_consultar_proximo(const Sistema *sis, Pedido *saida)
{
    (void)sis;
    (void)saida;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status sistema_processar_despacho(Sistema *sis, Pedido *saida)
{
    (void)sis;
    (void)saida;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

void sistema_exibir_pendentes(const Sistema *sis)
{
    (void)sis;
    /* TODO (Etapa 2): implementar. */
}

void sistema_exibir_historico(const Sistema *sis)
{
    (void)sis;
    /* TODO (Etapa 2): implementar. */
}

const Pedido *sistema_buscar_historico(const Sistema *sis, int cod_rastreio)
{
    (void)sis;
    (void)cod_rastreio;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

Status sistema_carga_inicial(Sistema *sis, size_t qtd_pontos, size_t qtd_pedidos, unsigned int semente)
{
    (void)sis;
    (void)qtd_pontos;
    (void)qtd_pedidos;
    (void)semente;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}
