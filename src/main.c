#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso correto: %s <arquivo_fonte.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *arquivo = fopen(argv[1], "r");
    if (!arquivo) {
        perror("Erro ao abrir o arquivo fonte");
        return EXIT_FAILURE;
    }
    
    inicializar_lexer(arquivo);
    executar_parser();
    
    fclose(arquivo);
    return EXIT_SUCCESS;
}