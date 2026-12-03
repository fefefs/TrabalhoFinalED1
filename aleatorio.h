/*
 * aleatorio.h
 * Geracao de numeros pseudoaleatorios usando a biblioteca Mersenne Twister (mtwister).
 * Responsavel pelo modulo: Cleverson Gonçalves (RA: 820750)
 */

#ifndef ALEATORIO_H
#define ALEATORIO_H

#include "mtwister.h"
#include "definicoes.h"

// --- Funcoes principais ---

// Inicializa o gerador Mersenne Twister compartilhado com a semente definida (1234567).
// Responsavel: Cleverson Gonçalves (RA: 820750)
void inicializarGeradorAleatorio(MTRand *gerador, unsigned long semente);

// Gera um numero inteiro no intervalo [p, q] usando p + genRandLong() % (q - p + 1).
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned int gerarNumeroNoIntervalo(MTRand *gerador, unsigned int p, unsigned int q);

// --- Funcoes auxiliares ---

// Sorteia a quantidade de transacoes de um bloco (entre 0 e 61).
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearQuantidadeTransacoes(MTRand *gerador);

// Sorteia um endereco de usuario valido no intervalo [0, 255].
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearEndereco(MTRand *gerador);

// Sorteia o valor de uma transacao entre 0 e o minimo entre saldoDisponivel e 50.
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearQuantidadeBitcoins(MTRand *gerador, unsigned int saldoDisponivel);

// Sorteia uma posicao de 1 ate tamanhoLista para escolher o endereco de origem na ListaSaldos.
// Responsavel: Cleverson Gonçalves (RA: 820750)
int sortearIndiceListaSaldos(MTRand *gerador, int tamanhoLista);

#endif // ALEATORIO_H