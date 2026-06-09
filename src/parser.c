#include "parser.h"
#include "lexer.h"
#include "token.h"
#include <stdio.h>
#include <stdlib.h>

static Token token_corrente;

// Procedimento CasaToken 
void CasaToken(TipoToken tipo_esperado) {
    if (token_corrente.tipo == tipo_esperado) {
        token_corrente = obter_proximo_token(); 
    } else {
        // Tratamento e formatacao estrita de erros sintaticos
        if (token_corrente.tipo == TOKEN_EOF) {
            fprintf(stderr, "%d:fim de arquivo nao esperado.\n", token_corrente.linha); 
        } else {
            fprintf(stderr, "%d:token nao esperado [%s].\n", token_corrente.linha, token_corrente.lexema); 
        }
        exit(EXIT_FAILURE); 
    }
}

// <programa> ::= program <identificador>; <bloco>.
void programa() {
    printf("<programa> ::= program <identificador>; <bloco>.\n");
    CasaToken(TOKEN_PROGRAM); 
    CasaToken(TOKEN_IDENTIFICADOR); 
    CasaToken(TOKEN_PONTO_VIRGULA); 
    bloco(); 
    CasaToken(TOKEN_PONTO); 
}

// <bloco> ::= <parte de declaracoes de variaveis> <comando composto>
void bloco() {
    printf("<bloco> ::= <parte de declaracoes de variaveis> <comando composto>\n"); 
    parte_declaracoes_variaveis(); 
    comando_composto(); 
}

// <parte de declaracoes de variaveis> ::= { var <declaracao de variaveis> {; <declaracao de variaveis>}; }
void parte_declaracoes_variaveis() {
    printf("<parte de declaracoes de variaveis> ::= { var <declaracao de variaveis> {; <declaracao de variaveis>}; }\n");
    while (token_corrente.tipo == TOKEN_VAR) {
        CasaToken(TOKEN_VAR);
        declaracao_variaveis();
        
        int tem_ponto_virgula_fechamento = 0;
        
        while (token_corrente.tipo == TOKEN_PONTO_VIRGULA) {
            CasaToken(TOKEN_PONTO_VIRGULA);
            tem_ponto_virgula_fechamento = 1; // O ';' consumido pode ser o de fechamento
            
            // Se o proximo for um identificador, significa que o ';' era apenas um separador
            if (token_corrente.tipo == TOKEN_IDENTIFICADOR) {
                declaracao_variaveis();
                tem_ponto_virgula_fechamento = 0; // Um novo ';' para fechar
            } else {
                // Se nao for identificador, o ';' consumido era o ponto e virgula final do bloco var
                break;
            }
        }
        
        // Se saiu do laço sem um ponto e virgula valido no final, gera erro sintatico
        if (!tem_ponto_virgula_fechamento) {
            fprintf(stderr, "%d:token nao esperado [%s]. Esperava ';'\n", token_corrente.linha, token_corrente.lexema);
            exit(EXIT_FAILURE);
        }
    }
}

// <declaracao de variaveis> ::= <lista de identificadores>: <tipo>
void declaracao_variaveis() {
    printf("<declaracao de variaveis> ::= <lista de identificadores>: <tipo>\n"); 
    lista_identificadores(); 
    CasaToken(TOKEN_DOIS_PONTOS); 
    tipo(); 
}

// <lista de identificadores> ::= <identificador>{,<identificador> }
void lista_identificadores() {
    printf("<lista de identificadores> ::= <identificador> {, <identificador>}\n"); 
    CasaToken(TOKEN_IDENTIFICADOR); 
    while (token_corrente.tipo == TOKEN_VIRGULA) { 
        CasaToken(TOKEN_VIRGULA); 
        CasaToken(TOKEN_IDENTIFICADOR); 
    }
}

// <tipo> ::= integer | real
void tipo() {
    if (token_corrente.tipo == TOKEN_INTEGER) { 
        printf("<tipo> ::= integer\n"); 
        CasaToken(TOKEN_INTEGER); 
    } else if (token_corrente.tipo == TOKEN_REAL) { 
        printf("<tipo> ::= real\n"); 
        CasaToken(TOKEN_REAL); 
    } else {
        fprintf(stderr, "%d:token nao esperado [%s].\n", token_corrente.linha, token_corrente.lexema); 
        exit(EXIT_FAILURE); 
    }
}

// <comando composto> ::= begin <comando>; { <comando>; } end
void comando_composto() {
    printf("<comando composto> ::= begin <comando>; { <comando>; } end\n"); 
    CasaToken(TOKEN_BEGIN); 
    comando();
    CasaToken(TOKEN_PONTO_VIRGULA); 
    
    // Executa enquanto o token corrente puder iniciar um <comando> 
    while (token_corrente.tipo == TOKEN_IDENTIFICADOR || 
           token_corrente.tipo == TOKEN_BEGIN || 
           token_corrente.tipo == TOKEN_IF || 
           token_corrente.tipo == TOKEN_WHILE) { 
        comando(); 
        CasaToken(TOKEN_PONTO_VIRGULA); 
    }
    CasaToken(TOKEN_END); 
}

// <comando> ::= <atribuição> | <comando composto> | <comando condicional> | <comando repetitivo>
void comando() {
    printf("<comando> ::= <atribuicao> | <comando composto> | <comando condicional> | <comando repetitivo>\n"); 
    switch (token_corrente.tipo) {
        case TOKEN_IDENTIFICADOR:
            atribuicao(); 
            break;
        case TOKEN_BEGIN:
            comando_composto(); 
            break;
        case TOKEN_IF:
            comando_condicional(); 
            break;
        case TOKEN_WHILE:
            comando_repetitivo(); 
            break;
        default:
            fprintf(stderr, "%d:token nao esperado [%s].\n", token_corrente.linha, token_corrente.lexema); 
            exit(EXIT_FAILURE); 
    }
}

