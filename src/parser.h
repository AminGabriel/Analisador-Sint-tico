#ifndef PARSER_H
#define PARSER_H

void executar_parser();

// Prototipos dos procedimentos nao terminais
void programa();
void bloco();
void parte_declaracoes_variaveis();
void declaracao_variaveis();
void lista_identificadores();
void tipo();
void comando_composto();
void comando();
void atribuicao();
void comando_condicional();
void comando_repetitivo();
void expressao();
void relacao();
void expressao_simples();
void termo();
void fator();
void variavel();

#endif