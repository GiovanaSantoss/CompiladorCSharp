/*
 * ast.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef AST_H
#define AST_H

#include "lexer.h"

typedef enum {
    A_ROOT,
    A_USING,
    A_NAMESPACE,
    A_CLASS,
    A_METHOD,
    A_PARAM,
    A_VAR,
    A_BLOCK,
    A_IF,
    A_WHILE,
    A_FOR,
    A_RETURN,
    A_EMPTY,
    A_LIST,
    A_ID,
    A_INT,
    A_REAL,
    A_STRING,
    A_BOOL,
    A_BINARY,
    A_UNARY,
    A_MEMBER,
    A_CALL,
    A_INDEX,
    A_INVALID
} Kind;
typedef struct AST {
    Kind kind;
    Token tok;
    char type[32];
    struct AST *child, *last, *next;
} AST;

AST *node(Kind k, Token t);
void add(AST *n, AST *c);
const char *kindname(Kind k);
void printast(AST *n, int depth);
void freeast(AST *n);

#endif /* AST_H */
