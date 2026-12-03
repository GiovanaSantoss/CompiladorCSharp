/*
 * erros.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <stdio.h>
#include <stdlib.h>

#include "erros.h"

static Erro *erros;
static size_t nErros, capErros;
int contErros[3]; /* quantidade de erros por categoria: 0 lexico, 1 sintatico, 2 semantico */
void registrar(int categoria, Token t, const char *msg) {
    if (nErros == capErros) {
        capErros = capErros ? capErros * 2 : 32;
        Erro *e = realloc(erros, capErros * sizeof *e);
        if (!e)
            exit(2);
        erros = e;
    }
    erros[nErros].token = t;
    erros[nErros].categoria = categoria;
    snprintf(erros[nErros++].mensagem, 256, "%s", msg);
    contErros[categoria]++;
}
void imprimirErros(void) {
    const char *cats[] = {"Lexico", "Sintatico", "Semantico"};
    puts("\nTabela de erros");
    printf("%-7s%-8s%-15s%-20s%s\n", "Linha", "Coluna", "Categoria", "Lexema", "Descricao");
    for (size_t i = 0; i < nErros; i++)
        printf("%-7d%-8d%-15s%-20s%s\n", erros[i].token.linha, erros[i].token.coluna,
               cats[erros[i].categoria], erros[i].token.lexema, erros[i].mensagem);
    if (!nErros)
        puts("Nenhum erro encontrado.");
    printf("\nErros lexicos: %d\nErros sintaticos: %d\nErros semanticos: %d\n", contErros[0], contErros[1],
           contErros[2]);
}

void limparErros(void) { /* zera a tabela de erros para analisar outro arquivo */
    free(erros);
    erros = NULL;
    nErros = capErros = 0;
    contErros[0] = contErros[1] = contErros[2] = 0;
}
