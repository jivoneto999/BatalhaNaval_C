#include "funcoes.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void limparTela(void)
{
    system("cls");
}

void pausarTela(void)
{
    int caractere;
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
    }
}

/* Retorna 1: linha lida; 0: fim da entrada; -1: linha longa. */
int lerLinha(char entrada[], int capacidade)
{
    int caractere;

    if (fgets(entrada, capacidade, stdin) == NULL)
        return 0;

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
        }
        return -1;
    }
    return 1;
}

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

int lerOpcao(void)
{
    char entrada[100], extra;
    int opcao, resultado;

    printf("Escolha uma opcao: ");
    fflush(stdout);
    resultado = lerLinha(entrada, sizeof(entrada));
    if (resultado == 0)
        return 0;
    if (resultado == -1 ||
        sscanf(entrada, " %1d %c", &opcao, &extra) != 1)
        return -1;
    return opcao;
}

void exibirInstrucoes(void)
{
    printf("========== INSTRUCOES ==========\n");
    printf("Tabuleiro: %d x %d.\n", TAMANHO, TAMANHO);
    printf("Linhas de 1 a 10 e colunas de A a J.\n");
    printf("Encontre e afunde os %d navios.\n", QUANTIDADE_NAVIOS);
    printf("Voce possui %d tiros.\n", LIMITE_TIROS);
    printf("Nao repita disparos na mesma posicao.\n");
    printf("Disparo: digite uma coordenada, como A1 ou J10.\n");
    printf("Entradas invalidas e tiros repetidos nao gastam municao.\n");
    printf("Digite 0 durante os disparos para voltar ao menu.\n");
    printf("Escolha posicionamento manual ou aleatorio.\n");
    printf("Posicionamento manual: A1 H ou A1 V.\n");
    printf("H: horizontal; V: vertical.\n");
}

void inicializarTabuleiro(int tabuleiro[TAMANHO][TAMANHO], int valor)
{
    int i, j;
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
            tabuleiro[i][j] = valor;
    }
}

void exibirBorda(void)
{
    int j;
    printf("    +");
    for (j = 0; j < 2 * TAMANHO - 1; j++)
        printf("-");
    printf("+\n");
}

/* revelar = 1: tabuleiro real; revelar = 0: tabuleiro visivel. */
void exibirTabuleiro(int tabuleiro[TAMANHO][TAMANHO], int revelar)
{
    int i, j;
    printf("     ");
    for (j = 0; j < TAMANHO; j++)
    {
        printf("%c", 'A' + j);
        if (j < TAMANHO - 1)
            printf(" ");
    }
    printf("\n");
    exibirBorda();

    for (i = 0; i < TAMANHO; i++)
    {
        printf("%2d  |", i + 1);
        for (j = 0; j < TAMANHO; j++)
        {
            if (revelar)
            {
                if (tabuleiro[i][j] == AGUA)
                    printf(".");
                else
                    printf("%d", tabuleiro[i][j]);
            }
            else
            {
                switch (tabuleiro[i][j])
                {
                    case OCULTO: printf("~"); break;
                    case ACERTO: printf("X"); break;
                    case ERRO:   printf("O"); break;
                    default:     printf("?"); break;
                }
            }
            if (j < TAMANHO - 1)
                printf(" ");
        }
        printf("|\n");
    }
    exibirBorda();

    if (revelar)
        printf(". - Agua | 1 a 5 - Navios\n");
    else
        printf("~ - Area oculta | X - Acerto | O - Erro\n");
}

void exibirFrota(const Navio frota[QUANTIDADE_NAVIOS])
{
    int i;
    printf("\n============== FROTA ==============\n");
    for (i = 0; i < QUANTIDADE_NAVIOS; i++)
    {
        printf("%d - %-17s %d/%d atingidas%s\n", i + 1,
               frota[i].nome, frota[i].partesAtingidas, frota[i].tamanho,
               frota[i].partesAtingidas == frota[i].tamanho ? " [AFUNDADO]" : "");
    }
    printf("Total de partes: %d\n", contarPartesFrota(frota));
}

void exibirPlacar(Jogador jogador)
{
    printf("\n============= PLACAR =============\n");
    printf("Jogador: %s\n", jogador.nome);
    printf("Tiros restantes: %d\n", jogador.tirosRestantes);
    printf("Tiros utilizados: %d\n", LIMITE_TIROS - jogador.tirosRestantes);
    printf("Acertos: %d\n", jogador.acertos);
    printf("Erros: %d\n", LIMITE_TIROS - jogador.tirosRestantes - jogador.acertos);
}

