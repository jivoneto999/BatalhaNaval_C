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
    printf("Normal: exibe os disparos e bloqueia tiros repetidos.\n");
    printf("Dificil: oculta os disparos; repeticoes gastam tiros.\n");
    printf("Disparo: digite uma coordenada, como A1 ou J10.\n");
    printf("Entradas invalidas nunca gastam municao.\n");
    printf("Digite 0 durante os disparos para voltar ao menu.\n");
    printf("Escolha posicionamento manual ou aleatorio.\n");
    printf("No manual, outra pessoa monta a frota e entrega o teclado.\n");
    printf("Vitorias sao registradas no ranking por dificuldade.\n");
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
    printf("Tiros sem novo acerto: %d\n",
           LIMITE_TIROS - jogador.tirosRestantes - jogador.acertos);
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
                    int linha, int coluna, int dificuldade)
{
    int idNavio;

    /* Valida antes de acessar qualquer elemento da matriz. */
    if (linha < 0 || linha >= TAMANHO ||
        coluna < 0 || coluna >= TAMANHO || jogador->tirosRestantes <= 0)
        return DISPARO_INVALIDO;

    /* No dificil, repetir consome municao, mas nunca causa novo dano. */
    if (tabuleiroVisivel[linha][coluna] != OCULTO)
    {
        if (dificuldade == MODO_DIFICIL)
            jogador->tirosRestantes--;
        return DISPARO_REPETIDO;
    }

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

/* Seleciona a dificuldade independentemente do posicionamento. */
int escolherDificuldade(void)
{
    int opcao;
    do
    {
        limparTela();
        printf("========== DIFICULDADE ==========\n");
        printf("1 - Normal: mostra disparos; repeticoes nao gastam tiros.\n");
        printf("2 - Dificil: oculta disparos; repeticoes gastam tiros.\n");
        printf("0 - Voltar ao menu\n");
        opcao = lerOpcao();
        if (opcao != 0 && opcao != MODO_NORMAL && opcao != MODO_DIFICIL)
        {
            printf("Opcao invalida!\n");
            pausarTela();
        }
    } while (opcao != 0 && opcao != MODO_NORMAL && opcao != MODO_DIFICIL);
    return opcao;
}

/* Le um nome nao vazio, sem caracteres de controle do arquivo. */
int lerNomeJogador(Jogador *jogador)
{
    char entrada[100], *inicio, *fim, *p;
    int leitura, valido;
    while (1)
    {
        printf("Nome do jogador (ate 49 caracteres, 0 para voltar): ");
        fflush(stdout);
        leitura = lerLinha(entrada, sizeof(entrada));
        if (leitura == 0)
            return 0;
        if (leitura == 1)
        {
            inicio = entrada;
            while (isspace((unsigned char)*inicio))
                inicio++;
            fim = inicio + strlen(inicio);
            while (fim > inicio && isspace((unsigned char)fim[-1]))
                *--fim = '\0';
            if (strcmp(inicio, "0") == 0)
                return 0;
            valido = *inicio != '\0' && strlen(inicio) < sizeof(jogador->nome);
            for (p = inicio; *p != '\0'; p++)
                if (iscntrl((unsigned char)*p))
                    valido = 0;
            if (valido)
            {
                strcpy(jogador->nome, inicio);
                return 1;
            }
        }
        printf("Nome invalido. Tente novamente.\n");
    }
}

/* Cada vitoria gera uma linha: dificuldade, tabulacao, nome. */
int salvarVitoria(Jogador jogador, int dificuldade)
{
    FILE *arquivo = fopen(ARQUIVO_RANKING, "a");
    int escrito, fechado;
    if (arquivo == NULL)
        return 0;
    escrito = fprintf(arquivo, "%d\t%s\n", dificuldade, jogador.nome);
    fechado = fclose(arquivo);
    return escrito >= 0 && fechado == 0;
}

typedef struct
{
    char nome[50];
    unsigned long normal;
    unsigned long dificil;
} RegistroRanking;

/* Ordena por total de vitorias; desempate alfabetico. */
static int compararRanking(const void *a, const void *b)
{
    const RegistroRanking *x = a, *y = b;
    unsigned long tx = x->normal + x->dificil;
    unsigned long ty = y->normal + y->dificil;
    if (tx > ty) return -1;
    if (tx < ty) return 1;
    return strcmp(x->nome, y->nome);
}

void exibirRanking(void)
{
    FILE *arquivo;
    RegistroRanking *registros = NULL, *novo;
    size_t quantidade = 0, capacidade = 0, i;
    char entrada[100], *nome;
    int dificuldade, falha = 0;

    printf("========== RANKING DE VITORIAS ==========\n");
    arquivo = fopen(ARQUIVO_RANKING, "r");
    if (arquivo == NULL)
    {
        printf("Nenhum ranking disponivel ou arquivo inacessivel.\n");
        return;
    }
    while (fgets(entrada, sizeof(entrada), arquivo) != NULL)
    {
        /* Ignora linhas incompletas ou malformadas. */
        if (strchr(entrada, '\n') == NULL && !feof(arquivo))
        {
            int c;
            while ((c = fgetc(arquivo)) != '\n' && c != EOF) { }
            continue;
        }
        if ((entrada[0] != '1' && entrada[0] != '2') || entrada[1] != '\t')
            continue;
        dificuldade = entrada[0] - '0';
        nome = entrada + 2;
        nome[strcspn(nome, "\r\n")] = '\0';
        if (*nome == '\0' || strlen(nome) >= sizeof(registros[0].nome) ||
            strchr(nome, '\t') != NULL)
            continue;
        for (i = 0; i < quantidade; i++)
            if (strcmp(registros[i].nome, nome) == 0)
                break;
        if (i == quantidade)
        {
            if (quantidade == capacidade)
            {
                size_t proxima = capacidade == 0 ? 16 : capacidade * 2;
                if (proxima < capacidade || proxima > (size_t)-1 / sizeof(*registros))
                {
                    falha = 1;
                    break;
                }
                novo = realloc(registros, proxima * sizeof(*registros));
                if (novo == NULL)
                {
                    falha = 1;
                    break;
                }
                registros = novo;
                capacidade = proxima;
            }
            strcpy(registros[i].nome, nome);
            registros[i].normal = 0;
            registros[i].dificil = 0;
            quantidade++;
        }
        if (dificuldade == MODO_NORMAL)
            registros[i].normal++;
        else
            registros[i].dificil++;
    }
    if (ferror(arquivo)) falha = 1;
    fclose(arquivo);
    if (falha)
        printf("Nao foi possivel carregar o ranking completo.\n");
    else if (quantidade == 0)
        printf("Nenhuma vitoria registrada.\n");
    else
    {
        qsort(registros, quantidade, sizeof(*registros), compararRanking);
        printf("%-4s %-49s %8s %8s %8s\n", "Pos.", "Jogador", "Normal", "Dificil", "Total");
        for (i = 0; i < quantidade; i++)
            printf("%-4lu %-49s %8lu %8lu %8lu\n", (unsigned long)(i + 1),
                   registros[i].nome, registros[i].normal, registros[i].dificil,
                   registros[i].normal + registros[i].dificil);
    }
    free(registros);
}

/* Exibe um tabuleiro sem marcas, mas conserva o historico na matriz visivel. */
static void exibirTabuleiroDificil(void)
{
    int oculto[TAMANHO][TAMANHO];
    inicializarTabuleiro(oculto, OCULTO);
    exibirTabuleiro(oculto, 0);
    printf("Modo dificil: historico de disparos oculto.\n");
}

/* Resultado formal: apenas vitorias sao gravadas. */
static void finalizarPartida(Jogador jogador,
                             const Navio frota[QUANTIDADE_NAVIOS],
                             int dificuldade, int venceu)
{
    limparTela();
    printf("========== %s ==========\n", venceu ? "VITORIA!" : "DERROTA!");
    printf("%s\n", venceu ? "Todos os navios foram afundados!" : "Seus tiros acabaram!");
    printf("Dificuldade: %s\n", dificuldade == MODO_DIFICIL ? "Dificil" : "Normal");
    exibirFrota(frota);
    exibirPlacar(jogador);
    if (venceu)
    {
        if (salvarVitoria(jogador, dificuldade))
            printf("\nVitoria registrada no ranking!\n");
        else
            printf("\nNao foi possivel salvar a vitoria no ranking.\n");
    }
}

/* Controla os disparos e redesenha o tabuleiro a cada jogada. */
void jogarPartida(int tabuleiroReal[TAMANHO][TAMANHO],
                  int tabuleiroVisivel[TAMANHO][TAMANHO],
                  Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador,
                  int dificuldade)
{
    int linha = 0, coluna = 0, leitura, idNavio;
    int resultado = 0;
    int totalPartes = contarPartesFrota(frota);

    while (1)
    {
        limparTela();
        printf("========== BATALHA NAVAL ==========%s\n\n",
               dificuldade == MODO_DIFICIL ? " [DIFICIL]" : " [NORMAL]");
        if (dificuldade == MODO_DIFICIL)
            exibirTabuleiroDificil();
        else
            exibirTabuleiro(tabuleiroVisivel, 0);
        exibirFrota(frota);
        exibirPlacar(*jogador);

        switch (resultado)
        {
            case ACERTO:
                idNavio = tabuleiroReal[linha][coluna];
                if (dificuldade == MODO_NORMAL)
                    printf("\n%c%d: ", 'A' + coluna, linha + 1);
                else
                    printf("\n");
                printf("Acertou o %s!\n", frota[idNavio - 1].nome);
                if (frota[idNavio - 1].partesAtingidas == frota[idNavio - 1].tamanho)
                    printf("Navio afundado!\n");
                break;
            case ERRO:
                if (dificuldade == MODO_NORMAL)
                    printf("\n%c%d: Agua!\n", 'A' + coluna, linha + 1);
                else
                    printf("\nAgua!\n");
                break;
            case DISPARO_INVALIDO:
                printf("\nCoordenada invalida! Use A1 ate J10. Nenhum tiro gasto.\n");
                break;
            case DISPARO_REPETIDO:
                printf("\nVoce ja atirou nessa posicao! %s\n",
                       dificuldade == MODO_DIFICIL ? "Um tiro gasto; nenhum novo dano." : "Nenhum tiro gasto.");
                break;
        }

        /* Vitoria tem prioridade mesmo quando o ultimo tiro afunda a frota. */
        if (jogador->acertos == totalPartes || jogador->tirosRestantes == 0)
        {
            pausarTela();
            finalizarPartida(*jogador, frota, dificuldade,
                             jogador->acertos == totalPartes);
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
                                    frota, jogador, linha, coluna, dificuldade);
    }
}

void novaPartida(void)
{
    int modo, dificuldade;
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

    dificuldade = escolherDificuldade();
    if (dificuldade == 0)
    {
        limparTela();
        printf("Partida cancelada.\n");
        return;
    }
    limparTela();
    if (!lerNomeJogador(&jogador))
    {
        limparTela();
        printf("Partida cancelada.\n");
        return;
    }

    if (modo == 1)
    {
        limparTela();
        printf("Outra pessoa deve posicionar a frota sem o jogador olhar.\n");
        pausarTela();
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
        printf("Pressione ENTER para ocultar a frota antes de entregar o teclado.\n");
        pausarTela();
        limparTela();
        printf("%s, agora e sua vez de jogar!\n", jogador.nome);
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
    jogarPartida(tabuleiroReal, tabuleiroVisivel, frota, &jogador, dificuldade);
}
