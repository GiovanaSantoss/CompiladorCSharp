# Compilador CSharp

Front-end didatico para um subconjunto de C#, escrito em C. O lexer original e preservado; o parser descendente recursivo constroi a AST, percorrida pela etapa semantica. Os arquivos .h sao incluidos em main.c para manter a compilacao em uma unidade.

## Compilar e executar

```sh
gcc -std=c11 -Wall -Wextra main.c -o compilador.exe
./compilador.exe testes/correto.cs
./compilador.exe testes/erros_lexicos_sintaticos.cs
./compilador.exe testes/erros_semanticos.cs
```

No Eclipse, importe o projeto existente e informe o caminho do arquivo .cs em Run Configurations > Arguments.

## Arquivos

- main.c: lexer e integracao das etapas.
- parser.h: analise sintatica e construcao da AST.
- ast.h: nos, ligacoes, impressao e liberacao da arvore.
- simbolos.h: tabela de declaracoes e escopos hierarquicos.
- semantico.h: percurso da AST e verificacao de tipos, declaracoes, atribuicoes, operadores, condicoes, argumentos e retornos.
- erros.h: armazenamento e exibicao de erros das tres etapas.

## Resultados

O programa imprime tokens, AST textual, tabela de simbolos e tabela de erros. Retorna 1 quando encontra erros, 0 caso contrario. Se houver erros lexicos ou sintaticos, a AST e a tabela de simbolos podem ser parciais e os diagnosticos semanticos sao desativados para evitar cascatas.

## Limites

Subconjunto de C#, nao um compilador completo. Tipos int, bool, string, void e vetores simples; classes, namespaces, campos, metodos, parametros, blocos, if/else, while, for e return. Chamadas simples de metodos da classe e Console.WriteLine. Nao implementa sobrecarga, resolucao geral de membros, verificacao de acesso, atribuicao definida, analise de todos os caminhos de retorno ou geracao de executavel C#. Escopos e regras de tipos simplificados. O lexer original possui limitacoes em strings e comentarios nao terminados. A recuperacao sintatica pode produzir erros em cascata. DFD e relatorio nao incluidos.
