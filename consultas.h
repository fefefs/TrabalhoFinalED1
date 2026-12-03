/*
 * consultas.h
 * Menu interativo e os 7 procedimentos obrigatorios de consulta e desalocacao.
 * Responsaveis: Adrian Caua Farias (RA: 2715163), Fernanda Cardoso Serafim (RA: 2869853) e Cleverson Gonçalves (RA: 820750)
 */

#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "definicoes.h"

// --- Funcoes principais (menu e opcoes 1 a 7) ---

// Controla o laco do menu principal, le a opcao escolhida e chama o procedimento correspondente.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void executarMenuPrincipal(ListaBlockchain *blockchain,
                           const unsigned int carteira[NUM_ENDERECOS],
                           ListaSaldos *listaSaldos);

// [Opcao 1] Imprime todos os campos de um bloco a partir do numero informado.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void consultaImprimirBlocoPorNumero(const ListaBlockchain *blockchain, unsigned int numero);

// [Opcao 2] Imprime o numero e a quantidade de transacoes de cada bloco, do ultimo ate o primeiro.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void consultaImprimirQtdTransacoesReverso(const ListaBlockchain *blockchain);

// [Opcao 3] Imprime todos os campos dos n primeiros blocos minerados por um endereco especifico.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void consultaImprimirPrimeirosNBloPorMinerador(const ListaBlockchain *blockchain,
                                               unsigned int n,
                                               unsigned char enderecoMinerador);

// [Opcao 4] Desfaz as operacoes dos blocos p ate q (0 <= q <= p) em uma copia da carteira e imprime o resultado.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void consultaRollback(const ListaBlockchain *blockchain,
                      const unsigned int carteiraOriginal[NUM_ENDERECOS],
                      unsigned int p, unsigned int q);

// [Opcao 5] Copia os n primeiros blocos para um vetor dinamico, ordena por nonce crescente e imprime todos.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void consultaCopiarEOrdenarPorNonce(const ListaBlockchain *blockchain, unsigned int n);

// [Opcao 6] Monta a lista de mineradores com sublistas de blocos, le um endereco (ou -1) e imprime os blocos.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void consultaListarBlocosPorMinerador(const ListaBlockchain *blockchain);

// [Opcao 7] Desaloca todas as listas do projeto, imprimindo o numero de cada bloco antes de liberar.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void desalocarTodasAsListas(ListaBlockchain *blockchain,
                            ListaSaldos *listaSaldos,
                            NoMinerador *listaMineradores);

// --- Funcoes auxiliares ---

// Mostra no terminal as opcoes de 1 a 7 do menu.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void exibirMenu(void);

// [Auxiliar Opcao 5] Ordena um vetor dinamico de blocos minerados em ordem crescente de nonce.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void ordenarVetorBlocosPorNonce(BlocoMinerado *vetor, unsigned int n);

// [Auxiliar Opcao 6] Insere o numero do bloco na sublista do minerador sem duplicar o endereco na lista principal.
// Responsavel: Adrian Caua Farias (RA: 2715163)
NoMinerador *inserirBlocoListaMineradores(NoMinerador *lista,
                                         unsigned char enderecoMinerador,
                                         unsigned int numeroBloco);

// [Auxiliar Opcao 6] Percorre a blockchain e monta a lista de mineradores com suas sublistas de blocos.
// Responsavel: Adrian Caua Farias (RA: 2715163)
NoMinerador *construirListaMineradores(const ListaBlockchain *blockchain);

// [Auxiliar Opcao 6] Imprime os blocos de um minerador especifico ou de todos se enderecoFiltro == -1.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void imprimirListaMineradores(const NoMinerador *lista, int enderecoFiltro);

// [Auxiliar Opcao 6/7] Libera toda a memoria da lista de mineradores e de suas sublistas.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void liberarListaMineradores(NoMinerador *lista);

#endif // CONSULTAS_H