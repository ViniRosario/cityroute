#ifndef TIPOS_H
#define TIPOS_H
#include <stddef.h>
#define TAM_NOME_LOCAL 64

typedef enum { PRIORIDADE_EXPRESSA=1, PRIORIDADE_VIP,
               PRIORIDADE_CONVENCIONAL } Prioridade;

typedef enum { STATUS_OK, STATUS_ERRO_PARAMETRO, STATUS_ERRO_MEMORIA,
    STATUS_ERRO_DUPLICADO, STATUS_ERRO_NAO_ENCONTRADO,
    STATUS_ERRO_DESTINO_INEXISTENTE, STATUS_ERRO_PEDIDOS_PENDENTES,
    STATUS_ERRO_VAZIO } Status;

typedef struct {
    int id_ponto; char nome_local[TAM_NOME_LOCAL];
    double latitude, longitude;
} PontoEntrega;

typedef struct {
    int cod_rastreio, prioridade; unsigned long ordem_chegada;
    float peso; int id_destino; float valor;
} Pedido;

/*
 * Notacao usada nas analises de complexidade dos cabecalhos:
 * p: pontos na BST; h: altura da BST; m: pedidos pendentes no heap;
 * k: pedidos despachados no historico; n: tamanho do vetor;
 * N: maior volume do teste comparativo.
 */

/*
 * Funcao : pedido_tem_precedencia
 * Complexidade Temporal : O(1) em todos os casos
 * Compara prioridade (e ordem_chegada no desempate) entre dois pedidos.
 */
int pedido_tem_precedencia(const Pedido *a, const Pedido *b);

/*
 * Funcao : pedido_validar
 * Complexidade Temporal : O(1) em todos os casos
 * Valida prioridade, peso e valor dentro dos limites permitidos.
 */
Status pedido_validar(int prioridade, float peso, float valor);

/*
 * Funcao : ponto_validar
 * Complexidade Temporal : O(1) em todos os casos
 * Valida os campos do ponto (examina no maximo TAM_NOME_LOCAL bytes do nome).
 */
Status ponto_validar(int id_ponto, const char *nome_local, double latitude,
    double longitude);

/*
 * Funcao : prioridade_nome
 * Complexidade Temporal : O(1) em todos os casos
 * Retorna o nome textual correspondente a classe de prioridade.
 */
const char *prioridade_nome(int prioridade);

/*
 * Funcao : status_mensagem
 * Complexidade Temporal : O(1) em todos os casos
 * Retorna a mensagem descritiva correspondente ao codigo de Status.
 */
const char *status_mensagem(Status status);

/*
 * Funcao : ponto_imprimir
 * Complexidade Temporal : O(1) em todos os casos
 * Imprime os dados formatados de um ponto de entrega.
 */
void ponto_imprimir(const PontoEntrega *ponto);

/*
 * Funcao : pedido_imprimir
 * Complexidade Temporal : O(1) em todos os casos
 * Imprime os dados formatados de um pedido.
 */
void pedido_imprimir(const Pedido *pedido);
#endif
