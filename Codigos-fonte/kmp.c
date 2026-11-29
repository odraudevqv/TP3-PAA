#include <stdlib.h>
#include <string.h>
#include "kmp.h"

int* buscarKmp(const char* texto, const char* padrao, int* qtd){
    if (qtd == NULL){  //Verifica se o ponteiro qtd é válido
        return NULL;
    }

    *qtd = 0;

    if (texto == NULL || padrao == NULL){   //Verifica se o texto e o padrão foram informados
        return NULL;
    }
    
    //Obtém o tamanho do texto e do padrão
    size_t n = strlen(texto);
    size_t m = strlen(padrao);

    size_t i, j;
    size_t capacidade = 16;

    int* posicoes;
    size_t* pi;


    if (m == 0 || m > n){      //Verifica se o padrao e vazio ou maior que o texto
        return NULL;
    }
    
    //Aloca memoria para armazenar as posicoes e a tabela de prefixos
    posicoes = malloc(capacidade * sizeof(int));
    pi = malloc(m * sizeof(size_t));

    if (posicoes == NULL || pi == NULL){
        free(posicoes);
        free(pi);
        return NULL;
    }

    //Fase 1: construcao da tabela de prefixos (pi)
    //pi[i] armazena o tamanho do maior prefixo proprio
    
    pi[0] = 0;
    j = 0;

    for (i = 1; i < m; i++){         //Recuar na tabela quando ocorre uma incompatibilidade
        while (j > 0 && padrao[i] != padrao[j]){
            j = pi[j - 1];
        }

        if (padrao[i] == padrao[j]){   //Se os caracteres forem iguais, aumenta o prefixo correspondente
            j++;
        }

        pi[i] = j;      //Armazena o tamanho do prefixo encontrado
    }
    

    //Fase 2: busca do padrao no texto
    j = 0;

    for (i = 0; i < n; i++){
        while (j > 0 && texto[i] != padrao[j]){
            j = pi[j - 1];
        }

        if (texto[i] == padrao[j]){        //Se os caracteres forem iguais, aumenta o tamanho do prefixo correspondente
            j++;
        }

        if (j == m) {         //Verifica se o padrão foi encontrado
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

            posicoes[*qtd] = (int)(i - m + 1);        //Armazena a posição inicial da ocorrencia encontrada
            (*qtd)++;
            j = pi[j - 1];
        }
    }
    free(pi);
    return posicoes;        //Retorna o vetor de posições encontradas
}
