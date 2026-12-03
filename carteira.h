/*
 * carteira.h
 * Gerenciamento do vetor carteira[256] e da lista auxiliar de enderecos com saldo positivo.
 * Responsavel pelo modulo: Fernanda Cardoso Serafim (RA: 2869853)
 */

#ifndef CARTEIRA_H
#define CARTEIRA_H

#include "definicoes.h"

// --- Funcoes principais ---

// Zera todas as 256 posicoes do vetor carteira.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void inicializarCarteira(unsigned int carteira[NUM_ENDERECOS]);

// Aloca e inicializa uma ListaSaldos vazia. Retorna NULL em caso de falha na alocacao.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
ListaSaldos *criarListaSaldos(void);

// Debita da origem, credita no destino e mantem a ListaSaldos sincronizada apos uma transacao.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void atualizarSaldosTransacao(unsigned int carteira[NUM_ENDERECOS], ListaSaldos *listaSaldos,
                              unsigned char origem, unsigned char destino, unsigned char valor);

// Credita a recompensa de 50 bitcoins ao minerador na carteira e na ListaSaldos.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void recompensarMinerador(unsigned int carteira[NUM_ENDERECOS], ListaSaldos *listaSaldos,
                          unsigned char enderecoMinerador);

// Desaloca todos os nos e o descritor da ListaSaldos.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void liberarListaSaldos(ListaSaldos *lista);

// --- Funcoes auxiliares ---

// Copia os saldos da carteira original para uma carteira auxiliar (usado no rollback).
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void copiarCarteira(const unsigned int origem[NUM_ENDERECOS], unsigned int destino[NUM_ENDERECOS]);

// Imprime na tela os saldos de todos os enderecos da carteira informada.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void imprimirCarteira(const unsigned int carteira[NUM_ENDERECOS]);

// Procura um endereco na ListaSaldos e retorna o ponteiro para o no, ou NULL se nao encontrar.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
NoSaldo *buscarEnderecoListaSaldos(const ListaSaldos *lista, unsigned char endereco);

// Insere o endereco no inicio da ListaSaldos ou atualiza seu saldo se ele ja estiver na lista.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void inserirOuAtualizarSaldo(ListaSaldos *lista, unsigned char endereco, unsigned int novoSaldo);

// Remove um endereco da ListaSaldos quando o saldo dele chega a zero.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
void removerEnderecoListaSaldos(ListaSaldos *lista, unsigned char endereco);

// Retorna o no da ListaSaldos na posicao informada (indice de 1 ate lista->tamanho), ou NULL se invalido.
// Responsavel: Fernanda Cardoso Serafim (RA: 2869853)
NoSaldo *obterNoPorIndiceListaSaldos(const ListaSaldos *lista, int indice);

#endif // CARTEIRA_H