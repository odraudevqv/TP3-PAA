#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boyer-moore.h"

void construirTabelaDeslocamento(const char *padrao, int tamPadrao, int tabela[TAMANHO_ALFABETO]) {
    int i;

    // por padrao, se o caractere nao aparece no padrao, o deslocamento
    // é o tamanho do proprio padrao
    for (i = 0; i < TAMANHO_ALFABETO; i++) {
        tabela[i] = tamPadrao;
    }

    // para cada caractere do padrao (exceto o ultimo), guarda a distancia
    // dele ate o final do padrao
    for (i = 0; i < tamPadrao - 1; i++) {
        unsigned char c = (unsigned char) padrao[i];
        tabela[c] = tamPadrao - 1 - i;
    }
}

int* buscarBoyerMooreHorspool(const char *texto, const char *padrao, int *numOcorrencias) {
    if (numOcorrencias == NULL) {
        return NULL;
    }

    *numOcorrencias = 0;
    if (texto == NULL || padrao == NULL) {
        return NULL;
    }

    int tamTexto = strlen(texto);
    int tamPadrao = strlen(padrao);
    int tabela[TAMANHO_ALFABETO];

    int capacidade = 10;
    int *ocorrencias = malloc(capacidade * sizeof(int));
    int total = 0;

    if (tamPadrao == 0 || tamPadrao > tamTexto) {
        return ocorrencias;
    }

    construirTabelaDeslocamento(padrao, tamPadrao, tabela);

    int i = 0;
    while (i <= tamTexto - tamPadrao) {
        int j = tamPadrao - 1;

        // compara o padrao com o texto da direita para a esquerda
        while (j >= 0 && padrao[j] == texto[i + j]) {
            j--;
        }

        if (j < 0) {
            // achou uma ocorrencia comecando na posicao i
            if (total == capacidade) {
                int *temporario;
                capacidade = capacidade * 2;
                temporario = realloc(ocorrencias, capacidade * sizeof(int));
                if (temporario == NULL) {
                    free(ocorrencias);
                    *numOcorrencias = 0;
                    return NULL;
                }
                ocorrencias = temporario;
            }
            ocorrencias[total] = i;
            total++;

            // anda so uma posicao pra conseguir pegar ocorrencias
            // que se sobrepoem (ex: padrao "aa" no texto "aaa")
            i++;
        } else {
            unsigned char c = (unsigned char) texto[i + tamPadrao - 1];
            i += tabela[c];
        }
    }

    *numOcorrencias = total;
    return ocorrencias;
}
