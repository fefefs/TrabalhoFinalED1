#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lista_blocos.h"
#include "blockchain.h"
#include "carteira.h"
#include "aleatorio.h"

/* Prepara o bloco genesis (bloco 1) com data e hashAnterior zerados. */
void prepararBlocoGenesis(BlocoNaoMinerado *bloco, MTRand *gerador)
{
    if (bloco == NULL || gerador == NULL)
        return;

    bloco->numero = 1;
    bloco->nonce = 0;

    /* Zera todo o vetor data antes de gravar a frase e o minerador. */
    memset(bloco->data, 0, TAMANHO_DATA);
    strcpy((char *)bloco->data, MENSAGEM_GENESIS);

    /* No bloco 1, hashAnterior deve ser totalmente zerado. */
    memset(bloco->hashAnterior, 0, SHA256_DIGEST_LENGTH);

    bloco->data[POSICAO_MINERADOR] = sortearEndereco(gerador);
}

/* Incrementa nonce ate encontrar um hash SHA-256 valido (hash[0] == 0). */
void minerarBloco(BlocoNaoMinerado *bloco, unsigned char hashValido[SHA256_DIGEST_LENGTH])
{
    if (bloco == NULL || hashValido == NULL)
        return;

    bloco->nonce = 0;

    while (1)
    {
        SHA256((unsigned char *)bloco, sizeof(BlocoNaoMinerado), hashValido);

        if (hashValido[0] == 0)
            return;

        if (bloco->nonce == 0xFFFFFFFFu)
            return;

        bloco->nonce++;
    }
}

/* Gera as transacoes de um bloco sem alterar a carteira real. */
void gerarTransacoesBloco(BlocoNaoMinerado *bloco,
                          int qtdTransacoes,
                          unsigned int carteira[NUM_ENDERECOS],
                          ListaSaldos *listaSaldos,
                          MTRand *gerador)
{
    unsigned int carteiraTemporaria[NUM_ENDERECOS];
    ListaSaldos listaTemporaria;
    NoSaldo *atual;
    unsigned char origem, destino, valor;
    int i;

    if (bloco == NULL || carteira == NULL ||
        listaSaldos == NULL || gerador == NULL)
        return;

    copiarCarteira(carteira, carteiraTemporaria);

    /* Cria uma copia temporaria da lista de saldos. */
    listaTemporaria.inicio = NULL;
    listaTemporaria.tamanho = 0;

    atual = listaSaldos->inicio;

    while (atual != NULL)
    {
        NoSaldo *novo = malloc(sizeof(NoSaldo));

        if (novo == NULL)
        {
            while (listaTemporaria.inicio != NULL)
            {
                NoSaldo *remover = listaTemporaria.inicio;
                listaTemporaria.inicio = remover->prox;
                free(remover);
            }

            listaTemporaria.tamanho = 0;
            return;
        }

        novo->endereco = atual->endereco;
        novo->saldo = atual->saldo;
        novo->prox = NULL;

        if (listaTemporaria.inicio == NULL)
        {
            listaTemporaria.inicio = novo;
        }
        else
        {
            NoSaldo *fim = listaTemporaria.inicio;

            while (fim->prox != NULL)
                fim = fim->prox;

            fim->prox = novo;
        }

        listaTemporaria.tamanho++;
        atual = atual->prox;
    }

    /* Zera somente os bytes destinados as transacoes. */
    memset(bloco->data, 0, POSICAO_MINERADOR);

    /* Gera as transacoes. */
    for (i = 0; i < qtdTransacoes; i++)
    {
        NoSaldo *noOrigem;

        /* Sorteia a origem. */
        if (listaTemporaria.tamanho > 0)
        {
            int indice = sortearIndiceListaSaldos(
                gerador, listaTemporaria.tamanho
            );

            noOrigem = obterNoPorIndiceListaSaldos(
                &listaTemporaria, indice
            );

            if (noOrigem == NULL)
                break;

            origem = noOrigem->endereco;
        }
        else
        {
            origem = sortearEndereco(gerador);
        }

        /* Sorteia o destino. */
        destino = sortearEndereco(gerador);

        /* Sorteia o valor da transacao. */
        noOrigem = buscarEnderecoListaSaldos(
            &listaTemporaria, origem
        );

        if (noOrigem != NULL)
        {
            valor = sortearQuantidadeBitcoins(
                gerador, noOrigem->saldo
            );
        }
        else
        {
            valor = 0;
        }

        /* Armazena os tres bytes da transacao. */
        bloco->data[i * BYTES_POR_TRANSACAO] = origem;
        bloco->data[i * BYTES_POR_TRANSACAO + 1] = destino;
        bloco->data[i * BYTES_POR_TRANSACAO + 2] = valor;

        /* Atualiza somente a carteira e lista temporarias. */
        atualizarSaldosTransacao(
            carteiraTemporaria,
            &listaTemporaria,
            origem,
            destino,
            valor
        );
    }

    /* Libera a lista temporaria. */
    while (listaTemporaria.inicio != NULL)
    {
        NoSaldo *remover = listaTemporaria.inicio;
        listaTemporaria.inicio = remover->prox;
        free(remover);
    }

    listaTemporaria.tamanho = 0;
}

