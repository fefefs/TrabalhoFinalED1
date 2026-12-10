#include "aleatorio.h"

// Inicializa o gerador Mersenne Twister compartilhado com a semente definida (1234567).
// Responsavel: Cleverson Gonçalves (RA: 820750)
void inicializarGeradorAleatorio(MTRand *gerador, unsigned long semente) {
    *gerador = seedRand(semente);
}

// Gera um numero inteiro no intervalo [p, q] usando p + genRandLong() % (q - p + 1).
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned int gerarNumeroNoIntervalo(MTRand *gerador, unsigned int p, unsigned int q) {
    return p + genRandLong(gerador) % (q - p + 1);
}

// Sorteia a quantidade de transacoes de um bloco (entre 0 e 61).
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearQuantidadeTransacoes(MTRand *gerador){
    return gerarNumeroNoIntervalo(gerador, 0, MAX_TRANSACOES);
}

// Sorteia um endereco de usuario valido no intervalo [0, 255].
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearEndereco(MTRand *gerador){
    return gerarNumeroNoIntervalo(gerador, 0, NUM_ENDERECOS - 1);
}

// Sorteia o valor de uma transacao entre 0 e o minimo entre saldoDisponivel e 50.
// Responsavel: Cleverson Gonçalves (RA: 820750)
unsigned char sortearQuantidadeBitcoins(MTRand *gerador, unsigned int saldoDisponivel){
    if (saldoDisponivel < 50)
        return gerarNumeroNoIntervalo(gerador, 0, saldoDisponivel);
    else
        return gerarNumeroNoIntervalo(gerador, 0, 50);
}

// Sorteia uma posicao de 1 ate tamanhoLista para escolher o endereco de origem na ListaSaldos.
// Responsavel: Cleverson Gonçalves (RA: 820750)
int sortearIndiceListaSaldos(MTRand *gerador, int tamanhoLista){
    if (tamanhoLista <= 0)
        return -1; // Retorna -1 se a lista estiver vazia ou tamanho invalido
    return gerarNumeroNoIntervalo(gerador, 1, tamanhoLista);
}
