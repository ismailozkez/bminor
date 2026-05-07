/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    KEYWORD_ARRAY = 258,           /* KEYWORD_ARRAY  */
    KEYWORD_BOOLEAN = 259,         /* KEYWORD_BOOLEAN  */
    KEYWORD_CHAR = 260,            /* KEYWORD_CHAR  */
    KEYWORD_ELSE = 261,            /* KEYWORD_ELSE  */
    KEYWORD_FALSE = 262,           /* KEYWORD_FALSE  */
    KEYWORD_FOR = 263,             /* KEYWORD_FOR  */
    KEYWORD_FUNCTION = 264,        /* KEYWORD_FUNCTION  */
    KEYWORD_IF = 265,              /* KEYWORD_IF  */
    KEYWORD_INTEGER = 266,         /* KEYWORD_INTEGER  */
    KEYWORD_PRINT = 267,           /* KEYWORD_PRINT  */
    KEYWORD_RETURN = 268,          /* KEYWORD_RETURN  */
    KEYWORD_STRING = 269,          /* KEYWORD_STRING  */
    KEYWORD_TRUE = 270,            /* KEYWORD_TRUE  */
    KEYWORD_VOID = 271,            /* KEYWORD_VOID  */
    KEYWORD_WHILE = 272,           /* KEYWORD_WHILE  */
    PLUS = 273,                    /* PLUS  */
    MINUS = 274,                   /* MINUS  */
    STAR = 275,                    /* STAR  */
    SLASH = 276,                   /* SLASH  */
    PERCENT = 277,                 /* PERCENT  */
    CARET = 278,                   /* CARET  */
    ASSIGN = 279,                  /* ASSIGN  */
    EQ = 280,                      /* EQ  */
    NEQ = 281,                     /* NEQ  */
    LT = 282,                      /* LT  */
    LE = 283,                      /* LE  */
    GT = 284,                      /* GT  */
    GE = 285,                      /* GE  */
    AND = 286,                     /* AND  */
    OR = 287,                      /* OR  */
    NOT = 288,                     /* NOT  */
    INC = 289,                     /* INC  */
    DEC = 290,                     /* DEC  */
    LPAREN = 291,                  /* LPAREN  */
    RPAREN = 292,                  /* RPAREN  */
    LBRACE = 293,                  /* LBRACE  */
    RBRACE = 294,                  /* RBRACE  */
    LBRACKET = 295,                /* LBRACKET  */
    RBRACKET = 296,                /* RBRACKET  */
    SEMICOLON = 297,               /* SEMICOLON  */
    COLON = 298,                   /* COLON  */
    COMMA = 299,                   /* COMMA  */
    IDENTIFIER = 300,              /* IDENTIFIER  */
    STRING_LITERAL = 301,          /* STRING_LITERAL  */
    CHAR_LITERAL = 302,            /* CHAR_LITERAL  */
    INTEGER_LITERAL = 303,         /* INTEGER_LITERAL  */
    UMINUS = 304                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 16 "parser.y"

    struct decl *decl;
    struct stmt *stmt;
    struct expr *expr;
    struct type *type;
    struct param *param;
    char *name;
    int int_val;

#line 123 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
