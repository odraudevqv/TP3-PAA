#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "boyer-moore.h"

// lê o conteudo inteiro de um arquivo de texto e devolve em uma string
char *lerArquivo(const char *nomeArquivo, long *tamanho) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return NULL;
    }

    fseek(arquivo, 0, SEEK_END);
    *tamanho = ftell(arquivo);
    rewind(arquivo);

    char *buffer = malloc((*tamanho + 1) * sizeof(char));
    if (buffer == NULL) {
        printf("Erro ao alocar memoria para o arquivo\n");
        fclose(arquivo);
        return NULL;
    }

    long lidos = fread(buffer, sizeof(char), *tamanho, arquivo);
    buffer[lidos] = '\0';

    fclose(arquivo);
    return buffer;
}

int main() {
    char nomeArquivo[256];
    char padrao[256];

    printf("Digite o nome do arquivo de texto: ");
    scanf("%255s", nomeArquivo);

    printf("Digite o padrao a ser buscado: ");
    scanf("%255s", padrao);

    long tamanhoTexto;
    char *texto = lerArquivo(nomeArquivo, &tamanhoTexto);

    if (texto == NULL) {
        return 1;
    }

    int numOcorrencias;

    // só o tempo da busca em si é medido, a leitura do arquivo fica de fora
    clock_t inicio = clock();
    int *ocorrencias = buscarBoyerMooreHorspool(texto, padrao, &numOcorrencias);
    clock_t fim = clock();

    double tempoGasto = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("\nPadrao encontrado %d vez(es).\n", numOcorrencias);
    for (int i = 0; i < numOcorrencias; i++) {
        printf("Posicao: %d\n", ocorrencias[i]);
    }

    printf("\nTempo de busca (Boyer-Moore-Horspool): %f segundos\n", tempoGasto);

    free(texto);
    free(ocorrencias);

    return 0;
}