/* Le a coordenada e orientacao. Retorna 0 ao cancelar ou no EOF. */
int lerPosicionamento(int *linha, int *coluna, char *orientacao)
{
    char entrada[100], letra, direcao, extra;
    int numero, resultado;

    printf("Posicao e orientacao (ex.: A1 H) ou 0 para voltar: ");
    fflush(stdout);
    resultado = lerLinha(entrada, sizeof(entrada));
    if (resultado != 1)
        return resultado;

    if (sscanf(entrada, " %c %c", &letra, &extra) == 1 && letra == '0')
        return 0;

    if (sscanf(entrada, " %c %2d %c %c", &letra, &numero, &direcao, &extra) != 3)
        return -1;

    letra = (char)toupper((unsigned char)letra);
    direcao = (char)toupper((unsigned char)direcao);

    if (letra < 'A' || letra >= 'A' + TAMANHO ||
        numero < 1 || numero > TAMANHO ||
        (direcao != 'H' && direcao != 'V'))
        return -1;

    *linha = numero - 1;
    *coluna = letra - 'A';
    *orientacao = direcao;
    return 1;
}

/* Valida todos os segmentos antes de alterar a matriz. */
int validarPosicao(int tabuleiro[TAMANHO][TAMANHO], int linha,
                   int coluna, int tamanho, char orientacao)
{
    int i, l, c;

    if (linha < 0 || linha >= TAMANHO || coluna < 0 || coluna >= TAMANHO ||
        tamanho < 1 || tamanho > TAMANHO ||
        (orientacao != 'H' && orientacao != 'V'))
        return POSICAO_INVALIDA;

    if ((orientacao == 'H' && coluna + tamanho > TAMANHO) ||
        (orientacao == 'V' && linha + tamanho > TAMANHO))
        return POSICAO_INVALIDA;

    for (i = 0; i < tamanho; i++)
    {
        l = linha + (orientacao == 'V' ? i : 0);
        c = coluna + (orientacao == 'H' ? i : 0);
        if (tabuleiro[l][c] != AGUA)
            return SOBREPOSICAO;
    }
    return POSICAO_VALIDA;
}

/* Registra o navio na matriz e atualiza a struct original. */
void posicionarNavio(int tabuleiro[TAMANHO][TAMANHO], Navio *navio,
                     int id, int linha, int coluna, char orientacao)
{
    int i, l, c;
    for (i = 0; i < navio->tamanho; i++)
    {
        l = linha + (orientacao == 'V' ? i : 0);
        c = coluna + (orientacao == 'H' ? i : 0);
        tabuleiro[l][c] = id;
    }
    navio->linha = linha;
    navio->coluna = coluna;
    navio->orientacao = orientacao;
}

/* Posiciona os cinco navios; retorna 0 se o usuario cancelar. */
int posicionarFrotaManual(int tabuleiro[TAMANHO][TAMANHO],
                          Navio frota[QUANTIDADE_NAVIOS])
{
    int i = 0, linha, coluna, resultado;
    char orientacao;

    while (i < QUANTIDADE_NAVIOS)
    {
        limparTela();
        printf("========== POSICIONAMENTO MANUAL ==========\n\n");
        exibirTabuleiro(tabuleiro, 1);
        printf("\nNavio %d/%d: %s (%d partes)\n", i + 1,
               QUANTIDADE_NAVIOS, frota[i].nome, frota[i].tamanho);
        printf("H - Horizontal (direita) | V - Vertical (baixo)\n");

        resultado = lerPosicionamento(&linha, &coluna, &orientacao);
        if (resultado == 0)
            return 0;
        if (resultado == -1)
        {
            printf("\nEntrada invalida! Use, por exemplo, A1 H.\n");
            pausarTela();
            continue;
        }

        resultado = validarPosicao(tabuleiro, linha, coluna,
                                   frota[i].tamanho, orientacao);
        if (resultado == POSICAO_VALIDA)
        {
            posicionarNavio(tabuleiro, &frota[i], i + 1,
                            linha, coluna, orientacao);
            i++;
        }
        else
        {
            if (resultado == SOBREPOSICAO)
                printf("\nErro: posicao ocupada por outro navio!\n");
            else
                printf("\nErro: navio ultrapassa os limites do tabuleiro!\n");
            pausarTela();
        }
    }
    return 1;
}

