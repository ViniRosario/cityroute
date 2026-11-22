#ifndef SISTEMA_H
#define SISTEMA_H
#include "bst.h"
#include "heap.h"
#include "historico.h"
typedef struct {
    NoBST *pontos; HeapPedidos *fila; Historico *historico;
    unsigned long proxima_ordem; int proximo_cod;
} Sistema;
/* T: O(1): alocações iniciais fixas. */
Sistema *sistema_criar(void);
/* T: O(p): libera todos os nós da BST. */
void sistema_destruir(Sistema *sis);
/* T: O(p): validação limitada e inserção na BST. */
Status sistema_cadastrar_ponto(Sistema *sis, int id_ponto,
    const char *nome_local, double latitude, double longitude);
/* T: O(p): percorre até h níveis. */
const PontoEntrega *sistema_buscar_ponto(const Sistema *sis, int id_ponto);
/* T: O(p): percurso em ordem. */
void sistema_listar_pontos(const Sistema *sis);
/* T: O(m+p): varre o heap e remove da BST. */
Status sistema_remover_ponto(Sistema *sis, int id_ponto);
/* T: O(p+m): busca e expansão; amortizado O(h+log m). */
Status sistema_inserir_pedido(Sistema *sis, int prioridade, float peso,
    int id_destino, float valor, int *cod_saida);
/* T: O(1): lê o topo. */
Status sistema_consultar_proximo(const Sistema *sis, Pedido *saida);
/* T: O(k+log m): expansão e descida; O(log m) amortizado. */
Status sistema_processar_despacho(Sistema *sis, Pedido *saida);
/* T: O(m): percorre a fila. */
void sistema_exibir_pendentes(const Sistema *sis);
/* T: O(k): percorre o histórico. */
void sistema_exibir_historico(const Sistema *sis);
/* T: O(k): busca linear. */
const Pedido *sistema_buscar_historico(const Sistema *sis, int cod_rastreio);
/* T: O(p²+mp+m log m): BST, buscas e inserções no heap. */
Status sistema_carga_inicial(Sistema *sis, size_t qtd_pontos,
    size_t qtd_pedidos, unsigned int semente);
#endif
