#ifndef TOKEN_H
#define TOKEN_H

typedef enum {
    // Palavras reservadas
    TOKEN_PROGRAM, TOKEN_VAR, TOKEN_INTEGER, TOKEN_REAL,
    TOKEN_BEGIN, TOKEN_END, TOKEN_IF, TOKEN_THEN, TOKEN_ELSE,
    TOKEN_WHILE, TOKEN_DO,
    
    // Identificadores e numeros
    TOKEN_IDENTIFICADOR, TOKEN_NUMERO,
    
    // Operadores e Pontuação
    TOKEN_VEZES, TOKEN_DIVISAO,       // * , /
    TOKEN_MAIS, TOKEN_MENOS,          // + , -
    TOKEN_IGUAL, TOKEN_DIFERENTE,     // = , <>
    TOKEN_MENOR, TOKEN_MENOR_IGUAL,   // < , <=
    TOKEN_MAIOR, TOKEN_MAIOR_IGUAL,   // > , >=
    TOKEN_ATRIBUICAO,                 // :=
    
    TOKEN_PONTO_VIRGULA, TOKEN_DOIS_PONTOS,
    TOKEN_VIRGULA, TOKEN_PONTO,
    TOKEN_ABRE_PARENTESES, TOKEN_FECHA_PARENTESES,
    
    TOKEN_EOF
} TipoToken;

typedef struct {
    TipoToken tipo;
    char lexema[100];
    int linha;
} Token;

#endif