
#include <stdio.h>
#include <string.h>

/* Exibe o menu principal */
void exibirMenu(void)
{
    printf("\n================================\n");
    printf("         BATALHA NAVAL\n");
    printf("================================\n");
    printf("1 - Nova partida\n");
    printf("2 - Instrucoes\n");
    printf("3 - Ranking\n");
    printf("0 - Sair\n");
    printf("================================\n");
}

/* Recebe e valida a opcao do jogador */
int lerOpcao(void)
{
    char entrada[100];
    char extra;
    int opcao;
    int caractere;

    printf("Escolha uma opcao: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
    {
        return 0;
    }

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        while ((caractere = getchar()) != '\n'
               && caractere != EOF)
        {
        }

        return -1;
    }

    if (sscanf(entrada, " %1d %c", &opcao, &extra) != 1)
    {
        return -1;
    }

    return opcao;
}

/* Exibe as instrucoes do jogo */
void exibirInstrucoes(void)
{
    printf("\n========== INSTRUCOES ==========\n");
    printf("O tabuleiro possui 10 linhas e 10 colunas.\n");
    printf("Informe uma linha e uma coluna para atirar.\n");
    printf("Encontre e afunde todos os navios.\n");
    printf("Voce possui uma quantidade limitada de tiros.\n");
    printf("Nao repita disparos na mesma posicao.\n");
    printf("================================\n");
}

/* Funcao principal */
int main(void)
{
    int opcao;

    do
    {
        exibirMenu();

        opcao = lerOpcao();

        switch (opcao)
        {
            case 1:
                printf("\nIniciando nova partida...\n");
                printf("Funcionalidade em desenvolvimento.\n");
                break;

            case 2:
                exibirInstrucoes();
                break;

            case 3:
                printf("\nRanking de jogadores.\n");
                printf("Funcionalidade em desenvolvimento.\n");
                break;

            case 0:
                printf("\nEncerrando o jogo...\n");
                printf("Obrigado por jogar!\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}



