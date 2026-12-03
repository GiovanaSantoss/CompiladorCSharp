# Compilador CSharp

Front-end didatico para um subconjunto de C#, escrito em C. O lexer original e preservado; o parser descendente recursivo constroi a AST, percorrida pela etapa semantica. Os arquivos .h sao incluidos em main.c para manter a compilacao em uma unidade.

## Compilar e executar

```sh
make            # compila (gcc -std=c99 -Wall -Wextra -pedantic)
make test       # roda os 3 casos de teste
./compilador testes/correto.cs
make clean
```

Sem make: `gcc -std=c99 -Wall -Wextra main.c -o compilador`

No Eclipse, importe o projeto existente e informe o caminho do arquivo .cs em Run Configurations > Arguments.

## Arquivos

- main.c: lexer e integracao das etapas.
- parser.h: analise sintatica e construcao da AST.
- ast.h: nos, ligacoes, impressao e liberacao da arvore.
- simbolos.h: tabela de declaracoes e escopos hierarquicos.
- semantico.h: percurso da AST e verificacao de tipos, declaracoes, atribuicoes, operadores, condicoes, argumentos e retornos.
- erros.h: armazenamento e exibicao de erros das tres etapas.

## Resultados

O programa imprime tokens (com linha e coluna), AST textual, tabela de simbolos e tabela de erros. Retorna 1 quando encontra erros, 0 caso contrario. Se houver erros lexicos ou sintaticos, a AST e a tabela de simbolos podem ser parciais e os diagnosticos semanticos sao desativados para evitar cascatas.

## Limites

Subconjunto de C#, nao um compilador completo. Tipos int, double, bool, string, void e vetores simples; classes, namespaces, campos, metodos, parametros, blocos, if/else, while, for e return. Chamadas simples de metodos da classe e Console.WriteLine. Nao implementa sobrecarga, resolucao geral de membros, verificacao de acesso, atribuicao definida, analise de todos os caminhos de retorno ou geracao de executavel C#. Escopos e regras de tipos simplificados. A recuperacao sintatica pode produzir erros em cascata.

## Documentacao

- `docs/Relatorio_Compilador_CSharp.pdf`: relatorio tecnico (linguagem, gramatica EBNF, AFD do lexico, decisoes, testes, dificuldades, limitacoes, uso de IA).
- `docs/afd.png`: automato finito deterministico do analisador lexico.

## Integrantes

Arthur Faria Fantoni, Arthur Santos Rodrigues, Giovana Gonzaga dos Santos, Sofia Laila Silva Reis.
