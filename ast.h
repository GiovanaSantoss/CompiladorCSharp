typedef enum {
    A_ROOT,
    A_USING,
    A_NAMESPACE,
    A_CLASS,
    A_METHOD,
    A_PARAM,
    A_VAR,
    A_BLOCK,
    A_IF,
    A_WHILE,
    A_FOR,
    A_RETURN,
    A_EMPTY,
    A_LIST,
    A_ID,
    A_INT,
    A_REAL,
    A_STRING,
    A_BOOL,
    A_BINARY,
    A_UNARY,
    A_MEMBER,
    A_CALL,
    A_INDEX,
    A_INVALID
} Kind;
typedef struct AST {
    Kind kind;
    Token tok;
    char type[32];
    struct AST *child, *last, *next;
} AST;
static AST *node(Kind k, Token t) {
    AST *n = calloc(1, sizeof *n);
    if (!n)
        exit(2);
    n->kind = k;
    n->tok = t;
    return n;
}
static void add(AST *n, AST *c) {
    if (!c)
        return;
    if (n->last)
        n->last->next = c;
    else
        n->child = c;
    n->last = c;
}
static const char *kindname(Kind k) {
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
static void printast(AST *n, int depth) {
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
static void freeast(AST *n) {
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
