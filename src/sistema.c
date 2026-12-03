#include <limits.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "sistema.h"

#define CAPACIDADE_INICIAL_FILA 16

/*
 * O Sistema e o unico lugar que conhece as tres estruturas ao mesmo tempo.
 * bst, heap e historico nao incluem uns aos outros; as regras que cruzam
 * modulos (destino existe? ha pendentes? registrar ao despachar) ficam aqui.
 */

Sistema *sistema_criar(void)
{
    Sistema *sis = malloc(sizeof *sis);
    if (sis == NULL)
        return NULL;

    sis->pontos = NULL;                     /* BST comeca vazia */
    sis->fila = heap_criar(CAPACIDADE_INICIAL_FILA);
    sis->historico = historico_criar();
    sis->proxima_ordem = 0;
    sis->proximo_cod = 1;

    if (sis->fila == NULL || sis->historico == NULL) {
        sistema_destruir(sis);              /* libera o que chegou a alocar */
        return NULL;
    }
    return sis;
}

void sistema_destruir(Sistema *sis)
{
    if (sis == NULL)
        return;
    bst_liberar(sis->pontos);
    if (sis->fila != NULL)
        heap_destruir(sis->fila);
    if (sis->historico != NULL)
        historico_destruir(sis->historico);
    free(sis);
}

/* ------------------------- Modulo 1: pontos (BST) ------------------------ */

Status sistema_cadastrar_ponto(Sistema *sis, int id_ponto, const char *nome_local, double latitude, double longitude)
{
    PontoEntrega ponto;
    Status st;

    if (sis == NULL)
        return STATUS_ERRO_PARAMETRO;
    st = ponto_validar(id_ponto, nome_local, latitude, longitude);
    if (st != STATUS_OK)
        return st;

    ponto.id_ponto = id_ponto;
    strcpy(ponto.nome_local, nome_local);   /* seguro: validado com < 64 bytes */
    ponto.latitude = latitude;
    ponto.longitude = longitude;

    sis->pontos = bst_inserir(sis->pontos, &ponto, &st);
    return st;
}

const PontoEntrega *sistema_buscar_ponto(const Sistema *sis, int id_ponto)
{
    NoBST *no;
    if (sis == NULL)
        return NULL;
    no = bst_buscar(sis->pontos, id_ponto);
    return (no != NULL) ? &no->ponto : NULL;
}

void sistema_listar_pontos(const Sistema *sis)
{
    if (sis == NULL)
        return;
    bst_listar_inorder(sis->pontos);
}

Status sistema_remover_ponto(Sistema *sis, int id_ponto)
{
    Status st;

    if (sis == NULL)
        return STATUS_ERRO_PARAMETRO;
    if (bst_buscar(sis->pontos, id_ponto) == NULL)
        return STATUS_ERRO_NAO_ENCONTRADO;

    /* RF-03.1: so pedidos PENDENTES (na fila) impedem. Pedidos ja
       despachados ficam no historico com o codigo, sem ponteiro pro no. */
    if (heap_existe_destino(sis->fila, id_ponto))
        return STATUS_ERRO_PEDIDOS_PENDENTES;

    sis->pontos = bst_remover(sis->pontos, id_ponto, &st);
    return st;
}

/* ------------------------ Integracao: pedidos ---------------------------- */

Status sistema_inserir_pedido(Sistema *sis, int prioridade, float peso, int id_destino, float valor, int *cod_saida)
{
    Pedido p;
    Status st;

    if (sis == NULL)
        return STATUS_ERRO_PARAMETRO;
    st = pedido_validar(prioridade, peso, valor);
    if (st != STATUS_OK)
        return st;

    /* RF-04: o destino precisa existir na BST. */
    if (bst_buscar(sis->pontos, id_destino) == NULL)
        return STATUS_ERRO_DESTINO_INEXISTENTE;

    /* Contadores esgotados: recusa em vez de repetir um identificador. */
    if (sis->proximo_cod == INT_MAX || sis->proxima_ordem == ULONG_MAX)
        return STATUS_ERRO_PARAMETRO;

    p.cod_rastreio = sis->proximo_cod;
    p.prioridade = prioridade;
    p.ordem_chegada = sis->proxima_ordem;
    p.peso = peso;
    p.id_destino = id_destino;
    p.valor = valor;

    st = heap_inserir(sis->fila, &p);
    if (st != STATUS_OK)
        return st;

    /* Contadores so avancam depois da insercao dar certo. */
    sis->proximo_cod++;
    sis->proxima_ordem++;
    if (cod_saida != NULL)
        *cod_saida = p.cod_rastreio;
    return STATUS_OK;
}