/* Sorteia a posicao de cada navio, sem sobreposicao. */
int posicionarFrotaAleatoria(int tabuleiro[TAMANHO][TAMANHO],
                             Navio frota[QUANTIDADE_NAVIOS])
{
    int i, tentativa, linha, coluna;
    char orientacao;

    for (i = 0; i < QUANTIDADE_NAVIOS; i++)
    {
        for (tentativa = 0; tentativa < MAX_TENTATIVAS; tentativa++)
        {
            linha = rand() % TAMANHO;
            coluna = rand() % TAMANHO;
            orientacao = (rand() % 2 == 0) ? 'H' : 'V';

            if (validarPosicao(tabuleiro, linha, coluna,
                              frota[i].tamanho, orientacao) == POSICAO_VALIDA)
            {
                posicionarNavio(tabuleiro, &frota[i], i + 1,
                                linha, coluna, orientacao);
                break;
            }
        }

        /* Evita um laco infinito caso nao seja possivel posicionar. */
        if (tentativa == MAX_TENTATIVAS)
            return 0;
    }
    return 1;
}

/* Seleciona como a frota sera posicionada. */
int escolherPosicionamento(void)
{
    int opcao;

    do
    {
        limparTela();
        printf("========== NOVA PARTIDA ==========\n");
        printf("1 - Posicionamento manual\n");
        printf("2 - Posicionamento aleatorio\n");
        printf("0 - Voltar ao menu\n");
        opcao = lerOpcao();

        if (opcao != 0 && opcao != 1 && opcao != 2)
        {
            printf("\nOpcao invalida! Tente novamente.\n");
            pausarTela();
        }
    } while (opcao != 0 && opcao != 1 && opcao != 2);

    return opcao;
}

/* Le um disparo como A1 ou J10. Retorna 0 ao cancelar ou no EOF. */
int lerDisparo(int *linha, int *coluna)
{
    char entrada[100], letra, numeroTexto[3], extra;
    int numero, resultado;

    printf("\nCoordenada do disparo (ex.: A1) ou 0 para voltar: ");
    fflush(stdout);
    resultado = lerLinha(entrada, sizeof(entrada));
    if (resultado != 1)
        return resultado;

    if (sscanf(entrada, " %c %c", &letra, &extra) == 1 && letra == '0')
        return 0;

    /* Aceita ate dois algarismos e rejeita caracteres adicionais. */
    if (sscanf(entrada, " %c %2[0-9] %c", &letra, numeroTexto, &extra) != 2)
        return -1;

    letra = (char)toupper((unsigned char)letra);
    numero = atoi(numeroTexto);

    if (letra < 'A' || letra >= 'A' + TAMANHO ||
        numero < 1 || numero > TAMANHO)
        return -1;

    *linha = numero - 1;
    *coluna = letra - 'A';
    return 1;
}

/* Atualiza as duas informacoes de jogo: tabuleiro visivel e placar.
   O tabuleiro real conserva os identificadores dos navios. */
int realizarDisparo(int tabuleiroReal[TAMANHO][TAMANHO],
                    int tabuleiroVisivel[TAMANHO][TAMANHO],
                    Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador,
                    int linha, int coluna)
{
    int idNavio;

    /* Valida antes de acessar qualquer elemento da matriz. */
    if (linha < 0 || linha >= TAMANHO ||
        coluna < 0 || coluna >= TAMANHO || jogador->tirosRestantes <= 0)
        return DISPARO_INVALIDO;

    /* Uma posicao so pode receber um disparo valido. */
    if (tabuleiroVisivel[linha][coluna] != OCULTO)
        return DISPARO_REPETIDO;

    idNavio = tabuleiroReal[linha][coluna];
    if (idNavio < AGUA || idNavio > QUANTIDADE_NAVIOS)
        return DISPARO_INVALIDO;

    jogador->tirosRestantes--;

    if (idNavio == AGUA)
    {
        tabuleiroVisivel[linha][coluna] = ERRO;
        return ERRO;
    }

    tabuleiroVisivel[linha][coluna] = ACERTO;
    jogador->acertos++;
    frota[idNavio - 1].partesAtingidas++;
    return ACERTO;
}

