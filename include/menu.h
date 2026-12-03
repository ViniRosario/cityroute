#ifndef MENU_H
#define MENU_H

#include "sistema.h"

/*
 * Funcao : menu_executar
 * Complexidade Temporal : O(k + soma dos custos das operacoes e bytes lidos) pior caso
 * Executa o loop interativo do menu para k escolhas ate sair ou atingir EOF.
 */
void menu_executar(Sistema *sis);

#endif
