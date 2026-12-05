#ifndef FUNCOES_H
#define FUNCOES_H

/* Constantes e tipos compartilhados */
#define TAMANHO 10
#define AGUA 0
#define OCULTO 0
#define ACERTO 1
#define ERRO 2
#define QUANTIDADE_NAVIOS 5
#define LIMITE_TIROS 50
#define MAX_TENTATIVAS 1000
#define MODO_NORMAL 1
#define MODO_DIFICIL 2
#define ARQUIVO_RANKING "ranking.txt" /* Legado: vitorias da versao anterior. */
#define ARQUIVO_CAMPANHA "campanha.txt"
#define MODO_MANUAL 1
#define MODO_SOLO 2

#define POSICAO_VALIDA 1
#define POSICAO_INVALIDA 0
#define SOBREPOSICAO -1

/* Retornos do sistema de disparos (ACERTO e ERRO ja definidos). */
#define DISPARO_INVALIDO -1
#define DISPARO_REPETIDO -2

typedef struct
{
    char nome[30];
    int tamanho;
    int linha;
    int coluna;
    char orientacao;
    int partesAtingidas;
} Navio;

typedef struct
{
    char nome[50];
    int tirosRestantes;
    int acertos;
    int erros;
    int repeticoes;
} Jogador;

/* Prototipos das funcoes do jogo */
void limparTela(void);
void pausarTela(void);
int lerLinha(char entrada[], int capacidade);
void exibirMenu(void);
int lerOpcao(void);
void exibirInstrucoes(void);
void inicializarTabuleiro(int tabuleiro[TAMANHO][TAMANHO], int valor);
void exibirBorda(void);
void exibirTabuleiro(int tabuleiro[TAMANHO][TAMANHO], int revelar);
void exibirFrota(const Navio frota[QUANTIDADE_NAVIOS]);
void exibirPlacar(Jogador jogador);
int lerPosicionamento(int *linha, int *coluna, char *orientacao);
int validarPosicao(int tabuleiro[TAMANHO][TAMANHO], int linha,
                   int coluna, int tamanho, char orientacao);
void posicionarNavio(int tabuleiro[TAMANHO][TAMANHO], Navio *navio,
                     int id, int linha, int coluna, char orientacao);
int posicionarFrotaManual(int tabuleiro[TAMANHO][TAMANHO],
                          Navio frota[QUANTIDADE_NAVIOS]);
int posicionarFrotaAleatoria(int tabuleiro[TAMANHO][TAMANHO],
                             Navio frota[QUANTIDADE_NAVIOS]);
int escolherPosicionamento(void);
int lerDisparo(int *linha, int *coluna);
int realizarDisparo(int tabuleiroReal[TAMANHO][TAMANHO],
                    int tabuleiroVisivel[TAMANHO][TAMANHO],
                    Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador,
                    int linha, int coluna, int dificuldade);
int contarPartesFrota(const Navio frota[QUANTIDADE_NAVIOS]);
int jogarPartida(int tabuleiroReal[TAMANHO][TAMANHO],
                  int tabuleiroVisivel[TAMANHO][TAMANHO],
                  Navio frota[QUANTIDADE_NAVIOS], Jogador *jogador,
                  int dificuldade, int modo);
int escolherDificuldade(void);
int lerNomeJogador(Jogador *jogador);
int contarNaviosAfundados(const Navio frota[QUANTIDADE_NAVIOS]);
int calcularPontuacao(Jogador jogador, int afundados, int dificuldade,
                     int venceu);
int salvarCampanha(Jogador jogador, int afundados, int dificuldade,
                   int modo, int venceu);
void exibirRanking(void);
void exibirRankingPontuacao(void);
void exibirHistorico(void);
void novaPartida(void);

#endif
