CC = gcc
FLEX = flex
BISON = bison

CFLAGS = -Wall -Wextra -Isrc/parser -Isrc/ast -Isrc/semantic -Isrc/symbol_table

TARGET = src/compiler
PARSER_C = src/parser/parser.tab.c
PARSER_H = src/parser/parser.tab.h
LEXER_C = src/lexer/lex.yy.c

SOURCES = $(PARSER_C) $(LEXER_C) \
          src/ast/ast.c \
          src/semantic/semantic.c \
          src/symbol_table/symbol_table.c \
          src/tac/tac.c \
          src/interpreter/interpreter.c

.PHONY: all clean
all: $(TARGET)

$(PARSER_C) $(PARSER_H): src/parser/parser.y
	$(BISON) -d -o $(PARSER_C) $<

$(LEXER_C): src/lexer/lexer.l $(PARSER_H)
	$(FLEX) -o $@ $<

$(TARGET): $(SOURCES) $(PARSER_H) $(wildcard src/*/*.h)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

clean:
	rm -f $(TARGET)

.PHONY: test
test: $(TARGET)
	@set -e; \
	for input in tests/valid/*.txt; do \
		if ! output=$$(./$(TARGET) < "$$input" 2>&1) || \
		   ! printf '%s\n' "$$output" | grep -q 'THREE ADDRESS CODE'; then \
			printf 'FAIL: %s\n%s\n' "$$input" "$$output"; \
			exit 1; \
		fi; \
		printf 'PASS: %s\n' "$$input"; \
	done; \
	for input in tests/invalid/*.txt; do \
		status=0; \
		output=$$(./$(TARGET) < "$$input" 2>&1) || status=$$?; \
		if [ "$$status" -ne 1 ] || \
		   printf '%s\n' "$$output" | grep -q 'THREE ADDRESS CODE'; then \
			printf 'FAIL: %s (exit %s)\n%s\n' "$$input" "$$status" "$$output"; \
			exit 1; \
		fi; \
		printf 'PASS: %s\n' "$$input"; \
	done

	@set -e; \
	output=$$(printf '%s\n' 'int i = 0; for (; i < 2; ) { i++; } print i;' | ./$(TARGET)); \
	for line in 't1 = i < 2' 'IF_FALSE t1 GOTO L2' 'i = i + 1' 'GOTO L1' 'PRINT i'; do \
		if ! printf '%s\n' "$$output" | grep -Fxq "$$line"; then \
			printf 'FAIL: for TAC missing "%s"\n' "$$line"; \
			exit 1; \
		fi; \
	done; \
	printf '%s\n' 'PASS: for TAC with empty init and update'

.PHONY: demo
demo: BISON = $(or $(firstword $(wildcard /opt/homebrew/opt/bison/bin/bison /usr/local/opt/bison/bin/bison)),bison)
demo: $(TARGET)
	python3 web/server.py --open
