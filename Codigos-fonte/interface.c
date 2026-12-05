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
#include "interface.h"

#define TAMANHO_ENTRADA 512

// quantas posicoes sao mostradas na tela (o total de ocorrencias e sempre mostrado)
#define MAX_POSICOES_IMPRESSAS 10

// bateria de testes: quantos tamanhos de texto e quantas repeticoes por medida
#define NUM_TAMANHOS 10
#define REPETICOES 5


// Funcoes internas (so este arquivo usa) 


// Le o conteudo inteiro de um arquivo para a memoria (terminado em '\0').
// *tamanho recebe a quantidade de bytes lidos. Retorna NULL se der erro.
static char *lerArquivo(const char *nomeArquivo, long *tamanho) {
    FILE *arquivo;
    long tamanhoArquivo;
    long lidos;
    char *buffer;

    arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return NULL;
    }

    // descobre o tamanho do arquivo indo ate o final
    fseek(arquivo, 0, SEEK_END);
    tamanhoArquivo = ftell(arquivo);
    rewind(arquivo);
    if (tamanhoArquivo < 0) {
        fclose(arquivo);
        return NULL;
    }

    buffer = malloc(tamanhoArquivo + 1);
    if (buffer == NULL) {
        printf("Erro ao alocar memoria para o arquivo\n");
        fclose(arquivo);
        return NULL;
    }

    lidos = fread(buffer, 1, tamanhoArquivo, arquivo);
    buffer[lidos] = '\0';
    *tamanho = lidos;

    fclose(arquivo);
    return buffer;
}

// Mostra a mensagem e le uma linha inteira (aceita espacos).
// Retorna 0 se a entrada acabou ou se a linha veio vazia.
static int lerLinha(const char *mensagem, char *destino, int capacidade) {
    int tamanho;

    printf("%s", mensagem);
    if (fgets(destino, capacidade, stdin) == NULL) {
        return 0;
    }

    tamanho = strlen(destino);
    if (tamanho > 0 && destino[tamanho - 1] == '\n') {
        destino[tamanho - 1] = '\0';
    } else {
        // linha maior que o vetor: descarta o que sobrou
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }
    }

    return destino[0] != '\0';
}

// Mostra a mensagem e le um numero inteiro. Retorna 0 se for invalido.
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

    *valor = convertido;
    return 1;
}

static void imprimirOcorrencias(const int *ocorrencias, int quantidade) {
    int i;

    printf("Padrao encontrado %d vez(es).\n", quantidade);
    for (i = 0; i < quantidade && i < MAX_POSICOES_IMPRESSAS; i++) {
        printf("Posicao: %d\n", ocorrencias[i]);
    }
    if (quantidade > MAX_POSICOES_IMPRESSAS) {
        printf("(mostrando so as %d primeiras posicoes)\n", MAX_POSICOES_IMPRESSAS);
    }
}

// Roda um dos algoritmos (1 = BMH, 2 = KMP), mede so o tempo da busca e imprime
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
    printf("Tempo de busca: %.9f segundos\n", (double)(fim - inicio) / CLOCKS_PER_SEC);
    free(ocorrencias);
}

// Funcoes do menu (chamadas pelo main)

int lerOpcaoMenu(void) {
    int opcao;

    printf("\n=== Trabalho 3 - PAA ===\n");
    printf("1 - Buscar padrao\n");
    printf("2 - Criptografar arquivo\n");
    printf("3 - Descriptografar arquivo\n");
    printf("4 - Cifra aleatoria com analise de frequencia\n");
    printf("5 - Quebrar cifra automaticamente\n");
    printf("6 - Bateria de testes (tempo x tamanho do texto)\n");
    printf("0 - Sair\n");

    if (!lerInteiro("Opcao: ", &opcao)) {
        if (feof(stdin)) {
            return 0;
        }
        return -1;
    }

    if (opcao < 0 || opcao > 6) {
        printf("Opcao invalida.\n");
        return -1;
    }

    return opcao;
}

