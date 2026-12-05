

#include <stdio.h>

/* Funcao responsavel por exibir o menu principal */
void exibirMenu(void)
{
    printf("================================\n");
    printf("         BATALHA NAVAL\n");
    printf("================================\n");
    printf("1 - Nova partida\n");
    printf("2 - Instrucoes\n");
    printf("3 - Ranking\n");
    printf("0 - Sair\n");
    printf("================================\n");
}

/* Funcao principal do programa */
int main(void)
{
    exibirMenu();

    return 0;
}



