# Batalha Naval em C

Projeto final da disciplina de Programação em C — Grupo 2.

**Versão:** 1.0.0  
**Status:** implementação concluída; validação final nos ambientes Windows e preparação das entregas acadêmicas.

## 1. Objetivo

Desenvolver um jogo de Batalha Naval executado via terminal, aplicando os conceitos fundamentais da linguagem C. O jogador deve localizar e afundar uma frota de cinco navios em um tabuleiro 10 × 10, utilizando uma quantidade limitada de disparos.

O projeto foi desenvolvido incrementalmente, com funcionalidades separadas em etapas para facilitar a compreensão do código, os testes e o versionamento com Git.

## 2. Funcionalidades

- Menu interativo, instruções e validação de entradas.
- Posicionamento manual ou pseudoaleatório dos navios, sem sobreposição.
- Modalidades solo e desafio manual entre duas pessoas.
- Dificuldades normal e difícil.
- Sistema de disparos, controle de munição e identificação de navios afundados.
- Placar, pontuação parcial e final, vitória e derrota.
- Ranking de vitórias, ranking de pontuação solo e histórico individual de campanha.
- Armazenamento persistente dos resultados em arquivos de texto.
- Cores no console do Windows, limpeza de tela e pausas de navegação.
- Revelação da frota e do histórico de disparos no fim da partida.
- Opção de jogar novamente sem reiniciar o executável.

## 3. Estrutura do projeto

```text
Batalha-Naval-C/
├── main.c        # Ponto de entrada e controle do menu
├── funcoes.h     # Constantes, structs e protótipos públicos
├── funcoes.c     # Implementação da lógica e interface do jogo
├── iniciar.bat   # Script de compilação e execução no Windows
├── README.md     # Documentação do projeto
└── .gitignore    # Configuração dos arquivos ignorados pelo Git
```

Os arquivos de dados abaixo podem existir na pasta de execução e não precisam ser distribuídos com o código-fonte:

| Arquivo | Finalidade |
|---|---|
| `campanha.txt` | Registros de vitórias e derrotas da versão 1.0.0; criado ao salvar uma partida concluída. |
| `ranking.txt` | Arquivo legado de vitórias de versões anteriores; lido quando existente. |

## 4. Compilação e execução

O projeto utiliza o padrão C99 e pode ser compilado com GCC. É necessário compilar os dois arquivos `.c` juntos; o arquivo `.h` é incluído pelo pré-processador e não precisa ser compilado isoladamente.

### VS Code — Windows

Abra o terminal na pasta do projeto, feche qualquer execução anterior do jogo e execute:

```powershell
gcc -Wall -Wextra -std=c99 main.c funcoes.c -o batalha_naval.exe
.\batalha_naval.exe
```

O compilador GCC deve estar disponível no `PATH`. Os parâmetros `-Wall` e `-Wextra` habilitam avisos úteis durante o desenvolvimento.

### Dev-C++ — Windows

É possível criar um projeto do tipo Console Application em C e adicionar `main.c`, `funcoes.c` e `funcoes.h` à mesma pasta e ao projeto. Compile o projeto inteiro, não apenas `main.c`. Não inclua `funcoes.c` diretamente com `#include`.

Como alternativa, execute `iniciar.bat`. O script já está configurado para a instalação utilizada durante o desenvolvimento no computador do Ivo:

```text
C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\gcc.exe
```

Caso a instalação esteja em outro diretório, ajuste a variável `GCC_DIR` no script. O script entra na pasta do projeto, verifica os arquivos, compila os dois fontes e inicia o jogo se a compilação for bem-sucedida.

### Observações de compatibilidade

O programa foi desenvolvido para o terminal do Windows. A função `limparTela()` utiliza `system("cls")`. As cores usam `windows.h` sob a condição `_WIN32`; em outros sistemas, a saída é textual, mas a limpeza com `cls` exigiria adaptação ou simulação. Não são necessárias bibliotecas externas de terceiros.

## 5. Como jogar

O menu principal oferece as seguintes opções:

| Opção | Ação |
|---|---|
| 1 | Nova partida |
| 2 | Instruções |
| 3 | Ranking de vitórias |
| 4 | Ranking de pontuação (solo) |
| 5 | Histórico individual de campanha |
| 0 | Sair |

Ao iniciar uma partida, escolha a modalidade, a dificuldade e informe o nome do jogador (até 49 bytes úteis no vetor de caracteres). As coordenadas são identificadas pelas colunas A–J e pelas linhas 1–10. Por exemplo, `B3` representa a terceira linha e a segunda coluna.

### 5.1. Modalidades