/* Calcula a quantidade de segmentos a serem atingidos. */
int contarPartesFrota(const Navio frota[QUANTIDADE_NAVIOS])
{
    int i, total = 0;
    for (i = 0; i < QUANTIDADE_NAVIOS; i++)
        total += frota[i].tamanho;
    return total;
}

/* Controla os disparos e redesenha o tabuleiro a cada jogada. */
void jogarPartida(int tabuleiroReal[TAMANHO][TAMANHO],
                  int tabuleiroVisivel[TAMANHO][TAMANHO],
                  Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador)
{
    int linha = 0, coluna = 0, leitura, idNavio;
    int resultado = 0;
    int totalPartes = contarPartesFrota(frota);

    while (1)
    {
        limparTela();
        printf("========== BATALHA NAVAL ==========\n\n");
        exibirTabuleiro(tabuleiroVisivel, 0);
        exibirFrota(frota);
        exibirPlacar(*jogador);

        /* Exibe o resultado anterior junto ao tabuleiro atualizado. */
        switch (resultado)
        {
            case ACERTO:
                idNavio = tabuleiroReal[linha][coluna];
                printf("\n%c%d: Acertou o %s!\n", 'A' + coluna, linha + 1,
                       frota[idNavio - 1].nome);
                if (frota[idNavio - 1].partesAtingidas == frota[idNavio - 1].tamanho)
                    printf("Navio afundado!\n");
                break;
            case ERRO:
                printf("\n%c%d: Agua!\n", 'A' + coluna, linha + 1);
                break;
            case DISPARO_INVALIDO:
                printf("\nCoordenada invalida! Use A1 ate J10. Nenhum tiro gasto.\n");
                break;
            case DISPARO_REPETIDO:
                printf("\nVoce ja atirou nessa posicao! Nenhum tiro gasto.\n");
                break;
        }

        /* Encerra o ciclo; a tela formal de resultado fica para a etapa 10. */
        if (jogador->acertos == totalPartes)
        {
            printf("\nFim dos disparos: todas as partes foram atingidas.\n");
            return;
        }
        if (jogador->tirosRestantes == 0)
        {
            printf("\nFim dos disparos: nao ha mais tiros disponiveis.\n");
            return;
        }

        leitura = lerDisparo(&linha, &coluna);
        if (leitura == 0)
        {
            printf("\nPartida cancelada.\n");
            return;
        }
        if (leitura == -1)
        {
            resultado = DISPARO_INVALIDO;
            continue;
        }

        resultado = realizarDisparo(tabuleiroReal, tabuleiroVisivel,
                                    frota, jogador, linha, coluna);
    }
}

void novaPartida(void)
{
    int modo;
    int tabuleiroReal[TAMANHO][TAMANHO];
    int tabuleiroVisivel[TAMANHO][TAMANHO];
    Navio frota[QUANTIDADE_NAVIOS] =
    {
        {"Porta-avioes",     5, -1, -1, '-', 0},
        {"Encouracado",      4, -1, -1, '-', 0},
        {"Cruzador",         3, -1, -1, '-', 0},
        {"Submarino",        3, -1, -1, '-', 0},
        {"Contratorpedeiro", 2, -1, -1, '-', 0}
    };
    Jogador jogador = {"Jogador", LIMITE_TIROS, 0};

    inicializarTabuleiro(tabuleiroReal, AGUA);
    inicializarTabuleiro(tabuleiroVisivel, OCULTO);

    modo = escolherPosicionamento();

    if (modo == 0)
    {
        limparTela();
        printf("Partida cancelada.\n");
        return;
    }

    if (modo == 1)
    {
        if (!posicionarFrotaManual(tabuleiroReal, frota))
        {
            limparTela();
            printf("Posicionamento cancelado.\n");
            return;
        }

        limparTela();
        printf("========== FROTA POSICIONADA ==========\n\n");
        exibirTabuleiro(tabuleiroReal, 1);
        printf("\nTodos os navios foram posicionados!\n");
        pausarTela();
    }
    else
    {
        if (!posicionarFrotaAleatoria(tabuleiroReal, frota))
        {
            limparTela();
            printf("Nao foi possivel posicionar a frota. Inicie outra partida.\n");
            return;
        }
    }

    /* A frota permanece oculta durante todos os disparos. */
    jogarPartida(tabuleiroReal, tabuleiroVisivel, frota, &jogador);
}
