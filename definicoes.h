/*
 * definicoes.h
 * Constantes globais e estruturas de dados do projeto de simulacao de Blockchain.
 * Disciplina: Estruturas de Dados 1 (UTFPR) - Prof. Saulo Queiroz
 *
 * Equipe:
 * - Adrian Caua Farias (RA: 2715163)
 * - Fernanda Cardoso Serafim (RA: 2869853)
 * - Cleverson Gonçalves (RA: 820750)
 */

#ifndef DEFINICOES_H
#define DEFINICOES_H

#include <openssl/sha.h>

// Constantes da simulacao
#define NUM_ENDERECOS        256
#define RECOMPENSA_MINERACAO 50
#define TOTAL_BLOCOS         500
#define MAX_TRANSACOES       61
#define BYTES_POR_TRANSACAO  3
#define TAMANHO_DATA         184
#define POSICAO_MINERADOR    183
#define SEMENTE_ALEATORIA    1234567
#define MAX_VALOR_TRANSACAO  50
#define MENSAGEM_GENESIS     "The Times 03/Jan/2009 Chancellor on brink of second bailout for banks"

// Bloco antes de ser minerado
typedef struct BlocoNaoMinerado {
    unsigned int numero;                              // numero sequencial do bloco (comeca em 1)
    unsigned int nonce;                               // varia de 0 ate 2^32 - 1 na mineracao
    unsigned char data[TAMANHO_DATA];                 // transacoes (3 bytes cada) e minerador em data[183]
    unsigned char hashAnterior[SHA256_DIGEST_LENGTH]; // hash SHA-256 do bloco anterior (zeros no bloco 1)
    unsigned char quantidadeTransacoes;
} BlocoNaoMinerado;

// No da lista duplamente encadeada de blocos minerados
typedef struct BlocoMinerado {
    BlocoNaoMinerado bloco;
    unsigned char hash[SHA256_DIGEST_LENGTH];

    unsigned char qtdTransacoes;

    struct BlocoMinerado *ant;
    struct BlocoMinerado *prox;
} BlocoMinerado;

// Descritor da lista principal da blockchain
typedef struct ListaBlockchain {
    BlocoMinerado *inicio;                            // aponta para o bloco genesis
    BlocoMinerado *fim;                               // aponta para o ultimo bloco minerado
    unsigned int tamanho;                             // total de blocos na lista
} ListaBlockchain;

// No da lista auxiliar de enderecos que possuem bitcoins
typedef struct NoSaldo {
    unsigned char endereco;                           // endereco do usuario (0 a 255)
    unsigned int saldo;                               // saldo atual em bitcoins
    struct NoSaldo *prox;
} NoSaldo;

// Descritor da lista de enderecos com saldo positivo
typedef struct ListaSaldos {
    NoSaldo *inicio;
    int tamanho;
} ListaSaldos;

// No da sublista com os numeros dos blocos minerados por um endereco
typedef struct NoBlocoId {
    unsigned int numeroBloco;
    struct NoBlocoId *prox;
} NoBlocoId;

// No da lista principal de mineradores (usada na opcao 6 do menu)
typedef struct NoMinerador {
    unsigned char enderecoMinerador;                  // endereco unico do minerador
    NoBlocoId *blocos;                                // sublista de blocos que ele minerou
    struct NoMinerador *prox;
} NoMinerador;

#endif // DEFINICOES_H
