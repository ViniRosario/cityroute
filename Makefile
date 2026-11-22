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

clean:
	rm -rf build $(BIN)

.PHONY: all debug run valgrind clean
