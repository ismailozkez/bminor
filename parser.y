%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylex();
extern int line;
extern FILE *yyin;
extern char *yytext;
void yyerror(const char *s);

struct decl *root = NULL;
%}

%union {
    struct decl *decl;
    struct stmt *stmt;
    struct expr *expr;
    struct type *type;
    struct param *param;
    char *name;
    int int_val;
}

%token KEYWORD_ARRAY KEYWORD_BOOLEAN KEYWORD_CHAR KEYWORD_ELSE
%token KEYWORD_FALSE KEYWORD_FOR KEYWORD_FUNCTION KEYWORD_IF
%token KEYWORD_INTEGER KEYWORD_PRINT KEYWORD_RETURN KEYWORD_STRING
%token KEYWORD_TRUE KEYWORD_VOID KEYWORD_WHILE
%token PLUS MINUS STAR SLASH PERCENT CARET
%token ASSIGN EQ NEQ LT LE GT GE AND OR NOT
%token INC DEC
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token SEMICOLON COLON COMMA

%token <name> IDENTIFIER STRING_LITERAL CHAR_LITERAL
%token <int_val> INTEGER_LITERAL

%type <decl> decl_list decl var_decl func_decl
%type <stmt> stmt_list stmt
%type <expr> expr expr_list opt_expr
%type <type> type
%type <param> param_list param

%right ASSIGN
%left OR
%left AND
%left EQ NEQ
%left LT LE GT GE
%left PLUS MINUS
%left STAR SLASH PERCENT
%right CARET
%right NOT UMINUS
%left INC DEC

%%

program
    : decl_list { root = $1; }
    ;

decl_list
    : decl_list decl { $1->next = $2; $$ = $1; }
    | decl           { $$ = $1; }
    ;

decl
    : var_decl SEMICOLON { $$ = $1; }
    | func_decl          { $$ = $1; }
    ;

var_decl
    : IDENTIFIER COLON type
        { $$ = decl_create(DECL_VAR, $1); $$->type = $3; }
    | IDENTIFIER COLON type ASSIGN expr
        { $$ = decl_create(DECL_VAR, $1); $$->type = $3; $$->value = $5; }
    | IDENTIFIER COLON type ASSIGN LBRACE expr_list RBRACE
        { $$ = decl_create(DECL_VAR, $1); $$->type = $3; $$->array_values = $6; }
    ;

type
    : KEYWORD_INTEGER  { $$ = type_create(TYPE_INTEGER, NULL, 0); }
    | KEYWORD_BOOLEAN  { $$ = type_create(TYPE_BOOLEAN, NULL, 0); }
    | KEYWORD_CHAR     { $$ = type_create(TYPE_CHAR, NULL, 0); }
    | KEYWORD_STRING   { $$ = type_create(TYPE_STRING, NULL, 0); }
    | KEYWORD_VOID     { $$ = type_create(TYPE_VOID, NULL, 0); }
    | KEYWORD_ARRAY LBRACKET RBRACKET type
        { $$ = type_create(TYPE_ARRAY, $4, 0); }
    | KEYWORD_ARRAY LBRACKET INTEGER_LITERAL RBRACKET type
        { $$ = type_create(TYPE_ARRAY, $5, $3); }
    ;

func_decl
    : IDENTIFIER COLON KEYWORD_FUNCTION type LPAREN param_list RPAREN ASSIGN LBRACE stmt_list RBRACE
        { $$ = decl_create(DECL_FUNC, $1); $$->type = $4; $$->params = $6; $$->body = $10; }
    | IDENTIFIER COLON KEYWORD_FUNCTION type LPAREN param_list RPAREN SEMICOLON
        { $$ = decl_create(DECL_PROTO, $1); $$->type = $4; $$->params = $6; }
    ;

param_list
    : param_list COMMA param { $1->next = $3; $$ = $1; }
    | param                  { $$ = $1; }
    |                        { $$ = NULL; }
    ;

param
    : IDENTIFIER COLON type { $$ = param_create($1, $3, NULL); }
    ;

stmt_list
    : stmt_list stmt
        {
            if($1) {
                struct stmt *tmp = $1;
                while(tmp->next) tmp = tmp->next;
                tmp->next = $2;
                $$ = $1;
            } else {
                $$ = $2;
            }
        }
    |   { $$ = NULL; }
    ;

