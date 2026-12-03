#ifndef HEAP_H
#define HEAP_H
#include "tipos.h"

typedef struct { Pedido *dados; size_t tamanho, capacidade; } HeapPedidos;

/*
 * Funcao : heap_criar
 * Complexidade Temporal : O(1) em todos os casos
 * Aloca a estrutura do heap com a capacidade inicial informada.
 */
HeapPedidos *heap_criar(size_t capacidade_inicial);

/*
 * Funcao : heap_destruir
 * Complexidade Temporal : O(1) em todos os casos
 * Libera o vetor interno de pedidos e o descritor do heap.
 */
void heap_destruir(HeapPedidos *heap);

/*
 * Funcao : heap_tamanho
 * Complexidade Temporal : O(1) em todos os casos
 * Retorna a quantidade atual de pedidos pendentes no heap.
 */
size_t heap_tamanho(const HeapPedidos *heap);

/*
 * Funcao : heap_vazio
 * Complexidade Temporal : O(1) em todos os casos
 * Retorna diferente de zero se o heap estiver vazio, ou 0 caso contrario.
 */
int heap_vazio(const HeapPedidos *heap);

/*
 * Funcao : heap_inserir
 * Complexidade Temporal : O(log m) amortizado / O(m) pior caso (expansao do vetor)
 * Insere um pedido mantendo a propriedade de prioridade do heap.
 */
Status heap_inserir(HeapPedidos *heap, const Pedido *pedido);

/*
 * Funcao : heap_consultar_topo
 * Complexidade Temporal : O(1) em todos os casos
 * Copia o pedido mais prioritario (dados[0]) para saida sem remove-lo.
 */
Status heap_consultar_topo(const HeapPedidos *heap, Pedido *saida);

/*
 * Funcao : heap_remover_topo
 * Complexidade Temporal : O(log m) em todos os casos
 * Remove o pedido do topo, copia para saida e restaura a propriedade do heap.
 */
Status heap_remover_topo(HeapPedidos *heap, Pedido *saida);

/*
 * Funcao : heap_existe_destino
 * Complexidade Temporal : O(m) pior caso
 * Verifica linearmente se existe algum pedido pendente para id_destino.
 */
int heap_existe_destino(const HeapPedidos *heap, int id_destino);

/*
 * Funcao : heap_exibir
 * Complexidade Temporal : O(m) em todos os casos
 * Imprime todos os pedidos pendentes na ordem atual do vetor do heap.
 */
void heap_exibir(const HeapPedidos *heap);
#endif
