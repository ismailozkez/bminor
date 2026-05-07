%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

int line = 1;
%}

%option noyywrap

%%

[ \t\r]+        { /* skip whitespace */ }
\n              { line++; }

"/*"([^*]|\*+[^*/])*\*+"/"  { /* skip C-style comment */ }
"//"[^\n]*      { /* skip C++ style comment */ }

"array"         { return KEYWORD_ARRAY; }
"boolean"       { return KEYWORD_BOOLEAN; }
"char"          { return KEYWORD_CHAR; }
"else"          { return KEYWORD_ELSE; }
"false"         { return KEYWORD_FALSE; }
"for"           { return KEYWORD_FOR; }
"function"      { return KEYWORD_FUNCTION; }
"if"            { return KEYWORD_IF; }
"integer"       { return KEYWORD_INTEGER; }
"print"         { return KEYWORD_PRINT; }
"return"        { return KEYWORD_RETURN; }
"string"        { return KEYWORD_STRING; }
"true"          { return KEYWORD_TRUE; }
"void"          { return KEYWORD_VOID; }
"while"         { return KEYWORD_WHILE; }

[a-zA-Z_][a-zA-Z0-9_]*  { yylval.name = strdup(yytext); return IDENTIFIER; }

[0-9]+          { yylval.int_val = atoi(yytext); return INTEGER_LITERAL; }

\'([^'\\]|\\.)*\'  { yylval.name = strdup(yytext); return CHAR_LITERAL; }

\"([^"\\]|\\.)*\"  { yylval.name = strdup(yytext); return STRING_LITERAL; }

"++"            { return INC; }
"--"            { return DEC; }
"<="            { return LE; }
">="            { return GE; }
"=="            { return EQ; }
"!="            { return NEQ; }
"&&"            { return AND; }
"||"            { return OR; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return STAR; }
"/"             { return SLASH; }
"%"             { return PERCENT; }
"^"             { return CARET; }
"="             { return ASSIGN; }
"<"             { return LT; }
">"             { return GT; }
"!"             { return NOT; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
";"             { return SEMICOLON; }
":"             { return COLON; }
","             { return COMMA; }

.               { fprintf(stderr, "ERROR: unexpected character '%s' at line %d\n", yytext, line); }

%%

