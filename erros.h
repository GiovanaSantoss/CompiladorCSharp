/*
 * erros.h
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#ifndef ERROS_H
#define ERROS_H

#include "lexer.h"

typedef struct {
    Token token;
    int categoria;
    char mensagem[256];
} Erro;

extern int contErros[3];

void registrar(int categoria, Token t, const char *msg);
void imprimirErros(void);
void limparErros(void);

#endif /* ERROS_H */
