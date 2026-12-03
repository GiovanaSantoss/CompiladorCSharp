CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic
TARGET = compilador
OBJS = main.o lexer.o parser.o ast.o semantic.o simbolos.o erros.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c lexer.h ast.h erros.h parser.h simbolos.h semantic.h
lexer.o: lexer.c lexer.h
parser.o: parser.c parser.h ast.h lexer.h erros.h
ast.o: ast.c ast.h lexer.h
semantic.o: semantic.c semantic.h simbolos.h erros.h ast.h lexer.h
simbolos.o: simbolos.c simbolos.h erros.h ast.h lexer.h
erros.o: erros.c erros.h lexer.h

test: $(TARGET)
	-./$(TARGET) testes/correto.cs
	-./$(TARGET) testes/erros_lexicos_sintaticos.cs
	-./$(TARGET) testes/erros_semanticos.cs
	-./$(TARGET) testes/funcoes_escopos.cs

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all test clean
