#include <stdio.h>
#include <float.h>
#include <string.h>
#include "tipos.h"

int pedido_tem_precedencia(const Pedido *a, const Pedido *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a->prioridade != b->prioridade) {
        return a->prioridade < b->prioridade;
    }
    return a->ordem_chegada < b->ordem_chegada; /* empate: FIFO */
}

Status pedido_validar(int prioridade, float peso, float valor)
{
    if (prioridade < 1 || prioridade > 3) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (!(peso > 0 && peso <= FLT_MAX)) { /* recusa NaN tambem */
        return STATUS_ERRO_PARAMETRO;
    }
    if (!(valor >= 0 && valor <= FLT_MAX)) { /* recusa NaN tambem */
        return STATUS_ERRO_PARAMETRO;
    }
    return STATUS_OK;
}

Status ponto_validar(int id_ponto, const char *nome_local, double latitude, double longitude)
{
    const char *fim;

    if (id_ponto <= 0 || nome_local == NULL)
        return STATUS_ERRO_PARAMETRO;

    /* Nome com 1 a 63 bytes: o '\0' tem de aparecer nos primeiros 64 bytes,
       e nao pode ser o primeiro. memchr nunca le alem de TAM_NOME_LOCAL. */
    fim = memchr(nome_local, '\0', TAM_NOME_LOCAL);
    if (fim == NULL || fim == nome_local)
        return STATUS_ERRO_PARAMETRO;

    /* Escrito como !(dentro do intervalo) para tambem recusar NaN,
       que da falso em qualquer comparacao. */
    if (!(latitude >= -90.0 && latitude <= 90.0))
        return STATUS_ERRO_PARAMETRO;
    if (!(longitude >= -180.0 && longitude <= 180.0))
        return STATUS_ERRO_PARAMETRO;

    return STATUS_OK;
}

const char *prioridade_nome(int prioridade)
{
    switch (prioridade) {
    case PRIORIDADE_EXPRESSA:
        return "Expressa";
    case PRIORIDADE_VIP:
        return "VIP";
    case PRIORIDADE_CONVENCIONAL:
        return "Convencional";
    default:
        return "Desconhecida";
    }
}

const char *status_mensagem(Status status)
{
    switch (status) {
    case STATUS_OK:
        return "Operacao realizada com sucesso.";
    case STATUS_ERRO_PARAMETRO:
        return "Dados invalidos.";
    case STATUS_ERRO_MEMORIA:
        return "Memoria insuficiente.";
    case STATUS_ERRO_DUPLICADO:
        return "Codigo ja cadastrado.";
    case STATUS_ERRO_NAO_ENCONTRADO:
        return "Registro nao encontrado.";
    case STATUS_ERRO_DESTINO_INEXISTENTE:
        return "Ponto de destino nao cadastrado.";
    case STATUS_ERRO_PEDIDOS_PENDENTES:
        return "Ha pedidos pendentes para este ponto.";
    case STATUS_ERRO_VAZIO:
        return "Nao ha pedidos na fila.";
    }
    return "Status desconhecido.";
}

void ponto_imprimir(const PontoEntrega *ponto)
{
    if (ponto == NULL)
        return;
    printf("Ponto %d | %s | lat %.6f | lon %.6f\n", ponto->id_ponto,
           ponto->nome_local, ponto->latitude, ponto->longitude);
}

void pedido_imprimir(const Pedido *pedido)
{
    if (pedido == NULL) {
        return;
    }
    printf("Cod %d | %s | peso %.2f kg | destino %d | valor %.2f\n",
           pedido->cod_rastreio, prioridade_nome(pedido->prioridade),
           (double)pedido->peso, pedido->id_destino, (double)pedido->valor);
}
