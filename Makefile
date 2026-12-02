CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Wpedantic -Iinclude
SRC     = $(wildcard src/*.c) main.c
OBJ     = $(patsubst %.c,build/%.o,$(SRC))
BIN     = cityroute

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: %.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compilacao com sanitizers (use durante o desenvolvimento)
debug: CFLAGS += -g -O0 -fsanitize=address,undefined
debug: clean $(BIN)

run: $(BIN)
	./$(BIN)

# Teste de vazamentos (RNF-03), se o valgrind estiver instalado
valgrind: $(BIN)
	valgrind --leak-check=full --show-leak-kinds=all ./$(BIN)

# Testes do Modulo 1 (BST): nao dependem de heap nem historico
test_bst: tests/test_bst.c src/bst.c src/tipos.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -g -o $@ tests/test_bst.c src/bst.c src/tipos.c

# Testes do Modulo 3 (Historico, Insertion Sort e Relatorio Ordenado)
test_hist_ord: tests/test_historico_ordenacao.c src/historico.c src/ordenacao.c src/relatorio.c src/tipos.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -g -o $@ tests/test_historico_ordenacao.c src/historico.c src/ordenacao.c src/relatorio.c src/tipos.c

test: test_bst test_hist_ord
	./test_bst
	./test_hist_ord

test-valgrind: test_bst test_hist_ord
	valgrind --leak-check=full --error-exitcode=1 ./test_bst
	valgrind --leak-check=full --error-exitcode=1 ./test_hist_ord

clean:
	rm -rf build $(BIN) test_bst test_hist_ord

.PHONY: all debug run valgrind test test-valgrind clean
