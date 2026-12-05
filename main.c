#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "funcoes.h"

/* Ponto de entrada e controle do menu principal. */
int main(void)
{
    int opcao;

    /* Inicializa o gerador pseudoaleatorio uma vez por execucao. */
    srand((unsigned int)time(NULL));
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
                exibirRanking();
                break;
            case 4:
                exibirRankingPontuacao();
                break;
            case 5:
                exibirHistorico();
                break;
            case 0:
                printf("Encerrando o jogo...\nObrigado por jogar!\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }
        if (opcao != 0 && opcao != 1)
            pausarTela();
    } while (opcao != 0);
    return 0;
}
