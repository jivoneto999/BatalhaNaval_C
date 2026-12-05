
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Constantes do jogo */
#define TAMANHO 10
#define AGUA 0
#define OCULTO 0
#define ACERTO 1
#define ERRO 2

/* Limpa o terminal */
void limparTela(void)
{
    system("cls");
}

/* Aguarda o jogador pressionar ENTER */
void pausarTela(void)
{
    int caractere;

    printf("\nPressione ENTER para continuar...");
    fflush(stdout);

    while ((caractere = getchar()) != '\n'
           && caractere != EOF)
    {
    }
}

/* Exibe o menu principal */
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
    printf("========== INSTRUCOES ==========\n");
    printf("O tabuleiro possui 10 linhas e 10 colunas.\n");
    printf("As linhas vao de 1 a 10 e as colunas de A a J.\n");
    printf("Encontre e afunde todos os navios.\n");
    printf("Voce possui uma quantidade limitada de tiros.\n");
    printf("Nao repita disparos na mesma posicao.\n");
    printf("================================\n");
}

/* Inicializa todas as posicoes de uma matriz */
void inicializarTabuleiro(
    int tabuleiro[TAMANHO][TAMANHO],
    int valor)
{
    int i, j;

    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            tabuleiro[i][j] = valor;
        }
    }
}

/* Desenha a borda horizontal do tabuleiro */
void exibirBorda(void)
{
    int j;

    printf("    +");

    for (j = 0; j < 2 * TAMANHO - 1; j++)
    {
        printf("-");
    }

    printf("+\n");
}

/* Exibe o tabuleiro visivel ao jogador */
void exibirTabuleiro(
    int tabuleiro[TAMANHO][TAMANHO])
{
    int i, j;

    /* Exibe as letras das colunas */
    printf("     ");

    for (j = 0; j < TAMANHO; j++)
    {
        printf("%c", 'A' + j);

        if (j < TAMANHO - 1)
        {
            printf(" ");
        }
    }

    printf("\n");

    /* Borda superior */
    exibirBorda();

    /* Percorre todas as linhas */
    for (i = 0; i < TAMANHO; i++)
    {
        printf("%2d  |", i + 1);

        /* Percorre todas as colunas */
        for (j = 0; j < TAMANHO; j++)
        {
            switch (tabuleiro[i][j])
            {
                case OCULTO:
                    printf("~");
                    break;

                case ACERTO:
                    printf("X");
                    break;

                case ERRO:
                    printf("O");
                    break;

                default:
                    printf("?");
                    break;
            }

            /* Separa as colunas */
            if (j < TAMANHO - 1)
            {
                printf(" ");
            }
        }

        printf("|\n");
    }

    /* Borda inferior */
    exibirBorda();

    /* Legenda dos simbolos */
    printf("\nLEGENDA:\n");
    printf("~ - Area oculta\n");
    printf("X - Acerto\n");
    printf("O - Erro\n");
}

/* Prepara uma nova partida */
void novaPartida(void)
{
    int tabuleiroReal[TAMANHO][TAMANHO];
    int tabuleiroVisivel[TAMANHO][TAMANHO];

    inicializarTabuleiro(tabuleiroReal, AGUA);
    inicializarTabuleiro(tabuleiroVisivel, OCULTO);

    printf("================================\n");
    printf("         BATALHA NAVAL\n");
    printf("================================\n\n");

    exibirTabuleiro(tabuleiroVisivel);
}

/* Funcao principal */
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
                printf("Encerrando o jogo...\n");
                printf("Obrigado por jogar!\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }

        if (opcao != 0)
        {
            pausarTela();
        }

    } while (opcao != 0);

    return 0;
}



