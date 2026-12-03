#include <errno.h>
#include <limits.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "relatorio.h"

/* ----------------------------- Leitura segura ---------------------------- */

/* Le uma linha inteira para buf, sem o '\n'. Se a linha for maior que o
   buffer, descarta o resto e retorna 0 (entrada invalida). 0 tambem em EOF. */
static int ler_linha(const char *rotulo, char *buf, size_t tam)
{
    size_t n;

    printf("%s", rotulo);
    fflush(stdout);
    if (fgets(buf, (int)tam, stdin) == NULL)
        return 0;

    n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';
        return 1;
    }
    /* Se o texto ocupou todo o espaco, confira onde a linha termina. */
    int c = getchar();
    if (c == '\n' || (c == EOF && !ferror(stdin)))
        return 1;

    while (c != '\n' && c != EOF) c = getchar();
    return 0;
}

static int ler_int(const char *rotulo, int *saida)
{
    char buf[64], *fim;
    long v;

    if (!ler_linha(rotulo, buf, sizeof buf))
        return 0;
    errno = 0;
    v = strtol(buf, &fim, 10);
    if (fim == buf || *fim != '\0' || errno == ERANGE
        || v < INT_MIN || v > INT_MAX)
        return 0;
    *saida = (int)v;
    return 1;
}

static int ler_double(const char *rotulo, double *saida)
{
    char buf[64], *fim;
    double v;

    if (!ler_linha(rotulo, buf, sizeof buf))
        return 0;
    errno = 0;
    v = strtod(buf, &fim);
    if (fim == buf || *fim != '\0' || errno == ERANGE)
        return 0;
    *saida = v;
    return 1;
}

static int ler_float(const char *rotulo, float *saida)
{
    double v;
    if (!ler_double(rotulo, &v) || !(v >= -FLT_MAX && v <= FLT_MAX))
        return 0;
    *saida = (float)v;
    return 1;
}

/* ------------------------------ Acoes do menu ---------------------------- */

static void acao_cadastrar_ponto(Sistema *sis)
{
    int id;
    char nome[TAM_NOME_LOCAL];
    double lat, lon;

    /* Cada campo e conferido logo apos ser lido, para a mensagem dizer
       qual campo esta errado e o usuario nao digitar o resto a toa.
       sistema_cadastrar_ponto valida tudo de novo (ponto_validar), entao
       estas checagens servem so para a mensagem: a regra continua la. */
    if (!ler_int("Codigo do ponto: ", &id)) {
        puts("Codigo invalido: digite um numero inteiro.");
        return;
    }
    if (id <= 0) {
        puts("Codigo invalido: deve ser maior que zero.");
        return;
    }
    if (sistema_buscar_ponto(sis, id) != NULL) {
        puts(status_mensagem(STATUS_ERRO_DUPLICADO));
        return;
    }
    if (!ler_linha("Nome do local (ate 63 caracteres): ", nome, sizeof nome)
        || nome[0] == '\0') {
        puts("Nome invalido: deve ter de 1 a 63 caracteres.");
        return;
    }
    if (!ler_double("Latitude (-90 a 90): ", &lat)
        || !(lat >= -90.0 && lat <= 90.0)) {
        puts("Latitude invalida: deve ser um numero entre -90 e 90.");
        return;
    }
    if (!ler_double("Longitude (-180 a 180): ", &lon)
        || !(lon >= -180.0 && lon <= 180.0)) {
        puts("Longitude invalida: deve ser um numero entre -180 e 180.");
        return;
    }
    puts(status_mensagem(sistema_cadastrar_ponto(sis, id, nome, lat, lon)));
}

static void acao_buscar_ponto(const Sistema *sis)
{
    int id;
    const PontoEntrega *p;

    if (!ler_int("Codigo do ponto: ", &id)) {
        puts("Entrada invalida.");
        return;
    }
    p = sistema_buscar_ponto(sis, id);
    if (p == NULL)
        puts(status_mensagem(STATUS_ERRO_NAO_ENCONTRADO));
    else
        ponto_imprimir(p);
}

