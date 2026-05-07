#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// Symbol table
#define MAX_SYMBOLS 1024
#define MAX_SCOPES 64

typedef struct {
    char *name;
    struct type *type;
} symbol_t;

typedef struct {
    symbol_t symbols[MAX_SYMBOLS];
    int count;
} scope_t;

static scope_t scopes[MAX_SCOPES];
static int scope_depth = 0;
static int error_count = 0;

void scope_enter() {
    scopes[scope_depth].count = 0;
    scope_depth++;
}

void scope_exit() {
    scope_depth--;
}

void scope_bind(char *name, struct type *type) {
    scope_t *s = &scopes[scope_depth - 1];
    s->symbols[s->count].name = strdup(name);
    s->symbols[s->count].type = type;
    s->count++;
}

struct type *scope_lookup(char *name) {
    for(int i = scope_depth - 1; i >= 0; i--) {
        scope_t *s = &scopes[i];
        for(int j = 0; j < s->count; j++) {
            if(strcmp(s->symbols[j].name, name) == 0) {
                return s->symbols[j].type;
            }
        }
    }
    return NULL;
}

int types_equal(struct type *a, struct type *b) {
    if(!a || !b) return 0;
    if(a->kind != b->kind) return 0;
    if(a->kind == TYPE_ARRAY) return types_equal(a->subtype, b->subtype);
    return 1;
}

const char *type_name(struct type *t) {
    if(!t) return "unknown";
    switch(t->kind) {
        case TYPE_INTEGER:  return "integer";
        case TYPE_BOOLEAN:  return "boolean";
        case TYPE_CHAR:     return "char";
        case TYPE_STRING:   return "string";
        case TYPE_VOID:     return "void";
        case TYPE_ARRAY:    return "array";
        case TYPE_FUNCTION: return "function";
    }
    return "unknown";
}

struct type *typecheck_expr(struct expr *e) {
    if(!e) return NULL;

    struct type *left, *right;

    switch(e->kind) {
        case EXPR_INT:
            return type_create(TYPE_INTEGER, NULL, 0);
        case EXPR_BOOL:
            return type_create(TYPE_BOOLEAN, NULL, 0);
        case EXPR_CHAR:
            return type_create(TYPE_CHAR, NULL, 0);
        case EXPR_STRING:
            return type_create(TYPE_STRING, NULL, 0);

        case EXPR_IDENT: {
            struct type *t = scope_lookup(e->name);
            if(!t) {
                fprintf(stderr, "Type error: undefined variable '%s'\n", e->name);
                error_count++;
                return type_create(TYPE_INTEGER, NULL, 0);
            }
            return t;
        }

        case EXPR_ADD: case EXPR_SUB: case EXPR_MUL:
        case EXPR_DIV: case EXPR_MOD: case EXPR_EXP:
            left = typecheck_expr(e->left);
            right = typecheck_expr(e->right);
            if(!left || left->kind != TYPE_INTEGER) {
                fprintf(stderr, "Type error: arithmetic requires integer operands\n");
                error_count++;
            }
            if(!right || right->kind != TYPE_INTEGER) {
                fprintf(stderr, "Type error: arithmetic requires integer operands\n");
                error_count++;
            }
            return type_create(TYPE_INTEGER, NULL, 0);

        case EXPR_LT: case EXPR_LE: case EXPR_GT: case EXPR_GE:
        case EXPR_EQ: case EXPR_NEQ:
            left = typecheck_expr(e->left);
            right = typecheck_expr(e->right);
            if(!types_equal(left, right)) {
                fprintf(stderr, "Type error: comparison requires matching types (got %s and %s)\n",
                    type_name(left), type_name(right));
                error_count++;
            }
            return type_create(TYPE_BOOLEAN, NULL, 0);

        case EXPR_AND: case EXPR_OR:
            left = typecheck_expr(e->left);
            right = typecheck_expr(e->right);
            if(!left || left->kind != TYPE_BOOLEAN) {
                fprintf(stderr, "Type error: logical operators require boolean operands\n");
                error_count++;
            }
            if(!right || right->kind != TYPE_BOOLEAN) {
                fprintf(stderr, "Type error: logical operators require boolean operands\n");
                error_count++;
            }
            return type_create(TYPE_BOOLEAN, NULL, 0);

        case EXPR_NOT:
            left = typecheck_expr(e->left);
            if(!left || left->kind != TYPE_BOOLEAN) {
                fprintf(stderr, "Type error: '!' requires boolean operand\n");
                error_count++;
            }
            return type_create(TYPE_BOOLEAN, NULL, 0);

        case EXPR_NEG:
            left = typecheck_expr(e->left);
            if(!left || left->kind != TYPE_INTEGER) {
                fprintf(stderr, "Type error: unary minus requires integer operand\n");
                error_count++;
            }
            return type_create(TYPE_INTEGER, NULL, 0);

        case EXPR_INC: case EXPR_DEC:
            left = typecheck_expr(e->left);
            if(!left || left->kind != TYPE_INTEGER) {
                fprintf(stderr, "Type error: '++/--' requires integer operand\n");
                error_count++;
            }
            return type_create(TYPE_INTEGER, NULL, 0);

        case EXPR_ASSIGN: {
            left = typecheck_expr(e->left);
            right = typecheck_expr(e->right);
            if(!types_equal(left, right)) {
                fprintf(stderr, "Type error: assignment type mismatch (got %s and %s)\n",
                    type_name(left), type_name(right));
                error_count++;
            }
            return left;
        }

        case EXPR_CALL: {
            struct type *t = scope_lookup(e->name);
            if(!t) {
                fprintf(stderr, "Type error: undefined function '%s'\n", e->name);
                error_count++;
                return type_create(TYPE_VOID, NULL, 0);
            }
            if(t->kind != TYPE_FUNCTION) {
                fprintf(stderr, "Type error: '%s' is not a function\n", e->name);
                error_count++;
                return type_create(TYPE_VOID, NULL, 0);
            }
            return t->return_type ? t->return_type : type_create(TYPE_VOID, NULL, 0);
        }

        case EXPR_SUBSCRIPT: {
            struct type *t = scope_lookup(e->name);
            if(!t) {
                fprintf(stderr, "Type error: undefined array '%s'\n", e->name);
                error_count++;
                return type_create(TYPE_INTEGER, NULL, 0);
            }
            if(t->kind != TYPE_ARRAY) {
                fprintf(stderr, "Type error: '%s' is not an array\n", e->name);
                error_count++;
                return type_create(TYPE_INTEGER, NULL, 0);
            }
            struct type *idx = typecheck_expr(e->left);
            if(!idx || idx->kind != TYPE_INTEGER) {
                fprintf(stderr, "Type error: array index must be integer\n");
                error_count++;
            }
            return t->subtype;
        }

        default:
            return type_create(TYPE_INTEGER, NULL, 0);
    }
}

