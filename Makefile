CC = gcc
FLEX = flex
BISON = bison

PARSER_SRC = parser.tab.c lex.yy.c
AST_SRC = ast.c

all: scanner parser pretty typecheck codegen

parser.tab.c parser.tab.h: parser.y
	$(BISON) -d parser.y

lex.yy.c: scanner.l parser.tab.h
	$(FLEX) scanner.l

scanner: $(PARSER_SRC) $(AST_SRC) scanner_main.c
	$(CC) $(PARSER_SRC) $(AST_SRC) scanner_main.c -o scanner

parser: $(PARSER_SRC) $(AST_SRC) pretty.c
	$(CC) $(PARSER_SRC) $(AST_SRC) pretty.c -o parser

pretty: $(PARSER_SRC) $(AST_SRC) pretty.c
	$(CC) $(PARSER_SRC) $(AST_SRC) pretty.c -o pretty

typecheck: $(PARSER_SRC) $(AST_SRC) typechecker.c typecheck_main.c
	$(CC) $(PARSER_SRC) $(AST_SRC) typechecker.c typecheck_main.c -o typecheck

codegen: $(PARSER_SRC) $(AST_SRC) codegen.c codegen_main.c
	$(CC) $(PARSER_SRC) $(AST_SRC) codegen.c codegen_main.c -o codegen

clean:
	rm -f parser.tab.c parser.tab.h lex.yy.c
	rm -f scanner parser pretty typecheck codegen
	rm -f *.s *.o

.PHONY: all clean scanner parser pretty typecheck codegen