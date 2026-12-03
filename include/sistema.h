#ifndef SISTEMA_H
#define SISTEMA_H
#include "bst.h"
#include "heap.h"
#include "historico.h"

typedef struct {
    NoBST *pontos; HeapPedidos *fila; Historico *historico;
    unsigned long proxima_ordem; int proximo_cod;
} Sistema;

/*
 * Funcao : sistema_criar
 * Complexidade Temporal : O(1) em todos os casos
 * Aloca e inicializa as estruturas internas do sistema (BST, heap e historico).
 */
Sistema *sistema_criar(void);

/*
 * Funcao : sistema_destruir
 * Complexidade Temporal : O(p) em todos os casos
 * Libera todos os nos da BST, o heap, o historico e o descritor do sistema.
 */
void sistema_destruir(Sistema *sis);

/*
 * Funcao : sistema_cadastrar_ponto
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Valida os dados e insere um novo ponto de entrega na BST.
 */
Status sistema_cadastrar_ponto(Sistema *sis, int id_ponto,
    const char *nome_local, double latitude, double longitude);

/*
 * Funcao : sistema_buscar_ponto
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Busca um ponto de entrega por id_ponto na BST e retorna seu ponteiro, ou NULL.
 */
const PontoEntrega *sistema_buscar_ponto(const Sistema *sis, int id_ponto);

/*
 * Funcao : sistema_listar_pontos
 * Complexidade Temporal : O(p) em todos os casos
 * Lista todos os pontos cadastrados em ordem crescente de id_ponto.
 */
void sistema_listar_pontos(const Sistema *sis);

/*
 * Funcao : sistema_remover_ponto
 * Complexidade Temporal : O(m + p) pior caso
 * Verifica se ha pedidos pendentes no heap (O(m)) e remove o ponto da BST (O(p)).
 */
Status sistema_remover_ponto(Sistema *sis, int id_ponto);

/*
 * Funcao : sistema_inserir_pedido
 * Complexidade Temporal : O(h + log m) amortizado / O(p + m) pior caso
 * Valida o destino na BST e insere o pedido na fila de prioridades (heap).
 */
Status sistema_inserir_pedido(Sistema *sis, int prioridade, float peso,
    int id_destino, float valor, int *cod_saida);

/*
 * Funcao : sistema_consultar_proximo
 * Complexidade Temporal : O(1) em todos os casos
 * Consulta o proximo pedido a ser despachado sem remove-lo do heap.
 */
Status sistema_consultar_proximo(const Sistema *sis, Pedido *saida);

/*
 * Funcao : sistema_processar_despacho
 * Complexidade Temporal : O(log m) amortizado / O(k + log m) pior caso
 * Registra o topo do heap no historico e o remove da fila de prioridades.
 */
Status sistema_processar_despacho(Sistema *sis, Pedido *saida);

/*
 * Funcao : sistema_exibir_pendentes
 * Complexidade Temporal : O(m) em todos os casos
 * Exibe todos os pedidos pendentes na fila de prioridades.
 */
void sistema_exibir_pendentes(const Sistema *sis);

/*
 * Funcao : sistema_exibir_historico
 * Complexidade Temporal : O(k) em todos os casos
 * Exibe todos os pedidos ja despachados registrados no historico.
 */
void sistema_exibir_historico(const Sistema *sis);

/*
 * Funcao : sistema_buscar_historico
 * Complexidade Temporal : O(k) pior caso
 * Busca um pedido despachado no historico pelo codigo de rastreio.
 */
const Pedido *sistema_buscar_historico(const Sistema *sis, int cod_rastreio);

/*
 * Funcao : sistema_carga_inicial
 * Complexidade Temporal : O(p^2 + m*p + m log m) pior caso
 * Popula o sistema vazio com pontos de entrega e pedidos iniciais aleatorios.
 */
Status sistema_carga_inicial(Sistema *sis, size_t qtd_pontos,
    size_t qtd_pedidos, unsigned int semente);
#endif