void typecheck_stmt(struct stmt *s, struct type *return_type) {
    while(s) {
        switch(s->kind) {
            case STMT_EXPR:
                typecheck_expr(s->expr);
                break;

            case STMT_RETURN: {
                struct type *t = typecheck_expr(s->expr);
                if(return_type && s->expr) {
                    if(!types_equal(t, return_type)) {
                        fprintf(stderr, "Type error: return type mismatch (expected %s, got %s)\n",
                            type_name(return_type), type_name(t));
                        error_count++;
                    }
                }
                break;
            }

            case STMT_PRINT: {
                struct expr *e = s->expr;
                while(e) {
                    typecheck_expr(e);
                    e = e->next;
                }
                break;
            }

            case STMT_IF:
            case STMT_IF_ELSE: {
                struct type *t = typecheck_expr(s->expr);
                if(!t || t->kind != TYPE_BOOLEAN) {
                    fprintf(stderr, "Type error: if condition must be boolean\n");
                    error_count++;
                }
                scope_enter();
                typecheck_stmt(s->body, return_type);
                scope_exit();
                if(s->else_body) {
                    scope_enter();
                    typecheck_stmt(s->else_body, return_type);
                    scope_exit();
                }
                break;
            }

            case STMT_FOR:
                scope_enter();
                typecheck_expr(s->expr);
                if(s->expr2) {
                    struct type *t = typecheck_expr(s->expr2);
                    if(!t || t->kind != TYPE_BOOLEAN) {
                        fprintf(stderr, "Type error: for condition must be boolean\n");
                        error_count++;
                    }
                }
                typecheck_expr(s->expr3);
                typecheck_stmt(s->body, return_type);
                scope_exit();
                break;

            case STMT_BLOCK:
                scope_enter();
                typecheck_stmt(s->body, return_type);
                scope_exit();
                break;

            case STMT_DECL:
                if(s->decl) {
                    scope_bind(s->decl->name, s->decl->type);
                    if(s->decl->value) {
                        struct type *t = typecheck_expr(s->decl->value);
                        if(!types_equal(t, s->decl->type)) {
                            fprintf(stderr, "Type error: variable '%s' type mismatch\n", s->decl->name);
                            error_count++;
                        }
                    }
                }
                break;
        }
        s = s->next;
    }
}

void typecheck_decl(struct decl *d) {
    while(d) {
        switch(d->kind) {
            case DECL_VAR:
                scope_bind(d->name, d->type);
                if(d->value) {
                    struct type *t = typecheck_expr(d->value);
                    if(!types_equal(t, d->type)) {
                        fprintf(stderr, "Type error: variable '%s' type mismatch (expected %s, got %s)\n",
                            d->name, type_name(d->type), type_name(t));
                        error_count++;
                    }
                }
                break;

            case DECL_FUNC:
            case DECL_PROTO: {
                struct type *func_type = type_create(TYPE_FUNCTION, NULL, 0);
                func_type->return_type = d->type;
                func_type->params = d->params;
                scope_bind(d->name, func_type);

                if(d->kind == DECL_FUNC) {
                    scope_enter();
                    struct param *p = d->params;
                    while(p) {
                        scope_bind(p->name, p->type);
                        p = p->next;
                    }
                    typecheck_stmt(d->body, d->type);
                    scope_exit();
                }
                break;
            }
        }
        d = d->next;
    }
}

void typecheck_program(struct decl *program) {
    error_count = 0;
    scope_enter();
    typecheck_decl(program);
    scope_exit();

    if(error_count == 0) {
        printf("Type check passed!\n");
    } else {
        printf("Type check failed with %d error(s).\n", error_count);
    }
}