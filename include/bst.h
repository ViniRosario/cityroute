#ifndef BST_H
#define BST_H
#include "tipos.h"

/*
 * Arvore Binaria de Busca (BST) dos pontos de entrega, ordenada por id_ponto.
 * Regra: tudo a esquerda de um no tem id menor; tudo a direita, id maior.
 * p = quantidade de pontos; h = altura da arvore. Sem balanceamento, a arvore
 * pode virar uma "lista" (ids inseridos em ordem), e entao h = p. Por isso o
 * pior caso das operacoes que seguem um caminho e O(p), e o caso medio O(log p).
 */
typedef struct NoBST {
    PontoEntrega ponto; struct NoBST *esq, *dir;
} NoBST;

/*
 * Funcao : bst_inserir
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Insere uma copia do ponto (recursiva) e retorna a nova raiz da subarvore.
 * status: STATUS_OK, STATUS_ERRO_DUPLICADO ou STATUS_ERRO_MEMORIA.
 */
NoBST *bst_inserir(NoBST *raiz, const PontoEntrega *ponto, Status *status);

/*
 * Funcao : bst_buscar
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Retorna o ponteiro para o no com esse id_ponto, ou NULL (recursiva).
 */
NoBST *bst_buscar(NoBST *raiz, int id_ponto);

/*
 * Funcao : bst_listar_inorder
 * Complexidade Temporal : O(p) em todos os casos
 * Imprime os pontos em ordem crescente de id (esquerda, raiz, direita).
 */
void bst_listar_inorder(const NoBST *raiz);

/*
 * Funcao : bst_minimo
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Retorna o no de menor id (o mais a esquerda), ou NULL se vazia.
 */
NoBST *bst_minimo(NoBST *raiz);

/*
 * Funcao : bst_remover
 * Complexidade Temporal : O(log p) medio / O(p) pior caso
 * Remove o no do id (folha, 1 filho ou 2 filhos) e retorna a nova raiz.
 * status: STATUS_OK ou STATUS_ERRO_NAO_ENCONTRADO.
 * Nao checa pedidos pendentes: isso e regra do sistema (sistema_remover_ponto).
 */
NoBST *bst_remover(NoBST *raiz, int id_ponto, Status *status);

/*
 * Funcao : bst_contar
 * Complexidade Temporal : O(p) em todos os casos
 * Retorna a quantidade de nos da arvore.
 */
size_t bst_contar(const NoBST *raiz);

/*
 * Funcao : bst_altura
 * Complexidade Temporal : O(p) em todos os casos
 * Retorna a altura (arvore vazia = 0, so a raiz = 1).
 */
int bst_altura(const NoBST *raiz);

/*
 * Funcao : bst_liberar
 * Complexidade Temporal : O(p) em todos os casos
 * Libera todos os nos (pos-ordem: filhos antes do pai).
 */
void bst_liberar(NoBST *raiz);
#endif
