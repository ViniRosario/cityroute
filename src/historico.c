#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico.h"

#define CAPACIDADE_INICIAL_HISTORICO 16

/*
 * Historico de pedidos despachados: vetor dinamico que cresce por duplicacao.
 * Os pedidos ficam na ordem em que foram despachados (RF-08).
 */

Historico *historico_criar(void)
{
    Historico *hist = malloc(sizeof *hist);
    if (hist == NULL) return NULL;

    hist->itens = malloc(CAPACIDADE_INICIAL_HISTORICO * sizeof *hist->itens);
    if (hist->itens == NULL) {
        free(hist);
        return NULL;
    }
    hist->tamanho = 0;
    hist->capacidade = CAPACIDADE_INICIAL_HISTORICO;
    return hist;
}

void historico_destruir(Historico *hist)
{
    if (hist == NULL) return;
    free(hist->itens);
    free(hist);
}

size_t historico_tamanho(const Historico *hist)
{
    return (hist == NULL) ? 0 : hist->tamanho;
}

Status historico_registrar(Historico *hist, const Pedido *pedido)
{
    if (hist == NULL || pedido == NULL) return STATUS_ERRO_PARAMETRO;

    if (hist->tamanho == hist->capacidade) {
        size_t nova = hist->capacidade * 2;
        Pedido *novo;

        /* protege contra estouro de size_t antes de multiplicar */
        if (nova <= hist->capacidade || nova > SIZE_MAX / sizeof *novo)
            return STATUS_ERRO_MEMORIA;
        novo = realloc(hist->itens, nova * sizeof *novo);
        if (novo == NULL) return STATUS_ERRO_MEMORIA;   /* vetor antigo segue valido */
        hist->itens = novo;
        hist->capacidade = nova;
    }
    hist->itens[hist->tamanho] = *pedido;
    hist->tamanho++;
    return STATUS_OK;
}

void historico_listar(const Historico *hist)
{
    size_t i;

    if (hist == NULL) return;
    if (hist->tamanho == 0) {
        puts("Historico vazio.");
        return;
    }
    for (i = 0; i < hist->tamanho; i++) {
        pedido_imprimir(&hist->itens[i]);
    }
    printf("Total: %zu pedido(s) despachado(s).\n", hist->tamanho);
}

const Pedido *historico_buscar(const Historico *hist, int cod_rastreio)
{
    size_t i;

    if (hist == NULL) return NULL;
    for (i = 0; i < hist->tamanho; i++) {
        if (hist->itens[i].cod_rastreio == cod_rastreio) return &hist->itens[i];
    }
    return NULL;
}

/*
 * Devolve uma copia independente (o chamador libera com free). Para historico
 * vazio devolve um bloco valido com *qtd_saida = 0; assim NULL significa
 * sempre erro (parametro invalido ou falta de memoria).
 */
Pedido *historico_copiar(const Historico *hist, size_t *qtd_saida)
{
    Pedido *copia;

    if (qtd_saida != NULL) *qtd_saida = 0;
    if (hist == NULL || qtd_saida == NULL) return NULL;

    copia = malloc((hist->tamanho > 0 ? hist->tamanho : 1) * sizeof *copia);
    if (copia == NULL) return NULL;
    if (hist->tamanho > 0)
        memcpy(copia, hist->itens, hist->tamanho * sizeof *copia);
    *qtd_saida = hist->tamanho;
    return copia;
}
