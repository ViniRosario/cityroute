#include <stdio.h>
#include <stdlib.h>
#include "menu.h"

int main(void)
{
    Sistema *sis = sistema_criar();

    if (sis == NULL) {
        fputs("Erro: memoria insuficiente.\n", stderr);
        return EXIT_FAILURE;
    }

    menu_executar(sis);
    sistema_destruir(sis);
    return EXIT_SUCCESS;
}
