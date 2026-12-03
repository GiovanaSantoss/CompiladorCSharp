/*
 * main.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <stdio.h>   // printf, fopen, fread, fseek, ftell, rewind
#include <stdlib.h>  // malloc, free

#include "lexer.h"
#include "ast.h"
#include "erros.h"
#include "parser.h"
#include "simbolos.h"
#include "semantic.h"

int main(int argc, char *argv[]) {                               // ponto de entrada do programa
    if (argc != 2) {                                             // exige exatamente um argumento
        printf("Uso: %s arquivo.cs\n", argv[0]);                 // mostra como usar
        return 1;                                                // encerra com erro
    }

    FILE *arq = fopen(argv[1], "r");                             // abre o arquivo para leitura
    if (arq == NULL) {                                           // falhou ao abrir
        printf("Erro ao abrir o arquivo.\n");                    // mensagem de erro
        return 1;                                                // encerra com erro
    }

    fseek(arq, 0, SEEK_END);                                     // move o cursor para o fim
    long tam = ftell(arq);                                       // lê a posição do cursor: o tamanho em bytes
    rewind(arq);                                                 // volta o cursor para o início

    char *src = malloc(tam + 1);                                 // reserva memória para o conteúdo e o '\0'
    size_t lidos = fread(src, 1, tam, arq);                      // lê os bytes do arquivo para src
    src[lidos] = '\0';                                           // coloca o terminador de string no fim
    fclose(arq);                                                 // fecha o arquivo, já não é mais necessário

    Lexer lx = {src, 1, src, 0, 0, 0};                                         // inicia o lexer apontando para src, na linha 1

    printf("tabela de tokens\n");                              // título da tabela
    printf("%-13s%-17s%-7s%s\n", "lexema", "token", "linha", "coluna");   // cabeçalho das colunas

    for (;;) {                                                   // repete até encontrar o fim do arquivo
        Token t = proximoToken(&lx);                             // pede o próximo token ao lexer
        if (t.tipo == TK_EOF) break;                             // se chegou ao fim, sai do laço
        imprimeToken(t);                                         // imprime o token na tabela
    }

    AST *raiz = analisarSintaxe(src);
    int validar = !contErros[0] && !contErros[1];
    analisarSemantica(raiz, validar);
    puts("\nAST - Arvore Sintatica Abstrata");
    printast(raiz, 0);
    imprimirSimbolos();
    if (!validar) puts("Tabela parcial; verificacao semantica desativada por erros lexicos ou sintaticos.");
    imprimirErros();
    int resultado = contErros[0] || contErros[1] || contErros[2];
    liberarSimbolos();
    freeast(raiz);
    free(src);                                                   // libera a memória do conteúdo lido
    return resultado;
}
