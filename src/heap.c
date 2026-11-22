#include "heap.h"

HeapPedidos *heap_criar(size_t capacidade_inicial)
{
    (void)capacidade_inicial;
    /* TODO (Etapa 2): implementar. */
    return NULL;
}

void heap_destruir(HeapPedidos *heap)
{
    (void)heap;
    /* TODO (Etapa 2): implementar. */
}

size_t heap_tamanho(const HeapPedidos *heap)
{
    (void)heap;
    /* TODO (Etapa 2): implementar. */
    return 0;
}

int heap_vazio(const HeapPedidos *heap)
{
    (void)heap;
    /* TODO (Etapa 2): implementar. */
    return 0;
}

Status heap_inserir(HeapPedidos *heap, const Pedido *pedido)
{
    (void)heap;
    (void)pedido;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status heap_consultar_topo(const HeapPedidos *heap, Pedido *saida)
{
    (void)heap;
    (void)saida;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

Status heap_remover_topo(HeapPedidos *heap, Pedido *saida)
{
    (void)heap;
    (void)saida;
    /* TODO (Etapa 2): implementar. */
    return STATUS_ERRO_PARAMETRO;
}

int heap_existe_destino(const HeapPedidos *heap, int id_destino)
{
    (void)heap;
    (void)id_destino;
    /* TODO (Etapa 2): implementar. */
    return 0;
}

void heap_exibir(const HeapPedidos *heap)
{
    (void)heap;
    /* TODO (Etapa 2): implementar. */
}
