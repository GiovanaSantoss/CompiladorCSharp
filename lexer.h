/*
 * lexer.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

typedef enum { TK_PALAVRA, TK_IDENT, TK_NUMERO, TK_STRING, TK_OPERADOR, TK_DELIM, TK_ERRO, TK_EOF } TipoToken;   // categorias de token; TK_EOF marca o fim do arquivo

typedef struct {        // estrutura que representa um token completo
    TipoToken tipo;     // categoria do token
    char lexema[256];   // texto exato lido do código
    int linha;          // linha em que o token aparece
    int coluna;         // coluna em que o token começa
    const char *msg;    // mensagem de erro léxico (NULL se não houver)
} Token;

typedef struct {        // estado do lexer entre chamadas
    char *p;            // posição atual de leitura dentro de src
    int linha;          // linha atual
    char *iniLinha;     // início da linha atual (para calcular a coluna)
    int comentAberto;   // 1 se encontrou /* sem */ correspondente
    int comentLinha, comentColuna; // posição do /* não terminado
} Lexer;

void imprimeToken(Token t);      /* imprime uma linha da tabela de tokens */
Token proximoToken(Lexer *lx);   /* devolve o proximo token do codigo-fonte */

#endif /* LEXER_H */
