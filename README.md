# Batalha Naval em C

Projeto final da disciplina de Programacao em C.

## Objetivo

Desenvolver um jogo de Batalha Naval executado
via terminal, aplicando os conceitos fundamentais
da linguagem C.

## Etapa 01 - Estrutura inicial

* Criacao do arquivo main.c.
* Inclusao da biblioteca stdio.h.
* Implementacao da funcao main.
* Implementacao da funcao exibirMenu.
* Exibicao do menu principal.

## Compilacao

gcc -Wall -Wextra -std=c99 main.c -o batalha\_naval.exe

## Execucao no Windows

.\\batalha\_naval.exe

## Status

Projeto em desenvolvimento.

\## Etapa 02 - Menu interativo



\### Funcionalidades implementadas



\- Leitura da opcao do jogador.

\- Validacao de entradas numericas e textuais.

\- Navegacao entre as opcoes do menu.

\- Exibicao das instrucoes do jogo.

\- Repeticao do menu ate a escolha de sair.

\- Tratamento de opcoes invalidas.



\### Conceitos aplicados



\- Variaveis inteiras e caracteres.

\- Estrutura condicional switch case.

\- Estrutura de repeticao do while.

\- Estruturas condicionais if.

\- Funcoes com retorno.

\- Entrada e saida de dados.

\- Vetores de caracteres.

\- Enderecos de memoria.



\### Funcoes implementadas



\- exibirMenu(): apresenta o menu principal.

\- lerOpcao(): recebe e valida a entrada.

\- exibirInstrucoes(): apresenta as regras.

\- main(): controla o fluxo do programa.



\### Pendencias



\- Implementacao do tabuleiro.

\- Posicionamento dos navios.

\- Sistema de disparos.

\- Placar e ranking.





\## Etapa 03 - Criacao e inicializacao das matrizes



\### Funcionalidades implementadas



\- Limpeza do terminal utilizando system("cls").

\- Definicao das constantes do jogo.

\- Criacao de duas matrizes 10x10.

\- Inicializacao das posicoes do tabuleiro real.

\- Inicializacao das posicoes do tabuleiro visivel.

\- Preparacao de uma nova partida.

\- Integracao da nova partida ao menu principal.



\### Conceitos aplicados



\- Diretivas de pre-processamento (#define).

\- Matrizes bidimensionais.

\- Estruturas de repeticao for.

\- Lacos de repeticao aninhados.

\- Funcoes com parametros.

\- Passagem de matrizes para funcoes.

\- Escopo de variaveis locais.

\- Biblioteca stdlib.h.



\### Novas funcoes



\- inicializarTabuleiro(): preenche todas as

&#x20; posicoes de uma matriz com o valor informado.



\- novaPartida(): cria e inicializa os dois

&#x20; tabuleiros utilizados durante o jogo.



\### Pendencias



\- Representacao visual do tabuleiro.

\- Criacao das structs.

\- Posicionamento dos navios.

\- Sistema de disparos.





\## Etapa 03.1 - Melhoria da navegacao



\- Implementacao da funcao limparTela().

\- Implementacao da funcao pausarTela().

\- Limpeza do terminal entre as funcionalidades.

\- Pausa antes do retorno ao menu principal.

\- Melhoria da legibilidade e usabilidade.





\## Etapa 04 - Exibicao do tabuleiro



\### Funcionalidades implementadas



\- Representacao visual do tabuleiro 10x10.

\- Identificacao das colunas de A ate J.

\- Identificacao das linhas de 1 ate 10.

\- Geracao automatica das bordas.

\- Representacao de areas ocultas, acertos e erros.

\- Exibicao da legenda do jogo.



\### Conceitos aplicados



\- Matrizes bidimensionais.

\- Lacos de repeticao aninhados.

\- Estrutura condicional switch case.

\- Manipulacao de caracteres.

\- Formatacao de saida com printf.

\- Reutilizacao de funcoes.

\- Constantes simbolicas.



\### Novas funcoes



\- exibirBorda(): desenha a borda horizontal.

\- exibirTabuleiro(): apresenta a matriz ao jogador.



\### Pendencias



\- Modelagem das structs.

\- Posicionamento dos navios.

\- Sistema de disparos.

\- Controle de pontuacao.







