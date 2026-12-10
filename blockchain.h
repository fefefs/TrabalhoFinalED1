/*
 * blockchain.h
 * Criacao de blocos, geracao de transacoes, mineracao e exportacao da blockchain.
 * Responsaveis: Adrian Caua Farias (RA: 2715163) e Cleverson Gonçalves (RA: 820750)
 */

#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "definicoes.h"
#include "aleatorio.h"

// --- Funcoes principais ---

// Monta o bloco genesis (bloco 1) com hashAnterior zerado, mensagem do The Times e minerador sorteado.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void prepararBlocoGenesis(BlocoNaoMinerado *bloco, MTRand *gerador);

// Faz a mineracao incrementando o campo nonce a partir de 0 ate encontrar um hash com hash[0] == 0.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void minerarBloco(BlocoNaoMinerado *bloco, unsigned char hashValido[SHA256_DIGEST_LENGTH]);

// Controla todo o processo de criar, minerar, recompensar e encadear os blocos da simulacao.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void gerarBlockchainCompleta(ListaBlockchain *blockchain, unsigned int carteira[NUM_ENDERECOS],
                             ListaSaldos *listaSaldos, MTRand *gerador, unsigned int totalBlocos);

// Grava todos os dados de todos os blocos minerados em um arquivo texto. Retorna 1 se sucesso, 0 se erro.
// Responsavel: Cleverson Gonçalves (RA: 820750)
int exportarBlockchainArquivoTexto(const ListaBlockchain *blockchain, const char *nomeArquivo);

// --- Funcoes auxiliares ---

// Gera aleatoriamente as transacoes de um bloco (a partir do bloco 2) respeitando os saldos disponiveis.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void gerarTransacoesBloco(BlocoNaoMinerado *bloco,
                          int qtdTransacoes,
                          unsigned int carteira[NUM_ENDERECOS],
                          ListaSaldos *listaSaldos,
                          MTRand *gerador);
// Prepara um novo bloco nao minerado (numero >= 2) com hashAnterior, minerador e transacoes.
// Responsavel: Adrian Caua Farias (RA: 2715163)
int prepararProximoBloco(BlocoNaoMinerado *bloco, unsigned int numero,
                          const unsigned char hashAnterior[SHA256_DIGEST_LENGTH],
                          unsigned int carteira[NUM_ENDERECOS], ListaSaldos *listaSaldos,
                          MTRand *gerador);

#endif // BLOCKCHAIN_H