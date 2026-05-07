#ifndef AST_H
#define AST_H

typedef enum {
    EXPR_ADD, EXPR_SUB, EXPR_MUL, EXPR_DIV, EXPR_MOD, EXPR_EXP,
    EXPR_EQ, EXPR_NEQ, EXPR_LT, EXPR_LE, EXPR_GT, EXPR_GE,
    EXPR_AND, EXPR_OR, EXPR_NOT, EXPR_NEG,
    EXPR_INC, EXPR_DEC,
    EXPR_ASSIGN,
    EXPR_IDENT, EXPR_INT, EXPR_CHAR, EXPR_STRING, EXPR_BOOL,
    EXPR_CALL, EXPR_SUBSCRIPT,
} expr_kind_t;

typedef enum {
    TYPE_INTEGER, TYPE_BOOLEAN, TYPE_CHAR, TYPE_STRING, TYPE_VOID,
    TYPE_ARRAY, TYPE_FUNCTION,
} type_kind_t;

typedef enum {
    STMT_EXPR, STMT_RETURN, STMT_PRINT,
    STMT_IF, STMT_IF_ELSE,
    STMT_FOR, STMT_BLOCK,
    STMT_DECL,
} stmt_kind_t;

typedef enum {
    DECL_VAR, DECL_FUNC, DECL_PROTO,
} decl_kind_t;

struct expr {
    expr_kind_t kind;
    struct expr *left;
    struct expr *right;
    char *name;
    int int_val;
    char char_val;
    char *str_val;
    int bool_val;
    struct expr *args;
    struct expr *next;
};

struct type {
    type_kind_t kind;
    struct type *subtype;
    int array_size;
    struct param *params;
    struct type *return_type;
};

struct param {
    char *name;
    struct type *type;
    struct param *next;
};

struct stmt {
    stmt_kind_t kind;
    struct expr *expr;
    struct expr *expr2;
    struct expr *expr3;
    struct stmt *body;
    struct stmt *else_body;
    struct stmt *next;
    struct decl *decl;
};

struct decl {
    decl_kind_t kind;
    char *name;
    struct type *type;
    struct expr *value;
    struct expr *array_values;
    struct stmt *body;
    struct param *params;
    struct decl *next;
};

struct expr *expr_create(expr_kind_t kind, struct expr *left, struct expr *right);
struct expr *expr_create_ident(char *name);
struct expr *expr_create_int(int val);
struct expr *expr_create_char(char val);
struct expr *expr_create_string(char *val);
struct expr *expr_create_bool(int val);

struct type *type_create(type_kind_t kind, struct type *subtype, int size);
struct param *param_create(char *name, struct type *type, struct param *next);
struct stmt *stmt_create(stmt_kind_t kind);
struct decl *decl_create(decl_kind_t kind, char *name);

void decl_print(struct decl *d, int indent);
void stmt_print(struct stmt *s, int indent);
void expr_print(struct expr *e);
void type_print(struct type *t);
void param_print(struct param *p);

#endif