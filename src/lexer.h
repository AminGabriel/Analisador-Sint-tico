#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include "token.h"

void inicializar_lexer(FILE *arquivo);
Token obter_proximo_token();

#endif