static void acao_listar_pontos(const Sistema *sis)
{
    if (sis->pontos == NULL) {
        puts("Nenhum ponto cadastrado.");
        return;
    }
    sistema_listar_pontos(sis);
}

static void acao_remover_ponto(Sistema *sis)
{
    int id;
    if (!ler_int("Codigo do ponto a excluir: ", &id)) {
        puts("Entrada invalida.");
        return;
    }
    puts(status_mensagem(sistema_remover_ponto(sis, id)));
}

static void acao_inserir_pedido(Sistema *sis)
{
    int prio, destino, cod;
    float peso, valor;
    Status st;

    /* Mesmo esquema do cadastro de ponto: confere cada campo logo apos a
       leitura so para dar a mensagem certa. As regras de verdade continuam
       em sistema_inserir_pedido (pedido_validar e a busca do destino). */
    if (!ler_int("Prioridade (1=Expressa, 2=VIP, 3=Convencional): ", &prio)
        || prio < PRIORIDADE_EXPRESSA || prio > PRIORIDADE_CONVENCIONAL) {
        puts("Prioridade invalida: digite 1, 2 ou 3.");
        return;
    }
    if (!ler_float("Peso (kg): ", &peso) || !(peso > 0)) {
        puts("Peso invalido: deve ser um numero maior que zero.");
        return;
    }
    if (!ler_int("Codigo do ponto de destino: ", &destino)) {
        puts("Destino invalido: digite um numero inteiro.");
        return;
    }
    if (sistema_buscar_ponto(sis, destino) == NULL) {
        puts(status_mensagem(STATUS_ERRO_DESTINO_INEXISTENTE));
        return;
    }
    if (!ler_float("Valor (R$): ", &valor) || !(valor >= 0)) {
        puts("Valor invalido: deve ser um numero maior ou igual a zero.");
        return;
    }
    st = sistema_inserir_pedido(sis, prio, peso, destino, valor, &cod);
    if (st == STATUS_OK)
        printf("Pedido inserido com codigo de rastreio %d.\n", cod);
    else
        puts(status_mensagem(st));
}

static void acao_consultar_proximo(const Sistema *sis)
{
    Pedido p;
    Status st = sistema_consultar_proximo(sis, &p);
    if (st == STATUS_OK)
        pedido_imprimir(&p);
    else
        puts(status_mensagem(st));
}

static void acao_despachar(Sistema *sis)
{
    Pedido p;
    Status st = sistema_processar_despacho(sis, &p);
    if (st == STATUS_OK) {
        puts("Pedido despachado:");
        pedido_imprimir(&p);
    }
    else
        puts(status_mensagem(st));
}

static void acao_buscar_historico(const Sistema *sis)
{
    int cod;
    const Pedido *p;

    if (!ler_int("Codigo de rastreio: ", &cod)) {
        puts("Entrada invalida.");
        return;
    }
    p = sistema_buscar_historico(sis, cod);
    if (p == NULL)
        puts(status_mensagem(STATUS_ERRO_NAO_ENCONTRADO));
    else
        pedido_imprimir(p);
}

static void acao_relatorio(const Sistema *sis)
{
    int crit, alg;
    MetricasOrdenacao m;
    Status st;

    if (!ler_int("Ordenar por (1=codigo de rastreio, 2=valor): ", &crit)
        || !ler_int("Algoritmo (1=Insertion Sort, 2=Merge Sort): ", &alg)) {
        puts("Entrada invalida.");
        return;
    }
    st = relatorio_gerar_ordenado(sis->historico, (CriterioOrdenacao)crit,
                                  (AlgoritmoOrdenacao)alg, &m);
    if (st == STATUS_ERRO_VAZIO)
        puts("Historico vazio: nenhum pedido despachado ainda.");
    else if (st != STATUS_OK)
        puts(status_mensagem(st));
}

