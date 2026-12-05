#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cifra.h"
#include "frequencia.h"

#define TAMANHO_ALFABETO 256

static const double frequenciasPortugues[26] = {
    14.63, 1.04, 3.88, 4.99, 12.57, 1.02, 1.30, 1.28, 6.18,
    0.40, 0.02, 2.78, 4.74, 5.05, 10.73, 2.52, 1.20, 6.53,
    7.81, 4.34, 4.63, 1.67, 0.01, 0.21, 0.01, 0.47
};

static int gerarChaveAleatoria(void) {
    static int inicializado = 0;

    if (!inicializado) {
        srand((unsigned)time(NULL));
        inicializado = 1;
    }

    return rand() % TAMANHO_ALFABETO;
}

static int descobrirChave(const unsigned long long frequencias[TAMANHO_ALFABETO]) {
    double menorErro = 1e300;
    int palpite = -1;

    for (int chave = 0; chave < TAMANHO_ALFABETO; chave++) {
        unsigned long long letras[26];
        unsigned long long totalLetras = 0;

        for (int i = 0; i < 26; i++) {
            letras[i] = frequencias[(i + 'a' + chave) % TAMANHO_ALFABETO];
            totalLetras += letras[i];
        }

        if (totalLetras == 0) {
            continue;
        }

        double erro = 0;
        for (int i = 0; i < 26; i++) {
            double percentual = 100.0 * letras[i] / totalLetras;
            double diferenca = percentual - frequenciasPortugues[i];
            erro += diferenca * diferenca;
        }

        if (erro < menorErro) {
            menorErro = erro;
            palpite = chave;
        }
    }

    return palpite;
}

static int contarFrequencias(const char *nomeArquivo,
                             unsigned long long frequencias[TAMANHO_ALFABETO],
                             unsigned long long *total) {
    FILE *arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL) {
        return -1;
    }

    int caractere;
    *total = 0;
    while ((caractere = fgetc(arquivo)) != EOF) {
        frequencias[(unsigned char)caractere]++;
        (*total)++;
    }
    fclose(arquivo);
    return 0;
}

int criptografar_aleatorio_com_analise(const char *entrada, const char *saida) {
    int chave = gerarChaveAleatoria();

    if (criptografar_arquivo(entrada, saida, chave) != 0) {
        return -1;
    }

    unsigned long long frequencias[TAMANHO_ALFABETO] = {0};
    unsigned long long total = 0;
    if (contarFrequencias(saida, frequencias, &total) != 0) {
        return -1;
    }

    printf("\nFrequencia dos caracteres cifrados:\n");
    for (int i = 0; i < TAMANHO_ALFABETO; i++) {
        if (frequencias[i] > 0) {
            printf("0x%02X: %.2f%%\n", (unsigned int)i, 100.0 * frequencias[i] / total);
        }
    }

    int palpite = descobrirChave(frequencias);
    if (palpite < 0) {
        printf("Nao foi possivel estimar a chave.\n");
    } else {
        printf("Palpite da chave: %d\n", palpite);
    }
    printf("Chave real: %d\n", chave);

    return 0;
}

int quebrar_cifra(const char *entrada, const char *saida) {
    unsigned long long frequencias[TAMANHO_ALFABETO] = {0};
    unsigned long long total;

    if (contarFrequencias(entrada, frequencias, &total) != 0) {
        return -1;
    }
    if (total == 0) {
        printf("Nao foi possivel estimar a chave.\n");
        return -1;
    }

    int chave = descobrirChave(frequencias);
    if (chave < 0) {
        printf("Nao foi possivel estimar a chave.\n");
        return -1;
    }

    printf("Chave estimada: %d\n", chave);
    return descriptografar_arquivo(entrada, saida, chave);
}
