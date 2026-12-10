/*
 * main.c
 * Ponto de entrada do simulador de Blockchain (Projeto Final - ED1 / UTFPR).
 */

#include <stdio.h>
#include <stdlib.h>

#include "definicoes.h"
#include "aleatorio.h"
#include "carteira.h"
#include "lista_blocos.h"
#include "blockchain.h"
#include "consultas.h"

int main(void) {
    MTRand gerador;
    unsigned int carteira[NUM_ENDERECOS];
    ListaSaldos *listaSaldos;
    ListaBlockchain *blockchain;

    /* Inicializa o gerador pseudoaleatorio com a semente fixa do enunciado */
    inicializarGeradorAleatorio(&gerador, SEMENTE_ALEATORIA);

    /* Inicializa a carteira e aloca as listas principais */
    inicializarCarteira(carteira);

    listaSaldos = criarListaSaldos();
    if (listaSaldos == NULL) {
        printf("Erro ao alocar a lista de saldos.\n");
        return 1;
    }

    blockchain = criarListaBlockchain();
    if (blockchain == NULL) {
        printf("Erro ao alocar a blockchain.\n");
        liberarListaSaldos(listaSaldos);
        return 1;
    }

    /* Gera e minera todos os 500 blocos da simulacao */
    printf("Gerando e minerando %d blocos...\n", TOTAL_BLOCOS);
    gerarBlockchainCompleta(blockchain, carteira, listaSaldos, &gerador, TOTAL_BLOCOS);
    printf("Blockchain gerada com sucesso! Total de blocos: %u\n", blockchain->tamanho);

    /* Salva todos os blocos minerados no arquivo texto exigido na entrega */
    if (exportarBlockchainArquivoTexto(blockchain, "blockchain.txt")) {
        printf("Dados exportados para 'blockchain.txt'.\n");
    } else {
        printf("Aviso: nao foi possivel criar o arquivo 'blockchain.txt'.\n");
    }

    /* Abre o menu interativo (a opcao 7 desaloca todas as listas ao sair) */
    executarMenuPrincipal(blockchain, carteira, listaSaldos);

    return 0;
}