| Modalidade | Funcionamento |
|---|---|
| Desafio manual | Outra pessoa posiciona os cinco navios e oculta a frota antes de entregar o teclado ao jogador. |
| Solo | O computador posiciona os navios pseudoaleatoriamente, sem revelar suas coordenadas. |

No desafio manual, as duas pessoas desempenham papéis diferentes: uma prepara a frota e a outra dispara. Não se trata de um modo versus com alternância de tiros entre dois tabuleiros independentes.

O posicionamento manual utiliza comandos como `A1 H` (horizontal, para a direita) ou `B3 V` (vertical, para baixo).

### 5.2. Frota

| ID na matriz real | Navio | Partes |
|---:|---|---:|
| 1 | Porta-aviões | 5 |
| 2 | Encouraçado | 4 |
| 3 | Cruzador | 3 |
| 4 | Submarino | 3 |
| 5 | Contratorpedeiro | 2 |
| | **Total** | **17** |

### 5.3. Dificuldades

| Regra | Normal | Difícil |
|---|---|---|
| Munição inicial | 50 | 50 |
| Marcas de acerto e erro no tabuleiro durante a partida | Visíveis | Ocultas |
| Resultado do último disparo | Exibido com coordenada nos acertos e erros | Exibido sem coordenada nos acertos e erros |
| Placar e progresso dos navios | Visíveis | Visíveis |
| Tiro repetido | Rejeitado sem gasto de munição | Consome um tiro, sem causar novo dano |
| Coordenada inválida | Não consome munição | Não consome munição |
| Multiplicador de pontuação | 1× | 1,5× |

Em ambas as dificuldades, cada parte de um navio pode ser atingida apenas uma vez para efeito de dano e pontuação de acerto. O modo difícil registra o histórico internamente, embora o tabuleiro exibido permaneça oculto durante as jogadas.

### 5.4. Símbolos e encerramento

| Símbolo | Significado |
|---|---|
| `~` | Área oculta |
| `X` | Acerto |
| `O` | Disparo na água |
| `.` | Água no tabuleiro real revelado |
| `1` a `5` | Identificadores dos navios no tabuleiro real |

O jogador vence quando atinge as 17 partes da frota e perde quando utiliza todos os tiros sem afundá-la completamente. Se o último tiro atingir a última parte, a vitória tem prioridade sobre a derrota. Ao final, são apresentados o tabuleiro real, o histórico de disparos, as estatísticas e a pontuação.

Digite `0` durante o posicionamento ou os disparos para cancelar. Partidas canceladas não são registradas como vitórias ou derrotas. Após uma partida concluída, é possível jogar novamente ou voltar ao menu.

## 6. Estruturas de dados

### 6.1. Struct Navio

```c
typedef struct
{
    char nome[30];
    int tamanho;
    int linha;
    int coluna;
    char orientacao;
    int partesAtingidas;
} Navio;
```

A frota é representada por um vetor de cinco estruturas `Navio`. As posições iniciais usam índices internos de 0 a 9. Antes do posicionamento, linha e coluna recebem `-1` e a orientação recebe `'-'`.

### 6.2. Struct Jogador

```c
typedef struct
{
    char nome[50];
    int tirosRestantes;
    int acertos;
    int erros;
    int repeticoes;
} Jogador;
```

A estrutura mantém os dados da partida atual. `erros` contabiliza primeiros disparos na água; `repeticoes` contabiliza disparos repetidos que consumiram munição no modo difícil.

### 6.3. Matrizes do jogo

```c
int tabuleiroReal[TAMANHO][TAMANHO];
int tabuleiroVisivel[TAMANHO][TAMANHO];
```

- Matriz real: 0 representa água; 1 a 5 representam os IDs dos navios.
- Matriz visível: 0 representa posição oculta; 1 representa acerto; 2 representa erro.

Cada matriz tem 100 elementos. Os valores iguais possuem significados diferentes conforme a matriz. O tabuleiro real conserva os identificadores durante os disparos, enquanto o visível registra o histórico de jogadas. No difícil, uma matriz auxiliar de exibição mantém as marcas ocultas sem apagar o histórico real dos disparos.

### 6.4. Registros de campanha e ranking

`PartidaSalva` representa um registro individual lido do arquivo de campanha, incluindo nome, modalidade, dificuldade, resultado, acertos, erros, repetições, navios afundados e pontos.

`RegistroRanking` agrega estatísticas por nome: vitórias e derrotas por dificuldade, vitórias antigas, partidas por modalidade, tiros, acertos, pontos acumulados e melhores pontuações.

O vetor de registros agregados cresce dinamicamente com `realloc()` e é liberado com `free()` após a consulta.

