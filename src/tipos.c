#include "tipos.h"

int pedido_tem_precedencia(const Pedido *a, const Pedido *b)
{
    (void)a;
    (void)b;
    /* TODO (Etapa 2): implementar. */
    return 0;
}

Status pedido_validar(int prioridade, float peso, float valor)
{
    (void)prioridade;
    (void)peso;
    (void)valor;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status ponto_validar(int id_ponto, const char *nome_local, double latitude, double longitude)
{
    (void)id_ponto;
    (void)nome_local;
    (void)latitude;
    (void)longitude;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

const char *prioridade_nome(int prioridade)
{
    (void)prioridade;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

const char *status_mensagem(Status status)
{
    (void)status;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

void ponto_imprimir(const PontoEntrega *ponto)
{
    (void)ponto;
    /* TODO (Etapa 2): implementar. */
}

void pedido_imprimir(const Pedido *pedido)
{
    (void)pedido;
    /* TODO (Etapa 2): implementar. */
}
