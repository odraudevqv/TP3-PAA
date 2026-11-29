#include <stdlib.h>
#include <string.h>
#include "kmp.h"

int* buscarKmp(const char* texto, const char* padrao, int* qtd){
    if (qtd == NULL){
        return NULL;
    }

    *qtd = 0;

    if (texto == NULL || padrao == NULL){
        return NULL;
    }

    size_t n = strlen(texto);
    size_t m = strlen(padrao);

    size_t i, j;
    size_t capacidade = 16;

    int* posicoes;
    size_t* pi;

    if (m == 0 || m > n){
        return NULL;
    }

    posicoes = malloc(capacidade * sizeof(int));
    pi = malloc(m * sizeof(size_t));

    if (posicoes == NULL || pi == NULL){
        free(posicoes);
        free(pi);
        return NULL;
    }

    pi[0] = 0;
    j = 0;

    for (i = 1; i < m; i++){
        while (j > 0 && padrao[i] != padrao[j]){
            j = pi[j - 1];
        }

        if (padrao[i] == padrao[j]){
            j++;
        }

        pi[i] = j;
    }


    j = 0;

    for (i = 0; i < n; i++){
        while (j > 0 && texto[i] != padrao[j]){
            j = pi[j - 1];
        }

        if (texto[i] == padrao[j]){
            j++;
        }

        if (j == m) {
            if ((size_t)*qtd == capacidade){
                capacidade *= 2;
                int* temp = realloc(
                    posicoes,
                    capacidade * sizeof(int)
                );

                if (temp == NULL){
                    free(posicoes);
                    free(pi);
                    *qtd = 0;
                    return NULL;
                }

                posicoes = temp;
            }

            posicoes[*qtd] = (int)(i - m + 1);
            (*qtd)++;
            j = pi[j - 1];
        }
    }
    free(pi);
    return posicoes;
}
