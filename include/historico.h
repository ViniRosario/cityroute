#ifndef HISTORICO_H
#define HISTORICO_H
#include "tipos.h"
typedef struct { Pedido *itens; size_t tamanho, capacidade; } Historico;
/* T: O(1): capacidade inicial fixa. */
Historico *historico_criar(void);
/* T: O(1): libera vetor e descritor. */
void historico_destruir(Historico *hist);
/* T: O(1): lê o tamanho. */
size_t historico_tamanho(const Historico *hist);
/* T: O(k) ao expandir; O(1) amortizado com duplicação. */
Status historico_registrar(Historico *hist, const Pedido *pedido);
/* T: O(k): visita cada despacho. */
void historico_listar(const Historico *hist);
/* T: O(k): busca linear. */
const Pedido *historico_buscar(const Historico *hist, int cod_rastreio);
/* T: O(k): copia k pedidos. */
Pedido *historico_copiar(const Historico *hist, size_t *qtd_saida);
#endif