stmt
    : expr SEMICOLON
        { $$ = stmt_create(STMT_EXPR); $$->expr = $1; }
    | KEYWORD_RETURN expr SEMICOLON
        { $$ = stmt_create(STMT_RETURN); $$->expr = $2; }
    | KEYWORD_RETURN SEMICOLON
        { $$ = stmt_create(STMT_RETURN); }
    | KEYWORD_PRINT expr_list SEMICOLON
        { $$ = stmt_create(STMT_PRINT); $$->expr = $2; }
    | KEYWORD_IF LPAREN expr RPAREN stmt
        { $$ = stmt_create(STMT_IF); $$->expr = $3; $$->body = $5; }
    | KEYWORD_IF LPAREN expr RPAREN stmt KEYWORD_ELSE stmt
        { $$ = stmt_create(STMT_IF_ELSE); $$->expr = $3; $$->body = $5; $$->else_body = $7; }
    | KEYWORD_FOR LPAREN opt_expr SEMICOLON opt_expr SEMICOLON opt_expr RPAREN stmt
        { $$ = stmt_create(STMT_FOR); $$->expr = $3; $$->expr2 = $5; $$->expr3 = $7; $$->body = $9; }
    | LBRACE stmt_list RBRACE
        { $$ = stmt_create(STMT_BLOCK); $$->body = $2; }
    | var_decl SEMICOLON
        { $$ = stmt_create(STMT_DECL); $$->decl = $1; }
    ;

opt_expr
    : expr  { $$ = $1; }
    |       { $$ = NULL; }
    ;

expr_list
    : expr_list COMMA expr
        {
            struct expr *tmp = $1;
            while(tmp->next) tmp = tmp->next;
            tmp->next = $3;
            $$ = $1;
        }
    | expr { $$ = $1; }
    ;

expr
    : expr ASSIGN expr  { $$ = expr_create(EXPR_ASSIGN, $1, $3); }
    | expr OR expr      { $$ = expr_create(EXPR_OR, $1, $3); }
    | expr AND expr     { $$ = expr_create(EXPR_AND, $1, $3); }
    | expr EQ expr      { $$ = expr_create(EXPR_EQ, $1, $3); }
    | expr NEQ expr     { $$ = expr_create(EXPR_NEQ, $1, $3); }
    | expr LT expr      { $$ = expr_create(EXPR_LT, $1, $3); }
    | expr LE expr      { $$ = expr_create(EXPR_LE, $1, $3); }
    | expr GT expr      { $$ = expr_create(EXPR_GT, $1, $3); }
    | expr GE expr      { $$ = expr_create(EXPR_GE, $1, $3); }
    | expr PLUS expr    { $$ = expr_create(EXPR_ADD, $1, $3); }
    | expr MINUS expr   { $$ = expr_create(EXPR_SUB, $1, $3); }
    | expr STAR expr    { $$ = expr_create(EXPR_MUL, $1, $3); }
    | expr SLASH expr   { $$ = expr_create(EXPR_DIV, $1, $3); }
    | expr PERCENT expr { $$ = expr_create(EXPR_MOD, $1, $3); }
    | expr CARET expr   { $$ = expr_create(EXPR_EXP, $1, $3); }
    | NOT expr          { $$ = expr_create(EXPR_NOT, $2, NULL); }
    | MINUS expr %prec UMINUS { $$ = expr_create(EXPR_NEG, $2, NULL); }
    | expr INC          { $$ = expr_create(EXPR_INC, $1, NULL); }
    | expr DEC          { $$ = expr_create(EXPR_DEC, $1, NULL); }
    | IDENTIFIER LPAREN expr_list RPAREN
        { $$ = expr_create(EXPR_CALL, NULL, NULL); $$->name = $1; $$->args = $3; }
    | IDENTIFIER LPAREN RPAREN
        { $$ = expr_create(EXPR_CALL, NULL, NULL); $$->name = $1; $$->args = NULL; }
    | IDENTIFIER LBRACKET expr RBRACKET
        { $$ = expr_create(EXPR_SUBSCRIPT, $3, NULL); $$->name = $1; }
    | IDENTIFIER        { $$ = expr_create_ident($1); }
    | INTEGER_LITERAL   { $$ = expr_create_int($1); }
    | CHAR_LITERAL      { $$ = expr_create(EXPR_CHAR, NULL, NULL); $$->str_val = $1; }
    | STRING_LITERAL    { $$ = expr_create_string($1); }
    | KEYWORD_TRUE      { $$ = expr_create_bool(1); }
    | KEYWORD_FALSE     { $$ = expr_create_bool(0); }
    | LPAREN expr RPAREN { $$ = $2; }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Parse error at line %d: %s\n", line, s);
}

