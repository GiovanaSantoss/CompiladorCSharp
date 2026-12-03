typedef struct Scope {
    struct Scope *parent, *next;
    char nome[512];
} Scope;
typedef struct Symbol {
    AST *decl;
    Scope *scope;
    struct Symbol *next;
    struct Symbol *proxHash;
} Symbol;
#define TAM_HASH 211
static Scope *scopes;
static Symbol *symbols, *tail;
static unsigned scopeid;
static Symbol *tabelaHash[TAM_HASH]; /* tabela hash com encadeamento: chave = (escopo, nome) */
static unsigned hashSimbolo(const Scope *s, const char *nome) {
    unsigned long h = 5381;
    for (; *nome; nome++)
        h = h * 33 + (unsigned char)*nome;
    h ^= (unsigned long)(size_t)s;
    return (unsigned)(h % TAM_HASH);
}
static Scope *novoEscopo(Scope *parent, const char *nome) {
    Scope *s = calloc(1, sizeof *s);
    if (!s)
        exit(2);
    s->parent = parent;
    s->next = scopes;
    scopes = s;
    if (parent)
        snprintf(s->nome, sizeof s->nome, "%.340s/%.140s#%u", parent->nome, nome, ++scopeid);
    else
        snprintf(s->nome, sizeof s->nome, "%s", nome);
    return s;
}
static Symbol *local(Scope *s, const char *nome) {
    for (Symbol *a = tabelaHash[hashSimbolo(s, nome)]; a; a = a->proxHash)
        if (a->scope == s && !strcmp(a->decl->tok.lexema, nome))
            return a;
    return NULL;
}
static Symbol *buscar(Scope *s, const char *nome) {
    for (; s; s = s->parent) {
        Symbol *a = local(s, nome);
        if (a)
            return a;
    }
    return NULL;
}
static void inserir(Scope *s, AST *n, int validar) {
    if (!n->tok.lexema[0])
        return;
    if (local(s, n->tok.lexema)) {
        if (validar)
            registrar(2, n->tok, "Simbolo ja declarado neste escopo");
        return;
    }
    Symbol *a = calloc(1, sizeof *a);
    if (!a)
        exit(2);
    a->decl = n;
    a->scope = s;
    unsigned h = hashSimbolo(s, n->tok.lexema);
    a->proxHash = tabelaHash[h];
    tabelaHash[h] = a;
    if (tail)
        tail->next = a;
    else
        symbols = a;
    tail = a;
}
static void imprimirSimbolos(void) {
    puts("\nTabela de simbolos");
    printf("%-20s%-15s%-12s%-8s%s\n", "Simbolo", "Categoria", "Tipo", "Linha", "Escopo");
    for (Symbol *s = symbols; s; s = s->next)
        printf("%-20s%-15s%-12s%-8d%s\n", s->decl->tok.lexema, kindname(s->decl->kind),
               s->decl->type[0] ? s->decl->type : "-", s->decl->tok.linha, s->scope->nome);
    if (!symbols)
        puts("Nenhum simbolo encontrado.");
}
static void liberarSimbolos(void) {
    while (symbols) {
        Symbol *n = symbols->next;
        free(symbols);
        symbols = n;
    }
    while (scopes) {
        Scope *n = scopes->next;
        free(scopes);
        scopes = n;
    }
}
