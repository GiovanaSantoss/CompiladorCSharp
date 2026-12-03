/*
 * main.c
 *
 *  Created on: 3 de nov. de 2026
 *      Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *              Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <ctype.h>   // isspace, isalpha, isalnum, isdigit
#include <stdio.h>   // printf, fopen, fread, fseek, ftell, rewind, snprintf
#include <stdlib.h>  // malloc, free
#include <string.h>  // strcmp, strchr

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

static const char *nomesTipo[] = {"PALAVRA_CHAVE", "IDENTIFICADOR", "NUMERO", "STRING", "OPERADOR", "DELIMITADOR", "ERRO", "FIM"};   // nomes legíveis, na mesma ordem do enum

static const char *palavrasChave[] = {"class", "static", "void", "int", "double", "string", "bool", "if", "else", "while", "for", "return", "public", "private", "using", "namespace", "true", "false", NULL};   // palavras reservadas, terminadas em NULL

static const char *operadores2[] = {"==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "->", NULL};   // operadores de dois caracteres, terminados em NULL

static void imprimeToken(Token t) {                              // recebe um token e imprime uma linha da tabela
    printf("%-13s%-17s%-7d%d\n", t.lexema, nomesTipo[t.tipo], t.linha, t.coluna);   // formata lexema, tipo, linha e coluna
}

static int ehPalavraChave(const char *s) {                       // verifica se o texto é palavra reservada
    for (int i = 0; palavrasChave[i]; i++)                       // percorre a lista até o NULL
        if (strcmp(s, palavrasChave[i]) == 0) return 1;          // achou igual: é palavra reservada
    return 0;                                                    // não achou: não é palavra reservada
}

static int ehOperador2(const char *s) {                          // verifica se o texto é operador de dois caracteres
    for (int i = 0; operadores2[i]; i++)                         // percorre a lista até o NULL
        if (strcmp(s, operadores2[i]) == 0) return 1;            // achou igual: é operador de dois caracteres
    return 0;                                                    // não achou
}

static void pulaEspacos(Lexer *lx) {                             // descarta espaços, quebras de linha e comentários
    char *p = lx->p;                                             // cópia local da posição atual
    for (;;) {                                                   // repete até não haver mais nada a pular
        if (*p == '\n') {                                        // quebra de linha
            lx->linha++;                                         // incrementa o contador de linhas
            p++;                                                 // avança o ponteiro
            lx->iniLinha = p;                                    // nova linha começa aqui
        }
        else if (isspace((unsigned char)*p)) {                   // espaço, tab ou similar
            p++;                                                 // ignora e avança
        }
        else if (p[0] == '/' && p[1] == '/') {                   // comentário de linha
            while (*p && *p != '\n') p++;                        // avança até o fim da linha
        }
        else if (p[0] == '/' && p[1] == '*') {                   // comentário de bloco
            int lin = lx->linha, col = (int)(p - lx->iniLinha) + 1;   // posição do /*
            p += 2;                                              // pula o /*
            while (*p && !(p[0] == '*' && p[1] == '/')) {        // enquanto não achar */ nem o fim do texto
                if (*p == '\n') { lx->linha++; lx->iniLinha = p + 1; }   // conta linhas dentro do comentário
                p++;                                             // avança
            }
            if (*p) p += 2;                                      // pula o */ final, se existir
            else { lx->comentAberto = 1; lx->comentLinha = lin; lx->comentColuna = col; }   // erro: comentário não terminado
        }
        else {                                                   // não é nada que deva ser pulado
            break;                                               // sai do laço
        }
    }
    lx->p = p;                                                   // salva a nova posição no lexer
}

static void copiaLexema(Token *t, const char *ini, const char *fim) {   // copia o trecho [ini, fim) para o lexema do token
    snprintf(t->lexema, sizeof t->lexema, "%.*s", (int)(fim - ini), ini);   // calcula o tamanho e copia, respeitando o limite do buffer
}

