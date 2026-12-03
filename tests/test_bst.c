/*
 * Testes do Modulo 1 (BST). Compila so com bst.c e tipos.c:
 *   make test        (ou: gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude
 *                     tests/test_bst.c src/bst.c src/tipos.c -o test_bst)
 * A regra "pedido pendente impede exclusao" depende do heap e sera testada
 * em sistema quando o heap estiver pronto.
 */
#include <stdio.h>
#include <string.h>
#include "bst.h"

static int falhas = 0, total = 0;

#define CHECA(cond) do { \
    total++; \
    if (!(cond)) { \
        falhas++; \
        printf("FALHOU linha %d: %s\n", __LINE__, #cond); \
    } \
} while (0)

static PontoEntrega ponto(int id)
{
    PontoEntrega p;
    p.id_ponto = id;
    sprintf(p.nome_local, "Local %d", id);
    p.latitude = -14.79;
    p.longitude = -39.04;
    return p;
}

static NoBST *inserir(NoBST *raiz, int id, Status *st)
{
    PontoEntrega p = ponto(id);
    return bst_inserir(raiz, &p, st);
}

/* Guarda os ids na ordem do percurso in-order, para conferir a ordenacao. */
static void coletar(const NoBST *r, int *v, int *n)
{
    if (r == NULL)
        return;
    coletar(r->esq, v, n);
    v[(*n)++] = r->ponto.id_ponto;
    coletar(r->dir, v, n);
}

static int em_ordem(const NoBST *r, const int *esperado, int qtd)
{
    int v[64], n = 0;
    coletar(r, v, &n);
    return n == qtd && memcmp(v, esperado, (size_t)qtd * sizeof *v) == 0;
}

int main(void)
{
    NoBST *raiz = NULL;
    Status st;
    int i;
    /*            50
     *          /    \
     *        30      70
     *       /  \    /  \
     *     20   40  60   80
     *                     \
     *                      90      */
    int ids[] = { 50, 30, 70, 20, 40, 60, 80, 90 };

    /* Arvore vazia */
    CHECA(bst_buscar(NULL, 1) == NULL);
    CHECA(bst_contar(NULL) == 0);
    CHECA(bst_altura(NULL) == 0);
    CHECA(bst_minimo(NULL) == NULL);
    raiz = bst_remover(raiz, 1, &st);
    CHECA(raiz == NULL && st == STATUS_ERRO_NAO_ENCONTRADO);

    /* RF-01: insercao */
    for (i = 0; i < 8; i++) {
        raiz = inserir(raiz, ids[i], &st);
        CHECA(st == STATUS_OK);
    }
    CHECA(bst_contar(raiz) == 8);
    CHECA(bst_altura(raiz) == 4);
    CHECA(raiz->ponto.id_ponto == 50);

    /* RF-01: duplicado e recusado e nao altera a arvore */
    raiz = inserir(raiz, 40, &st);
    CHECA(st == STATUS_ERRO_DUPLICADO);
    CHECA(bst_contar(raiz) == 8);

    /* RF-02: busca */
    CHECA(bst_buscar(raiz, 60) != NULL);
    CHECA(strcmp(bst_buscar(raiz, 60)->ponto.nome_local, "Local 60") == 0);
    CHECA(bst_buscar(raiz, 55) == NULL);
    CHECA(bst_minimo(raiz)->ponto.id_ponto == 20);

    /* RF-03: in-order sai crescente */
    { int e[] = { 20, 30, 40, 50, 60, 70, 80, 90 }; CHECA(em_ordem(raiz, e, 8)); }

    /* RF-03.1 caso 1: folha (20) */
    raiz = bst_remover(raiz, 20, &st);
    CHECA(st == STATUS_OK && bst_buscar(raiz, 20) == NULL);
    CHECA(raiz->esq->esq == NULL);
    { int e[] = { 30, 40, 50, 60, 70, 80, 90 }; CHECA(em_ordem(raiz, e, 7)); }

    /* RF-03.1 caso 2: um filho (80, filho direito 90 sobe) */
    raiz = bst_remover(raiz, 80, &st);
    CHECA(st == STATUS_OK && bst_buscar(raiz, 80) == NULL);
    CHECA(raiz->dir->dir->ponto.id_ponto == 90);
    { int e[] = { 30, 40, 50, 60, 70, 90 }; CHECA(em_ordem(raiz, e, 6)); }

    /* RF-03.1 caso 3: dois filhos, na raiz (50 -> sucessor 60 assume) */
    raiz = bst_remover(raiz, 50, &st);
    CHECA(st == STATUS_OK && bst_buscar(raiz, 50) == NULL);
    CHECA(raiz->ponto.id_ponto == 60);
    CHECA(strcmp(raiz->ponto.nome_local, "Local 60") == 0);
    CHECA(bst_buscar(raiz, 70)->esq == NULL);   /* 60 saiu de baixo do 70 */
    { int e[] = { 30, 40, 60, 70, 90 }; CHECA(em_ordem(raiz, e, 5)); }

    /* Remover inexistente nao altera nada */
    raiz = bst_remover(raiz, 999, &st);
    CHECA(st == STATUS_ERRO_NAO_ENCONTRADO && bst_contar(raiz) == 5);

    /* Esvaziar a arvore toda removendo sempre a raiz */
    while (raiz != NULL) raiz = bst_remover(raiz, raiz->ponto.id_ponto, &st);
    CHECA(bst_contar(raiz) == 0);

    /* Pior caso: ids em ordem crescente viram uma "lista" (h = p) */
    for (i = 1; i <= 50; i++) raiz = inserir(raiz, i, &st);
    CHECA(bst_altura(raiz) == 50);
    bst_liberar(raiz);
    raiz = NULL;

    /* Validacao de ponto (regras do relatorio da Etapa 1) */
    CHECA(ponto_validar(1, "Centro", 0.0, 0.0) == STATUS_OK);
    CHECA(ponto_validar(0, "Centro", 0.0, 0.0) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(-5, "Centro", 0.0, 0.0) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(1, "", 0.0, 0.0) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(1, NULL, 0.0, 0.0) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(1, "Centro", 90.1, 0.0) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(1, "Centro", 0.0, -180.1) == STATUS_ERRO_PARAMETRO);
    CHECA(ponto_validar(1, "Centro", 90.0, 180.0) == STATUS_OK);
    {
        char longo[TAM_NOME_LOCAL + 1];
        memset(longo, 'a', TAM_NOME_LOCAL);
        longo[TAM_NOME_LOCAL] = '\0';            /* 64 letras: invalido */
        CHECA(ponto_validar(1, longo, 0.0, 0.0) == STATUS_ERRO_PARAMETRO);
        longo[TAM_NOME_LOCAL - 1] = '\0';        /* 63 letras: valido */
        CHECA(ponto_validar(1, longo, 0.0, 0.0) == STATUS_OK);
    }

    printf("%d/%d verificacoes passaram.\n", total - falhas, total);
    return falhas == 0 ? 0 : 1;
}
