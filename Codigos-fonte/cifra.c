#include <stdio.h>
#include "cifra.h"

// funcao que faz o shift, serve pros dois casos
static int aplicar_deslocamento(const char *entrada, const char *saida, int chave) {
    FILE *in = fopen(entrada, "rb");
    if (!in) {
        printf("Erro ao abrir '%s'.\n", entrada);
        return -1;
    }
    FILE *out = fopen(saida, "wb");
    if (!out) {
        printf("Erro ao criar '%s'.\n", saida);
        fclose(in);
        return -1;
    }

    // arruma a chave pra ficar entre 0 e 255 (se for negativa tb)
    int k = ((chave % 256) + 256) % 256;
    int c;
    while ((c = fgetc(in)) != EOF) {
        unsigned char novo = (unsigned char)((c + k) % 256); // %256 pra nao estourar
        fputc(novo, out); // salva no arquivo
        putchar(novo);    // mostra na tela
    }
    putchar('\n');

    fclose(in);
    fclose(out);
    return 0;
}

int criptografar_arquivo(const char *entrada, const char *saida, int chave) {
    return aplicar_deslocamento(entrada, saida, chave);
}

// descriptografar eh so criptografar com -chave
int descriptografar_arquivo(const char *entrada, const char *saida, int chave) {
    int deslocamento = ((chave % 256) + 256) % 256;
    return aplicar_deslocamento(entrada, saida, (256 - deslocamento) % 256);
}
