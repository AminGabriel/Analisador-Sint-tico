#include "lexer.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

static FILE *src_file = NULL;
static int linha_atual = 1;

void inicializar_lexer(FILE *arquivo) {
    src_file = arquivo;
    linha_atual = 1;
}

Token obter_proximo_token() {
    Token t;
    t.linha = linha_atual;
    t.lexema[0] = '\0';
    
    int c;
    
    while ((c = fgetc(src_file)) != EOF) {
        if (c == '\n') {
            linha_atual++;
            continue;
        }
        if (isspace(c)) {
            continue;
        }
        
        t.linha = linha_atual;
        
        // Identificadores e Palavras Reservadas
        if (isalpha(c)) {
            int i = 0;
            t.lexema[i++] = c;
            while ((c = fgetc(src_file)) != EOF && (isalnum(c) || c == '_')) {
                if (i < 99) t.lexema[i++] = c;
            }
            if (c != EOF) ungetc(c, src_file);
            t.lexema[i] = '\0';
            
            if (strcmp(t.lexema, "program") == 0) t.tipo = TOKEN_PROGRAM;
            else if (strcmp(t.lexema, "var") == 0) t.tipo = TOKEN_VAR;
            else if (strcmp(t.lexema, "integer") == 0) t.tipo = TOKEN_INTEGER;
            else if (strcmp(t.lexema, "real") == 0) t.tipo = TOKEN_REAL;
            else if (strcmp(t.lexema, "begin") == 0) t.tipo = TOKEN_BEGIN;
            else if (strcmp(t.lexema, "end") == 0) t.tipo = TOKEN_END;
            else if (strcmp(t.lexema, "if") == 0) t.tipo = TOKEN_IF;
            else if (strcmp(t.lexema, "then") == 0) t.tipo = TOKEN_THEN;
            else if (strcmp(t.lexema, "else") == 0) t.tipo = TOKEN_ELSE;
            else if (strcmp(t.lexema, "while") == 0) t.tipo = TOKEN_WHILE;
            else if (strcmp(t.lexema, "do") == 0) t.tipo = TOKEN_DO;
            else t.tipo = TOKEN_IDENTIFICADOR;
            
            return t;
        }
        
        // Numeros
        if (isdigit(c)) {
            int i = 0;
            t.lexema[i++] = c;
            while ((c = fgetc(src_file)) != EOF && (isdigit(c) || c == '.')) {
                if (i < 99) t.lexema[i++] = c;
            }
            if (c != EOF) ungetc(c, src_file);
            t.lexema[i] = '\0';
            t.tipo = TOKEN_NUMERO;
            return t;
        }
        
        // Operadores Compostos e Simples
        t.lexema[0] = c;
        t.lexema[1] = '\0';
        
        switch (c) {
            case ';': t.tipo = TOKEN_PONTO_VIRGULA; return t;
            case ':':
                c = fgetc(src_file);
                if (c == '=') {
                    strcpy(t.lexema, ":=");
                    t.tipo = TOKEN_ATRIBUICAO;
                } else {
                    if (c != EOF) ungetc(c, src_file);
                    t.tipo = TOKEN_DOIS_PONTOS;
                }
                return t;
            case ',': t.tipo = TOKEN_VIRGULA; return t;
            case '.': t.tipo = TOKEN_PONTO; return t;
            case '(': t.tipo = TOKEN_ABRE_PARENTESES; return t;
            case ')': t.tipo = TOKEN_FECHA_PARENTESES; return t;
            case '=': t.tipo = TOKEN_IGUAL; return t;
            case '<':
                c = fgetc(src_file);
                if (c == '>') {
                    strcpy(t.lexema, "<>");
                    t.tipo = TOKEN_DIFERENTE;
                } else if (c == '=') {
                    strcpy(t.lexema, "<=");
                    t.tipo = TOKEN_MENOR_IGUAL;
                } else {
                    if (c != EOF) ungetc(c, src_file);
                    t.tipo = TOKEN_MENOR;
                }
                return t;
            case '>':
                c = fgetc(src_file);
                if (c == '=') {
                    strcpy(t.lexema, ">=");
                    t.tipo = TOKEN_MAIOR_IGUAL;
                } else {
                    if (c != EOF) ungetc(c, src_file);
                    t.tipo = TOKEN_MAIOR;
                }
                return t;
            case '+': t.tipo = TOKEN_MAIS; return t;
            case '-': t.tipo = TOKEN_MENOS; return t;
            case '*': t.tipo = TOKEN_VEZES; return t;
            case '/': t.tipo = TOKEN_DIVISAO; return t;
            default:
                // Caractere invalido ignorado ou tratado como erro lexico basico
                break;
        }
    }
    
    t.tipo = TOKEN_EOF;
    strcpy(t.lexema, "EOF");
    return t;
}