## 7. Pontuação, ranking e persistência

### 7.1. Pontuação por desempenho

| Evento | Pontos |
|---|---:|
| Acerto em uma parte inédita | +100 |
| Navio afundado | +250 |
| Disparo inédito na água | -20 |
| Disparo repetido que consome munição | -50 |
| Vitória | +1.000 |
| Tiro restante, em caso de vitória | +30 |

A pontuação base é a soma dos eventos aplicáveis. Resultados negativos são limitados a zero. No difícil, aplica-se o multiplicador de 1,5 utilizando aritmética inteira (`pontos * 3 / 2`). A pontuação parcial não inclui o bônus de vitória nem o bônus de munição restante.

Exemplo: uma vitória normal com 17 acertos, cinco navios afundados, dez tiros na água e 23 tiros restantes produz:

```text
17 * 100 + 5 * 250 - 10 * 20 + 1000 + 23 * 30 = 4440 pontos
```

Com os mesmos resultados no difícil, sem repetições, a pontuação seria 6.660 pontos. A precisão é calculada dividindo os acertos pelos tiros efetivamente utilizados e multiplicando por 100.

### 7.2. Ranking de vitórias

Agrupa os registros por nome e ordena os jogadores pelo número total de vitórias, mostrando os totais no normal e no difícil. Considera vitórias tanto do solo quanto do desafio manual e também os registros legados de `ranking.txt`. Empates são ordenados pelo nome com `strcmp()`.

### 7.3. Ranking de pontuação

Considera somente partidas solo concluídas, incluindo vitórias e derrotas. Classifica cada jogador pela sua maior pontuação em qualquer dificuldade, não pela soma de pontos. Em caso de empate, utiliza o nome. Excluir o desafio manual do ranking de pontos evita que posições combinadas favoreçam artificialmente a classificação.

### 7.4. Histórico individual

A busca é realizada pelo nome exato registrado. Apresenta partidas completas, vitórias, derrotas, taxa de vitória, desempenho por dificuldade, modalidades, acertos, tiros, precisão, pontos acumulados, melhor pontuação e melhor resultado solo. Também lista as partidas em ordem de registro.

Vitórias antigas aparecem separadamente, pois não possuem os dados necessários para reconstruir pontuação, precisão ou modalidade.

### 7.5. Persistência

A função `salvarCampanha()` abre `campanha.txt` com `fopen()` no modo de acréscimo (`"a"`), registra os dados com `fprintf()` e fecha o arquivo com `fclose()`. Cada linha contém os seguintes campos separados por tabulações:

```text
modo  dificuldade  venceu  acertos  erros  repeticoes  afundados  pontos  nome
```

Na leitura, o programa verifica os campos e a coerência da pontuação antes de agregar os registros. Os rankings são reconstruídos a partir dos arquivos e ordenados com `qsort()`. Os dados são locais à pasta de execução; não há banco de dados, autenticação ou sincronização pela internet.

## 8. Histórico de desenvolvimento

As etapas abaixo registram a evolução do projeto. As pendências das versões intermediárias foram substituídas pelas funcionalidades efetivamente incorporadas à versão final.

### Etapa 01 — Estrutura inicial

Criação de `main.c`, inclusão de `stdio.h`, implementação de `main()` e `exibirMenu()`, com a primeira apresentação do menu no terminal.

**Conceitos:** funções, ponto de entrada, saída de dados com `printf()` e compilação de um programa em C.

### Etapa 02 — Menu interativo

Implementação da leitura da opção, navegação entre funcionalidades, instruções, repetição do menu até a saída e tratamento de entradas inválidas.

**Conceitos:** variáveis, `if`, `switch`, `do while`, funções com retorno, vetores de caracteres, `fgets()`, `sscanf()` e endereços de memória.

**Funções:** `lerOpcao()`, `exibirInstrucoes()` e integração com `main()`.

### Etapa 03 — Criação e inicialização das matrizes

Definição das constantes, criação de duas matrizes 10 × 10, inicialização dos tabuleiros e preparação de uma nova partida. Inclusão inicial de `system("cls")`.

**Conceitos:** `#define`, matrizes bidimensionais, laços `for` aninhados, funções com parâmetros e escopo local.

**Funções:** `inicializarTabuleiro()` e `novaPartida()`.

### Etapa 03.1 — Melhoria da navegação

Criação de funções para limpar o terminal entre funcionalidades e aguardar ENTER antes de retornar ao menu, evitando que informações desapareçam imediatamente.

**Conceitos:** `stdlib.h`, `system()`, leitura com `getchar()` e reutilização de funções.

**Funções:** `limparTela()` e `pausarTela()`.

