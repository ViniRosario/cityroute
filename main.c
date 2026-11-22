#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sistema.h"
#include "relatorio.h"

/* Le uma linha e converte para inteiro; retorna 0 se a entrada for invalida. */
static int ler_int(const char *rotulo, int *saida)
{
    char buf[64], *fim;
    long v;

    printf("%s", rotulo);
    if (fgets(buf, sizeof buf, stdin) == NULL) return 0;
    v = strtol(buf, &fim, 10);
    if (fim == buf || (*fim != '\n' && *fim != '\0')) return 0;
    *saida = (int)v;
    return 1;
}

static void menu(void)
{
    puts("\n=== CityRoute C ===");
    puts(" 1 - Cadastrar ponto de entrega      (RF-01)");
    puts(" 2 - Buscar ponto de entrega         (RF-02)");
    puts(" 3 - Listar pontos em ordem          (RF-03)");
    puts(" 4 - Excluir ponto de entrega        (RF-03.1)");
    puts(" 5 - Inserir pedido                  (RF-04)");
    puts(" 6 - Consultar proximo pedido        (RF-05)");
    puts(" 7 - Processar despacho              (RF-06/08)");
    puts(" 8 - Exibir pedidos pendentes        (RF-07)");
    puts(" 9 - Exibir historico                (RF-09)");
    puts("10 - Buscar pedido no historico      (RF-10)");
    puts("11 - Relatorio ordenado              (RF-11)");
    puts("12 - Comparar algoritmos de ordenacao(RF-12)");
    puts("13 - Carga inicial automatizada      (RF-13)");
    puts(" 0 - Sair");
}

int main(void)
{
    Sistema *sis = sistema_criar();
    int op;

    if (sis == NULL) {
        fputs("Erro: memoria insuficiente.\n", stderr);
        return EXIT_FAILURE;
    }

    do {
        menu();
        if (!ler_int("Opcao: ", &op)) {
            puts("Entrada invalida.");
            op = -1;
            continue;
        }
        switch (op) {
        case 0: break;
        /* TODO (Etapa 2): ligar cada opcao as funcoes de sistema_* e relatorio_* */
        case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13:
            puts("Ainda nao implementado.");
            break;
        default:
            puts("Opcao inexistente.");
        }
    } while (op != 0);

    sistema_destruir(sis);
    return EXIT_SUCCESS;
}
