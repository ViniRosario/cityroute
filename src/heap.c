#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "heap.h"

HeapPedidos *heap_criar(size_t capacidade_inicial)
{
    HeapPedidos *heap;

    if (capacidade_inicial == 0) {
        capacidade_inicial = 1;
    }
    if (capacidade_inicial > SIZE_MAX / sizeof(Pedido))
        return NULL;
    heap = malloc(sizeof(HeapPedidos));
    if (heap == NULL) {
        return NULL;
    }
    heap->dados = malloc(capacidade_inicial * sizeof(Pedido));
    if (heap->dados == NULL) {
        free(heap);
        return NULL;
    }
    heap->tamanho = 0;
    heap->capacidade = capacidade_inicial;
    return heap;
}

void heap_destruir(HeapPedidos *heap)
{
    if (heap == NULL) {
        return;
    }
    free(heap->dados);
    free(heap);
}

size_t heap_tamanho(const HeapPedidos *heap)
{
    return heap == NULL ? 0 : heap->tamanho;
}

int heap_vazio(const HeapPedidos *heap)
{
    return heap == NULL || heap->tamanho == 0;
}

Status heap_inserir(HeapPedidos *heap, const Pedido *pedido)
{
    if (heap == NULL || pedido == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (heap->tamanho == heap->capacidade) {
        if (heap->capacidade > SIZE_MAX / sizeof(Pedido) / 2)
            return STATUS_ERRO_MEMORIA;
        size_t nova_cap = heap->capacidade * 2;
        Pedido *tmp = realloc(heap->dados, nova_cap * sizeof(Pedido));
        if (tmp == NULL) {
            return STATUS_ERRO_MEMORIA;
        }
        heap->dados = tmp;
        heap->capacidade = nova_cap;
    }
    // Inserção e lógica de subir
    heap->dados[heap->tamanho] = *pedido;
    size_t i = heap->tamanho;
    heap->tamanho++;

    while (i > 0) {
        size_t pai = (i - 1) / 2;
        if (!pedido_tem_precedencia(&heap->dados[i], &heap->dados[pai])) {
            break;
        }
        Pedido tmp = heap->dados[i];
        heap->dados[i] = heap->dados[pai];
        heap->dados[pai] = tmp;
        i = pai;
    }

    return STATUS_OK;
}

Status heap_consultar_topo(const HeapPedidos *heap, Pedido *saida)
{
    if (heap == NULL || saida == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (heap->tamanho == 0) {
        return STATUS_ERRO_VAZIO;
    }
    *saida = heap->dados[0];
    return STATUS_OK;
}

Status heap_remover_topo(HeapPedidos *heap, Pedido *saida)
{
    if (heap == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (heap->tamanho == 0) {
        return STATUS_ERRO_VAZIO;
    }
    if (saida != NULL) {
        *saida = heap->dados[0];
    }
    
    heap->tamanho--;
    if (heap->tamanho > 0) {
        heap->dados[0] = heap->dados[heap->tamanho];
        
        // Lógica de "descer" incorporada
        size_t i = 0;
        for (;;) {
            size_t esq = 2 * i + 1;
            size_t dir = 2 * i + 2;
            size_t menor = i;

            if (esq < heap->tamanho &&
                pedido_tem_precedencia(&heap->dados[esq], &heap->dados[menor])) {
                menor = esq;
            }
            if (dir < heap->tamanho &&
                pedido_tem_precedencia(&heap->dados[dir], &heap->dados[menor])) {
                menor = dir;
            }
            if (menor == i) {
                break;
            }
            Pedido tmp = heap->dados[i];
            heap->dados[i] = heap->dados[menor];
            heap->dados[menor] = tmp;
            i = menor;
        }
    }
    return STATUS_OK;
}

int heap_existe_destino(const HeapPedidos *heap, int id_destino)
{
    size_t i;

    if (heap == NULL) {
        return 0;
    }
    for (i = 0; i < heap->tamanho; i++) {
        if (heap->dados[i].id_destino == id_destino) {
            return 1;
        }
    }
    return 0;
}

void heap_exibir(const HeapPedidos *heap)
{
    size_t i;

    if (heap == NULL) {
        return;
    }
    if (heap->tamanho == 0) {
        printf("Nenhum pedido pendente.\n");
        return;
    }
    printf("Pedidos pendentes (ordem do heap, nao a ordem de saida):\n");
    for (i = 0; i < heap->tamanho; i++) {
        printf("[%lu] ", (unsigned long)i);
        pedido_imprimir(&heap->dados[i]);
    }
}