static void acao_comparar(void)
{
    int criterio, semente;
    if (!ler_int("Ordenar por (1=codigo de rastreio, 2=valor): ", &criterio)
        || !ler_int("Semente (inteiro >= 0): ", &semente) || semente < 0) {
        puts("Entrada invalida.");
        return;
    }
    Status st = relatorio_comparar_algoritmos((CriterioOrdenacao)criterio, (unsigned)semente);
    if (st != STATUS_OK)
        puts(status_mensagem(st));
}

static void acao_carga(Sistema *sis)
{
    int pontos, pedidos, semente;
    if (sis->pontos || !heap_vazio(sis->fila) || historico_tamanho(sis->historico)) {
        puts("A carga inicial requer um sistema vazio.");
        return;
    }
    if (!ler_int("Quantidade de pontos: ", &pontos) || pontos <= 0
        || !ler_int("Quantidade de pedidos: ", &pedidos) || pedidos <= 0
        || !ler_int("Semente (inteiro >= 0): ", &semente) || semente < 0) {
        puts("Entrada invalida.");
        return;
    }
    Status st = sistema_carga_inicial(sis, (size_t)pontos, (size_t)pedidos, (unsigned)semente);
    if (st == STATUS_OK)
        printf("Carga concluida: %d pontos e %d pedidos pendentes.\n", pontos, pedidos);
    else
        puts(status_mensagem(st));
}

static int aguardar_enter(void)
{
    int tecla;

    if (feof(stdin) || ferror(stdin))
        return 0;

    printf("\nPressione Enter para voltar ao menu...");
    fflush(stdout);
    do {
        tecla = getchar();
    } while (tecla != '\n' && tecla != EOF);

    return tecla == '\n';
}

static void exibir_menu(void)
{
    puts("\n------------- CityRoute C -------------\n");
    puts("1  - Cadastrar ponto de entrega");
    puts("2  - Buscar ponto de entrega");
    puts("3  - Listar pontos em ordem");
    puts("4  - Excluir ponto de entrega");
    puts("5  - Inserir pedido");
    puts("6  - Consultar proximo pedido");
    puts("7  - Processar despacho");
    puts("8  - Exibir pedidos pendentes");
    puts("9  - Exibir historico");
    puts("10 - Buscar pedido no historico");
    puts("11 - Relatorio ordenado");
    puts("12 - Comparar algoritmos de ordenacao");
    puts("13 - Carga inicial automatizada");
    puts("0  - Sair");
}

void menu_executar(Sistema *sis)
{
    int op;

    do {
        exibir_menu();
        if (!ler_int("Opcao: ", &op)) {
            if (feof(stdin))
                break;         /* Ctrl+D / fim da entrada: sai */
            puts("Entrada invalida.");
            op = -1;
            continue;
        }
        switch (op) {
        case 0:
            break;
        case 1:
            acao_cadastrar_ponto(sis);
            break;
        case 2:
            acao_buscar_ponto(sis);
            break;
        case 3:
            acao_listar_pontos(sis);
            break;
        case 4:
            acao_remover_ponto(sis);
            break;
        case 5:
            acao_inserir_pedido(sis);
            break;
        case 6:
            acao_consultar_proximo(sis);
            break;
        case 7:
            acao_despachar(sis);
            break;
        case 8:
            sistema_exibir_pendentes(sis);
            break;
        case 9:
            sistema_exibir_historico(sis);
            break;
        case 10:
            acao_buscar_historico(sis);
            break;
        case 11:
            acao_relatorio(sis);
            break;
        case 12:
            acao_comparar();
            break;
        case 13:
            acao_carga(sis);
            break;
        default:
            puts("Opcao inexistente.");
        }
    } while (op != 0 && aguardar_enter());
}
