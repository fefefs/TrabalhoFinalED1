
#include <stdio.h>
#include <stdlib.h>

#include "consultas.h"
#include "lista_blocos.h"
#include "carteira.h"

/* Exibe as opcoes do menu principal no terminal. */
void exibirMenu(void) {
    printf("\n================ MENU BLOCKCHAIN ================\n");
    printf("1 - Imprimir todos os campos de um bloco\n");
    printf("2 - Imprimir quantidade de transacoes (do ultimo ao primeiro)\n");
    printf("3 - Imprimir os n primeiros blocos de um minerador\n");
    printf("4 - Rollback de blocos (de p ate q)\n");
    printf("5 - Copiar n primeiros blocos e ordenar por nonce\n");
    printf("6 - Listar blocos por endereco minerador\n");
    printf("7 - Desalocar todas as listas e sair\n");
    printf("=================================================\n");
    printf("Escolha uma opcao: ");
}

void consultaImprimirBlocoPorNumero(
    const ListaBlockchain *blockchain,
    unsigned int numero)
{
    BlocoMinerado *bloco;

    if (blockchain == NULL) {
        printf("Blockchain invalida.\n");
        return;
    }

    bloco = buscarBlocoPorNumero(blockchain, numero);

    if (bloco == NULL) {
        printf("Bloco %u nao encontrado.\n", numero);
        return;
    }

    imprimirBloco(bloco);
}

void ordenarVetorBlocosPorNonce(BlocoMinerado *vetor, unsigned int n)
{
    unsigned int i, j;
    BlocoMinerado temp;

    for (i = 1; i < n; i++) {
        temp = vetor[i];
        j = i;

        while (j > 0 && vetor[j - 1].bloco.nonce > temp.bloco.nonce) {
            vetor[j] = vetor[j - 1];
            j--;
        }

        vetor[j] = temp;
    }
}

void consultaCopiarEOrdenarPorNonce(
    const ListaBlockchain *blockchain,
    unsigned int n)
{
    BlocoMinerado *vetor;
    BlocoMinerado *atual;
    unsigned int i, quantidade;

    if (blockchain == NULL || blockchain->inicio == NULL) {
        printf("Blockchain vazia.\n");
        return;
    }

    if (n == 0) {
        printf("Quantidade deve ser maior que zero.\n");
        return;
    }

    quantidade = n;

    if (quantidade > blockchain->tamanho) {
        quantidade = blockchain->tamanho;
    }

    vetor = malloc(quantidade * sizeof(BlocoMinerado));

    if (vetor == NULL) {
        printf("Erro ao alocar memoria.\n");
        return;
    }

    atual = blockchain->inicio;

    for (i = 0; i < quantidade; i++) {
        vetor[i] = *atual;
        atual = atual->prox;
    }

    ordenarVetorBlocosPorNonce(vetor, quantidade);

    printf("\n--- Blocos ordenados por nonce crescente ---\n");

    for (i = 0; i < quantidade; i++) {
        imprimirBloco(&vetor[i]);
    }

    free(vetor);
}

/* [Opcao 2] Imprime o numero e a quantidade de transacoes do ultimo bloco ate o primeiro. */
void consultaImprimirQtdTransacoesReverso(const ListaBlockchain *blockchain) {
    BlocoMinerado *atual;

    if (blockchain == NULL || blockchain->fim == NULL) {
        printf("Blockchain vazia.\n");
        return;
    }

    printf("\n--- Quantidade de Transacoes (Reverso) ---\n");
    atual = blockchain->fim;

    while (atual != NULL) {
        printf("Bloco %u: %d transacoes\n",
               atual->bloco.numero,
               contarTransacoesBloco(atual));
        atual = atual->ant;
    }
}

/* [Opcao 3] Imprime todos os campos dos n primeiros blocos minerados por um endereco. */
void consultaImprimirPrimeirosNBloPorMinerador(const ListaBlockchain *blockchain,
                                               unsigned int n,
                                               unsigned char enderecoMinerador) {
    BlocoMinerado *atual;
    unsigned int encontrados = 0;

    if (blockchain == NULL || blockchain->inicio == NULL) {
        printf("Blockchain vazia.\n");
        return;
    }

    if (n == 0) {
        printf("Quantidade n deve ser maior que zero.\n");
        return;
    }

    atual = blockchain->inicio;

    while (atual != NULL && encontrados < n) {
        if (atual->bloco.data[POSICAO_MINERADOR] == enderecoMinerador) {
            imprimirBloco(atual);
            encontrados++;
        }
        atual = atual->prox;
    }

    if (encontrados == 0) {
        printf("Nenhum bloco foi minerado pelo endereco %u.\n", enderecoMinerador);
    } else if (encontrados < n) {
        printf("\nAviso: o minerador %u minerou apenas %u bloco(s).\n",
               enderecoMinerador, encontrados);
    }
}

