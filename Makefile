CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic
TARGET = compilador
FONTES = main.c
CABECALHOS = ast.h erros.h parser.h simbolos.h semantico.h

all: $(TARGET)

$(TARGET): $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) $(FONTES) -o $(TARGET)

test: $(TARGET)
	-./$(TARGET) testes/correto.cs
	-./$(TARGET) testes/erros_lexicos_sintaticos.cs
	-./$(TARGET) testes/erros_semanticos.cs

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all test clean