### Etapa 04 — Exibição do tabuleiro

Representação das dez linhas e colunas, bordas geradas automaticamente, símbolos de áreas ocultas, acertos e erros, e legenda.

**Conceitos:** matrizes, laços aninhados, `switch`, manipulação de caracteres e formatação com `printf()`.

**Funções:** `exibirBorda()` e `exibirTabuleiro()`.

### Etapa 05 — Structs e modelagem da frota

Criação de `Navio` e `Jogador`, vetor com cinco navios, tamanhos da frota, cálculo de 17 partes e placar inicial com 50 tiros.

**Conceitos:** `struct`, `typedef`, vetores de structs, operador ponto, inicialização, parâmetros `const`, passagem por valor e acumulação.

**Funções:** `exibirFrota()` e `exibirPlacar()`.

### Etapa 06 — Posicionamento manual

Leitura de coordenadas e orientação, validação de limites e sobreposições, atualização da matriz real e das structs, visualização temporária da frota e cancelamento do posicionamento.

**Conceitos:** ponteiros, operadores `&` e `->`, operador ternário, operadores lógicos, `ctype.h`, conversão de coordenadas e validação de matrizes.

**Funções:** `lerLinha()`, `lerPosicionamento()`, `validarPosicao()`, `posicionarNavio()` e `posicionarFrotaManual()`.

### Etapa 06.1 — Modularização do código

Separação em `main.c`, `funcoes.c` e `funcoes.h`, centralização das constantes e tipos, declaração de protótipos e proteção contra inclusão duplicada. O menu permanece no arquivo principal e a implementação das funções fica em módulo separado.

**Conceitos:** separação de responsabilidades, cabeçalhos, include guards, compilação separada e linkedição. A partir dessa etapa, ambos os arquivos `.c` precisam ser compilados juntos.

### Etapa 07 — Posicionamento aleatório

Criação do submenu de posicionamento, sorteio de coordenadas e orientação, reutilização das validações e limitação a 1.000 tentativas por navio para evitar laços infinitos. A frota sorteada permanece oculta.

**Conceitos:** `rand()`, `srand()`, `time()`, operador módulo, laços aninhados e reutilização de funções.

**Funções:** `posicionarFrotaAleatoria()` e `escolherPosicionamento()`.

### Etapa 08 — Sistema de disparos

Leitura de coordenadas, aceitação de letras maiúsculas e minúsculas, identificação de acertos e água, prevenção de dano repetido, atualização da matriz visível e controle do ciclo de jogadas.

**Conceitos:** validação de entradas, passagem de matrizes e structs por ponteiros, condicionais e valores de retorno.

**Funções:** `lerDisparo()`, `realizarDisparo()`, `contarPartesFrota()` e `jogarPartida()`.

### Etapa 09 — Placar e controle de tiros

Atualização dos tiros restantes, acertos e danos nos navios. Identificação de navios afundados, contagem de tiros utilizados e exibição do placar a cada jogada.

**Conceitos:** operadores de incremento e decremento, contadores, comparação de atributos e atualização de structs por ponteiros.

**Funções aprimoradas:** `realizarDisparo()`, `exibirFrota()`, `exibirPlacar()` e `jogarPartida()`.

### Etapa 10 — Vitória, derrota e dificuldade

Formalização das condições de encerramento, implementação da dificuldade normal e difícil, ocultação das marcas dos disparos no difícil, penalidade de munição por repetição nesse modo e identificação do jogador.

**Conceitos:** condicionais, constantes simbólicas, manipulação de strings e controle de estado.

**Funções introduzidas ou aprimoradas:** `escolherDificuldade()`, `lerNomeJogador()`, `realizarDisparo()` e `jogarPartida()`.

### Etapa 11 — Ranking persistente

Implementação inicial do registro de vitórias em arquivo de texto, agrupamento por nome e dificuldade e ordenação do ranking. Na versão final, esse formato passou a ser tratado como legado e continua disponível para leitura.

**Conceitos:** manipulação de arquivos, vetores de structs, comparação de strings, ordenação e memória dinâmica.

### Etapa 12 — Refinamento final (v1.0.0)

Implementação da pontuação por desempenho, registro de vitórias e derrotas em `campanha.txt`, ranking competitivo de pontuação, histórico individual, distinção explícita entre solo e desafio manual, cores no Windows, revelação dos tabuleiros ao fim da partida e opção de jogar novamente.

**Conceitos:** aritmética inteira, `FILE`, `fopen()`, `fprintf()`, `fclose()`, `realloc()`, `free()`, `qsort()`, compilação condicional e modularização.

