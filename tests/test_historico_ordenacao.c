/*
 * Testes do Integrante 3: historico (RF-08..RF-10), insertion_sort e
 * relatorio ordenado (RF-11). Independente de bst, heap e sistema.
 */
#include <stdio.h>
#include <stdlib.h>
#include "historico.h"
#include "ordenacao.h"
#include "relatorio.h"

static int falhas = 0, total = 0;
#define CHECK(cond) do { \
    total++; \
    if (!(cond)) { \
        falhas++; \
        printf("FALHA %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

static Pedido novo_pedido(int cod, float valor)
{
    Pedido p;
    p.cod_rastreio = cod;
    p.prioridade = 1 + cod % 3;
    p.ordem_chegada = (unsigned long)cod;
    p.peso = 1.5f;
    p.id_destino = 1 + cod % 7;
    p.valor = valor;
    return p;
}

static void teste_historico_vazio_e_parametros(void)
{
    size_t n = 99;
    Pedido p = novo_pedido(1, 10.0f), *copia;
    Historico *h = historico_criar();

    CHECK(h != NULL);
    CHECK(historico_tamanho(h) == 0);
    CHECK(historico_buscar(h, 1) == NULL);
    copia = historico_copiar(h, &n);           /* vazio: NULL, qtd 0 */
    CHECK(copia == NULL && n == 0);
    free(copia);
    CHECK(relatorio_gerar_ordenado(h, ORD_POR_VALOR, ALG_INSERTION_SORT, NULL) == STATUS_ERRO_VAZIO);

    CHECK(historico_registrar(NULL, &p) == STATUS_ERRO_PARAMETRO);
    CHECK(historico_registrar(h, NULL) == STATUS_ERRO_PARAMETRO);
    CHECK(historico_copiar(NULL, &n) == NULL && n == 0);
    CHECK(historico_copiar(h, NULL) == NULL);
    CHECK(historico_tamanho(NULL) == 0);
    CHECK(historico_buscar(NULL, 1) == NULL);
    historico_listar(NULL);
    historico_destruir(NULL);
    historico_destruir(h);
}

static void teste_historico_crescimento_e_busca(void)
{
    enum { N = 1000 };
    Historico *h = historico_criar();
    size_t n, i;
    Pedido *copia;
    int ok_ordem = 1;

    for (i = 1; i <= N; i++) {                 /* cruza varias duplicacoes */
        Pedido p = novo_pedido((int)i * 3, (float)(N - i));
        CHECK(historico_registrar(h, &p) == STATUS_OK);
    }
    CHECK(historico_tamanho(h) == N);

    copia = historico_copiar(h, &n);
    CHECK(copia != NULL && n == N);
    for (i = 0; copia != NULL && i < n; i++)
        if (copia[i].cod_rastreio != (int)(i + 1) * 3)
            ok_ordem = 0;
    CHECK(ok_ordem);                            /* ordem de despacho preservada */

    copia[0].cod_rastreio = -1;                 /* copia e independente */
    CHECK(historico_buscar(h, 3) != NULL);
    free(copia);

    CHECK(historico_buscar(h, 3) != NULL);                 /* primeiro */
    CHECK(historico_buscar(h, 1500) != NULL);              /* meio */
    CHECK(historico_buscar(h, 3000) != NULL);              /* ultimo */
    CHECK(historico_buscar(h, 3000)->cod_rastreio == 3000);
    CHECK(historico_buscar(h, 4) == NULL);                 /* inexistente */
    CHECK(historico_buscar(h, 0) == NULL);
    historico_destruir(h);
}

static void teste_insertion_sort_basico(void)
{
    Pedido v[6];
    MetricasOrdenacao m;
    long soma_antes = 0, soma_depois = 0;
    size_t i;
    float valores[6] = { 50.0f, 10.0f, 50.0f, 5.0f, 99.0f, 10.0f };

    for (i = 0; i < 6; i++) { v[i] = novo_pedido(600 - (int)i * 7, valores[i]); soma_antes += v[i].cod_rastreio; }
    CHECK(!vetor_ordenado(v, 6, ORD_POR_COD_RASTREIO));
    CHECK(insertion_sort(v, 6, ORD_POR_COD_RASTREIO, &m) == STATUS_OK);
    CHECK(vetor_ordenado(v, 6, ORD_POR_COD_RASTREIO));

    for (i = 0; i < 6; i++) v[i] = novo_pedido(600 - (int)i * 7, valores[i]);
    CHECK(insertion_sort(v, 6, ORD_POR_VALOR, &m) == STATUS_OK);
    CHECK(vetor_ordenado(v, 6, ORD_POR_VALOR));
    CHECK(v[0].valor == 5.0f && v[5].valor == 99.0f);
    /* empates de valor (10 e 50) desempatados por cod_rastreio crescente */
    CHECK(v[1].valor == 10.0f && v[2].valor == 10.0f && v[1].cod_rastreio < v[2].cod_rastreio);
    CHECK(v[3].valor == 50.0f && v[4].valor == 50.0f && v[3].cod_rastreio < v[4].cod_rastreio);
    for (i = 0; i < 6; i++) soma_depois += v[i].cod_rastreio;
    CHECK(soma_antes == soma_depois);           /* mesma multiconjunto */
}

static void teste_insertion_sort_bordas_e_metricas(void)
{
    enum { N = 100 };
    Pedido v[N], um;
    MetricasOrdenacao m;
    size_t i;

    CHECK(insertion_sort(NULL, 0, ORD_POR_VALOR, &m) == STATUS_OK);
    CHECK(m.comparacoes == 0 && m.trocas == 0);
    CHECK(insertion_sort(NULL, 5, ORD_POR_VALOR, &m) == STATUS_ERRO_PARAMETRO);
    CHECK(insertion_sort(v, 5, (CriterioOrdenacao)99, &m) == STATUS_ERRO_PARAMETRO);
    um = novo_pedido(7, 1.0f);
    CHECK(insertion_sort(&um, 1, ORD_POR_VALOR, NULL) == STATUS_OK);   /* metricas NULL ok */
    CHECK(vetor_ordenado(NULL, 0, ORD_POR_VALOR) && !vetor_ordenado(NULL, 3, ORD_POR_VALOR));

    for (i = 0; i < N; i++) v[i] = novo_pedido((int)i + 1, 0.0f);      /* melhor caso */
    CHECK(insertion_sort(v, N, ORD_POR_COD_RASTREIO, &m) == STATUS_OK);
    CHECK(m.comparacoes == N - 1 && m.trocas == N - 1); /* escrita final de cada chave */

    for (i = 0; i < N; i++) v[i] = novo_pedido(N - (int)i, 0.0f);      /* pior caso */
    CHECK(insertion_sort(v, N, ORD_POR_COD_RASTREIO, &m) == STATUS_OK);
    CHECK(m.trocas == N * (N - 1) / 2 + N - 1); /* deslocamentos e escritas finais */
    CHECK(m.comparacoes == N * (N - 1) / 2);
    CHECK(vetor_ordenado(v, N, ORD_POR_COD_RASTREIO));
}

static void teste_insertion_sort_volume(void)
{
    enum { N = 10000 };
    Pedido *v = malloc(N * sizeof *v);
    MetricasOrdenacao m;
    size_t i;

    srand(123);
    for (i = 0; i < N; i++) v[i] = novo_pedido((int)i + 1, (float)(rand() % 5000) / 10.0f);
    for (i = N; i > 1; i--) {                   /* embaralha */
        size_t j = (size_t)rand() % i;
        Pedido t = v[i - 1]; v[i - 1] = v[j]; v[j] = t;
    }
    CHECK(insertion_sort(v, N, ORD_POR_VALOR, &m) == STATUS_OK);
    CHECK(vetor_ordenado(v, N, ORD_POR_VALOR));
    printf("  [N=%d] comparacoes=%lu trocas=%lu tempo=%.2f ms\n", N, m.comparacoes, m.trocas, m.tempo_ms);
    free(v);
}

static void teste_relatorio(void)
{
    Historico *h = historico_criar();
    MetricasOrdenacao m;
    Pedido antes[5];
    size_t i, n;
    Pedido *depois;
    int intacto = 1;
    float valores[5] = { 30.0f, 10.0f, 50.0f, 20.0f, 40.0f };
    int cods[5] = { 205, 101, 150, 300, 120 };

    for (i = 0; i < 5; i++) {
        Pedido p = novo_pedido(cods[i], valores[i]);
        antes[i] = p;
        CHECK(historico_registrar(h, &p) == STATUS_OK);
    }
    CHECK(relatorio_gerar_ordenado(h, ORD_POR_COD_RASTREIO, ALG_INSERTION_SORT, &m) == STATUS_OK);
    CHECK(m.comparacoes > 0 && m.trocas > 0);
    CHECK(relatorio_gerar_ordenado(h, ORD_POR_VALOR, ALG_INSERTION_SORT, NULL) == STATUS_OK);

    depois = historico_copiar(h, &n);            /* o original nao foi alterado */
    CHECK(depois != NULL && n == 5);
    for (i = 0; depois != NULL && i < 5; i++)
        if (depois[i].cod_rastreio != antes[i].cod_rastreio || depois[i].valor != antes[i].valor)
            intacto = 0;
    CHECK(intacto);
    free(depois);

    CHECK(relatorio_gerar_ordenado(NULL, ORD_POR_VALOR, ALG_INSERTION_SORT, &m) == STATUS_ERRO_PARAMETRO);
    CHECK(relatorio_gerar_ordenado(h, (CriterioOrdenacao)9, ALG_INSERTION_SORT, &m) == STATUS_ERRO_PARAMETRO);
    CHECK(relatorio_gerar_ordenado(h, ORD_POR_VALOR, (AlgoritmoOrdenacao)9, &m) == STATUS_ERRO_PARAMETRO);
    historico_destruir(h);
}

int main(void)
{
    teste_historico_vazio_e_parametros();
    teste_historico_crescimento_e_busca();
    teste_insertion_sort_basico();
    teste_insertion_sort_bordas_e_metricas();
    teste_insertion_sort_volume();
    teste_relatorio();
    printf("\n%d verificacoes, %d falha(s).\n", total, falhas);
    return falhas == 0 ? 0 : 1;
}
