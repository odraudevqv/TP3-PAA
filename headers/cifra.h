#ifndef CIFRA_H
#define CIFRA_H

// criptografa o arquivo e salva no de saida
int criptografar_arquivo(const char *entrada, const char *saida, int chave);

// descriptografa (mesma coisa mas com a chave negativa)
int descriptografar_arquivo(const char *entrada, const char *saida, int chave);

#endif