**Funções:** `calcularPontuacao()`, `salvarCampanha()`, `contarNaviosAfundados()`, `exibirRanking()`, `exibirRankingPontuacao()`, `exibirHistorico()` e auxiliares de leitura, agregação, cores e finalização.

## 9. Conceitos obrigatórios da disciplina

| Conceito | Aplicação no projeto |
|---|---|
| Estruturas condicionais | Validação, menus, disparos e resultado da partida. |
| Estruturas de repetição | Menus, jogadas, posicionamento e percurso das matrizes. |
| Funções | Separação das responsabilidades entre entrada, interface e lógica. |
| Structs | Navios, jogador, partidas salvas e registros agregados. |
| Vetores e matrizes | Frota, strings, tabuleiros e registros do ranking. |
| Entrada e saída | Leitura com `fgets()` e `sscanf()` e exibição com `printf()`. |
| Menus interativos | Menu principal, modalidade, dificuldade e reinício. |
| Validação de entradas | Coordenadas, sobreposição, repetição, nome e opções. |

**Diferenciais implementados:** ponteiros, arquivos de texto, alocação dinâmica de memória, separação em `.c` e `.h`, ranking persistente, dificuldades e pontuação.

## 10. Testes e validação

### 10.1. Cenários verificados na revisão da versão 1.0.0

O código foi extraído do ZIP final e recompilado em Linux com GCC, utilizando `-Wall -Wextra -Werror -pedantic -std=c99`. A limpeza de tela foi simulada para permitir a execução automatizada; a API de cores do Windows não foi exercitada nesse ambiente.

| Cenário | Resultado observado |
|---|---|
| Compilação dos dois arquivos `.c` | Sem erros ou avisos. |
| Posicionamento manual da frota | Partida iniciada com a configuração de cinco navios. |
| Coordenada inválida e tiro repetido no normal | Mensagens de rejeição, sem perda indevida de munição. |
| Vitória normal com 17 acertos e um tiro na água | Vitória registrada; 4.890 pontos. |
| Modo difícil com 50 disparos na mesma posição de um navio | Repetições consomem munição; derrota registrada com apenas um acerto e zero pontos. |
| Persistência entre execuções | Histórico recuperou uma vitória e uma derrota para o mesmo jogador. |
| Ranking de vitórias | Vitória do desafio manual contabilizada. |
| Ranking competitivo de pontuação | Partidas manuais excluídas da classificação solo. |

Os resultados de testes das etapas intermediárias podem ser preservados no relatório técnico quando houver registros ou evidências de execução. A tabela acima se refere aos cenários reexecutados nesta revisão.

### 10.2. Roteiro para demonstração e regressão

Os cenários seguintes servem como roteiro de verificação nos computadores do grupo. Não representam, por si só, resultados de testes executados nessa revisão.

| Cenário | Resultado esperado |
|---|---|
| Posicionar porta-aviões em `H1 H` | Rejeitar por ultrapassar o tabuleiro. |
| Posicionar outro navio sobre `A1 H` | Rejeitar sobreposição. |
| Iniciar partida solo | Posicionar os cinco navios sem revelar coordenadas. |
| Disparar em `K1`, `A0` ou `J11` | Rejeitar sem gastar munição. |
| Repetir um disparo no normal | Preservar os tiros restantes. |
| Repetir um disparo no difícil | Gastar um tiro sem contabilizar novo acerto. |
| Atingir a última parte com o último tiro | Registrar vitória, não derrota. |
| Cancelar uma partida | Não criar registro de resultado. |
| Jogar novamente | Reinicializar matrizes, frota e contadores. |
| Fechar e reabrir o jogo | Preservar campanhas e rankings. |
| Compilar no VS Code e com o BAT do Ivo | Executar corretamente no Windows. |
| Verificar as cores e `cls` no Windows | Exibir estados legíveis e restaurar a cor do console. |

## 11. Limitações e possibilidades futuras

O jogo opera localmente, em um terminal, com tabuleiro 10 × 10, cinco navios e duas dificuldades. O ranking de derrotas separado, o modo impossível e o modo versus com alternância de turnos não fazem parte da versão 1.0.0. As derrotas são apresentadas no histórico de campanha. Essas funcionalidades adicionais podem ser consideradas em versões futuras.

## 12. Conclusão

O desenvolvimento incremental permitiu evoluir de um menu simples para uma aplicação modularizada de Batalha Naval, integrando os oito conceitos obrigatórios da disciplina e recursos adicionais de persistência, pontuação e gerenciamento de memória. O código-fonte da versão 1.0.0 constitui a base para a demonstração prática, a elaboração do documento técnico e a apresentação final.
