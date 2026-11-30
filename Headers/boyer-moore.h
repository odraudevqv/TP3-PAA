#ifndef BOYER_MOORE_H
#define BOYER_MOORE_H

#define TAMANHO_ALFABETO 256

// Monta a tabela de deslocamento (bad character) com base no padrao
void construirTabelaDeslocamento(const char *padrao, int tamPadrao, int tabela[TAMANHO_ALFABETO]);

// Busca o padrao dentro do texto usando Boyer-Moore-Horspool
// Retorna um vetor com as posicoes onde o padrao foi encontrado
// numOcorrencias recebe quantas vezes o padrao apareceu
int* buscarBoyerMooreHorspool(const char *texto, const char *padrao, int *numOcorrencias);

#endif