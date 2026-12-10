/*
 * cripto.c
 * Funcoes de calculo e validacao de hash SHA-256 (OpenSSL) e exibicao em hexadecimal.
 * Responsavel pelo modulo: Cleverson Gonçalves (RA: 820750)
 */


#include <stdio.h>
#include "cripto.h"

// Calcula o hash SHA-256 de um bloco nao minerado e grava os 32 bytes em hashSaida.
// Responsavel: Cleverson Gonçalves (RA: 820750)
void calcularHashBloco(const BlocoNaoMinerado *bloco, unsigned char hashSaida[SHA256_DIGEST_LENGTH]){
    SHA256((const unsigned char *)bloco, sizeof(BlocoNaoMinerado), hashSaida);
}

// Verifica se o hash atende ao criterio de mineracao (hash[0] == 0). Retorna 1 se valido, 0 caso contrario.
// Responsavel: Cleverson Gonçalves (RA: 820750)
int verificarHashValido(const unsigned char hash[SHA256_DIGEST_LENGTH]){
    if (hash[0] == 0)
        return 1;
    return 0;
}

// --- Funcoes auxiliares ---

// Imprime um hash SHA-256 na tela em formato hexadecimal (64 caracteres).
// Responsavel: Cleverson Gonçalves (RA: 820750)
void imprimirHashHex(const unsigned char hash[SHA256_DIGEST_LENGTH]){
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
        printf("%02x", hash[i]);
}

// Converte o hash SHA-256 para uma string hexadecimal terminada em '\0' (buffer de 65 bytes).
// Responsavel: Cleverson Gonçalves (RA: 820750)
void formatarHashHex(const unsigned char hash[SHA256_DIGEST_LENGTH], char buffer[SHA256_DIGEST_LENGTH * 2 + 1]){
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
        sprintf(buffer + i * 2, "%02x", hash[i]);
}