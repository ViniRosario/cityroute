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
/* T = tempo no pior caso. p: pontos; h: altura da BST; m: pendentes;
   k: despachados; n: tamanho do vetor; N: maior volume do teste. */
/* T: O(1): compara até dois campos. */
int pedido_tem_precedencia(const Pedido *a, const Pedido *b);
/* T: O(1): verifica limites fixos. */
Status pedido_validar(int prioridade, float peso, float valor);
/* T: O(1): examina no máximo 64 bytes do nome. */
Status ponto_validar(int id_ponto, const char *nome_local, double latitude,
    double longitude);
/* T: O(1): três classes. */
const char *prioridade_nome(int prioridade);
/* T: O(1): conjunto fixo de códigos. */
const char *status_mensagem(Status status);
/* T: O(1): registro de tamanho limitado. */
void ponto_imprimir(const PontoEntrega *ponto);
/* T: O(1): número fixo de campos. */
void pedido_imprimir(const Pedido *pedido);
#endif
