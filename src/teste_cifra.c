// teste rapido da cifra, o menu de verdade a pessoa 5 faz
#include <stdio.h>
#include "cifra.h"

int main(void) {
    int op, chave;
    char entrada[256], saida[256];

    printf("1 - Criptografar\n2 - Descriptografar\nOpcao: ");
    if (scanf("%d", &op) != 1 || (op != 1 && op != 2)) return 1;
    printf("Arquivo de entrada: ");
    scanf("%255s", entrada);
    printf("Arquivo de saida: ");
    scanf("%255s", saida);
    printf("Chave (inteiro): ");
    scanf("%d", &chave);

    int r = (op == 1) ? criptografar_arquivo(entrada, saida, chave)
                      : descriptografar_arquivo(entrada, saida, chave);
    return r == 0 ? 0 : 1;
}
