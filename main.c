#include <stdio.h>
#include "funcoes.h"

/* Ponto de entrada e controle do menu principal. */
int main(void)
{
    int opcao;
    do
    {
        limparTela();
        exibirMenu();
        opcao = lerOpcao();
        limparTela();
        switch (opcao)
        {
            case 1:
                novaPartida();
                break;
            case 2:
                exibirInstrucoes();
                break;
            case 3:
                printf("========== RANKING ==========\n");
                printf("Funcionalidade em desenvolvimento.\n");
                break;
            case 0:
                printf("Encerrando o jogo...\nObrigado por jogar!\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }
        if (opcao != 0)
            pausarTela();
    } while (opcao != 0);
    return 0;
}