static Token proximoToken(Lexer *lx) {                           // devolve o próximo token do código
    Token t;                                                     // token que será preenchido e devolvido
    pulaEspacos(lx);                                             // descarta o que não é token antes de começar

    t.msg = NULL;                                                // sem erro, por padrão
    if (lx->comentAberto) {                                      // comentário de bloco não terminado
        lx->comentAberto = 0;
        t.tipo = TK_ERRO; t.linha = lx->comentLinha; t.coluna = lx->comentColuna;
        snprintf(t.lexema, sizeof t.lexema, "/*");
        t.msg = "Comentario de bloco nao terminado";
        return t;
    }
    t.linha = lx->linha;                                         // registra a linha em que o token começa
    t.coluna = (int)(lx->p - lx->iniLinha) + 1;                  // coluna = distância até o início da linha
    char *ini = lx->p;                                           // guarda o início do lexema
    char *p = lx->p;                                             // ponteiro local que vai avançar pelo lexema

    if (*p == '\0') {                                            // chegou ao fim do texto
        t.tipo = TK_EOF;                                         // sinaliza fim de arquivo
        t.lexema[0] = '\0';                                      // lexema vazio
        return t;                                                // devolve e encerra
    }

    if (isalpha((unsigned char)*p) || *p == '_') {               // começa com letra ou _: identificador ou palavra-chave
        while (isalnum((unsigned char)*p) || *p == '_') p++;     // avança enquanto houver letras, dígitos ou _
        copiaLexema(&t, ini, p);                                 // copia o trecho lido para o lexema
        t.tipo = ehPalavraChave(t.lexema) ? TK_PALAVRA : TK_IDENT;   // classifica conforme a lista de palavras reservadas
    }
    else if (isdigit((unsigned char)*p)) {                       // começa com dígito: número inteiro
        while (isdigit((unsigned char)*p)) p++;                  // avança enquanto houver dígitos
        if (*p == '.' && isdigit((unsigned char)p[1])) {         // parte fracionária: literal real (double)
            p++;
            while (isdigit((unsigned char)*p)) p++;
        }
        copiaLexema(&t, ini, p);                                 // copia o número para o lexema
        t.tipo = TK_NUMERO;                                      // define o tipo
    }
    else if (*p == '"') {                                        // começa com aspas: string
        p++;                                                     // pula a aspas de abertura
        while (*p && *p != '"' && *p != '\n') p++;               // avança até aspas, quebra de linha ou fim do texto
        copiaLexema(&t, ini, p);                                 // copia a string lida
        if (*p == '"') {                                         // aspas de fechamento encontrada
            p++;
            copiaLexema(&t, ini, p);                             // copia a string com as aspas
            t.tipo = TK_STRING;                                  // define o tipo
        } else {                                                 // chegou ao fim da linha sem fechar
            t.tipo = TK_ERRO;
            t.msg = "String nao terminada";
        }
    }
    else if (strchr("(){}[];,.:", *p)) {                         // delimitador de um caractere
        p++;                                                     // avança um caractere
        copiaLexema(&t, ini, p);                                 // copia o delimitador
        t.tipo = TK_DELIM;                                       // define o tipo
    }
    else if (strchr("+-*/%=<>!&|", *p)) {                        // início de operador
        snprintf(t.lexema, sizeof t.lexema, "%.2s", p);          // pega até dois caracteres a partir de p
        if (ehOperador2(t.lexema)) {                             // se o par for operador válido
            p += 2;                                              // consome os dois caracteres
        }
        else {                                                   // senão, é operador de um caractere
            t.lexema[1] = '\0';                                  // mantém só o primeiro caractere
            p++;                                                 // consome um caractere
        }
        t.tipo = TK_OPERADOR;                                    // define o tipo
    }
    else {                                                       // qualquer outro caractere não reconhecido
        p++;                                                     // avança para não travar o laço
        copiaLexema(&t, ini, p);                                 // guarda o caractere estranho como lexema
        t.tipo = TK_ERRO;                                        // marca como erro
        t.msg = "Caractere invalido";
    }

    lx->p = p;                                                   // salva a nova posição no lexer
    return t;                                                    // devolve o token
}

#include "ast.h"
#include "erros.h"
#include "parser.h"
#include "simbolos.h"
#include "semantico.h"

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