/* [Opcao 4] Desfaz as operacoes dos blocos de p ate q em uma copia da carteira. */
void consultaRollback(const ListaBlockchain *blockchain,
                      const unsigned int carteiraOriginal[NUM_ENDERECOS],
                      unsigned int p, unsigned int q) {
    unsigned int carteiraAux[NUM_ENDERECOS];
    BlocoMinerado *atual;
    int qtd, j, pos;
    unsigned char origem, destino, valor, minerador;

    if (blockchain == NULL || carteiraOriginal == NULL || blockchain->inicio == NULL) {
        printf("Dados invalidos para rollback.\n");
        return;
    }

    if (p == 0 || p > blockchain->tamanho || q > p) {
        printf("Valores invalidos! Informe p valido (1 a %u) e 0 <= q <= p.\n",
               blockchain->tamanho);
        return;
    }

    /* Copia a carteira original para nao altera-la. */
    copiarCarteira(carteiraOriginal, carteiraAux);

    /* Encontra o bloco p para comecar a voltar ate q. */
    atual = buscarBlocoPorNumero(blockchain, p);
    if (atual == NULL) {
        printf("Bloco %u nao encontrado.\n", p);
        return;
    }

    while (atual != NULL && atual->bloco.numero >= q) {
        /* 1. Desfaz a recompensa do minerador (50 BTC). */
        minerador = atual->bloco.data[POSICAO_MINERADOR];
        if (carteiraAux[minerador] >= RECOMPENSA_MINERACAO) {
            carteiraAux[minerador] -= RECOMPENSA_MINERACAO;
        } else {
            carteiraAux[minerador] = 0;
        }

        /* 2. Desfaz as transacoes do bloco (da ultima para a primeira). */
        qtd = contarTransacoesBloco(atual);
        for (j = qtd - 1; j >= 0; j--) {
            pos = j * BYTES_POR_TRANSACAO;
            origem = atual->bloco.data[pos];
            destino = atual->bloco.data[pos + 1];
            valor = atual->bloco.data[pos + 2];

            /* Retira de quem recebeu e devolve para quem enviou. */
            if (carteiraAux[destino] >= valor) {
                carteiraAux[destino] -= valor;
            } else {
                carteiraAux[destino] = 0;
            }
            carteiraAux[origem] += valor;
        }

        atual = atual->ant;
    }

    printf("\nCarteira auxiliar apos rollback dos blocos %u ate %u:\n", p, q);
    imprimirCarteira(carteiraAux);
}