/* Prepara um bloco novo, ainda nao minerado, e retorna a qtd de transacoes. */
int prepararProximoBloco(BlocoNaoMinerado *bloco,
                         unsigned int numero,
                         const unsigned char hashAnterior[SHA256_DIGEST_LENGTH],
                         unsigned int carteira[NUM_ENDERECOS],
                         ListaSaldos *listaSaldos,
                         MTRand *gerador)
{
    int qtdTransacoes;

    if (bloco == NULL || hashAnterior == NULL ||
        carteira == NULL || listaSaldos == NULL ||
        gerador == NULL)
        return 0;

    bloco->numero = numero;
    bloco->nonce = 0;

    memcpy(bloco->hashAnterior,
           hashAnterior,
           SHA256_DIGEST_LENGTH);

    /* Sorteia primeiro a quantidade de transacoes. */
    qtdTransacoes = sortearQuantidadeTransacoes(gerador);

    /* Sorteia o endereco do minerador. */
    bloco->data[POSICAO_MINERADOR] =
        sortearEndereco(gerador);

    /* Gera as transacoes. */
    gerarTransacoesBloco(
        bloco,
        qtdTransacoes,
        carteira,
        listaSaldos,
        gerador
    );

    return qtdTransacoes;
}

/* Gera e encadeia toda a blockchain. */
void gerarBlockchainCompleta(ListaBlockchain *blockchain,
                             unsigned int carteira[NUM_ENDERECOS],
                             ListaSaldos *listaSaldos,
                             MTRand *gerador,
                             unsigned int totalBlocos)
{
    BlocoNaoMinerado bloco;
    BlocoMinerado *novoNo;
    unsigned char hashValido[SHA256_DIGEST_LENGTH];
    unsigned int i;
    int j, qtdTransacoes;

    if (blockchain == NULL || carteira == NULL ||
        listaSaldos == NULL || gerador == NULL)
        return;

    /* Evita gerar uma blockchain duplicada. */
    if (blockchain->tamanho != 0 || totalBlocos == 0)
        return;

    /* Prepara o bloco genesis. */
    prepararBlocoGenesis(&bloco, gerador);

    /* Minera o bloco genesis. */
    minerarBloco(&bloco, hashValido);

    /* Cria o no do bloco minerado (qtdTransacoes comeca em 0). */
    novoNo = criarNoBlocoMinerado(&bloco, hashValido);

    if (novoNo == NULL)
        return;

    /* Insere o genesis na blockchain. */
    if (!inserirBlocoFim(blockchain, novoNo))
    {
        free(novoNo);
        return;
    }

    /* Recompensa o minerador do genesis. */
    recompensarMinerador(
        carteira,
        listaSaldos,
        bloco.data[POSICAO_MINERADOR]
    );

    /* Gera os blocos seguintes. */
    for (i = 2; i <= totalBlocos; i++)
    {
        /* Prepara o proximo bloco usando o hash anterior. */
        qtdTransacoes = prepararProximoBloco(
            &bloco,
            i,
            blockchain->fim->hash,
            carteira,
            listaSaldos,
            gerador
        );

        /* Minera o bloco. */
        minerarBloco(&bloco, hashValido);

        /* Cria o no com os dados e o hash valido. */
        novoNo = criarNoBlocoMinerado(&bloco, hashValido);

        if (novoNo == NULL)
            return;

        /* Salva a quantidade de transacoes no no da lista. */
        novoNo->qtdTransacoes = qtdTransacoes;

        /* Insere o bloco na blockchain. */
        if (!inserirBlocoFim(blockchain, novoNo))
        {
            free(novoNo);
            return;
        }

        /* Aplica as transacoes depois da mineracao. */
        for (j = 0; j < qtdTransacoes; j++)
        {
            unsigned char origem;
            unsigned char destino;
            unsigned char valor;

            origem = bloco.data[j * BYTES_POR_TRANSACAO];
            destino = bloco.data[j * BYTES_POR_TRANSACAO + 1];
            valor = bloco.data[j * BYTES_POR_TRANSACAO + 2];

            atualizarSaldosTransacao(
                carteira,
                listaSaldos,
                origem,
                destino,
                valor
            );
        }

        /* Recompensa o minerador do bloco. */
        recompensarMinerador(
            carteira,
            listaSaldos,
            bloco.data[POSICAO_MINERADOR]
        );
    }
}
int exportarBlockchainArquivoTexto(
    const ListaBlockchain *blockchain,
    const char *nomeArquivo)
{
    FILE *arquivo;
    const BlocoMinerado *atual;
    int i, j, qtd, pos;

    if (blockchain == NULL || nomeArquivo == NULL)
        return 0;

    arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        printf("Erro ao criar arquivo.\n");
        return 0;
    }

    atual = blockchain->inicio;

    while (atual != NULL) {

        fprintf(arquivo, "\n========== BLOCO %u ==========\n",
                atual->bloco.numero);

        fprintf(arquivo, "Nonce: %u\n", atual->bloco.nonce);

        fprintf(arquivo, "Minerador: %u\n",
                atual->bloco.data[POSICAO_MINERADOR]);

        qtd = contarTransacoesBloco(atual);

        fprintf(arquivo, "Quantidade de transacoes: %d\n", qtd);

        fprintf(arquivo, "Hash anterior: ");

        for (i = 0; i < SHA256_DIGEST_LENGTH; i++)
            fprintf(arquivo, "%02x", atual->bloco.hashAnterior[i]);

        fprintf(arquivo, "\nHash atual: ");

        for (i = 0; i < SHA256_DIGEST_LENGTH; i++)
            fprintf(arquivo, "%02x", atual->hash[i]);

        fprintf(arquivo, "\n");

        for (j = 0; j < qtd; j++) {

            pos = j * BYTES_POR_TRANSACAO;

            fprintf(arquivo,
                    "Transacao %d: Origem %u | Destino %u | Valor %u\n",
                    j + 1,
                    atual->bloco.data[pos],
                    atual->bloco.data[pos + 1],
                    atual->bloco.data[pos + 2]);
        }

        atual = atual->prox;
    }

    i = ferror(arquivo);
    fclose(arquivo);

    return !i;
}