#ifndef HISTORICO_H
#define HISTORICO_H
#include "tipos.h"

typedef struct { Pedido *itens; size_t tamanho, capacidade; } Historico;

/*
 * Funcao : historico_criar
 * Complexidade Temporal : O(1) em todos os casos
 * Aloca o historico com capacidade inicial fixa.
 */
Historico *historico_criar(void);

/*
 * Funcao : historico_destruir
 * Complexidade Temporal : O(1) em todos os casos
 * Libera o vetor dinamico de pedidos e o descritor do historico.
 */
void historico_destruir(Historico *hist);

/*
 * Funcao : historico_tamanho
 * Complexidade Temporal : O(1) em todos os casos
 * Retorna a quantidade de pedidos despachados registrados no historico.
 */
size_t historico_tamanho(const Historico *hist);

/*
 * Funcao : historico_registrar
 * Complexidade Temporal : O(1) amortizado / O(k) pior caso (expansao do vetor)
 * Adiciona um pedido despachado ao final do vetor dinamico.
 */
Status historico_registrar(Historico *hist, const Pedido *pedido);

/*
 * Funcao : historico_listar
 * Complexidade Temporal : O(k) em todos os casos
 * Imprime todos os pedidos do historico na ordem em que foram despachados.
 */
void historico_listar(const Historico *hist);

/*
 * Funcao : historico_buscar
 * Complexidade Temporal : O(k) pior caso
 * Realiza busca linear por cod_rastreio e retorna ponteiro para o pedido, ou NULL.
 */
const Pedido *historico_buscar(const Historico *hist, int cod_rastreio);

/*
 * Funcao : historico_copiar
 * Complexidade Temporal : O(k) em todos os casos
 * Aloca uma copia independente. Historico vazio: retorna NULL e quantidade zero.
 */
Pedido *historico_copiar(const Historico *hist, size_t *qtd_saida);
#endif
