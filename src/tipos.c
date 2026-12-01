#include <stdio.h>
#include <string.h>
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
    const char *fim;

    if (id_ponto <= 0 || nome_local == NULL) return STATUS_ERRO_PARAMETRO;

    /* Nome com 1 a 63 bytes: o '\0' tem de aparecer nos primeiros 64 bytes,
       e nao pode ser o primeiro. memchr nunca le alem de TAM_NOME_LOCAL. */
    fim = memchr(nome_local, '\0', TAM_NOME_LOCAL);
    if (fim == NULL || fim == nome_local) return STATUS_ERRO_PARAMETRO;

    /* Escrito como !(dentro do intervalo) para tambem recusar NaN,
       que da falso em qualquer comparacao. */
    if (!(latitude >= -90.0 && latitude <= 90.0)) return STATUS_ERRO_PARAMETRO;
    if (!(longitude >= -180.0 && longitude <= 180.0)) return STATUS_ERRO_PARAMETRO;

    return STATUS_OK;
}

const char *prioridade_nome(int prioridade)
{
    (void)prioridade;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

const char *status_mensagem(Status status)
{
    switch (status) {
    case STATUS_OK:                       return "Operacao realizada com sucesso.";
    case STATUS_ERRO_PARAMETRO:           return "Dados invalidos.";
    case STATUS_ERRO_MEMORIA:             return "Memoria insuficiente.";
    case STATUS_ERRO_DUPLICADO:           return "Codigo ja cadastrado.";
    case STATUS_ERRO_NAO_ENCONTRADO:      return "Registro nao encontrado.";
    case STATUS_ERRO_DESTINO_INEXISTENTE: return "Ponto de destino nao cadastrado.";
    case STATUS_ERRO_PEDIDOS_PENDENTES:   return "Ha pedidos pendentes para este ponto.";
    case STATUS_ERRO_VAZIO:               return "Nao ha pedidos na fila.";
    }
    return "Status desconhecido.";
}

void ponto_imprimir(const PontoEntrega *ponto)
{
    if (ponto == NULL) return;
    printf("Ponto %d | %s | lat %.6f | lon %.6f\n", ponto->id_ponto,
           ponto->nome_local, ponto->latitude, ponto->longitude);
}

void pedido_imprimir(const Pedido *pedido)
{
    (void)pedido;
    /* TODO (Etapa 2): implementar. */
}