/* Controla o laco principal do menu e chama cada procedimento escolhido. */
void executarMenuPrincipal(ListaBlockchain *blockchain,
                           const unsigned int carteira[NUM_ENDERECOS],
                           ListaSaldos *listaSaldos) {
    int opcao = 0;
    unsigned int numero, n, p, q;
    int endereco;

    do {
        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite um numero de 1 a 7.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (opcao) {
            case 1:
                printf("Digite o numero do bloco: ");
                scanf("%u", &numero);
                consultaImprimirBlocoPorNumero(blockchain, numero);
                break;

            case 2:
                consultaImprimirQtdTransacoesReverso(blockchain);
                break;

            case 3:
                printf("Digite a quantidade n de blocos: ");
                scanf("%u", &n);
                printf("Digite o endereco do minerador (0 a 255): ");
                scanf("%d", &endereco);

                if (endereco < 0 || endereco > 255) {
                    printf("Endereco invalido.\n");
                } else {
                    consultaImprimirPrimeirosNBloPorMinerador(
                        blockchain, n, (unsigned char) endereco
                    );
                }
                break;

            case 4:
                printf("Digite o numero do bloco p: ");
                scanf("%u", &p);
                printf("Digite o valor de q (0 <= q <= p): ");
                scanf("%u", &q);
                consultaRollback(blockchain, carteira, p, q);
                break;

            case 5:
                printf("Digite a quantidade n de primeiros blocos: ");
                scanf("%u", &n);
                consultaCopiarEOrdenarPorNonce(blockchain, n);
                break;

            case 6:
                consultaListarBlocosPorMinerador(blockchain);
                break;

            case 7:
                printf("\nDesalocando todas as listas do sistema...\n");
                desalocarTodasAsListas(blockchain, listaSaldos, NULL);
                printf("Memoria liberada. Encerrando programa.\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }
    } while (opcao != 7);
}

/* Insere um bloco na lista do respectivo minerador. */
NoMinerador *inserirBlocoListaMineradores(
    NoMinerador *lista,
    unsigned char enderecoMinerador,
    unsigned int numeroBloco)
{
    NoMinerador *atual = lista;
    NoBlocoId *novoBloco;

    /* Procura o minerador na lista principal. */
    while (atual != NULL &&
           atual->enderecoMinerador != enderecoMinerador)
    {
        atual = atual->prox;
    }

    /* Se nao encontrou, cria um novo minerador. */
    if (atual == NULL)
    {
        NoMinerador *novoMinerador = malloc(sizeof(NoMinerador));

        if (novoMinerador == NULL)
            return lista;

        novoMinerador->enderecoMinerador = enderecoMinerador;
        novoMinerador->blocos = NULL;
        novoMinerador->prox = lista;

        lista = novoMinerador;
        atual = novoMinerador;
    }

    /* Verifica se o bloco ja esta registrado. */
    {
        NoBlocoId *temp = atual->blocos;

        while (temp != NULL)
        {
            if (temp->numeroBloco == numeroBloco)
                return lista;

            temp = temp->prox;
        }
    }

    /* Cria o no do bloco. */
    novoBloco = malloc(sizeof(NoBlocoId));

    if (novoBloco == NULL)
        return lista;

    novoBloco->numeroBloco = numeroBloco;
    novoBloco->prox = atual->blocos;

    atual->blocos = novoBloco;

    return lista;
}


/* Constroi a lista de mineradores percorrendo a blockchain. */
NoMinerador *construirListaMineradores(
    const ListaBlockchain *blockchain)
{
    NoMinerador *lista = NULL;
    BlocoMinerado *atual;

    if (blockchain == NULL)
        return NULL;

    atual = blockchain->inicio;

    while (atual != NULL)
    {
        unsigned char endereco;

        endereco = atual->bloco.data[POSICAO_MINERADOR];

        lista = inserirBlocoListaMineradores(
            lista,
            endereco,
            atual->bloco.numero
        );

        atual = atual->prox;
    }

    return lista;
}


/* Imprime os blocos de um minerador ou de todos. */
void imprimirListaMineradores(
    const NoMinerador *lista,
    int enderecoFiltro)
{
    const NoMinerador *atual = lista;

    while (atual != NULL)
    {
        if (enderecoFiltro == -1 ||
            atual->enderecoMinerador == enderecoFiltro)
        {
            const NoBlocoId *bloco = atual->blocos;

            printf("\nMinerador: %u\n",
                   atual->enderecoMinerador);

            printf("Blocos minerados: ");

            while (bloco != NULL)
            {
                printf("%u ", bloco->numeroBloco);
                bloco = bloco->prox;
            }

            printf("\n");
        }

        atual = atual->prox;
    }
}


/* Libera a lista de mineradores e suas sublistas. */
void liberarListaMineradores(NoMinerador *lista)
{
    NoMinerador *atual = lista;

    while (atual != NULL)
    {
        NoMinerador *proximoMinerador = atual->prox;
        NoBlocoId *bloco = atual->blocos;

        while (bloco != NULL)
        {
            NoBlocoId *proximoBloco = bloco->prox;
            free(bloco);
            bloco = proximoBloco;
        }

        free(atual);
        atual = proximoMinerador;
    }
}


/* Consulta os blocos minerados por um endereco. */
void consultaListarBlocosPorMinerador(
    const ListaBlockchain *blockchain)
{
    NoMinerador *lista;
    int endereco;

    if (blockchain == NULL)
        return;

    lista = construirListaMineradores(blockchain);

    if (lista == NULL)
    {
        printf("Nenhum minerador encontrado.\n");
        return;
    }

    printf("\nDigite o endereco do minerador (0 a 255)");
    printf("\nou -1 para listar todos: ");

    if (scanf("%d", &endereco) != 1)
    {
        printf("Entrada invalida.\n");
        liberarListaMineradores(lista);
        return;
    }

    if (endereco < -1 || endereco > 255)
    {
        printf("Endereco invalido.\n");
    }
    else
    {
        imprimirListaMineradores(lista, endereco);
    }

    liberarListaMineradores(lista);
}


/* Desaloca todas as listas do projeto. */
void desalocarTodasAsListas(
    ListaBlockchain *blockchain,
    ListaSaldos *listaSaldos,
    NoMinerador *listaMineradores)
{
    liberarListaMineradores(listaMineradores);

    liberarListaSaldos(listaSaldos);

    desalocarListaBlockchain(blockchain);
}

