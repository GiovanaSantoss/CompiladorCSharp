# Compilador CSharp

Front-end didatico para um subconjunto de C#, escrito em C (C99). O lexer gera os tokens, o parser descendente recursivo constroi a AST e a etapa semantica a percorre verificando tipos e escopos.

## Compilar e executar

```sh
make            # compila (gcc -std=c99 -Wall -Wextra -pedantic)
make test       # roda os 4 casos de teste da pasta testes/
./compilador testes/correto.cs
make clean
```

### Menu de testes

Rodando sem argumentos (por exemplo, no Eclipse sem configurar Arguments), o programa abre um menu:

```
1 - testes/correto.cs
2 - testes/erros_lexicos_sintaticos.cs
3 - testes/erros_semanticos.cs
4 - testes/funcoes_escopos.cs
5 - Rodar todos
6 - Digitar o caminho de outro arquivo
0 - Sair
```

Tambem e possivel passar varios arquivos de uma vez: `./compilador testes/correto.cs testes/erros_semanticos.cs`

Sem make: `gcc -std=c99 -Wall -Wextra *.c -o compilador`

No Eclipse, importe o projeto existente e informe o caminho do arquivo .cs em Run Configurations > Arguments.

## Fluxo de compilacao

```
codigo .cs --> [lexer] --> tokens --> [parser] --> AST --> [semantico] --> tabela de simbolos + erros
```

1. **Analise lexica** (`lexer.c`): le o codigo caractere a caractere, ignora espacos e comentarios (`//` e `/* */`) e agrupa os caracteres em tokens, guardando linha e coluna de cada um.
2. **Analise sintatica** (`parser.c`): consome os tokens seguindo a gramatica (um procedimento por regra, descendente recursivo) e monta a arvore sintatica abstrata (AST).
3. **Analise semantica** (`semantic.c`): percorre a AST, registra declaracoes na tabela de simbolos e verifica tipos, escopos, chamadas de metodo e retornos.

Os erros de todas as etapas sao acumulados em `erros.c` e exibidos juntos ao final.

### Categorias de tokens

| Categoria | Exemplos |
|---|---|
| PALAVRA_CHAVE | `class`, `static`, `void`, `int`, `double`, `string`, `bool`, `if`, `else`, `while`, `for`, `return`, `public`, `private`, `using`, `namespace`, `true`, `false` |
| IDENTIFICADOR | `x`, `soma`, `Program` |
| NUMERO | `10`, `3.14` |
| STRING | `"texto"` |
| OPERADOR | `+`, `-`, `*`, `/`, `=`, `==`, `!=`, `<=`, `>=`, `&&`, `\|\|`, `++`, `--`, `+=`, `-=` ... |
| DELIMITADOR | `(`, `)`, `{`, `}`, `[`, `]`, `;`, `,`, `.`, `:` |
| ERRO | caractere invalido, string ou comentario nao fechado |

## Arquivos

- `lexer.c/.h`: analisador lexico (tokens com linha e coluna).
- `parser.c/.h`: analise sintatica descendente recursiva e construcao da AST.
- `ast.c/.h`: nos, ligacoes, impressao e liberacao da arvore.
- `semantic.c/.h`: percurso da AST e verificacao de tipos, declaracoes, escopos, argumentos e retornos.
- `simbolos.c/.h`: tabela de simbolos (hash) e escopos hierarquicos.
- `erros.c/.h`: armazenamento e exibicao de erros das tres etapas.
- `main.c`: leitura do arquivo e integracao das etapas.
- `Makefile`: compilacao separada dos modulos.

## Resultados

O programa imprime tokens (com linha e coluna), AST textual, tabela de simbolos e tabela de erros. Retorna 1 quando encontra erros, 0 caso contrario. Se houver erros lexicos ou sintaticos, a AST e a tabela de simbolos podem ser parciais e os diagnosticos semanticos sao desativados para evitar cascatas.

## Casos de teste

| Arquivo | O que testa | Lexicos | Sintaticos | Semanticos |
|---|---|---|---|---|
| `testes/correto.cs` | `using`, `namespace`, `int`/`double`, expressoes, `if/else`, `for`, `while`, `Console.WriteLine` | 0 | 0 | 0 |
| `testes/erros_lexicos_sintaticos.cs` | falta de `;`, expressao incompleta, caractere `@`, `)` faltando no `if` | 1 | 3 | 0 |
| `testes/erros_semanticos.cs` | string atribuida a `int`, variavel nao declarada, variavel declarada duas vezes | 0 | 0 | 3 |
| `testes/funcoes_escopos.cs` | argumentos a menos e a mais em chamada de metodo, variavel usada fora do seu bloco | 0 | 0 | 3 |

### Exemplo de saida

Trecho da saida de `./compilador testes/erros_semanticos.cs`:

```
Tabela de erros
Linha  Coluna  Categoria      Lexema              Descricao
3      13      Semantico      idade               Tipo incompativel na inicializacao
4      9       Semantico      numero              Identificador nao declarado
6      13      Semantico      x                   Simbolo ja declarado neste escopo

Erros lexicos: 0
Erros sintaticos: 0
Erros semanticos: 3
```

## Erros detectados

**Lexicos** (`lexer.c`): caractere invalido, string nao terminada, comentario de bloco nao terminado.

**Sintaticos** (`parser.c`): token inesperado, com a mensagem indicando o que era esperado (ex.: `Esperado 'class' (encontrado '22222')`).

**Semanticos** (`semantic.c` e `simbolos.c`):
- identificador nao declarado ou declarado duas vezes no mesmo escopo;
- tipo incompativel na inicializacao, na atribuicao ou no retorno;
- condicao de `if`/`while`/`for` que nao e `bool`;
- operadores aritmeticos e de comparacao com operandos nao numericos, operadores logicos (`&&`, `||`, `!`) com operandos nao `bool`;
- chamada de metodo nao declarado, com argumentos a menos, a mais ou de tipo incompativel;
- indice de vetor que nao e `int`.

## Estruturas de dados

- **AST**: cada no (`struct AST` em `ast.h`) guarda o tipo do no (classe, metodo, variavel, if, operador binario...), o token de origem, o tipo inferido e as ligacoes `child` (primeiro filho) e `next` (proximo irmao).
- **Tabela de simbolos**: tabela hash com 211 posicoes e encadeamento para colisoes (`simbolos.c`). A chave e o par (escopo, nome), entao o mesmo nome pode existir em escopos diferentes.
- **Escopos**: cada classe, metodo e bloco cria um escopo filho que aponta para o pai. A busca de um nome sobe pelos pais ate o global. Os escopos sao nomeados pelo caminho, por exemplo `global/Program#1/Main#2`.

## Limites

Subconjunto de C#, nao um compilador completo. Tipos int, double, bool, string, void e vetores simples; classes, namespaces, campos, metodos, parametros, blocos, if/else, while, for e return. Chamadas simples de metodos da classe e Console.WriteLine. Nao implementa sobrecarga, resolucao geral de membros, verificacao de acesso, atribuicao definida, analise de todos os caminhos de retorno ou geracao de executavel C#. Escopos e regras de tipos simplificados. A recuperacao sintatica pode produzir erros em cascata.

## Documentacao

- `docs/Relatorio_Compilador_CSharp.pdf`: relatorio tecnico (linguagem, gramatica EBNF, AFD do lexico, decisoes, testes, dificuldades, limitacoes, uso de IA).
- `docs/afd.png`: automato finito deterministico do analisador lexico.

## Integrantes

Arthur Faria Fantoni, Arthur Santos Rodrigues, Giovana Gonzaga dos Santos, Sofia Laila Silva Reis.