void executarBuscaDePadrao(void) {
    char nomeArquivo[TAMANHO_ENTRADA];
    char padrao[TAMANHO_ENTRADA];
    long tamanhoTexto;
    int tamanhoPadrao;
    int algoritmo;
    char *texto;

    if (!lerLinha("Digite o nome do arquivo de texto: ", nomeArquivo, sizeof(nomeArquivo)) ||
        !lerLinha("Digite o padrao a ser buscado: ", padrao, sizeof(padrao))) {
        printf("Entrada invalida.\n");
        return;
    }

    // a leitura do arquivo fica fora da medicao de tempo
    texto = lerArquivo(nomeArquivo, &tamanhoTexto);
    if (texto == NULL) {
        return;
    }
    tamanhoPadrao = strlen(padrao);
    printf("Arquivo lido: %ld bytes. Tamanho do padrao: %d\n", tamanhoTexto, tamanhoPadrao);

    printf("1 - Boyer-Moore-Horspool\n");
    printf("2 - KMP\n");
    printf("3 - Executar os dois\n");
    if (!lerInteiro("Escolha o algoritmo: ", &algoritmo) || algoritmo < 1 || algoritmo > 3) {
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

void executarCifra(int descriptografar) {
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

    if (descriptografar) {
        resultado = descriptografar_arquivo(entrada, saida, chave);
    } else {
        resultado = criptografar_arquivo(entrada, saida, chave);
    }
    if (resultado != 0) {
        printf("A operacao nao foi concluida.\n");
    }
}

void executarCifraAleatoria(void) {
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

void executarQuebraCifra(void) {
    char entrada[TAMANHO_ENTRADA];
    char saida[TAMANHO_ENTRADA];

    if (!lerLinha("Arquivo cifrado: ", entrada, sizeof(entrada)) ||
        !lerLinha("Arquivo de saida: ", saida, sizeof(saida))) {
        printf("Entrada invalida.\n");
        return;
    }

    if (quebrar_cifra(entrada, saida) != 0) {
        printf("A operacao nao foi concluida.\n");
    }
}

// Extra: usa so o comeco do texto (10%, 20%, ..., 100%) para medir o tempo
// dos dois algoritmos com tamanhos crescentes. Cada medida e a media de
// REPETICOES execucoes, porque clock() tem pouca precisao para tempos curtos.
void executarBateriaDeTestes(void) {
    char nomeArquivo[TAMANHO_ENTRADA];
    char padrao[TAMANHO_ENTRADA];
    long tamanhoTexto;
    long tamanhoAtual;
    char *texto;
    char guardado;
    FILE *csv;
    int *ocorrencias;
    int i, r;
    int tamanhoPadrao;
    int quantidadeKmp = 0;
    int quantidadeBmh = 0;
    clock_t inicio;
    double tempoKmp, tempoBmh;

    if (!lerLinha("Digite o nome do arquivo de texto: ", nomeArquivo, sizeof(nomeArquivo)) ||
        !lerLinha("Digite o padrao a ser buscado: ", padrao, sizeof(padrao))) {
        printf("Entrada invalida.\n");
        return;
    }

    texto = lerArquivo(nomeArquivo, &tamanhoTexto);
    if (texto == NULL) {
        return;
    }
    if (tamanhoTexto < NUM_TAMANHOS) {
        printf("Arquivo muito pequeno para a bateria de testes.\n");
        free(texto);
        return;
    }

    csv = fopen("resultados.csv", "w");
    if (csv == NULL) {
        printf("Erro ao criar resultados.csv\n");
        free(texto);
        return;
    }

    tamanhoPadrao = strlen(padrao);
    printf("\nPadrao com %d caracteres, media de %d execucoes por medida\n", tamanhoPadrao, REPETICOES);
    printf("%15s %12s %14s %14s\n", "Texto (bytes)", "Ocorrencias", "KMP (s)", "BMH (s)");
    fprintf(csv, "tamanho_bytes,ocorrencias,kmp_segundos,bmh_segundos\n");

    for (i = 1; i <= NUM_TAMANHOS; i++) {
        if (i == NUM_TAMANHOS) {
            tamanhoAtual = tamanhoTexto;
        } else {
            tamanhoAtual = tamanhoTexto / NUM_TAMANHOS * i;
        }

        // "corta" o texto no tamanho atual colocando um '\0' (e restaura depois)
        guardado = texto[tamanhoAtual];
        texto[tamanhoAtual] = '\0';

        inicio = clock();
        for (r = 0; r < REPETICOES; r++) {
            ocorrencias = buscarKmp(texto, padrao, &quantidadeKmp);
            free(ocorrencias);
        }
        tempoKmp = (double)(clock() - inicio) / CLOCKS_PER_SEC / REPETICOES;

        inicio = clock();
        for (r = 0; r < REPETICOES; r++) {
            ocorrencias = buscarBoyerMooreHorspool(texto, padrao, &quantidadeBmh);
            free(ocorrencias);
        }
        tempoBmh = (double)(clock() - inicio) / CLOCKS_PER_SEC / REPETICOES;

        texto[tamanhoAtual] = guardado;

        printf("%15ld %12d %14.6f %14.6f", tamanhoAtual, quantidadeKmp, tempoKmp, tempoBmh);
        if (quantidadeKmp != quantidadeBmh) {
            printf("  <- ATENCAO: os algoritmos acharam quantidades diferentes!");
        }
        printf("\n");
        fprintf(csv, "%ld,%d,%.9f,%.9f\n", tamanhoAtual, quantidadeKmp, tempoKmp, tempoBmh);
    }

    fclose(csv);
    free(texto);
    printf("\nResultados gravados em resultados.csv\n");
}
