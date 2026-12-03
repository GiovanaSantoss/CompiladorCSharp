/*
 * ast.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <stdio.h>
#include <stdlib.h>

#include "ast.h"

AST *node(Kind k, Token t) {
    AST *n = calloc(1, sizeof *n);
    if (!n)
        exit(2);
    n->kind = k;
    n->tok = t;
    return n;
}
void add(AST *n, AST *c) {
    if (!c)
        return;
    if (n->last)
        n->last->next = c;
    else
        n->child = c;
    n->last = c;
}
const char *kindname(Kind k) {
    static const char *names[] = {"Programa",
                                  "Using",
                                  "Namespace",
                                  "Classe",
                                  "Metodo",
                                  "Parametro",
                                  "Variavel",
                                  "Bloco",
                                  "If",
                                  "While",
                                  "For",
                                  "Return",
                                  "Vazio",
                                  "Lista",
                                  "Identificador",
                                  "Inteiro",
                                  "Real",
                                  "String",
                                  "Booleano",
                                  "Operador binario",
                                  "Operador unario",
                                  "Membro",
                                  "Chamada",
                                  "Indice",
                                  "Invalido"};
    return names[k];
}
void printast(AST *n, int depth) {
    if (!n)
        return;
    printf("%*s%s", depth * 2, "", kindname(n->kind));
    if (n->tok.lexema[0])
        printf(": %s", n->tok.lexema);
    if (n->type[0])
        printf(" [%s]", n->type);
    puts("");
    for (AST *c = n->child; c; c = c->next)
        printast(c, depth + 1);
}
void freeast(AST *n) {
    if (!n)
        return;
    AST *c = n->child;
    while (c) {
        AST *next = c->next;
        freeast(c);
        c = next;
    }
    free(n);
}
