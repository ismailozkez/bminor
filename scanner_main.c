#include <stdio.h>
#include <stdlib.h>
#include "parser.tab.h"

extern int yylex();
extern FILE *yyin;
extern char *yytext;
extern int line;

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if(!f) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }
    yyin = f;
    int token;
    while((token = yylex()) != 0) {
        switch(token) {
            case IDENTIFIER:      printf("%d IDENTIFIER %s\n", line, yytext); break;
            case INTEGER_LITERAL: printf("%d INTEGER_LITERAL %s\n", line, yytext); break;
            case CHAR_LITERAL:    printf("%d CHAR_LITERAL %s\n", line, yytext); break;
            case STRING_LITERAL:  printf("%d STRING_LITERAL %s\n", line, yytext); break;
            case KEYWORD_ARRAY:   printf("%d KEYWORD_ARRAY\n", line); break;
            case KEYWORD_BOOLEAN: printf("%d KEYWORD_BOOLEAN\n", line); break;
            case KEYWORD_CHAR:    printf("%d KEYWORD_CHAR\n", line); break;
            case KEYWORD_ELSE:    printf("%d KEYWORD_ELSE\n", line); break;
            case KEYWORD_FALSE:   printf("%d KEYWORD_FALSE\n", line); break;
            case KEYWORD_FOR:     printf("%d KEYWORD_FOR\n", line); break;
            case KEYWORD_FUNCTION:printf("%d KEYWORD_FUNCTION\n", line); break;
            case KEYWORD_IF:      printf("%d KEYWORD_IF\n", line); break;
            case KEYWORD_INTEGER: printf("%d KEYWORD_INTEGER\n", line); break;
            case KEYWORD_PRINT:   printf("%d KEYWORD_PRINT\n", line); break;
            case KEYWORD_RETURN:  printf("%d KEYWORD_RETURN\n", line); break;
            case KEYWORD_STRING:  printf("%d KEYWORD_STRING\n", line); break;
            case KEYWORD_TRUE:    printf("%d KEYWORD_TRUE\n", line); break;
            case KEYWORD_VOID:    printf("%d KEYWORD_VOID\n", line); break;
            case KEYWORD_WHILE:   printf("%d KEYWORD_WHILE\n", line); break;
            case PLUS:            printf("%d PLUS\n", line); break;
            case MINUS:           printf("%d MINUS\n", line); break;
            case STAR:            printf("%d STAR\n", line); break;
            case SLASH:           printf("%d SLASH\n", line); break;
            case PERCENT:         printf("%d PERCENT\n", line); break;
            case CARET:           printf("%d CARET\n", line); break;
            case ASSIGN:          printf("%d ASSIGN\n", line); break;
            case EQ:              printf("%d EQ\n", line); break;
            case NEQ:             printf("%d NEQ\n", line); break;
            case LT:              printf("%d LT\n", line); break;
            case LE:              printf("%d LE\n", line); break;
            case GT:              printf("%d GT\n", line); break;
            case GE:              printf("%d GE\n", line); break;
            case AND:             printf("%d AND\n", line); break;
            case OR:              printf("%d OR\n", line); break;
            case NOT:             printf("%d NOT\n", line); break;
            case INC:             printf("%d INC\n", line); break;
            case DEC:             printf("%d DEC\n", line); break;
            case LPAREN:          printf("%d LPAREN\n", line); break;
            case RPAREN:          printf("%d RPAREN\n", line); break;
            case LBRACE:          printf("%d LBRACE\n", line); break;
            case RBRACE:          printf("%d RBRACE\n", line); break;
            case LBRACKET:        printf("%d LBRACKET\n", line); break;
            case RBRACKET:        printf("%d RBRACKET\n", line); break;
            case SEMICOLON:       printf("%d SEMICOLON\n", line); break;
            case COLON:           printf("%d COLON\n", line); break;
            case COMMA:           printf("%d COMMA\n", line); break;
            default:              printf("%d UNKNOWN\n", line); break;
        }
    }
    fclose(f);
    return 0;
}