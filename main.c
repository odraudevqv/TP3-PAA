#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include "boyer-moore.h"
#include "cifra.h"
#include "frequencia.h"
#include "kmp.h"

#define TAMANHO_ENTRADA 512

/* Le o conteudo inteiro de um arquivo de texto. */
char *lerArquivo(const char *nomeArquivo, long *tamanho) {
    FILE *arquivo;
    long tamanhoArquivo;
    char *buffer;
    size_t lidos;

    if (nomeArquivo == NULL || tamanho == NULL) {
        return NULL;
    }

    arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return NULL;
    }

    if (fseek(arquivo, 0, SEEK_END) != 0) {
        fclose(arquivo);
        return NULL;
    }

    tamanhoArquivo = ftell(arquivo);
    if (tamanhoArquivo < 0 || fseek(arquivo, 0, SEEK_SET) != 0) {
        fclose(arquivo);
        return NULL;
    }

    buffer = malloc((size_t)tamanhoArquivo + 1);
    if (buffer == NULL) {
        printf("Erro ao alocar memoria para o arquivo\n");
        fclose(arquivo);
        return NULL;
    }

    lidos = fread(buffer, sizeof(char), (size_t)tamanhoArquivo, arquivo);
    if (ferror(arquivo)) {
        free(buffer);
        fclose(arquivo);
        return NULL;
    }

    buffer[lidos] = '\0';
    *tamanho = (long)lidos;
    fclose(arquivo);
    return buffer;
}

static int lerLinha(const char *mensagem, char *destino, size_t capacidade) {
    size_t tamanho;

    printf("%s", mensagem);
    if (fgets(destino, (int)capacidade, stdin) == NULL) {
        return 0;
    }

    tamanho = strlen(destino);
    if (tamanho > 0 && destino[tamanho - 1] == '\n') {
        destino[tamanho - 1] = '\0';
    } else {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            /* descarta o restante da entrada */
        }
    }

    return destino[0] != '\0';
}

static int lerInteiro(const char *mensagem, int *valor) {
    char entrada[64];
    char *fim;
    long convertido;

    if (!lerLinha(mensagem, entrada, sizeof(entrada))) {
        return 0;
    }

    errno = 0;
    convertido = strtol(entrada, &fim, 10);
    while (*fim == ' ' || *fim == '\t') {
        fim++;
    }

    if (errno != 0 || fim == entrada || *fim != '\0' ||
        convertido < INT_MIN || convertido > INT_MAX) {
        printf("Valor invalido.\n");
        return 0;
    }

    *valor = (int)convertido;
    return 1;
}

static void imprimirOcorrencias(const int *ocorrencias, int quantidade) {
    int i;

    printf("Padrao encontrado %d vez(es).\n", quantidade);
    for (i = 0; i < quantidade; i++) {
        printf("Posicao: %d\n", ocorrencias[i]);
    }
}

static void executarBusca(const char *texto, const char *padrao, int algoritmo) {
    int quantidade = 0;
    int *ocorrencias = NULL;
    clock_t inicio = clock();
    clock_t fim;

    if (algoritmo == 1) {
        ocorrencias = buscarBoyerMooreHorspool(texto, padrao, &quantidade);
    } else {
        ocorrencias = buscarKmp(texto, padrao, &quantidade);
    }
    fim = clock();

    if (ocorrencias == NULL && quantidade > 0) {
        printf("Erro ao alocar memoria para as ocorrencias.\n");
        return;
    }

    imprimirOcorrencias(ocorrencias, quantidade);
    printf("Tempo de busca: %.9f segundos\n",
           (double)(fim - inicio) / CLOCKS_PER_SEC);
    free(ocorrencias);
}

static void executarBuscaDePadrao(void) {
    char nomeArquivo[TAMANHO_ENTRADA];
    char padrao[TAMANHO_ENTRADA];
    long tamanhoTexto;
    int algoritmo;
    char *texto;

    if (!lerLinha("Digite o nome do arquivo de texto: ", nomeArquivo,
                  sizeof(nomeArquivo)) ||
        !lerLinha("Digite o padrao a ser buscado: ", padrao, sizeof(padrao))) {
        printf("Entrada invalida.\n");
        return;
    }

    texto = lerArquivo(nomeArquivo, &tamanhoTexto);
    if (texto == NULL) {
        return;
    }

    printf("1 - Boyer-Moore-Horspool\n");
    printf("2 - KMP\n");
    printf("3 - Executar os dois\n");
    if (!lerInteiro("Escolha o algoritmo: ", &algoritmo) ||
        algoritmo < 1 || algoritmo > 3) {
        printf("Algoritmo invalido.\n");
        free(texto);
        return;
    }

    if (algoritmo == 1 || algoritmo == 3) {
        printf("\n[Boyer-Moore-Horspool]\n");
        executarBusca(texto, padrao, 1);
    }
    if (algoritmo == 2 || algoritmo == 3) {
        printf("\n[KMP]\n");
        executarBusca(texto, padrao, 2);
    }

    free(texto);
}

static void executarCifra(int descriptografar) {
    char entrada[TAMANHO_ENTRADA];
    char saida[TAMANHO_ENTRADA];
    int chave;
    int resultado;

    if (!lerLinha("Arquivo de entrada: ", entrada, sizeof(entrada)) ||
        !lerLinha("Arquivo de saida: ", saida, sizeof(saida)) ||
        !lerInteiro("Chave (inteiro): ", &chave)) {
        printf("Entrada invalida.\n");
        return;
    }

    resultado = descriptografar
        ? descriptografar_arquivo(entrada, saida, chave)
        : criptografar_arquivo(entrada, saida, chave);
    if (resultado != 0) {
        printf("A operacao nao foi concluida.\n");
    }
}

static void executarCifraAleatoria(void) {
    char entrada[TAMANHO_ENTRADA];
    char saida[TAMANHO_ENTRADA];

    if (!lerLinha("Arquivo de entrada: ", entrada, sizeof(entrada)) ||
        !lerLinha("Arquivo de saida: ", saida, sizeof(saida))) {
        printf("Entrada invalida.\n");
        return;
    }

    if (criptografar_aleatorio_com_analise(entrada, saida) != 0) {
        printf("A operacao nao foi concluida.\n");
    }
}

int main(void) {
    int opcao;

    do {
        printf("\n=== Trabalho 3 - PAA ===\n");
        printf("1 - Buscar padrao\n");
        printf("2 - Criptografar arquivo\n");
        printf("3 - Descriptografar arquivo\n");
        printf("4 - Cifra aleatoria com analise de frequencia\n");
        printf("0 - Sair\n");

        if (!lerInteiro("Opcao: ", &opcao)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        switch (opcao) {
            case 1:
                executarBuscaDePadrao();
                break;
            case 2:
                executarCifra(0);
                break;
            case 3:
                executarCifra(1);
                break;
            case 4:
                executarCifraAleatoria();
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
