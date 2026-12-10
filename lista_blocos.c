#include <stdio.h>
#include <stdlib.h>
#include "lista_blocos.h"
#include <string.h>
#include "cripto.h"

ListaBlockchain *criarListaBlockchain(void) {

    ListaBlockchain *lista;

    lista = malloc(sizeof(ListaBlockchain));

    if (lista == NULL) {
        return NULL;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;

    return lista;
}

BlocoMinerado *criarNoBlocoMinerado(
    const BlocoNaoMinerado *bloco,
    const unsigned char hash[SHA256_DIGEST_LENGTH]) {

    BlocoMinerado *novoNo;

    if (bloco == NULL || hash == NULL) {
        return NULL;
    }

    novoNo = malloc(sizeof(BlocoMinerado));

    if (novoNo == NULL) {
        return NULL;
    }

    novoNo->bloco = *bloco;

    memcpy(novoNo->hash, hash, SHA256_DIGEST_LENGTH);

    novoNo->ant = NULL;
    novoNo->prox = NULL;
    novoNo->qtdTransacoes = 0;

    return novoNo;
}


int inserirBlocoFim(ListaBlockchain *lista, BlocoMinerado *novoNo) {

    if (lista == NULL || novoNo == NULL) {
        return 0;
    }

    novoNo->prox = NULL;

    if (lista->inicio == NULL) {

        novoNo->ant = NULL;

        lista->inicio = novoNo;
        lista->fim = novoNo;

    } else {

        novoNo->ant = lista->fim;
        lista->fim->prox = novoNo;
        lista->fim = novoNo;
    }

    lista->tamanho++;

    return 1;
}

BlocoMinerado *buscarBlocoPorNumero(
    const ListaBlockchain *lista,
    unsigned int numero) {

    BlocoMinerado *atual;

    if (lista == NULL) {
        return NULL;
    }

    atual = lista->inicio;

    while (atual != NULL) {

        if (atual->bloco.numero == numero) {
            return atual;
        }

        atual = atual->prox;
    }

    return NULL;
}

int contarTransacoesBloco(const BlocoMinerado *no) {

    if (no == NULL) {
        return 0;
    }

    return no->qtdTransacoes;
}

void imprimirBloco(const BlocoMinerado *no) {

    int i;
    int pos;

    if (no == NULL) {
        printf("Bloco invalido!\n");
        return;
    }

    printf("\n========== BLOCO %u ==========\n", no->bloco.numero);

    printf("Nonce: %u\n", no->bloco.nonce);

    printf("Minerador: %u\n", no->bloco.data[POSICAO_MINERADOR]);

    printf("Quantidade de transacoes: %d\n", contarTransacoesBloco(no));

    for (i = 0; i < contarTransacoesBloco(no); i++) {

        pos = i * BYTES_POR_TRANSACAO;

        printf("Transacao %d: Origem %u | Destino %u | Valor %u\n",
               i + 1,
               no->bloco.data[pos],
               no->bloco.data[pos + 1],
               no->bloco.data[pos + 2]);
    }

    printf("\nHash anterior: ");
    imprimirHashHex(no->bloco.hashAnterior);

    printf("\nHash atual: ");
    imprimirHashHex(no->hash);

    printf("\n==============================\n");
}

void desalocarListaBlockchain(ListaBlockchain *lista) {

    BlocoMinerado *atual;
    BlocoMinerado *proximo;

    if (lista == NULL) {
        return;
    }

    atual = lista->inicio;

    while (atual != NULL) {

        proximo = atual->prox;

        printf("Liberando bloco %u\n", atual->bloco.numero);

        free(atual);

        atual = proximo;
    }

    free(lista);
}