Status sistema_consultar_proximo(const Sistema *sis, Pedido *saida)
{
    if (sis == NULL)
        return STATUS_ERRO_PARAMETRO;
    return heap_consultar_topo(sis->fila, saida);
}

Status sistema_processar_despacho(Sistema *sis, Pedido *saida)
{
    Pedido topo, removido;
    Status st;

    if (sis == NULL)
        return STATUS_ERRO_PARAMETRO;

    /* Registra ANTES de remover: se faltar memoria no historico,
       o pedido continua na fila e nada se perde. */
    st = heap_consultar_topo(sis->fila, &topo);
    if (st != STATUS_OK)
        return st;
    st = historico_registrar(sis->historico, &topo);
    if (st != STATUS_OK)
        return st;
    st = heap_remover_topo(sis->fila, &removido);
    if (st != STATUS_OK)
        return st;

    if (saida != NULL)
        *saida = topo;
    return STATUS_OK;
}

void sistema_exibir_pendentes(const Sistema *sis)
{
    if (sis == NULL)
        return;
    heap_exibir(sis->fila);
}

void sistema_exibir_historico(const Sistema *sis)
{
    if (sis == NULL)
        return;
    historico_listar(sis->historico);
}

const Pedido *sistema_buscar_historico(const Sistema *sis, int cod_rastreio)
{
    if (sis == NULL)
        return NULL;
    return historico_buscar(sis->historico, cod_rastreio);
}

/* ------------------------- RF-13 (Arthur) -------------------------------- */

Status sistema_carga_inicial(Sistema *sis, size_t qtd_pontos, size_t qtd_pedidos, unsigned int semente)
{
    if (sis == NULL || sis->pontos != NULL || !heap_vazio(sis->fila)
        || historico_tamanho(sis->historico) != 0 || qtd_pontos == 0
        || qtd_pedidos == 0 || qtd_pontos > INT_MAX
        || qtd_pedidos > (size_t)(INT_MAX - sis->proximo_cod)
        || qtd_pedidos > ULONG_MAX - sis->proxima_ordem)
        return STATUS_ERRO_PARAMETRO;
    if (qtd_pontos > SIZE_MAX / sizeof(int))
        return STATUS_ERRO_MEMORIA;

    int *ids = malloc(qtd_pontos * sizeof *ids);
    if (ids == NULL)
        return STATUS_ERRO_MEMORIA;
    Sistema *novo = sistema_criar();
    if (novo == NULL) {
        free(ids);
        return STATUS_ERRO_MEMORIA;
    }
    novo->proximo_cod = sis->proximo_cod;
    novo->proxima_ordem = sis->proxima_ordem;
    srand(semente);
    for (size_t i = 0; i < qtd_pontos; i++) ids[i] = (int)i + 1;
    for (size_t i = qtd_pontos; i > 1; i--) {
        size_t j = (size_t)((rand() / (RAND_MAX + 1.0)) * i);
        int tmp = ids[i - 1];
        ids[i - 1] = ids[j];
        ids[j] = tmp;
    }
    Status st = STATUS_OK;
    for (size_t i = 0; i < qtd_pontos && st == STATUS_OK; i++) {
        char nome[TAM_NOME_LOCAL];
        snprintf(nome, sizeof nome, "Ponto %d", ids[i]);
        double lat = -90.0 + 180.0 * rand() / RAND_MAX;
        double lon = -180.0 + 360.0 * rand() / RAND_MAX;
        st = sistema_cadastrar_ponto(novo, ids[i], nome, lat, lon);
    }
    free(ids);
    for (size_t i = 0; i < qtd_pedidos && st == STATUS_OK; i++) {
        int destino = 1 + (int)((rand() / (RAND_MAX + 1.0)) * qtd_pontos);
        int prioridade = 1 + rand() % 3;
        float peso = (1 + rand() % 5000) / 100.0f;
        float valor = (rand() % 30000) / 100.0f;
        st = sistema_inserir_pedido(novo, prioridade, peso, destino, valor, NULL);
    }
    /* Publica a carga completa. Em caso de falha, descarta a carga parcial. */
    if (st == STATUS_OK) {
        Sistema anterior = *sis;
        *sis = *novo;
        *novo = anterior;
    }
    sistema_destruir(novo);
    return st;
}
