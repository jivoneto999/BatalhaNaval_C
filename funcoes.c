#include "funcoes.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Cores da API do console Windows; saida redirecionada fica sem cores. */
#define COR_PADRAO -1
#define COR_AZUL 9
#define COR_CIANO 11
#define COR_VERMELHO 12
#define COR_VERDE 10
#define COR_AMARELO 14

static void definirCor(int cor)
{
#ifdef _WIN32
    static WORD original;
    static int inicializado = 0;
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD modo;
    if (!GetConsoleMode(console, &modo) ||
        !GetConsoleScreenBufferInfo(console, &info))
        return;
    if (!inicializado)
    {
        original = info.wAttributes;
        inicializado = 1;
    }
    fflush(stdout);
    SetConsoleTextAttribute(console, cor == COR_PADRAO ? original :
                            (WORD)((original & ~0x0F) | cor));
#else
    (void)cor;
#endif
}

static const char *nomeModo(int modo)
{
    return modo == MODO_SOLO ? "Solo" : "Desafio manual";
}

static const char *nomeDificuldade(int dificuldade)
{
    return dificuldade == MODO_DIFICIL ? "Dificil" : "Normal";
}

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
    definirCor(COR_AZUL);
    printf("================================\n");
    printf("      BATALHA NAVAL v1.0\n");
    printf("================================\n");
    definirCor(COR_PADRAO);
    printf("1 - Nova partida\n");
    printf("2 - Instrucoes\n");
    printf("3 - Ranking de vitorias\n");
    printf("4 - Ranking de pontuacao (solo)\n");
    printf("5 - Historico individual de campanha\n");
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
    printf("Vitorias e derrotas concluidas sao salvas na campanha.\n");
    printf("Ranking de pontuacao: apenas partidas solo, por melhor resultado.\n");
    printf("Pontos: +100 por acerto, +250 por navio afundado,\n");
    printf("-20 por agua, -50 por repeticao que gasta tiro.\n");
    printf("Vitoria: +1000 e +30 por tiro restante. Dificil: 1,5x.\n");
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
                {
                    definirCor(COR_AMARELO);
                    printf("%d", tabuleiro[i][j]);
                    definirCor(COR_PADRAO);
                }
            }
            else
            {
                switch (tabuleiro[i][j])
                {
                    case OCULTO: definirCor(COR_AZUL); printf("~"); break;
                    case ACERTO: definirCor(COR_VERMELHO); printf("X"); break;
                    case ERRO:   definirCor(COR_CIANO); printf("O"); break;
                    default:     printf("?"); break;
                }
                definirCor(COR_PADRAO);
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
    printf("Tiros na agua: %d\n", jogador.erros);
    printf("Repeticoes que gastaram tiros: %d\n", jogador.repeticoes);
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
        printf("1 - Desafio manual (outra pessoa monta a frota)\n");
        printf("2 - Solo (computador monta a frota)\n");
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
        {
            jogador->tirosRestantes--;
            jogador->repeticoes++;
        }
        return DISPARO_REPETIDO;
    }

    idNavio = tabuleiroReal[linha][coluna];
    if (idNavio < AGUA || idNavio > QUANTIDADE_NAVIOS)
        return DISPARO_INVALIDO;

    jogador->tirosRestantes--;

    if (idNavio == AGUA)
    {
        tabuleiroVisivel[linha][coluna] = ERRO;
        jogador->erros++;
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

int contarNaviosAfundados(const Navio frota[QUANTIDADE_NAVIOS])
{
    int i, total = 0;
    for (i = 0; i < QUANTIDADE_NAVIOS; i++)
        if (frota[i].partesAtingidas == frota[i].tamanho)
            total++;
    return total;
}

int calcularPontuacao(Jogador jogador, int afundados, int dificuldade, int venceu)
{
    int pontos = 100 * jogador.acertos + 250 * afundados -
                 20 * jogador.erros - 50 * jogador.repeticoes;
    if (venceu)
        pontos += 1000 + 30 * jogador.tirosRestantes;
    if (pontos < 0) pontos = 0;
    if (dificuldade == MODO_DIFICIL) pontos = pontos * 3 / 2;
    return pontos;
}

/* Cada linha guarda uma partida completa; o nome vem por ultimo. */
int salvarCampanha(Jogador jogador, int afundados, int dificuldade, int modo, int venceu)
{
    FILE *arquivo = fopen(ARQUIVO_CAMPANHA, "a");
    int escrito, fechado;
    if (arquivo == NULL) return 0;
    escrito = fprintf(arquivo, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s\n",
                       modo, dificuldade, venceu, jogador.acertos, jogador.erros,
                       jogador.repeticoes, afundados,
                       calcularPontuacao(jogador, afundados, dificuldade, venceu), jogador.nome);
    fechado = fclose(arquivo);
    return escrito >= 0 && fechado == 0;
}

typedef struct
{
    char nome[50];
    int modo, dificuldade, venceu, acertos, erros, repeticoes, afundados, pontos;
} PartidaSalva;

typedef struct
{
    char nome[50];
    unsigned long vitorias[2], derrotas[2], antigas[2];
    unsigned long partidasSolo, partidasManual, acertos, tiros, pontos;
    int melhor, melhorSolo;
} RegistroRanking;

/* Le linhas completas; descarta registros longos sem interpretar fragmentos. */
static int lerRegistro(FILE *arquivo, char *linha, int tamanho)
{
    int c;
    while (fgets(linha, tamanho, arquivo) != NULL)
    {
        if (strchr(linha, '\n') == NULL)
        {
            while ((c = fgetc(arquivo)) != '\n' && c != EOF) { }
            continue;
        }
        linha[strcspn(linha, "\r\n")] = '\0';
        return 1;
    }
    return 0;
}

static int nomeValido(const char *nome)
{
    const unsigned char *p = (const unsigned char *)nome;
    if (!*p || strlen(nome) >= 50) return 0;
    for (; *p; p++) if (iscntrl(*p)) return 0;
    return 1;
}

/* Limites de largura impedem conversoes de inteiros excessivamente grandes. */
static int interpretarPartida(char *linha, PartidaSalva *p)
{
    int n = 0, tiros;
    Jogador j = {"", 0, 0, 0, 0};
    if (sscanf(linha, "%1d\t%1d\t%1d\t%2d\t%2d\t%2d\t%1d\t%5d%n",
               &p->modo, &p->dificuldade, &p->venceu, &p->acertos, &p->erros,
               &p->repeticoes, &p->afundados, &p->pontos, &n) != 8 ||
        linha[n] != '\t' || !nomeValido(linha + n + 1)) return 0;
    tiros = p->acertos + p->erros + p->repeticoes;
    if ((p->modo != MODO_MANUAL && p->modo != MODO_SOLO) ||
        (p->dificuldade != MODO_NORMAL && p->dificuldade != MODO_DIFICIL) ||
        (p->venceu != 0 && p->venceu != 1) || p->acertos < 0 || p->acertos > 17 ||
        p->erros < 0 || p->repeticoes < 0 || p->afundados < 0 || p->afundados > 5 ||
        tiros > LIMITE_TIROS || (p->dificuldade == MODO_NORMAL && p->repeticoes) ||
        (p->venceu && (p->acertos != 17 || p->afundados != 5)) ||
        (!p->venceu && (tiros != LIMITE_TIROS || p->acertos == 17 || p->afundados == 5))) return 0;
    j.acertos = p->acertos; j.erros = p->erros; j.repeticoes = p->repeticoes;
    j.tirosRestantes = LIMITE_TIROS - tiros;
    if (p->pontos != calcularPontuacao(j, p->afundados, p->dificuldade, p->venceu)) return 0;
    strcpy(p->nome, linha + n + 1);
    return 1;
}

static RegistroRanking *obterRegistro(RegistroRanking **vetor, size_t *quantidade,
                                      size_t *capacidade, const char *nome)
{
    size_t i, novaCapacidade;
    RegistroRanking *novo;
    for (i = 0; i < *quantidade; i++)
        if (strcmp((*vetor)[i].nome, nome) == 0) return &(*vetor)[i];
    if (*quantidade == *capacidade)
    {
        novaCapacidade = *capacidade ? *capacidade * 2 : 16;
        if (novaCapacidade < *capacidade || novaCapacidade > (size_t)-1 / sizeof(**vetor)) return NULL;
        novo = realloc(*vetor, novaCapacidade * sizeof(**vetor));
        if (!novo) return NULL;
        *vetor = novo; *capacidade = novaCapacidade;
    }
    novo = &(*vetor)[(*quantidade)++];
    memset(novo, 0, sizeof(*novo));
    strcpy(novo->nome, nome);
    return novo;
}

static int carregarRegistros(RegistroRanking **vetor, size_t *quantidade)
{
    FILE *arquivo;
    size_t capacidade = 0;
    char linha[256];
    RegistroRanking *r;
    PartidaSalva p;
    int falha = 0, d;
    *vetor = NULL; *quantidade = 0;
    arquivo = fopen(ARQUIVO_CAMPANHA, "r");
    if (arquivo)
    {
        while (lerRegistro(arquivo, linha, sizeof(linha)))
        {
            if (!interpretarPartida(linha, &p)) continue;
            r = obterRegistro(vetor, quantidade, &capacidade, p.nome);
            if (!r) { falha = 1; break; }
            d = p.dificuldade - 1;
            if (p.venceu) r->vitorias[d]++; else r->derrotas[d]++;
            if (p.modo == MODO_SOLO)
            {
                r->partidasSolo++;
                if (p.pontos > r->melhorSolo) r->melhorSolo = p.pontos;
            }
            else r->partidasManual++;
            r->acertos += p.acertos;
            r->tiros += p.acertos + p.erros + p.repeticoes;
            r->pontos += p.pontos;
            if (p.pontos > r->melhor) r->melhor = p.pontos;
        }
        if (ferror(arquivo)) falha = 1;
        fclose(arquivo);
    }
    else if (errno != ENOENT) falha = 1;
    /* Vitorias antigas continuam acessiveis, sem inventar pontos ou tiros. */
    arquivo = fopen(ARQUIVO_RANKING, "r");
    if (arquivo)
    {
        while (!falha && lerRegistro(arquivo, linha, sizeof(linha)))
        {
            if ((linha[0] != '1' && linha[0] != '2') || linha[1] != '\t' || !nomeValido(linha + 2)) continue;
            r = obterRegistro(vetor, quantidade, &capacidade, linha + 2);
            if (!r) { falha = 1; break; }
            r->antigas[linha[0] - '1']++;
        }
        if (ferror(arquivo)) falha = 1;
        fclose(arquivo);
    }
    else if (errno != ENOENT) falha = 1;
    if (falha)
    {
        free(*vetor); *vetor = NULL; *quantidade = 0;
        printf("Nao foi possivel carregar os registros completos.\n");
    }
    return !falha;
}

static unsigned long totalVitorias(const RegistroRanking *r)
{
    return r->vitorias[0] + r->vitorias[1] + r->antigas[0] + r->antigas[1];
}

static int compararVitorias(const void *a, const void *b)
{
    const RegistroRanking *x = a, *y = b;
    if (totalVitorias(x) != totalVitorias(y)) return totalVitorias(x) > totalVitorias(y) ? -1 : 1;
    return strcmp(x->nome, y->nome);
}

static int compararPontos(const void *a, const void *b)
{
    const RegistroRanking *x = a, *y = b;
    if (x->melhorSolo != y->melhorSolo) return x->melhorSolo > y->melhorSolo ? -1 : 1;
    return strcmp(x->nome, y->nome);
}

void exibirRanking(void)
{
    RegistroRanking *r;
    size_t n, i;
    printf("========== RANKING DE VITORIAS ==========\n");
    if (!carregarRegistros(&r, &n)) return;
    if (n) qsort(r, n, sizeof(*r), compararVitorias);
    if (!n || !totalVitorias(&r[0])) printf("Nenhuma vitoria registrada.\n");
    else
    {
        printf("%-4s %-49s %8s %8s %8s\n", "Pos.", "Jogador", "Normal", "Dificil", "Total");
        for (i = 0; i < n && totalVitorias(&r[i]); i++)
            printf("%-4lu %-49s %8lu %8lu %8lu\n", (unsigned long)i + 1, r[i].nome,
                   r[i].vitorias[0] + r[i].antigas[0], r[i].vitorias[1] + r[i].antigas[1], totalVitorias(&r[i]));
    }
    free(r);
}

void exibirRankingPontuacao(void)
{
    RegistroRanking *r;
    size_t n, i;
    unsigned long pos = 0;
    printf("========== RANKING DE PONTUACAO (SOLO) ==========\n");
    printf("Melhor pontuacao individual, em qualquer dificuldade.\n");
    if (!carregarRegistros(&r, &n)) return;
    if (n) qsort(r, n, sizeof(*r), compararPontos);
    printf("%-4s %-49s %8s\n", "Pos.", "Jogador", "Pontos");
    for (i = 0; i < n; i++)
        if (r[i].partidasSolo) printf("%-4lu %-49s %8d\n", ++pos, r[i].nome, r[i].melhorSolo);
    if (!pos) printf("Nenhuma partida solo registrada.\n");
    free(r);
}

void exibirHistorico(void)
{
    RegistroRanking *r;
    Jogador jogador = {"", 0, 0, 0, 0};
    size_t n, i;
    unsigned long v, d, total;
    FILE *arquivo;
    char linha[256];
    PartidaSalva p;
    unsigned long numero = 0;
    printf("========== HISTORICO INDIVIDUAL ==========\n");
    if (!lerNomeJogador(&jogador)) return;
    if (!carregarRegistros(&r, &n)) return;
    for (i = 0; i < n; i++) if (strcmp(r[i].nome, jogador.nome) == 0) break;
    if (i == n) { printf("Nenhuma campanha encontrada para esse nome.\n"); free(r); return; }
    v = r[i].vitorias[0] + r[i].vitorias[1];
    d = r[i].derrotas[0] + r[i].derrotas[1];
    total = v + d;
    printf("\nComandante: %s\nPartidas completas: %lu | Vitorias: %lu | Derrotas: %lu\n", r[i].nome, total, v, d);
    printf("Normal: %lu V / %lu D | Dificil: %lu V / %lu D\n", r[i].vitorias[0], r[i].derrotas[0], r[i].vitorias[1], r[i].derrotas[1]);
    printf("Solo: %lu | Desafio manual: %lu\n", r[i].partidasSolo, r[i].partidasManual);
    printf("Taxa de vitoria: %.1f%% | Precisao: %.1f%%\n", total ? 100.0*v/total : 0.0, r[i].tiros ? 100.0*r[i].acertos/r[i].tiros : 0.0);
    printf("Acertos: %lu | Tiros: %lu\n", r[i].acertos, r[i].tiros);
    printf("Pontos acumulados: %lu | Melhor: %d | Melhor solo: %d\n", r[i].pontos, r[i].melhor, r[i].melhorSolo);
    if (r[i].antigas[0] || r[i].antigas[1])
        printf("Vitorias antigas (sem estatisticas): %lu normal / %lu dificil\n", r[i].antigas[0], r[i].antigas[1]);
    free(r);
    arquivo = fopen(ARQUIVO_CAMPANHA, "r");
    if (!arquivo) return;
    printf("\n--- PARTIDAS EM ORDEM DE REGISTRO ---\n");
    while (lerRegistro(arquivo, linha, sizeof(linha)))
        if (interpretarPartida(linha, &p) && strcmp(p.nome, jogador.nome) == 0)
            printf("%lu. %-8s | %-14s | %-7s | %d/%d acertos | %d pontos\n", ++numero,
                   p.venceu ? "Vitoria" : "Derrota", nomeModo(p.modo), nomeDificuldade(p.dificuldade),
                   p.acertos, p.acertos+p.erros+p.repeticoes, p.pontos);
    if (ferror(arquivo)) printf("Falha ao ler os detalhes da campanha.\n");
    fclose(arquivo);
}

/* Exibe um tabuleiro sem marcas, mas conserva o historico na matriz visivel. */
static void exibirTabuleiroDificil(void)
{
    int oculto[TAMANHO][TAMANHO];
    inicializarTabuleiro(oculto, OCULTO);
    exibirTabuleiro(oculto, 0);
    printf("Modo dificil: historico de disparos oculto.\n");
}

/* Resultado final: revela a frota e salva uma unica partida concluida. */
static void finalizarPartida(Jogador jogador,
                             const Navio frota[QUANTIDADE_NAVIOS],
                             int tabuleiroReal[TAMANHO][TAMANHO],
                             int tabuleiroVisivel[TAMANHO][TAMANHO],
                             int dificuldade, int modo, int venceu)
{
    int afundados = contarNaviosAfundados(frota);
    int tiros = LIMITE_TIROS - jogador.tirosRestantes;
    limparTela();
    definirCor(venceu ? COR_VERDE : COR_VERMELHO);
    printf("========== %s ==========\n", venceu ? "VITORIA!" : "DERROTA!");
    definirCor(COR_PADRAO);
    printf("%s\n", venceu ? "Todos os navios foram afundados!" : "Seus tiros acabaram!");
    printf("Modalidade: %s | Dificuldade: %s\n", nomeModo(modo), nomeDificuldade(dificuldade));
    printf("\n=== FROTA REVELADA ===\n");
    exibirTabuleiro(tabuleiroReal, 1);
    printf("\n=== SEUS DISPAROS ===\n");
    exibirTabuleiro(tabuleiroVisivel, 0);
    exibirFrota(frota);
    exibirPlacar(jogador);
    printf("Navios afundados: %d/%d\n", afundados, QUANTIDADE_NAVIOS);
    printf("Precisao: %.1f%%\n", tiros ? 100.0 * jogador.acertos / tiros : 0.0);
    definirCor(COR_AMARELO);
    printf("Pontuacao final: %d\n", calcularPontuacao(jogador, afundados, dificuldade, venceu));
    definirCor(COR_PADRAO);
    if (salvarCampanha(jogador, afundados, dificuldade, modo, venceu))
        printf("\nResultado salvo no historico de campanha.\n");
    else
        printf("\nNao foi possivel salvar o resultado.\n");
    if (modo == MODO_MANUAL)
        printf("Desafio manual nao entra no ranking de pontuacao.\n");
}

/* Controla os disparos e redesenha o tabuleiro a cada jogada. */
int jogarPartida(int tabuleiroReal[TAMANHO][TAMANHO],
                  int tabuleiroVisivel[TAMANHO][TAMANHO],
                  Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador,
                  int dificuldade, int modo)
{
    int linha = 0, coluna = 0, leitura, idNavio;
    int resultado = 0;
    int totalPartes = contarPartesFrota(frota);

    while (1)
    {
        limparTela();
        printf("========== BATALHA NAVAL ==========%s\n\n",
               dificuldade == MODO_DIFICIL ? " [DIFICIL]" : " [NORMAL]");
        printf("Modalidade: %s\n\n", nomeModo(modo));
        if (dificuldade == MODO_DIFICIL)
            exibirTabuleiroDificil();
        else
            exibirTabuleiro(tabuleiroVisivel, 0);
        exibirFrota(frota);
        exibirPlacar(*jogador);
        printf("Pontuacao parcial: %d\n", calcularPontuacao(*jogador,
               contarNaviosAfundados(frota), dificuldade, 0));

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
            finalizarPartida(*jogador, frota, tabuleiroReal, tabuleiroVisivel,
                             dificuldade, modo, jogador->acertos == totalPartes);
            return 1;
        }

        leitura = lerDisparo(&linha, &coluna);
        if (leitura == 0)
        {
            printf("\nPartida cancelada.\n");
            return 0;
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

static int executarNovaPartida(void)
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
    Jogador jogador = {"Jogador", LIMITE_TIROS, 0, 0, 0};

    inicializarTabuleiro(tabuleiroReal, AGUA);
    inicializarTabuleiro(tabuleiroVisivel, OCULTO);

    modo = escolherPosicionamento();

    if (modo == 0)
    {
        limparTela();
        printf("Partida cancelada.\n");
        return 0;
    }

    dificuldade = escolherDificuldade();
    if (dificuldade == 0)
    {
        limparTela();
        printf("Partida cancelada.\n");
        return 0;
    }
    limparTela();
    if (!lerNomeJogador(&jogador))
    {
        limparTela();
        printf("Partida cancelada.\n");
        return 0;
    }

    if (modo == MODO_MANUAL)
    {
        limparTela();
        printf("Outra pessoa deve posicionar a frota sem o jogador olhar.\n");
        pausarTela();
        if (!posicionarFrotaManual(tabuleiroReal, frota))
        {
            limparTela();
            printf("Posicionamento cancelado.\n");
            return 0;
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
            return 0;
        }
    }

    /* A frota permanece oculta durante todos os disparos. */
    return jogarPartida(tabuleiroReal, tabuleiroVisivel, frota, &jogador, dificuldade, modo);
}

/* Reinicia a partida sem recursao e sem reaproveitar dados anteriores. */
void novaPartida(void)
{
    int opcao;
    do
    {
        if (!executarNovaPartida())
        {
            pausarTela();
            return;
        }
        do
        {
            printf("\n1 - Jogar novamente | 0 - Voltar ao menu\n");
            opcao = lerOpcao();
            if (opcao != 0 && opcao != 1)
                printf("Opcao invalida!\n");
        } while (opcao != 0 && opcao != 1);
    } while (opcao == 1);
}