// <atribuicao> ::= <variavel> := <expressao>
void atribuicao() {
    printf("<atribuicao> ::= <variavel> := <expressao>\n"); 
    variavel(); 
    CasaToken(TOKEN_ATRIBUICAO); 
    expressao();
}

// <comando condicional> ::= if <expressao> then <comando> [else <comando>]
void comando_condicional() {
    printf("<comando condicional> ::= if <expressao> then <comando> [else <comando>]\n"); 
    CasaToken(TOKEN_IF); 
    expressao(); 
    CasaToken(TOKEN_THEN); 
    comando(); 
    
    if (token_corrente.tipo == TOKEN_ELSE) { 
        printf("-> Derivando opcional [else <comando>]\n");
        CasaToken(TOKEN_ELSE); 
        comando(); 
    }
}

// <comando repetitivo> ::= while <expressao> do <comando>
void comando_repetitivo() {
    printf("<comando repetitivo> ::= while <expressao> do <comando>\n"); 
    CasaToken(TOKEN_WHILE); 
    expressao(); 
    CasaToken(TOKEN_DO); 
    comando(); 
}

// <expressao> ::= <expressao simples> [<relacao> <expressao simples> ]
void expressao() {
    printf("<expressao> ::= <expressao simples> [<relacao> <expressao simples>]\n"); 
    expressao_simples(); 
    
    if (token_corrente.tipo == TOKEN_IGUAL || token_corrente.tipo == TOKEN_DIFERENTE ||
        token_corrente.tipo == TOKEN_MENOR || token_corrente.tipo == TOKEN_MENOR_IGUAL ||
        token_corrente.tipo == TOKEN_MAIOR || token_corrente.tipo == TOKEN_MAIOR_IGUAL) { 
        relacao(); 
        expressao_simples();
    }
}

// <relacao> ::= = | <> | < | <= | >= | >
void relacao() {
    printf("<relacao> ::= = | <> | < | <= | >= | >\n"); 
    switch (token_corrente.tipo) { 
        case TOKEN_IGUAL: CasaToken(TOKEN_IGUAL); break; 
        case TOKEN_DIFERENTE: CasaToken(TOKEN_DIFERENTE); break; 
        case TOKEN_MENOR: CasaToken(TOKEN_MENOR); break; 
        case TOKEN_MENOR_IGUAL: CasaToken(TOKEN_MENOR_IGUAL); break; 
        case TOKEN_MAIOR: CasaToken(TOKEN_MAIOR); break; 
        case TOKEN_MAIOR_IGUAL: CasaToken(TOKEN_MAIOR_IGUAL); break; 
        default:
            fprintf(stderr, "%d:token nao esperado [%s].\n", token_corrente.linha, token_corrente.lexema); 
            exit(EXIT_FAILURE); 
    }
}

// <expressao simples> ::= [+|-] <termo> {(+|-) <termo>}
void expressao_simples() {
    printf("<expressao simples> ::= [+|-] <termo> {(+|-) <termo>}\n"); 
    if (token_corrente.tipo == TOKEN_MAIS || token_corrente.tipo == TOKEN_MENOS) { 
        CasaToken(token_corrente.tipo); 
    }
    termo(); 
    
    while (token_corrente.tipo == TOKEN_MAIS || token_corrente.tipo == TOKEN_MENOS) { 
        CasaToken(token_corrente.tipo); 
        termo(); 
    }
}

// <termo> ::= <fator> {(*|/) <fator> }
void termo() {
    printf("<termo> ::= <fator> {(*|/) <fator>}\n");
    fator(); 
    
    while (token_corrente.tipo == TOKEN_VEZES || token_corrente.tipo == TOKEN_DIVISAO) { 
        CasaToken(token_corrente.tipo); 
        fator(); 
    }
}

// <fator> ::= <variavel> | <numero> | (<expressao>)
void fator() {
    printf("<fator> ::= <variavel> | <numero> | (<expressao>)\n"); 
    if (token_corrente.tipo == TOKEN_IDENTIFICADOR) { 
        variavel(); 
    } else if (token_corrente.tipo == TOKEN_NUMERO) { 
        CasaToken(TOKEN_NUMERO); 
    } else if (token_corrente.tipo == TOKEN_ABRE_PARENTESES) { 
        CasaToken(TOKEN_ABRE_PARENTESES); 
        expressao(); 
        CasaToken(TOKEN_FECHA_PARENTESES); 
    } else {
        fprintf(stderr, "%d:token nao esperado [%s].\n", token_corrente.linha, token_corrente.lexema); 
        exit(EXIT_FAILURE); 
    }
}

// <variavel> ::= <identificador>
void variavel() {
    printf("<variavel> ::= <identificador>\n"); 
    CasaToken(TOKEN_IDENTIFICADOR); 
}

// Inicializacao principal do processo sintatico
void executar_parser() {
    token_corrente = obter_proximo_token(); 
    programa(); 
    if (token_corrente.tipo != TOKEN_EOF) {
        fprintf(stderr, "%d:token nao esperado [%s] apos o fim do programa.\n", token_corrente.linha, token_corrente.lexema);
        exit(EXIT_FAILURE);
    }
    printf("\nCOMPILACAO SINTATICA CONCLUIDA COM SUCESSO!\n");
}