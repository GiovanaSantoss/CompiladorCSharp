/*
 * parser.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "erros.h"

typedef struct {
    Lexer lexer;
    Token atual;
    Token anterior;
    unsigned long passos;
    int errosLexicos;
    int errosSintaticos;
} Parser;

static void avancar(Parser *p) {
    p->anterior = p->atual;
    do {
        p->atual = proximoToken(&p->lexer);
        p->passos++;
        if (p->atual.tipo == TK_ERRO) {
            registrar(0, p->atual, p->atual.msg ? p->atual.msg : "Token invalido");
            p->errosLexicos++;
        }
    } while (p->atual.tipo == TK_ERRO);
}

static int conferir(Parser *p, const char *s) {
    return strcmp(p->atual.lexema, s) == 0;
}

static int aceitar(Parser *p, const char *s) {
    if (!conferir(p, s))
        return 0;
    avancar(p);
    return 1;
}

static void erroSintatico(Parser *p, const char *mensagem) {
    registrar(1, p->atual, mensagem);
    p->errosSintaticos++;
}

static int esperar(Parser *p, const char *s) {
    if (aceitar(p, s))
        return 1;
    char mensagem[160];
    Token t = p->anterior.lexema[0] ? p->anterior : p->atual; /* aponta para o fim do token anterior */
    if (p->anterior.lexema[0])
        t.coluna += (int)strlen(t.lexema);
    snprintf(mensagem, sizeof mensagem, "Esperado '%s' (encontrado '%.40s')", s,
             p->atual.lexema[0] ? p->atual.lexema : "fim do arquivo");
    registrar(1, t, mensagem);
    p->errosSintaticos++;
    return 0;
}

static int identificador(Parser *p) {
    if (p->atual.tipo == TK_IDENT) {
        avancar(p);
        return 1;
    }
    erroSintatico(p, "Esperado identificador");
    return 0;
}

static int tipo(Parser *p) {
    return conferir(p, "int") || conferir(p, "double") || conferir(p, "string") || conferir(p, "bool");
}

static int precedencia(Parser *p) {
    if (conferir(p, "=") || conferir(p, "+=") || conferir(p, "-=") || conferir(p, "*=") || conferir(p, "/="))
        return 1;
    if (conferir(p, "||"))
        return 2;
    if (conferir(p, "&&"))
        return 3;
    if (conferir(p, "|"))
        return 4;
    if (conferir(p, "&"))
        return 5;
    if (conferir(p, "==") || conferir(p, "!="))
        return 6;
    if (conferir(p, "<") || conferir(p, ">") || conferir(p, "<=") || conferir(p, ">="))
        return 7;
    if (conferir(p, "+") || conferir(p, "-"))
        return 8;
    if (conferir(p, "*") || conferir(p, "/") || conferir(p, "%"))
        return 9;
    return 0;
}

