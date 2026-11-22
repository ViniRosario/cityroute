#ifndef HEAP_H
#define HEAP_H
#include "tipos.h"
typedef struct { Pedido *dados; size_t tamanho, capacidade; } HeapPedidos;
/* T: O(1) no modelo de malloc sem inicializar as posições. */
HeapPedidos *heap_criar(size_t capacidade_inicial);
/* T: O(1): dois free, sem elementos alocados individualmente. */
void heap_destruir(HeapPedidos *heap);
/* T: O(1): lê um campo. */
size_t heap_tamanho(const HeapPedidos *heap);
/* T: O(1): consulta o tamanho. */
int heap_vazio(const HeapPedidos *heap);
/* T: O(m) ao expandir; O(log m) amortizado pela subida. */
Status heap_inserir(HeapPedidos *heap, const Pedido *pedido);
/* T: O(1): lê dados[0]. */
Status heap_consultar_topo(const HeapPedidos *heap, Pedido *saida);
/* T: O(log m): desce até a altura do heap. */
Status heap_remover_topo(HeapPedidos *heap, Pedido *saida);
/* T: O(m): varre a fila por destino. */
int heap_existe_destino(const HeapPedidos *heap, int id_destino);
/* T: O(m): percorre o vetor. */
void heap_exibir(const HeapPedidos *heap);
#endif
