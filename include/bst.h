#ifndef BST_H
#define BST_H
#include "tipos.h"
typedef struct NoBST {
    PontoEntrega ponto; struct NoBST *esq, *dir;
} NoBST;
/* T: O(p): segue um caminho; O(h) em função da altura. */
NoBST *bst_inserir(NoBST *raiz, const PontoEntrega *ponto, Status *status);
/* T: O(p): até h níveis. */
NoBST *bst_buscar(NoBST *raiz, int id_ponto);
/* T: O(p): visita todos os nós. */
void bst_listar_inorder(const NoBST *raiz);
/* T: O(p): segue os filhos esquerdos. */
NoBST *bst_minimo(NoBST *raiz);
/* T: O(p): busca e remoção do sucessor custam O(h). */
NoBST *bst_remover(NoBST *raiz, int id_ponto, Status *status);
/* T: O(p): visita cada nó. */
size_t bst_contar(const NoBST *raiz);
/* T: O(p): avalia ambas as subárvores. */
int bst_altura(const NoBST *raiz);
/* T: O(p): uma liberação por nó. */
void bst_liberar(NoBST *raiz);
#endif
