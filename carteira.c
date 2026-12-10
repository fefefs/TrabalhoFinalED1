#include <stdio.h>
#include <stdlib.h>
#include "carteira.h"

void inicializarCarteira(unsigned int carteira[NUM_ENDERECOS]) {
    int i;
    for (i = 0; i < NUM_ENDERECOS; i++) {
        carteira[i] = 0;
    }
}

ListaSaldos *criarListaSaldos(void) {
    ListaSaldos *lista = (ListaSaldos *) malloc(sizeof(ListaSaldos));
    if (lista == NULL) {
        return NULL;
    }

    lista->inicio = NULL;
    lista->tamanho = 0;

    return lista;
}

void copiarCarteira(const unsigned int origem[NUM_ENDERECOS], unsigned int destino[NUM_ENDERECOS]) {
    int i;
    for (i = 0; i < NUM_ENDERECOS; i++) {
        destino[i] = origem[i];
    }
}

void imprimirCarteira(const unsigned int carteira[NUM_ENDERECOS]) {
    int i;
    printf("\n--- Carteira do Sistema ---\n");
    for (i = 0; i < NUM_ENDERECOS; i++) {
        printf("Endereco %d: %u BTC\n", i, carteira[i]);
    }
}

NoSaldo *buscarEnderecoListaSaldos(const ListaSaldos *lista, unsigned char endereco) {
    if (lista == NULL) {
        return NULL;
    }

    NoSaldo *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->endereco == endereco) {
            return atual;
        }
        atual = atual->prox;
    }

    return NULL;
}

void removerEnderecoListaSaldos(ListaSaldos *lista, unsigned char endereco) {
    if (lista == NULL || lista->inicio == NULL) {
        return;
    }

    NoSaldo *ant = NULL;
    NoSaldo *atual = lista->inicio;

    // Procura o no guardando quem vem antes dele
    while (atual != NULL && atual->endereco != endereco) {
        ant = atual;
        atual = atual->prox;
    }

    // Se chegou ao fim sem achar, nao faz nada
    if (atual == NULL) {
        return;
    }

    if (ant == NULL) {
        // O no a remover e o primeiro da lista
        lista->inicio = atual->prox;
    } else {
        ant->prox = atual->prox;
    }

    free(atual);
    lista->tamanho--;
}

void inserirOuAtualizarSaldo(ListaSaldos *lista, unsigned char endereco, unsigned int novoSaldo) {
    if (lista == NULL) {
        return;
    }

    // Se o saldo zerou, garante que o endereco nao fique na lista
    if (novoSaldo == 0) {
        removerEnderecoListaSaldos(lista, endereco);
        return;
    }

    NoSaldo *no = buscarEnderecoListaSaldos(lista, endereco);

    // Se ja existe, apenas atualiza o valor
    if (no != NULL) {
        no->saldo = novoSaldo;
        return;
    }

    // Se nao existe, cria um novo no e insere no inicio
    NoSaldo *novo = (NoSaldo *) malloc(sizeof(NoSaldo));
    if (novo == NULL) {
        return;
    }

    novo->endereco = endereco;
    novo->saldo = novoSaldo;
    novo->prox = lista->inicio;
    lista->inicio = novo;
    lista->tamanho++;
}

NoSaldo *obterNoPorIndiceListaSaldos(const ListaSaldos *lista, int indice) {
    if (lista == NULL || indice < 1 || indice > lista->tamanho) {
        return NULL;
    }

    NoSaldo *atual = lista->inicio;
    int pos = 1;

    while (atual != NULL && pos < indice) {
        atual = atual->prox;
        pos++;
    }

    return atual;
}

void atualizarSaldosTransacao(unsigned int carteira[NUM_ENDERECOS], ListaSaldos *listaSaldos,
                              unsigned char origem, unsigned char destino, unsigned char valor) {
    if (carteira == NULL || listaSaldos == NULL || valor == 0) {
        return;
    }

    // Evita saldo negativo em unsigned int
    if (carteira[origem] < valor) {
        return;
    }

    carteira[origem] -= valor;
    carteira[destino] += valor;

    // Sincroniza a origem na lista auxiliar
    if (carteira[origem] == 0) {
        removerEnderecoListaSaldos(listaSaldos, origem);
    } else {
        inserirOuAtualizarSaldo(listaSaldos, origem, carteira[origem]);
    }

    // Sincroniza o destino na lista auxiliar
    if (carteira[destino] > 0) {
        inserirOuAtualizarSaldo(listaSaldos, destino, carteira[destino]);
    }
}

void recompensarMinerador(unsigned int carteira[NUM_ENDERECOS], ListaSaldos *listaSaldos,
                          unsigned char enderecoMinerador) {
    if (carteira == NULL || listaSaldos == NULL) {
        return;
    }

    carteira[enderecoMinerador] += RECOMPENSA_MINERACAO;
    inserirOuAtualizarSaldo(listaSaldos, enderecoMinerador, carteira[enderecoMinerador]);
}

void liberarListaSaldos(ListaSaldos *lista) {
    if (lista == NULL) {
        return;
    }

    NoSaldo *atual = lista->inicio;
    NoSaldo *aux;

    while (atual != NULL) {
        aux = atual->prox;
        free(atual);
        atual = aux;
    }

    free(lista);
}