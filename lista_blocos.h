/*
 * lista_blocos.h
 * Operacoes sobre a lista duplamente encadeada que armazena os blocos minerados.
 * Responsavel pelo modulo: Adrian Caua Farias (RA: 2715163)
 */

#ifndef LISTA_BLOCOS_H
#define LISTA_BLOCOS_H

#include "definicoes.h"

// --- Funcoes principais ---

// Aloca e inicializa uma ListaBlockchain vazia. Retorna NULL se falhar a alocacao.
// Responsavel: Adrian Caua Farias (RA: 2715163)
ListaBlockchain *criarListaBlockchain(void);

// Insere um no BlocoMinerado no final da lista. Retorna 1 se sucesso ou 0 se erro.
// Responsavel: Adrian Caua Farias (RA: 2715163)
int inserirBlocoFim(ListaBlockchain *lista, BlocoMinerado *novoNo);

// Busca um bloco pelo seu numero sequencial e retorna o ponteiro para o no (ou NULL).
// Responsavel: Adrian Caua Farias (RA: 2715163)
BlocoMinerado *buscarBlocoPorNumero(const ListaBlockchain *lista, unsigned int numero);

// Desaloca todos os nos da blockchain, imprimindo o numero de cada bloco antes de liberar.
// Responsavel: Adrian Caua Farias (RA: 2715163)
void desalocarListaBlockchain(ListaBlockchain *lista);

// --- Funcoes auxiliares ---

// Aloca e preenche um novo no BlocoMinerado com os dados do bloco e seu hash valido.
// Responsavel: Adrian Caua Farias (RA: 2715163)
BlocoMinerado *criarNoBlocoMinerado(const BlocoNaoMinerado *bloco,
                                    const unsigned char hash[SHA256_DIGEST_LENGTH]);

// Conta quantas transacoes existem no vetor data de um bloco (retorna 0 no bloco genesis).
// Responsavel: Adrian Caua Farias (RA: 2715163)
int contarTransacoesBloco(const BlocoMinerado *no);

// Imprime todos os campos de um bloco (numero, nonce, minerador, transacoes e hashes).
// Responsavel: Adrian Caua Farias (RA: 2715163)
void imprimirBloco(const BlocoMinerado *no);

#endif // LISTA_BLOCOS_H