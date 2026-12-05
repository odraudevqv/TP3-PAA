#ifndef INTERFACE_H
#define INTERFACE_H

// Mostra o menu principal e le a opcao escolhida.
// Retorna a opcao (0 a 6), -1 se a entrada foi invalida
// e 0 se a entrada acabou (fim do arquivo/teclado).
int lerOpcaoMenu(void);

// Opcao 1: pede arquivo e padrao e busca com BMH e/ou KMP, mostrando o tempo
void executarBuscaDePadrao(void);

// Opcoes 2 e 3: pede arquivos e chave e criptografa (0) ou descriptografa (1)
void executarCifra(int descriptografar);

// Opcao 4: cifra com chave aleatoria + tabela de frequencias + chute da chave
void executarCifraAleatoria(void);

// Opcao 5 (extra): tenta descobrir a chave e descriptografa o arquivo
void executarQuebraCifra(void);

// Opcao 6 (extra): mede o tempo dos dois algoritmos para tamanhos crescentes
// de texto e grava os resultados em resultados.csv (dados para o grafico)
void executarBateriaDeTestes(void);

#endif
