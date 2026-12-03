/*
 * semantic.c
 * Compilador C# - Compiladores 2026
 * Alunos: Arthur Faria Fantoni, Arthur Santos Rodrigues,
 *         Giovana Gonzaga dos Santos, Sofia Laila Silva Reis
 */
#include <string.h>

#include "semantic.h"
#include "simbolos.h"
#include "erros.h"

static int eq(const char *a, const char *b) {
    return !strcmp(a, b);
}
static int compat(const char *a, const char *b) {
    return eq(a, "?") || eq(b, "?") || eq(a, b) || (eq(a, "double") && eq(b, "int"));
}
static int numerico(const char *a) {
    return eq(a, "?") || eq(a, "int") || eq(a, "double");
}
static void semerro(AST *n, const char *msg, int validar) {
    if (validar)
        registrar(2, n->tok, msg);
}
static int atribuivel(AST *n) {
    return n && (n->kind == A_ID || n->kind == A_INDEX);
}
static const char *inferir(AST *n, Scope *s, int v) {
    if (!n)
        return "?";
    AST *a = n->child, *b = a ? a->next : NULL;
    const char *x, *y, *op = n->tok.lexema;
    Symbol *sym;
    switch (n->kind) {
    case A_INT:
        return "int";
    case A_REAL:
        return "double";
    case A_STRING:
        return "string";
    case A_BOOL:
        return "bool";
    case A_ID:
        sym = buscar(s, op);
        if (!sym) {
            semerro(n, "Identificador nao declarado", v);
            return "?";
        }
        if (sym->decl->kind != A_VAR && sym->decl->kind != A_PARAM) {
            semerro(n, "Identificador nao representa variavel", v);
            return "?";
        }
        return sym->decl->type;
    case A_CALL:
        if (a && a->kind == A_MEMBER && a->child && a->child->kind == A_ID &&
            eq(a->child->tok.lexema, "Console") && eq(a->tok.lexema, "WriteLine")) {
            for (AST *arg = b; arg; arg = arg->next)
                inferir(arg, s, v);
            return "void";
        }
        if (a && a->kind == A_ID && (sym = buscar(s, a->tok.lexema)) && sym->decl->kind == A_METHOD) {
            AST *param = sym->decl->child, *arg = b;
            while (arg) {
                x = inferir(arg, s, v);
                if (param && param->kind == A_PARAM) {
                    if (!compat(param->type, x))
                        semerro(arg, "Tipo de argumento incompativel", v);
                    param = param->next;
                } else
                    semerro(arg, "Argumento excedente", v);
                arg = arg->next;
            }
            if (param && param->kind == A_PARAM)
                semerro(n, "Argumentos insuficientes", v);
            return sym->decl->type;
        }
        semerro(n, "Metodo nao declarado ou chamada nao suportada", v);
        for (AST *arg = b; arg; arg = arg->next)
            inferir(arg, s, v);
        return "?";
    case A_MEMBER:
        semerro(n, "Acesso a membro nao suportado", v);
        return "?";
    case A_INDEX:
        x = inferir(a, s, v);
        y = inferir(b, s, v);
        if (!compat(y, "int"))
            semerro(n, "Indice deve ser int", v);
        if (eq(x, "int[]"))
            return "int";
        if (eq(x, "bool[]"))
            return "bool";
        if (eq(x, "string[]"))
            return "string";
        if (!eq(x, "?"))
            semerro(n, "Expressao nao e vetor suportado", v);
        return "?";
    case A_UNARY:
        x = inferir(a, s, v);
        if (eq(op, "!")) {
            if (!compat(x, "bool"))
                semerro(n, "Operador ! exige bool", v);
            return "bool";
        }
        if (!numerico(x))
            semerro(n, "Operador unario exige numero", v);
        if ((eq(op, "++") || eq(op, "--")) && !atribuivel(a))
            semerro(n, "Operando nao atribuivel", v);
        return eq(x, "double") ? "double" : "int";
    case A_BINARY:
        x = inferir(a, s, v);
        y = inferir(b, s, v);
        if (eq(op, "=") || eq(op, "+=") || eq(op, "-=") || eq(op, "*=") || eq(op, "/=")) {
            if (!atribuivel(a))
                semerro(n, "Destino de atribuicao invalido", v);
            if (!compat(x, y))
                semerro(n, "Tipos incompativeis na atribuicao", v);
            if (!eq(op, "=") && !(eq(op, "+=") && eq(x, "string")) && (!numerico(x) || !numerico(y)))
                semerro(n, "Operador composto exige numero", v);
            return x;
        }
        if (eq(op, "&&") || eq(op, "||")) {
            if (!compat(x, "bool") || !compat(y, "bool"))
                semerro(n, "Operador logico exige bool", v);
            return "bool";
        }
        if (eq(op, "==") || eq(op, "!=")) {
            if (!(compat(x, y) || compat(y, x) || (numerico(x) && numerico(y))) || eq(x, "void") ||
                eq(y, "void"))
                semerro(n, "Tipos incompativeis na comparacao", v);
            return "bool";
        }
        if (eq(op, "<") || eq(op, ">") || eq(op, "<=") || eq(op, ">=")) {
            if (!numerico(x) || !numerico(y))
                semerro(n, "Comparacao exige numero", v);
            return "bool";
        }
        if (eq(op, "+") && (eq(x, "string") || eq(y, "string")) && !eq(x, "void") && !eq(y, "void"))
            return "string";
        if ((eq(op, "&") || eq(op, "|")) && eq(x, "bool") && eq(y, "bool"))
            return "bool";
        if (!numerico(x) || !numerico(y))
            semerro(n, "Operador aritmetico exige numero", v);
        return (eq(x, "double") || eq(y, "double")) ? "double" : "int";
    default:
        return "?";
    }
}
static void visitar(AST *n, Scope *s, const char *ret, int v);
static void filhos(AST *n, Scope *s, const char *ret, int v) {
    for (AST *c = n->child; c; c = c->next)
        visitar(c, s, ret, v);
}
static void condSem(AST *n, Scope *s, int v) {
    if (n && n->kind != A_EMPTY && !compat(inferir(n, s, v), "bool"))
        semerro(n, "Condicao deve ser bool", v);
}
static void visitar(AST *n, Scope *s, const char *ret, int v) {
    if (!n)
        return;
    AST *a = n->child;
    switch (n->kind) {
    case A_ROOT:
        filhos(n, s, ret, v);
        break;
    case A_NAMESPACE:
        inserir(s, n, v);
        filhos(n, novoEscopo(s, n->tok.lexema), ret, v);
        break;
    case A_CLASS: {
        inserir(s, n, v);
        Scope *c = novoEscopo(s, n->tok.lexema);
        for (AST *m = a; m; m = m->next) {
            if (m->kind == A_METHOD)
                inserir(c, m, v);
            else if (m->kind == A_LIST)
                for (AST *f = m->child; f; f = f->next)
                    if (f->kind == A_VAR)
                        inserir(c, f, v);
        }
        for (AST *m = a; m; m = m->next) {
            if (m->kind == A_LIST) {
                for (AST *f = m->child; f; f = f->next)
                    if (f->child && !compat(f->type, inferir(f->child, c, v)))
                        semerro(f, "Tipo incompativel na inicializacao", v);
            } else
                visitar(m, c, ret, v);
        }
        break;
    }
    case A_METHOD: {
        Scope *m = novoEscopo(s, n->tok.lexema);
        for (AST *c = a; c; c = c->next) {
            if (c->kind == A_BLOCK)
                filhos(c, m, n->type, v);
            else
                visitar(c, m, n->type, v);
        }
        break;
    }
    case A_PARAM:
        inserir(s, n, v);
        break;
    case A_VAR:
        inserir(s, n, v);
        if (a && !compat(n->type, inferir(a, s, v)))
            semerro(n, "Tipo incompativel na inicializacao", v);
        break;
    case A_BLOCK:
        filhos(n, novoEscopo(s, "bloco"), ret, v);
        break;
    case A_LIST:
        filhos(n, s, ret, v);
        break;
    case A_IF:
    case A_WHILE:
        condSem(a, s, v);
        for (AST *c = a ? a->next : NULL; c; c = c->next)
            visitar(c, novoEscopo(s, "controle"), ret, v);
        break;
    case A_FOR: {
        Scope *f = novoEscopo(s, "for");
        if (a) {
            visitar(a, f, ret, v);
            a = a->next;
        }
        if (a) {
            condSem(a, f, v);
            a = a->next;
        }
        if (a) {
            visitar(a, f, ret, v);
            a = a->next;
        }
        if (a)
            visitar(a, f, ret, v);
        break;
    }
    case A_RETURN:
        if (!compat(ret, a ? inferir(a, s, v) : "void"))
            semerro(n, "Tipo de retorno incompativel", v);
        break;
    case A_USING:
    case A_EMPTY:
    case A_INVALID:
        break;
    default:
        inferir(n, s, v);
        break;
    }
}
void analisarSemantica(AST *n, int validar) {
    visitar(n, novoEscopo(NULL, "global"), "void", validar);
}
