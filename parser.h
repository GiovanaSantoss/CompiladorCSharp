/*
 * parser.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef PARSER_H
#define PARSER_H

#include "ast.h"

/* analisa o codigo-fonte e devolve a raiz da AST */
AST *analisarSintaxe(char *src);

#endif /* PARSER_H */
