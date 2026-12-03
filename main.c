/*
 * main.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <stdio.h>   // printf, fopen, fread, fseek, ftell, rewind
#include <stdlib.h>  // malloc, free, atoi
#include <string.h>  // strcspn

#include "lexer.h"
#include "ast.h"
#include "erros.h"
#include "parser.h"
#include "simbolos.h"
#include "semantic.h"

static int compilarArquivo(const char *caminho) {               // roda as tres etapas sobre um arquivo
    FILE *arq = fopen(caminho, "r");                             // abre o arquivo para leitura
    if (arq == NULL) {                                           // falhou ao abrir
        printf("Erro ao abrir o arquivo: %s\n", caminho);        // mensagem de erro
        return 1;                                                // encerra com erro
    }

    printf("\n==================== %s ====================\n", caminho);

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
    liberarSimbolos();                                           // limpa as tabelas para o proximo arquivo
    limparErros();
    freeast(raiz);
    free(src);                                                   // libera a memória do conteúdo lido
    return resultado;
}

static const char *testes[] = {                                  // casos de teste mostrados no menu
    "testes/correto.cs",
    "testes/erros_lexicos_sintaticos.cs",
    "testes/erros_semanticos.cs",
    "testes/funcoes_escopos.cs",
};
#define N_TESTES (int)(sizeof testes / sizeof testes[0])

static void menu(void) {                                         // menu interativo quando nao ha argumentos
    char linha[512];
    for (;;) {
        printf("\n===== Compilador C# =====\n");
        for (int i = 0; i < N_TESTES; i++) printf("%d - %s\n", i + 1, testes[i]);
        printf("%d - Rodar todos\n", N_TESTES + 1);
        printf("%d - Digitar o caminho de outro arquivo\n", N_TESTES + 2);
        printf("0 - Sair\nOpcao: ");
        fflush(stdout);                                          // garante que o menu aparece antes da leitura
        if (!fgets(linha, sizeof linha, stdin)) return;          // fim da entrada: encerra
        int op = atoi(linha);
        if (op == 0) return;
        if (op >= 1 && op <= N_TESTES) compilarArquivo(testes[op - 1]);
        else if (op == N_TESTES + 1) for (int i = 0; i < N_TESTES; i++) compilarArquivo(testes[i]);
        else if (op == N_TESTES + 2) {
            printf("Caminho do arquivo .cs: ");
            fflush(stdout);
            if (!fgets(linha, sizeof linha, stdin)) return;
            linha[strcspn(linha, "\r\n")] = '\0';             // remove a quebra de linha digitada
            compilarArquivo(linha);
        } else printf("Opcao invalida.\n");
        fflush(stdout);
    }
}

int main(int argc, char *argv[]) {                               // ponto de entrada do programa
    if (argc < 2) {                                              // sem argumentos: abre o menu
        menu();
        return 0;
    }
    int resultado = 0;
    for (int i = 1; i < argc; i++)                               // um ou mais arquivos passados como argumento
        resultado |= compilarArquivo(argv[i]);
    return resultado;                                            // 1 se algum arquivo teve erros
}
