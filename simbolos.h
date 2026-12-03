/*
 * simbolos.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef SIMBOLOS_H
#define SIMBOLOS_H

#include "ast.h"

typedef struct Scope {
    struct Scope *parent, *next;
    char nome[512];
} Scope;
typedef struct Symbol {
    AST *decl;
    Scope *scope;
    struct Symbol *next;
    struct Symbol *proxHash;
} Symbol;
#define TAM_HASH 211

Scope *novoEscopo(Scope *parent, const char *nome);
Symbol *local(Scope *s, const char *nome);
Symbol *buscar(Scope *s, const char *nome);
void inserir(Scope *s, AST *n, int validar);
void imprimirSimbolos(void);
void liberarSimbolos(void);

#endif /* SIMBOLOS_H */
