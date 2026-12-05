#include "interface.h"

int main(void) {
    int opcao;

    do {
        opcao = lerOpcaoMenu();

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
            case 5:
                executarQuebraCifra();
                break;
            case 6:
                executarBateriaDeTestes();
                break;
        }
    } while (opcao != 0);

    return 0;
}