static AST *expressao(Parser *p);
static AST *comando(Parser *p);
static Token take(Parser *p) {
    Token t = p->atual;
    avancar(p);
    return t;
}
static Token nome(Parser *p) {
    Token t = p->atual;
    if (!identificador(p))
        t.lexema[0] = 0;
    return t;
}
static void lerTipo(Parser *p, char *out) {
    Token t = take(p);
    snprintf(out, 32, "%.20s", t.lexema);
    while (aceitar(p, "[")) {
        esperar(p, "]");
        if (strlen(out) < 29)
            strcat(out, "[]");
    }
}
static AST *unario(Parser *p) {
    Token t = p->atual;
    AST *n;
    if (conferir(p, "!") || conferir(p, "-") || conferir(p, "+") || conferir(p, "++") || conferir(p, "--")) {
        n = node(A_UNARY, take(p));
        add(n, unario(p));
        return n;
    }
    if (aceitar(p, "(")) {
        n = expressao(p);
        esperar(p, ")");
    } else if (t.tipo == TK_IDENT || t.tipo == TK_NUMERO || t.tipo == TK_STRING || conferir(p, "true") ||
               conferir(p, "false")) {
        n = node(t.tipo == TK_IDENT    ? A_ID
                 : t.tipo == TK_NUMERO ? (strchr(t.lexema, '.') ? A_REAL : A_INT)
                 : t.tipo == TK_STRING ? A_STRING
                                       : A_BOOL,
                 take(p));
    } else {
        erroSintatico(p, "Esperada expressao");
        return node(A_INVALID, t);
    }
    for (;;) {
        t = p->atual;
        AST *m;
        if (aceitar(p, ".")) {
            m = node(A_MEMBER, nome(p));
            add(m, n);
        } else if (aceitar(p, "(")) {
            if (n->tok.lexema[0])
                snprintf(t.lexema, sizeof t.lexema, "%s", n->tok.lexema);
            m = node(A_CALL, t);
            add(m, n);
            if (!conferir(p, ")")) {
                do {
                    add(m, expressao(p));
                } while (aceitar(p, ","));
            }
            esperar(p, ")");
        } else if (aceitar(p, "[")) {
            m = node(A_INDEX, t);
            add(m, n);
            add(m, expressao(p));
            esperar(p, "]");
        } else if (conferir(p, "++") || conferir(p, "--")) {
            m = node(A_UNARY, take(p));
            add(m, n);
            return m;
        } else
            break;
        n = m;
    }
    return n;
}
static AST *nivel(Parser *p, int min) {
    AST *n = unario(p);
    int v;
    while ((v = precedencia(p)) >= min) {
        AST *m = node(A_BINARY, take(p));
        add(m, n);
        add(m, nivel(p, v + (v != 1)));
        n = m;
    }
    return n;
}
static AST *expressao(Parser *p) {
    return nivel(p, 1);
}
static AST *declaradores(Parser *p, Token t, const char *type) {
    AST *n = node(A_LIST, (Token){0});
    do {
        AST *v = node(A_VAR, t);
        snprintf(v->type, 32, "%s", type);
        if (aceitar(p, "="))
            add(v, expressao(p));
        add(n, v);
        if (!aceitar(p, ","))
            break;
        t = nome(p);
    } while (1);
    esperar(p, ";");
    return n;
}
static AST *declaracao(Parser *p) {
    char type[32];
    lerTipo(p, type);
    Token t = nome(p);
    return declaradores(p, t, type);
}
static AST *bloco(Parser *p) {
    AST *n = node(A_BLOCK, p->atual);
    if (!esperar(p, "{"))
        return n;
    while (p->atual.tipo != TK_EOF && !conferir(p, "}")) {
        unsigned long antes = p->passos;
        add(n, comando(p));
        if (antes == p->passos)
            avancar(p);
    }
    esperar(p, "}");
    return n;
}
static AST *condicao(Parser *p) {
    esperar(p, "(");
    AST *n = expressao(p);
    esperar(p, ")");
    return n;
}
static AST *listaexp(Parser *p, const char *fim) {
    AST *n = node(A_LIST, (Token){0});
    if (!conferir(p, fim)) {
        do {
            add(n, expressao(p));
        } while (aceitar(p, ","));
    }
    return n;
}
static AST *comando(Parser *p) {
    Token t = p->atual;
    AST *n;
    if (conferir(p, "{"))
        return bloco(p);
    if (aceitar(p, ";"))
        return node(A_EMPTY, t);
    if (tipo(p))
        return declaracao(p);
    if (aceitar(p, "if")) {
        n = node(A_IF, t);
        add(n, condicao(p));
        add(n, comando(p));
        if (aceitar(p, "else"))
            add(n, comando(p));
        return n;
    }
    if (aceitar(p, "while")) {
        n = node(A_WHILE, t);
        add(n, condicao(p));
        add(n, comando(p));
        return n;
    }
    if (aceitar(p, "for")) {
        n = node(A_FOR, t);
        esperar(p, "(");
        if (tipo(p))
            add(n, declaracao(p));
        else {
            add(n, listaexp(p, ";"));
            esperar(p, ";");
        }
        add(n, conferir(p, ";") ? node(A_EMPTY, p->atual) : expressao(p));
        esperar(p, ";");
        add(n, listaexp(p, ")"));
        esperar(p, ")");
        add(n, comando(p));
        return n;
    }
    if (aceitar(p, "return")) {
        n = node(A_RETURN, t);
        if (!conferir(p, ";"))
            add(n, expressao(p));
        esperar(p, ";");
        return n;
    }
    if (t.tipo == TK_IDENT || conferir(p, "++") || conferir(p, "--")) {
        n = expressao(p);
        esperar(p, ";");
        return n;
    }
    erroSintatico(p, "Esperado comando");
    if (t.tipo != TK_EOF && !conferir(p, "}"))
        avancar(p);
    return node(A_INVALID, t);
}
static void modificadores(Parser *p) {
    while (aceitar(p, "public") || aceitar(p, "private") || aceitar(p, "static")) {
    }
}
static AST *membro(Parser *p) {
    modificadores(p);
    if (!tipo(p) && !conferir(p, "void")) {
        erroSintatico(p, "Esperado tipo de membro");
        return node(A_INVALID, p->atual);
    }
    char type[32];
    lerTipo(p, type);
    Token t = nome(p);
    if (aceitar(p, "(")) {
        AST *n = node(A_METHOD, t);
        strcpy(n->type, type);
        if (!conferir(p, ")")) {
            do {
                char pt[32] = "?";
                if (tipo(p))
                    lerTipo(p, pt);
                else
                    erroSintatico(p, "Esperado tipo de parametro");
                AST *a = node(A_PARAM, nome(p));
                strcpy(a->type, pt);
                add(n, a);
            } while (aceitar(p, ","));
        }
        esperar(p, ")");
        add(n, bloco(p));
        return n;
    }
    if (!strcmp(type, "void"))
        erroSintatico(p, "Campo nao pode ter tipo void");
    return declaradores(p, t, type);
}
static AST *classe(Parser *p) {
    modificadores(p);
    if (!esperar(p, "class"))
        return node(A_INVALID, p->atual);
    AST *n = node(A_CLASS, nome(p));
    if (!esperar(p, "{"))
        return n;
    while (p->atual.tipo != TK_EOF && !conferir(p, "}")) {
        unsigned long antes = p->passos;
        add(n, membro(p));
        if (antes == p->passos)
            avancar(p);
    }
    esperar(p, "}");
    return n;
}
static Token qualificado(Parser *p) {
    Token t = nome(p);
    while (aceitar(p, ".")) {
        Token q = nome(p);
        size_t len = strlen(t.lexema);
        snprintf(t.lexema + len, sizeof t.lexema - len, ".%s", q.lexema);
    }
    return t;
}
static void unidade(Parser *p, AST *n) {
    while (aceitar(p, "using")) {
        add(n, node(A_USING, qualificado(p)));
        esperar(p, ";");
    }
    while (p->atual.tipo != TK_EOF && !conferir(p, "}")) {
        unsigned long antes = p->passos;
        if (aceitar(p, "namespace")) {
            AST *m = node(A_NAMESPACE, qualificado(p));
            add(n, m);
            if (esperar(p, "{")) {
                unidade(p, m);
                esperar(p, "}");
            }
        } else
            add(n, classe(p));
        if (antes == p->passos)
            avancar(p);
    }
}
AST *analisarSintaxe(char *src) {
    Parser p = {0};
    p.lexer = (Lexer){src, 1, src, 0, 0, 0};
    AST *n = node(A_ROOT, (Token){0});
    avancar(&p);
    unidade(&p, n);
    while (p.atual.tipo != TK_EOF) {
        erroSintatico(&p, "Token inesperado fora da classe");
        avancar(&p);
        unidade(&p, n);
    }
    return n;
}
