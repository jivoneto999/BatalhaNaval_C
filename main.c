
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Constantes do jogo */
#define TAMANHO 10
#define AGUA 0
#define OCULTO 0
#define ACERTO 1
#define ERRO 2
#define QUANTIDADE_NAVIOS 5
#define LIMITE_TIROS 50

/* Estrutura de um navio */
typedef struct
{
    char nome[30];
    int tamanho;
    int linha;
    int coluna;
    char orientacao;
    int partesAtingidas;

} Navio;

/* Estrutura do jogador */
typedef struct
{
    char nome[50];
    int tirosRestantes;
    int acertos;

} Jogador;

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
    fflush(stdout);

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

    printf("O tabuleiro possui %d linhas e %d colunas.\n",
           TAMANHO, TAMANHO);

    printf("As linhas vao de 1 a 10 e as colunas de A a J.\n");

    printf("Encontre e afunde os %d navios.\n",
           QUANTIDADE_NAVIOS);

    printf("Voce possui %d tiros.\n", LIMITE_TIROS);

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

/* Desenha a borda horizontal */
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

    printf("     ");

    /* Exibe as letras das colunas */
    for (j = 0; j < TAMANHO; j++)
    {
        printf("%c", 'A' + j);

        if (j < TAMANHO - 1)
        {
            printf(" ");
        }
    }

    printf("\n");

    exibirBorda();

    /* Percorre as linhas */
    for (i = 0; i < TAMANHO; i++)
    {
        printf("%2d  |", i + 1);

        /* Percorre as colunas */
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

            if (j < TAMANHO - 1)
            {
                printf(" ");
            }
        }

        printf("|\n");
    }

    exibirBorda();

    printf("\nLEGENDA:\n");
    printf("~ - Area oculta\n");
    printf("X - Acerto\n");
    printf("O - Erro\n");
}

/* Exibe os dados da frota sem alterar os navios */
void exibirFrota(
    const Navio frota[QUANTIDADE_NAVIOS])
{
    int i;
    int totalPartes = 0;

    printf("\n============== FROTA ==============\n");

    for (i = 0; i < QUANTIDADE_NAVIOS; i++)
    {
        printf("%d - %-17s %d/%d atingidas\n",
               i + 1,
               frota[i].nome,
               frota[i].partesAtingidas,
               frota[i].tamanho);

        totalPartes += frota[i].tamanho;
    }

    printf("Total de partes: %d\n", totalPartes);
}

/* Exibe os dados atuais do jogador */
void exibirPlacar(Jogador jogador)
{
    printf("\n============= PLACAR =============\n");

    printf("Jogador: %s\n", jogador.nome);
    printf("Tiros restantes: %d\n", jogador.tirosRestantes);
    printf("Acertos: %d\n", jogador.acertos);
}

/* Prepara uma nova partida */
void novaPartida(void)
{
    int tabuleiroReal[TAMANHO][TAMANHO];
    int tabuleiroVisivel[TAMANHO][TAMANHO];

    /* Cria o vetor de navios */
    Navio frota[QUANTIDADE_NAVIOS] =
    {
        {"Porta-avioes",     5, -1, -1, '-', 0},
        {"Encouracado",      4, -1, -1, '-', 0},
        {"Cruzador",         3, -1, -1, '-', 0},
        {"Submarino",        3, -1, -1, '-', 0},
        {"Contratorpedeiro", 2, -1, -1, '-', 0}
    };

    /* Inicializa os dados do jogador */
    Jogador jogador = {"Jogador", LIMITE_TIROS, 0};

    /* Inicializa os tabuleiros */
    inicializarTabuleiro(tabuleiroReal, AGUA);
    inicializarTabuleiro(tabuleiroVisivel, OCULTO);

    printf("================================\n");
    printf("         BATALHA NAVAL\n");
    printf("================================\n\n");

    exibirTabuleiro(tabuleiroVisivel);
    exibirFrota(frota);
    exibirPlacar(jogador);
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



