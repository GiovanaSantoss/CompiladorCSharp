/*
 * semantic.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

/* percorre a AST, preenche a tabela de simbolos e registra erros semanticos */
void analisarSemantica(AST *n, int validar);

#endif /* SEMANTIC_H */
