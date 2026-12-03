#include <stdlib.h>
#include "bst.h"

/* Escreve o status so se o chamador passou um ponteiro (pode ser NULL). */
static void definir_status(Status *status, Status valor)
{
    if (status != NULL)
        *status = valor;
}

/*
 * Ideia geral: as funcoes que alteram a arvore RETORNAM a nova raiz da
 * subarvore, e quem chama faz "raiz->esq = bst_inserir(raiz->esq, ...)".
 * Assim nao precisamos de ponteiro para ponteiro (NoBST **), e o caso da
 * arvore vazia (raiz == NULL) e tratado igual a qualquer outro.
 */

NoBST *bst_inserir(NoBST *raiz, const PontoEntrega *ponto, Status *status)
{
    if (ponto == NULL) {
        definir_status(status, STATUS_ERRO_PARAMETRO);
        return raiz;
    }

    /* Caso base: achamos a posicao vazia onde o novo no deve entrar. */
    if (raiz == NULL) {
        NoBST *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            definir_status(status, STATUS_ERRO_MEMORIA);
            return NULL;            /* a posicao continua vazia */
        }
        novo->ponto = *ponto;       /* copia a struct inteira */
        novo->esq = novo->dir = NULL;
        definir_status(status, STATUS_OK);
        return novo;
    }

    if (ponto->id_ponto < raiz->ponto.id_ponto)
        raiz->esq = bst_inserir(raiz->esq, ponto, status);
    else if (ponto->id_ponto > raiz->ponto.id_ponto)
        raiz->dir = bst_inserir(raiz->dir, ponto, status);
    else
        definir_status(status, STATUS_ERRO_DUPLICADO);  /* id ja existe */

    return raiz;    /* a raiz desta subarvore nao muda */
}

NoBST *bst_buscar(NoBST *raiz, int id_ponto)
{
    if (raiz == NULL || raiz->ponto.id_ponto == id_ponto)
        return raiz;                /* nao achou (NULL) ou achou */
    if (id_ponto < raiz->ponto.id_ponto)
        return bst_buscar(raiz->esq, id_ponto);
    return bst_buscar(raiz->dir, id_ponto);
}

void bst_listar_inorder(const NoBST *raiz)
{
    if (raiz == NULL)
        return;
    bst_listar_inorder(raiz->esq);  /* menores primeiro */
    ponto_imprimir(&raiz->ponto);
    bst_listar_inorder(raiz->dir);  /* depois os maiores */
}

NoBST *bst_minimo(NoBST *raiz)
{
    if (raiz == NULL || raiz->esq == NULL)
        return raiz;
    return bst_minimo(raiz->esq);
}

NoBST *bst_remover(NoBST *raiz, int id_ponto, Status *status)
{
    if (raiz == NULL) {             /* chegou ao fim sem achar */
        definir_status(status, STATUS_ERRO_NAO_ENCONTRADO);
        return NULL;
    }

    if (id_ponto < raiz->ponto.id_ponto) {
        raiz->esq = bst_remover(raiz->esq, id_ponto, status);
        return raiz;
    }
    if (id_ponto > raiz->ponto.id_ponto) {
        raiz->dir = bst_remover(raiz->dir, id_ponto, status);
        return raiz;
    }

    /* Achou o no a remover. */

    /* Casos 1 e 2: folha ou um filho. O filho (ou NULL) sobe no lugar. */
    if (raiz->esq == NULL || raiz->dir == NULL) {
        NoBST *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
        free(raiz);
        definir_status(status, STATUS_OK);
        return filho;
    }

    /*
     * Caso 3: dois filhos. Pegamos o sucessor in-order (menor id da
     * subarvore direita), copiamos os dados dele para este no e removemos
     * o sucessor da direita. O sucessor nunca tem filho esquerdo, entao
     * essa segunda remocao sempre cai no caso 1 ou 2.
     */
    {
        NoBST *sucessor = bst_minimo(raiz->dir);
        raiz->ponto = sucessor->ponto;
        raiz->dir = bst_remover(raiz->dir, sucessor->ponto.id_ponto, status);
    }
    return raiz;
}

size_t bst_contar(const NoBST *raiz)
{
    if (raiz == NULL)
        return 0;
    return 1 + bst_contar(raiz->esq) + bst_contar(raiz->dir);
}

int bst_altura(const NoBST *raiz)
{
    int he, hd;
    if (raiz == NULL)
        return 0;
    he = bst_altura(raiz->esq);
    hd = bst_altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

void bst_liberar(NoBST *raiz)
{
    if (raiz == NULL)
        return;
    bst_liberar(raiz->esq);         /* filhos antes: depois do free(raiz) */
    bst_liberar(raiz->dir);         /* nao poderiamos mais ler esq/dir   */
    free(raiz);
}
