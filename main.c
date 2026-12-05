
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Constantes do jogo */
#define TAMANHO 10
#define AGUA 0
#define OCULTO 0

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

    /* Descarta entradas maiores que o buffer */
    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        while ((caractere = getchar()) != '\n'
               && caractere != EOF)
        {
        }

        return -1;
    }

    /* Valida a entrada */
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
    printf("Informe uma linha e uma coluna para atirar.\n");
    printf("Encontre e afunde todos os navios.\n");
    printf("Voce possui uma quantidade limitada de tiros.\n");
    printf("Nao repita disparos na mesma posicao.\n");
    printf("================================\n");
}

/* Inicializa todas as posicoes de um tabuleiro */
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

/* Prepara uma nova partida */
void novaPartida(void)
{
    int tabuleiroReal[TAMANHO][TAMANHO];
    int tabuleiroVisivel[TAMANHO][TAMANHO];

    inicializarTabuleiro(tabuleiroReal, AGUA);
    inicializarTabuleiro(tabuleiroVisivel, OCULTO);

    printf("========== NOVA PARTIDA ==========\n");
    printf("Tabuleiro real inicializado.\n");
    printf("Tabuleiro visivel inicializado.\n");
    printf("Dimensoes: %d x %d\n", TAMANHO, TAMANHO);

    /* Verificacao temporaria das matrizes */
    printf("Real[0][0]: %d\n", tabuleiroReal[0][0]);

    printf("Real[9][9]: %d\n",
           tabuleiroReal[TAMANHO - 1][TAMANHO - 1]);

    printf("Visivel[0][0]: %d\n",
           tabuleiroVisivel[0][0]);

    printf("Visivel[9][9]: %d\n",
           tabuleiroVisivel[TAMANHO - 1][TAMANHO - 1]);
}

/* Funcao principal */
int main(void)
{
    int opcao;

    do
    {
        /* Limpa a tela antes de exibir o menu */
        limparTela();

        exibirMenu();

        opcao = lerOpcao();

        /* Limpa a tela antes de executar a opcao */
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

        /* Aguarda antes de retornar ao menu */
        if (opcao != 0)
        {
            pausarTela();
        }

    } while (opcao != 0);

    return 0;
}



